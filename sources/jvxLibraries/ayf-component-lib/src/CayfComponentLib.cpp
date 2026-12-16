#include "CayfComponentLib.h"
#include "CayfComponentLibContainer.h"
#include "common/CjvxConnectorFactory.h"

// #define AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_NO_HOST
//#define AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST

#ifdef AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST
#include "ayf-connection-host.h"
#else
#include "ayf-embedding-proxy-entries.h"
#include "ayf-embedding-libs.h"
#endif

#include "jvxHosts/CjvxDataConnections.h"

#define Q(x) #x
#define Quotes(x) Q(x)
#define SET_DLL_REFERENCE(ret, entry) ret.entry ## _call = (entry) JVX_GETPROCADDRESS(proxyLibHandleGlobal, Quotes(entry))

#define VERBOSEOUT

// Create a local data connections object if required
class myLocalHost : public AYF::IjvxDataConnections, public AYF::CjvxDataConnections, public AYF::IjvxHiddenInterface
{
public:

	jvxErrorType request_hidden_interface(jvxInterfaceType ifTp, jvxHandle** retPtr) override
	{
		switch (ifTp)
		{
		case JVX_INTERFACE_DATA_CONNECTIONS:
			if (retPtr)
			{
				*retPtr = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxDataConnections*>(this));
			}
			return JVX_NO_ERROR;
			break;
		default:
			break;
		}
		return JVX_ERROR_UNSUPPORTED;
	}

	jvxErrorType return_hidden_interface(jvxInterfaceType ifTp, jvxHandle* ptrRet) override
	{
		switch (ifTp)
		{
		case JVX_INTERFACE_DATA_CONNECTIONS:
			if (ptrRet == reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxDataConnections*>(this)))
			{
				return JVX_NO_ERROR;
			}
			return JVX_ERROR_INVALID_ARGUMENT;
			break;
		default:
			break;
		}
		return JVX_ERROR_UNSUPPORTED;
	}

	jvxErrorType object_hidden_interface(AYF::IjvxObject** objRef) override
	{
		if (objRef) *objRef = nullptr;
		return JVX_NO_ERROR;
	}

#include "codeFragments/simplify/jvxDataConnections_simplify.h"
};

/*
extern jvxErrorType register_module_host(const char* nm, jvxApiString& nmAsRegistered, AYF::IjvxObject* regMe, AYF::IjvxMinHost** hostOnReturn);
extern jvxErrorType unregister_module_host(AYF::IjvxObject* regMe);
*/

// ================================================================================================
// Here, we run the global stuff: opening sub dll once and receiving the binding references
// ================================================================================================

#ifndef AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB
JVX_HMODULE proxyLibHandleGlobal = JVX_HMODULE_INVALID;
#endif

ayfEmbeddingProxyReferences proxyReferencesGlobal;
ayfHostBindingReferences* bindingGlobal = nullptr;
jvxSize idRegisterGlobal = 0;
jvxSize refCntGlobal = 0;

jvxErrorType
CayfComponentLib::populateBindingRefs(const std::string& myRegisterName, const std::string& rootPath, ayfHostBindingReferences*& bindOnReturn, const char* fNameIniDirect, const char* fNameDllProxy, jvxBool doNotLoadProxy)
{
	
#if defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_NO_HOST) || defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST) 

	if (bindingGlobal == nullptr)
	{
#ifdef AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_NO_HOST
		ayfHostBindingReferences* ptrRet = nullptr;
		JVX_SAFE_ALLOCATE_OBJECT(ptrRet, ayfHostBindingReferences);
		ptrRet->bindType = ayfHostBindingType::AYF_HOST_BINDING_NONE;
#endif

#ifdef AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST
		ayfHostBindingReferencesMinHost* ptrRet = nullptr;
		JVX_SAFE_ALLOCATE_OBJECT(ptrRet, ayfHostBindingReferencesMinHost);		
		ptrRet->ayf_register_object_host_call = ayf_register_object_host;
		ptrRet->ayf_unregister_object_host_call = ayf_unregister_object_host;
		ptrRet->ayf_load_config_content_call = ayf_load_config_content;
		ptrRet->ayf_release_config_content_call = ayf_release_config_content;
		ptrRet->ayf_attach_component_module_call = ayf_attach_component_module;
		ptrRet->ayf_detach_component_module_call = ayf_detach_component_module;
		ptrRet->ayf_forward_text_command_call = ayf_forward_text_command;
		ptrRet->bindType = ayfHostBindingType::AYF_HOST_BINDING_MIN_HOST;
#endif

#ifdef JVX_OS_WINDOWS
		AllocConsole();
		freopen("conin$", "r", stdin);
		freopen("conout$", "w", stdout);
		freopen("conout$", "w", stderr);
		printf("Attached Debugging Window:\n");				
#endif

		bindingGlobal = static_cast<ayfHostBindingReferences*>(ptrRet);
		refCntGlobal = 1;
		bindOnReturn = bindingGlobal;
		return JVX_NO_ERROR;
	}

#else

	if (proxyLibHandleGlobal == JVX_HMODULE_INVALID)
	{
		std::string fNameDll = AYF_EMBEDDING_PROXY_HOST;
		std::string fNameIni;
		const char* fNameIniPtr = nullptr;

		if (fNameIniDirect)
		{
			fNameIni = fNameIniDirect;
			if (!fNameIni.empty())
			{
				fNameIniPtr = fNameIni.c_str();
			}
		}

		// Allow override of fNameDllProxy
		if (fNameDllProxy)
		{
			fNameDll = fNameDllProxy;
		}

		if (!doNotLoadProxy)
		{
#ifdef VERBOSEOUT
			std::cout << "Trying to open dynamic library <" << fNameDll << ">." << std::flush;
#endif
			proxyLibHandleGlobal = JVX_LOADLIBRARY(fNameDll.c_str());
		}
		else
		{
#ifdef VERBOSEOUT
			std::cout << "Open dynamic library <" << fNameDll << "> is suppressed." << std::flush;
#endif
		}
		if (proxyLibHandleGlobal != JVX_HMODULE_INVALID)
		{
#ifdef VERBOSEOUT
			std::cout << " --> Success!" << std::endl;
#endif
			SET_DLL_REFERENCE(proxyReferencesGlobal, ayf_embedding_proxy_init);
			SET_DLL_REFERENCE(proxyReferencesGlobal, ayf_embedding_proxy_terminate);

			if (proxyReferencesGlobal.ayf_embedding_proxy_init_call)
			{
				proxyReferencesGlobal.ayf_embedding_proxy_init_call(myRegisterName.c_str(), &idRegisterGlobal, &bindingGlobal, rootPath.c_str(), fNameIniPtr);
			}
			refCntGlobal = 1;
		}
		else
		{
			if (!doNotLoadProxy)
			{
#ifdef VERBOSEOUT
				std::cout << " --> Failed!" << std::endl;
#endif
			}
			// No bindngs
			ayfHostBindingReferences* ptrRet = nullptr;
			JVX_SAFE_ALLOCATE_OBJECT(ptrRet, ayfHostBindingReferences);
			ptrRet->bindType = ayfHostBindingType::AYF_HOST_BINDING_NONE;
			bindingGlobal = static_cast<ayfHostBindingReferences*>(ptrRet);			
		}

		bindOnReturn = bindingGlobal;
		return JVX_NO_ERROR;
	}
#endif

	// We need to increment the global ref counter on every single call - to find out when to unload the lib on the last component
	refCntGlobal++;
	bindOnReturn = bindingGlobal;
	return JVX_ERROR_ALREADY_IN_USE;
}

jvxErrorType
CayfComponentLib::unpopulateBindingRefs()
{
#if defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_NO_HOST) || defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST) 

#else
	if (proxyLibHandleGlobal)
	{
#endif
		refCntGlobal--;
		if (refCntGlobal == 0)
		{

#if defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_NO_HOST) || defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST) 
			JVX_SAFE_DELETE_OBJECT(bindingGlobal);		

#ifdef JVX_OS_WINDOWS
			BOOL freeResult = FreeConsole();
			if (!freeResult)
			{
				DWORD lErr = GetLastError();
			}
#endif

			return JVX_NO_ERROR;
#else

			if (proxyReferencesGlobal.ayf_embedding_proxy_terminate_call)
			{
				proxyReferencesGlobal.ayf_embedding_proxy_terminate_call(idRegisterGlobal, bindingGlobal);
				bindingGlobal = nullptr;
				JVX_UNLOADLIBRARY(proxyLibHandleGlobal);
				proxyLibHandleGlobal = JVX_HMODULE_INVALID;				
			}			
#endif
		}
		return JVX_NO_ERROR;
#if defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_NO_HOST) || defined(AYF_COMPONENT_LIB_WITHOUT_DYN_PROXYLIB_MIN_HOST) 
#else
	}

	// Remove the local handle
	JVX_SAFE_DELETE_OBJECT(bindingGlobal);
	return JVX_NO_ERROR;
#endif
}

// ===========================================================================
// ===========================================================================
// ===========================================================================

CayfComponentLib::CayfComponentLib(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE, CayfComponentLibContainer* parentArg) :
	AYF::CjvxObject(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL), AYF::CjvxProperties(module_name, *this)
{
	_common_set.theObjectSpecialization = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxNode*>(this));
	switch (bindingGlobal->bindType)
	{
	case ayfHostBindingType::AYF_HOST_BINDING_NONE:
		bindingGlobal->request_specialization(reinterpret_cast<jvxHandle**>(&binding), bindingGlobal->bindType);
		break;
	case ayfHostBindingType::AYF_HOST_BINDING_MIN_HOST:
		bindingGlobal->request_specialization(reinterpret_cast<jvxHandle**>(&bindingMinHost), bindingGlobal->bindType);
		if (bindingMinHost)
		{
			bindingTxtCmdHost = static_cast<ayfHostBindingReferencesTxtCommand*>(bindingMinHost);
		}
		break;
	case ayfHostBindingType::AYF_HOST_BINDING_EMBEDDED_HOST:
		bindingGlobal->request_specialization(reinterpret_cast<jvxHandle**>(&bindingEmbHost), bindingGlobal->bindType);
		if (bindingEmbHost)
		{
			bindingTxtCmdHost = static_cast<ayfHostBindingReferencesTxtCommand*>(bindingEmbHost);
		}
		break;
	default: 
		assert(0);
	}
	parent = parentArg;
}

CayfComponentLib::~CayfComponentLib()
{
	binding = nullptr;
}

jvxErrorType 
CayfComponentLib::initialize(AYF::IjvxHiddenInterface* hostRef)
{
	// This entry to be done later..
	jvxErrorType res = JVX_NO_ERROR;
	/*
	res = CjvxObject::_initialize(hostRef);
	if (res == JVX_NO_ERROR)
	{
		// 
	*/
	AYF::IjvxToolsHost* toolsHost = reqInterface<AYF::IjvxToolsHost>(hostRef);
	if (toolsHost)
	{
		embHost.retCfgProc = reqRefTool<AYF::IjvxConfigProcessor>(toolsHost, embHost.tp);
		retInterface<AYF::IjvxToolsHost>(hostRef, toolsHost);
	}
	embHost.hostRef = reqInterface<AYF::IjvxHost>(hostRef);
	return initialize(embHost.hostRef, embHost.retCfgProc.cpPtr, _common_set.theModuleName);
}

jvxErrorType
CayfComponentLib::initialize(AYF::IjvxMinHost* hostRef, AYF::IjvxConfigProcessor* confProc, const std::string& realRegName)
{
	jvxErrorType res = JVX_NO_ERROR;
	res = AYF::CjvxObject::_initialize(hostRef);
	if (res == JVX_NO_ERROR)
	{
		this->minHostRef = hostRef;
		this->confProcHdl = confProc;
		this->hostRef = static_cast<AYF::IjvxHiddenInterface*>(this->minHostRef);

		// If there is no host embedding available, open this tiny local host implementation
		if (this->hostRef == nullptr)
		{
			JVX_DSP_SAFE_ALLOCATE_OBJECT(locHost, myLocalHost);
			this->hostRef = locHost;
		}

		_common_set_min.theHostRef = this->hostRef;		

		// If we received a config processor pointer, we load the global configure tokens
		if (this->confProcHdl)
		{
			if (bindingMinHost)
			{
				bindingMinHost->ayf_load_config_content_call(this, &cfgDataInit, nullptr);
			}
			if (bindingEmbHost)
			{
				bindingEmbHost->ayf_load_config_content_factory_host_call(parent, &cfgDataInit, nullptr);
			}
		}
	}
	return res;
}

jvxErrorType
CayfComponentLib::terminate()
{
	// To be done later
	jvxErrorType res = JVX_NO_ERROR;
	ayfHostBindingReferencesMinHost* bind = nullptr;

	AYF::IjvxHiddenInterface* hostRefLoc = _common_set_min.theHostRef;

	res = terminate(bind);

	AYF::IjvxToolsHost* toolsHost = reqInterface<AYF::IjvxToolsHost>(hostRefLoc);
	if (toolsHost)
	{
		retRefTool<AYF::IjvxConfigProcessor>(toolsHost, embHost.retCfgProc, embHost.tp.tp);
		retInterface<AYF::IjvxToolsHost>(embHost.hostRef, toolsHost);
	}
	retInterface<AYF::IjvxHost>(hostRefLoc, embHost.hostRef);

	return res;

}

jvxErrorType
CayfComponentLib::terminate(ayfHostBindingReferencesMinHost*& refOnReturn)
{
	jvxErrorType res = JVX_NO_ERROR;	

	if (cfgDataInit)
	{
		if (this->confProcHdl)
		{
			if (bindingMinHost)
			{
				bindingMinHost->ayf_release_config_content_call(this, cfgDataInit);
			}
			if (bindingEmbHost)
			{
				bindingEmbHost->ayf_release_config_content_factory_host_call(parent, cfgDataInit);
			}
		}
	}
	
	if (locHost)
	{
		JVX_DSP_SAFE_DELETE_OBJECT(locHost);
	}
	else
	{
		refOnReturn = bindingMinHost;
		this->minHostRef = nullptr;
	}

	this->hostRef = nullptr;
	_common_set_min.theHostRef = nullptr;

	this->confProcHdl = nullptr;
	AYF::CjvxObject::_terminate();

	return res;
}

#include "common/CjvxConnectorFactory.h"

jvxErrorType
CayfComponentLib::activate()
{
	jvxSize i;
	jvxApiString astr;
	jvxErrorType resC = JVX_NO_ERROR;
	AYF::IjvxDataConnections* theConnections = NULL;
	AYF::IjvxDataConnectionProcess* theProc = NULL;
	AYF::IjvxProperties* props = nullptr;
	JVX_CONNECTION_FEEDBACK_TYPE_DEFINE(fdb);
	jvxBool errorDetected = false;

	resC = _activate();
	if (resC == JVX_NO_ERROR)
	{
		JVX_PROPERTIES_ALL_START(genComponentLib);

		// Need this link
		/*
		_common_set_ocon.ocon = static_cast<AYF::IjvxOutputConnector*>(this);
		_common_set_icon.icon = static_cast<AYF::IjvxInputConnector*>(this);
		_common_set_io_common.theMaster = static_cast<AYF::IjvxConnectionMaster*>(this);
		*/
		if (exposeFactories)
		{
			JVX_SAFE_ALLOCATE_OBJECT(optConFactory, CjvySimpleConnectorFactory(static_cast<AYF::IjvxObject*>(this)));
			JVX_SAFE_ALLOCATE_OBJECT(optMasFactory, CjvxSimpleConnectionMasterFactory(static_cast<AYF::IjvxObject*>(this)));
		}

		AYF::CjvxInputOutputConnector::lds_activate(nullptr, static_cast<AYF::IjvxObject*>(this),
			optConFactory, static_cast<AYF::IjvxConnectionMaster*>(this), "default",
			static_cast<AYF::IjvxInputConnector*>(this), static_cast<AYF::IjvxOutputConnector*>(this));

		// Start the input output connector factory
		if (optConFactory)
		{
			optConFactory->activate(
				static_cast<AYF::IjvxInputConnectorSelect*>(this), 
				static_cast<AYF::IjvxOutputConnectorSelect*>(this), 
				static_cast<AYF::IjvxConnectionMaster*>(this), 
				_common_set.theModuleName.c_str());
		}

		if (optMasFactory)
		{
			_init_master(static_cast<AYF::CjvxObject*>(this), "default", optMasFactory);
			optMasFactory->activate("default", static_cast<AYF::IjvxConnectionMaster*>(this));
		}

		// Allocate the single main node for processing 
		auto refCbParent = parent->ptr_callback_multipurpose;
		auto refPrivParent = parent->prv_callback_multipurpose;
		jvxHandle* embeddingInfo = &bindingGlobal->bindType;
		jvxBool attachToHostRef = true;
		ayfConnectArgAllocateDeallocate argAllocate(mainObj, subsequentComponents, attachToHostRef, refCbParent, refPrivParent, embeddingInfo);
		resC = allocate_nodes(argAllocate);
		
		if ((resC == JVX_NO_ERROR) && this->mainObj)
		{
			oneNodeSequence oneNodeSeq;
			if (mainObj)
			{
				oneNodeSeq.nodePtr = castFromObject<AYF::IjvxNode>(this->mainObj);
				oneNodeSeq.nodeStat = JVX_STATE_NONE;
				oneNodeSeq.isEntryNode = true;
				oneNodeSeq.attachToHost = attachToHostRef;
				mainNodes.push_back(oneNodeSeq);
			}
			for (auto& elm : subsequentComponents)
			{
				oneNodeSeq.nodePtr = castFromObject<AYF::IjvxNode>(elm);
				oneNodeSeq.nodeStat = JVX_STATE_NONE;
				oneNodeSeq.isEntryNode = false;
				oneNodeSeq.attachToHost = attachToHostRef;
				mainNodes.push_back(oneNodeSeq);
			}

			jvxSize desiredSlot = parent->desiredSlotIdNode;
			for(auto& elm : mainNodes)
			{
				resC = post_allocate_one_main_node(elm.nodePtr, elm.statOnInit);
				elm.nodePtr->state(&elm.nodeStat);
				if (resC == JVX_NO_ERROR)
				{
					// Request initial component type before changing type to external node
					jvxComponentIdentification cpTpOrig;
					elm.nodePtr->request_specialization(nullptr, &cpTpOrig, nullptr, nullptr);

					passConfigSection(elm.nodePtr, astr.std_str());
					// Attach main node to host control - if embedded in full host
					if (elm.attachToHost)
					{
						AYF::IjvxComponentHostExt* hostExt = nullptr;
						hostExt = reqInterface<AYF::IjvxComponentHostExt>(hostRef);
						if (hostExt)
						{
							hostExt->attach_external_component(elm.nodePtr, cpTpOrig.tp, parent->modName.c_str(), parent->regToken.c_str(), true, true, desiredSlot);
						}
						else
						{
							if (bindingMinHost)
							{
								resC = bindingMinHost->ayf_attach_component_module_call(mainNodeName.c_str(), this, this->mainObj);
							}
						}
					}
					elm.nodeReady = true;
					desiredSlot++;
				}
			}
		}

		if((resC != JVX_NO_ERROR))
		{
			// Remove all mainNodes
		}
		else
		{
			uId_process = JVX_SIZE_UNSELECTED;
			if ((mainNodes.size()))
			{
				// Create simple connection
				theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
				assert(theConnections);

				std::string nmprocess = chainName;

				jvxSize cnt = 1;
				jvxBool interceptors = false;
				jvxSize idProcDepends = JVX_SIZE_UNSELECTED;
				jvxBool preventStore = true;
				jvxSize uId_bridge_node_dev = JVX_SIZE_UNSELECTED;

				// Find a name with a generic number extension
				resC = JVX_ERROR_DUPLICATE_ENTRY;
				while (1)
				{

					resC = theConnections->create_connection_process(nmprocess.c_str(), &uId_process, interceptors, false, false, false, idProcDepends);
					if (resC == JVX_NO_ERROR)
					{
						break;
					}
					nmprocess = chainName + "(" + jvx_size2String(cnt) + ")";
					cnt++;

					if (cnt >= 10)
					{
						break;
					}
				}

				if (resC == JVX_NO_ERROR)
				{
					resC = theConnections->reference_connection_process_uid(uId_process, &theProc);
				}

				if (resC == JVX_NO_ERROR)
				{
					resC = theProc->set_connection_context(theConnections);
				}

				if (resC == JVX_NO_ERROR)
				{
					// Do not create an entry in the config file by actively preventing it!
					resC = theProc->set_misc_connection_parameters(JVX_SIZE_UNSELECTED, preventStore, false);
				}

				if (resC == JVX_NO_ERROR)
				{
					// We need to specify this object as the owener, otherwise, the connection will
					// be removed before the "deactivate" member function is called
					resC = theProc->associate_master(static_cast<AYF::IjvxConnectionMaster*>(this), nullptr);
				}

				// Create all bridges
				if (resC == JVX_NO_ERROR)
				{
					jvxSize cntB = 0;
					AYF::IjvxOutputConnectorSelect* outConnector = static_cast<AYF::IjvxOutputConnector*>(this);
					std::string bridgeName = "Device to node bridge";

					for (auto& elm : mainNodes)
					{
						elm.iFac = reqInterfaceObj< AYF::IjvxConnectorFactory>(elm.nodePtr);
						if (elm.iFac)
						{
							jvxSize numIcons = 0;
							jvxSize numOcons = 0;
							elm.iFac->number_input_connectors(&numIcons);
							elm.iFac->number_output_connectors(&numOcons);
							for (i = 0; i < numIcons; i++)
							{
								jvxApiString conName;
								elm.iFac->reference_input_connector(i, &elm.icon);
								if (elm.icon)
								{
									elm.icon->descriptor_connector(&conName);
									if (conName.std_str() == conToName)
									{
										break;
									}
									else
									{
										elm.iFac->return_reference_input_connector(elm.icon);
										elm.icon = nullptr;
									}
								}
							}

							for (i = 0; i < numOcons; i++)
							{
								jvxApiString conName;
								elm.iFac->reference_output_connector(i, &elm.ocon);
								if (elm.ocon)
								{
									elm.ocon->descriptor_connector(&conName);
									if (conName.std_str() == conFromName)
									{
										break;
									}
									else
									{
										elm.iFac->return_reference_output_connector(elm.ocon);
										elm.ocon = nullptr;
									}
								}
							}

							// Two connector objects, prepare connect
							if (elm.icon && elm.ocon)
							{
								resC = theProc->create_bridge(outConnector, elm.icon, bridgeName.c_str(), &elm.nodeBridgeId, false, false);
								outConnector = elm.ocon;
								bridgeName = "Bridge #" + jvx_size2String(cntB);
								cntB++;
							}
							else
							{
								resC = JVX_ERROR_ELEMENT_NOT_FOUND;
								std::cout << "Unable to find connectors for from and to connection." << std::endl;
							}
						}
					} // for (auto& elm : mainNodes)

					// Still the output bridge
					theProc->create_bridge(outConnector, static_cast<AYF::IjvxInputConnector*>(this), "Last Node to Device Bridge", &uId_bridge_node_dev, false, false);
				}

				if (resC == JVX_NO_ERROR)
				{
					// Nevertheless, return all references
					// Release all references as used before
					for (auto& elm : mainNodes)
					{
						if (elm.iFac)
						{
							if (elm.icon)
							{
								elm.iFac->return_reference_input_connector(elm.icon);
								elm.icon = nullptr;
							}
							if (elm.ocon)
							{
								elm.iFac->return_reference_output_connector(elm.ocon);
								elm.ocon = nullptr;
							}

							retInterfaceObj< AYF::IjvxConnectorFactory>(elm.nodePtr, elm.iFac);
							elm.iFac = nullptr;
						}
					}

					// Here, finalze the connection
					if (resC == JVX_NO_ERROR)
					{

						// Prevent that we run the test function immediately after connect
						theProc->set_test_on_connect(false);

						if (resC == JVX_NO_ERROR)
						{
							resC = theProc->connect_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
						}

						theConnections->return_reference_connection_process(theProc);
						theProc = nullptr;

					}
					retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
					theConnections = nullptr;

				} // if ((mainNodes.size()))
			}
			else
			{
				// We need to undo all which was before to deal with a possible error
			}

		} // resC = this->mainNode->activate(); if (resC == JVX_NO_ERROR)

	}
	if (resC != JVX_NO_ERROR)
	{
		this->deactivate();
	}
	return resC;

	/*
exit_error:
	if (JVX_CHECK_SIZE_SELECTED(uId_process))
	{
		theConnections->remove_connection_process(uId_process);
	}
	if (theConnections)
	{
		retInterface<AYF::IjvxDataConnections>(this->host, theConnections);
		theConnections = nullptr;
	}
	return JVX_NO_ERROR;
	*/
}

jvxErrorType 
CayfComponentLib::deactivate()
{
	jvxErrorType resC = JVX_NO_ERROR;
	JVX_CONNECTION_FEEDBACK_TYPE_DEFINE(fdb);
	AYF::IjvxDataConnections* theConnections = NULL;
	AYF::IjvxDataConnectionProcess* theProc = NULL;
	AYF::IjvxProperties* props = nullptr;
	theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
	resC = _pre_check_deactivate();
	if (resC == JVX_NO_ERROR)
	{
		// No process would also be an option..
		if (JVX_CHECK_SIZE_SELECTED(uId_process))
		{
			// Only if there is a mainNode
			if (theConnections)
			{
				resC = theConnections->reference_connection_process_uid(uId_process, &theProc);

				// The process might have been removed already if we use the embedded or full host: 
				// As soon as we unregister the connector factory and/or the master factory, the process will be cleared by
				// the host. This is ok, however.
				if (resC == JVX_NO_ERROR)
				{

					resC = theProc->disconnect_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
					assert(resC == JVX_NO_ERROR);

					theConnections->return_reference_connection_process(theProc);

					if (JVX_CHECK_SIZE_SELECTED(uId_process))
					{
						resC = theConnections->remove_connection_process(uId_process);
						assert(resC == JVX_NO_ERROR);
					}
				}
				resC = JVX_NO_ERROR;
				uId_process = JVX_SIZE_UNSELECTED;
				retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
			}
			theConnections = nullptr;
		}
		for (auto& elm : mainNodes)
		{
			if (elm.nodeReady && elm.attachToHost)
			{
				AYF::IjvxComponentHostExt* hostExt = nullptr;
				hostExt = reqInterface<AYF::IjvxComponentHostExt>(hostRef);
				if (hostExt)
				{
					resC = hostExt->detach_external_component(elm.nodePtr, parent->modName.c_str(), JVX_STATE_ACTIVE);
				}
				else
				{
					if (bindingMinHost)
					{
						resC = bindingMinHost->ayf_detach_component_module_call(mainNodeName.c_str(), this);
					}
				}

				elm.nodeReady = false;
				elm.nodeBridgeId = JVX_SIZE_UNSELECTED;
				
				assert(resC == JVX_NO_ERROR);
				this->pre_deallocate_one_main_node(elm.nodePtr, elm.statOnInit);
				
				elm.nodePtr->state(&elm.nodeStat);
				elm.isEntryNode = false;
			}
		}

		mainNodes.clear();

		auto refCbParent = parent->ptr_callback_multipurpose;
		auto refPrivParent = parent->prv_callback_multipurpose;
		jvxHandle* embeddingInfo = &bindingGlobal->bindType;
		jvxBool addHostRef = true;
		ayfConnectArgAllocateDeallocate argDealloc(mainObj, subsequentComponents, addHostRef, refCbParent, refPrivParent, embeddingInfo);
		
		deallocate_nodes(argDealloc);

		this->mainObj = nullptr;
		
		// The list of components SHOULD empty. This is up to the deallocate_main:node function!
		assert(subsequentComponents.size() == 0);
		
		if (optMasFactory)
		{			
			optMasFactory->deactivate();
			_terminate_master();
			JVX_SAFE_DELETE_OBJECT(optMasFactory);
		}

		if (optConFactory)
		{
			optConFactory->deactivate();
			JVX_SAFE_DELETE_OBJECT(optConFactory);
		}

		AYF::CjvxInputOutputConnector::lds_deactivate();

		resC = _deactivate();
		assert(resC == JVX_NO_ERROR);

		JVX_PROPERTIES_ALL_STOP(genComponentLib);
	}
	return resC;
}

jvxErrorType 
CayfComponentLib::test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = neg_input._negotiate_connect_icon(_common_set_icon.theData_in,
		static_cast<AYF::IjvxObject*>(this),
		_common_set_io_common.descriptor.c_str()
		JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	if (res == JVX_NO_ERROR)
	{
	}
	return res;
}

jvxErrorType 
CayfComponentLib::transfer_backward_ocon(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	// procParams
	jvxLinkDataDescriptor* ld = (jvxLinkDataDescriptor*)data;
	jvxCBitField modFlags = 0;
	switch (tp)
	{
	case JVX_LINKDATA_TRANSFER_COMPLAIN_DATA_SETTINGS:
	{
		res = neg_output._negotiate_transfer_backward_ocon(ld,
			&this->_common_set_ocon.theData_out,
			this, &modFlags JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		if(res != JVX_NO_ERROR)
		{
			if (parent)
			{
				if (parent->ptr_callback_multipurpose)
				{
					jvxLinkDataDescriptor_con_params params = ld->con_params;
					jvxErrorType resLocal = parent->ptr_callback_multipurpose(AYF_VOID_PVOID_ID_TRANSFER_OCON, parent->prv_callback_multipurpose, &params);
					if (resLocal == JVX_NO_ERROR)
					{
						if (
							(params.buffersize != ld->con_params.buffersize) ||
							(params.rate != ld->con_params.rate) ||
							(params.number_channels != ld->con_params.number_channels))
						{
							neg_output._update_parameters_fixed(
								params.number_channels,
								params.buffersize, 
								params.rate,
								params.format);

							res = neg_output._negotiate_transfer_backward_ocon(ld, &this->_common_set_ocon.theData_out,
								this, &modFlags JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
							
							neg_input._update_parameters_fixed(JVX_SIZE_UNSELECTED, params.buffersize, params.rate, params.format);
								procParams.bSize = params.buffersize;
								procParams.sRate = params.rate;
								procParams.numInChans = params.number_channels;
							
						}						
					}
					else
					{
						res = JVX_ERROR_INTERNAL;
					}
				}
				else
				{
					res = JVX_ERROR_UNSUPPORTED;
				}
			}
		}
		else
		{
			res = JVX_ERROR_UNSUPPORTED;
		}		
		break;
	}
	}

	return res;
}

jvxErrorType
CayfComponentLib::add_text_message_token(const std::string& txtIn)
{
	if (txtMessageStatus == ayfTextIoStatus::AYF_TEXT_IO_STATUS_COLLECTING)
	{
		txtMessageCollect += txtIn;
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_WRONG_STATE;
}

jvxErrorType 
CayfComponentLib::new_text_message_status(int value, char* fldRespond, jvxSize szRespond, int* newStatOnReturn)
{
	jvxErrorType res = JVX_ERROR_WRONG_STATE;
	switch (value)
	{
	case 0:

		// Message reset
		txtMessageCollect.clear();
		txtMessageResponse.clear();
		txtMessageStatus = ayfTextIoStatus::AYF_TEXT_IO_STATUS_COLLECTING;
		res = JVX_NO_ERROR;
		
		break;
	case 1:
		// Process txtMessageCollect
		if (txtMessageStatus == ayfTextIoStatus::AYF_TEXT_IO_STATUS_COLLECTING)
		{
			// txtMessageResponse = txtMessageCollect;
			jvxApiString astr;
			if (bindingTxtCmdHost)
			{
				bindingTxtCmdHost->ayf_forward_text_command_call(txtMessageCollect.c_str(), this, astr);
			}
			txtMessageResponse = astr.std_str();
			txtMessageStatus = ayfTextIoStatus::AYF_TEXT_IO_STATUS_RESPONDING;
			res = JVX_NO_ERROR;
		}
		break;
	case 2: 
		if (txtMessageStatus == ayfTextIoStatus::AYF_TEXT_IO_STATUS_RESPONDING)
		{
			jvxSize copyNum = JVX_MIN(txtMessageResponse.size(), szRespond-1);
			memset(fldRespond, 0, szRespond);
			memcpy(fldRespond, txtMessageResponse.c_str(), copyNum);
			txtMessageResponse = txtMessageResponse.substr(copyNum);

			// Here we can copy the chunks
			if (txtMessageResponse.empty())
			{
				txtMessageStatus = ayfTextIoStatus::AYF_TEXT_IO_STATUS_DONE;
				txtMessageCollect.clear();
			}
			res = JVX_NO_ERROR;
		}
		break;
	}
	if (newStatOnReturn) *newStatOnReturn = (int)txtMessageStatus;
	return res;
}

jvxErrorType
CayfComponentLib::passConfigSection(AYF::IjvxSimpleNode* node, const std::string& moduleName)
{
	jvxErrorType res = JVX_NO_ERROR;
	jvxConfigData* datSec = nullptr;
	if (confProcHdl && cfgDataInit)
	{
		confProcHdl->getReferenceEntryCurrentSection_name(cfgDataInit, &datSec, parent->regToken.c_str());
		if (datSec)
		{
			jvxConfigData* datSubSec = nullptr;
			confProcHdl->getReferenceEntryCurrentSection_name(datSec, &datSubSec, moduleName.c_str());
			if (datSubSec)
			{
				// The passed configuration is a section with the name as it fits. We need not search for any 
				// sub section to match it properly
				AYF::IjvxConfiguration* cfg = reqInterfaceObj<AYF::IjvxConfiguration>(node);
				if (cfg)
				{
					jvxCallManagerConfiguration callMan;
					res = cfg->put_configuration(&callMan, confProcHdl, datSubSec);
					retInterfaceObj<AYF::IjvxConfiguration>(node, cfg);
				}
			}
		}
	}
	return res;
}

// Callback to report that the system is ready now
jvxErrorType 
CayfComponentLib::system_ready()  
{
	return JVX_NO_ERROR;
}

// Callback to report that the system is about to shutdown
jvxErrorType 
CayfComponentLib::system_about_to_shutdown() 
{
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLib::on_node_state_switch(AYF::IjvxHiddenInterface* hostRef, AYF::IjvxNode* node, jvxStateSwitch sw)
{
	AYF::IjvxProperties* props = nullptr;
	// Add the sub components
	props = reqInterfaceObj<AYF::IjvxProperties>(node);
	if (props)
	{
		retInterfaceObj<AYF::IjvxProperties>(node, props);
	}
	return JVX_NO_ERROR;
}


jvxErrorType
CayfComponentLib::before_node_state_switch(AYF::IjvxHiddenInterface* hostRef, AYF::IjvxNode* node, jvxStateSwitch sw)
{
	AYF::IjvxProperties* props = nullptr;
	// Add the sub components
	props = reqInterfaceObj<AYF::IjvxProperties>(node);
	if (props)
	{
		retInterfaceObj<AYF::IjvxProperties>(node, props);
	}
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLib::post_allocate_one_main_node(AYF::IjvxNode* mainNode, jvxState& statMainNodeOnInit)
{
	jvxApiString astr;
	jvxErrorType resC = JVX_NO_ERROR;
	jvxState stat = JVX_STATE_NONE;
	mainNode->state(&stat);
	statMainNodeOnInit = stat;

	if (stat > JVX_STATE_ACTIVE)
	{
		mainNode->name(nullptr, &astr);
		std::cout << __FUNCTION__ << ": Error when involving the main node from module <" << astr.std_str() << ">: node has been set into a wrong state before."
			<< " This typically indicates that it was tried to involve a second instance of a component that is arealized as a unique instance(no MULT - INSTANCE)." << std::endl;
		assert(0);
	}

	if (stat == JVX_STATE_NONE)
	{		
		resC = mainNode->initialize(hostRef);

		if (resC == JVX_NO_ERROR)
		{
			mainNode->set_location_info(jvxComponentIdentification(JVX_COMPONENT_EXTERNAL_NODE, JVX_SIZE_SLOT_OFF_SYSTEM, JVX_SIZE_SLOT_OFF_SYSTEM, 0));

			resC = mainNode->select(nullptr);

			mainNode->module_reference(&astr, nullptr);

			passConfigSection(mainNode, astr.std_str());

		}
		if (resC == JVX_NO_ERROR)
		{
			resC = on_node_state_switch(hostRef, mainNode, JVX_STATE_SWITCH_SELECT);
		}
	}

	mainNode->state(&stat);
	if (stat == JVX_STATE_SELECTED)
	{
		if (resC == JVX_NO_ERROR)
		{
			resC = mainNode->activate();
		}

		if (resC == JVX_NO_ERROR)
		{
			resC = on_node_state_switch(hostRef, mainNode, JVX_STATE_SWITCH_ACTIVATE);
		}

		if (resC == JVX_NO_ERROR)
		{
			passConfigSection(mainNode, astr.std_str());
		}
	}

	return resC;
}

jvxErrorType
CayfComponentLib::pre_deallocate_one_main_node(AYF::IjvxNode* mainNode, jvxState& statMainNodeOnInit)
{
	jvxErrorType resC = JVX_NO_ERROR;
	if (statMainNodeOnInit < JVX_STATE_ACTIVE)
	{
		before_node_state_switch(hostRef, mainNode, JVX_STATE_SWITCH_DEACTIVATE);
		assert(resC == JVX_NO_ERROR);

		resC = mainNode->deactivate();
		assert(resC == JVX_NO_ERROR);
	}

	if (statMainNodeOnInit < JVX_STATE_SELECTED)
	{
		resC = before_node_state_switch(hostRef, mainNode, JVX_STATE_SWITCH_UNSELECT);
		assert(resC == JVX_NO_ERROR);

		resC = mainNode->unselect();
		assert(resC == JVX_NO_ERROR);
	}

	if (statMainNodeOnInit < JVX_STATE_INIT)
	{
		resC = mainNode->terminate();
		assert(resC == JVX_NO_ERROR);
	}
	return resC;
}
