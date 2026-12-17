#ifndef __CAYFCOMPONENTLIB_H_
#define __CAYFCOMPONENTLIB_H_

#include "common/CjvxObject.h"
#include "common/CjvxConnectionMaster.h"
#include "common/CjvxConnectorMasterFactory.h"
#include "common/CjvxInputOutputConnector.h"
#include "common/CjvxConnectorFactory.h"
#include "common/CjvxNegotiate.h"

#include "common/CjvxProperties.h"

#include "pcg_CayfComponentLib.h"
#include "jvx.h"

#include "ayf-embedding-proxy.h"
#include "ayf-embedding-proxy-entries.h"

//#include "IayfComponentLib.h"
#include "ayf_component_lib_types.h"
#include "ayf_component_lib_types_cpp.h"

class myLocalHost;
class CayfComponentLibContainer;

class CjvySimpleConnectorFactory : public AYF::IjvxConnectorFactory, public AYF::CjvxConnectorFactory
{
private:
	AYF::IjvxObject* objRef = nullptr;
public:
	CjvySimpleConnectorFactory(AYF::IjvxObject* objArg) : objRef(objArg) {};

	void activate(AYF::IjvxInputConnectorSelect* icon, AYF::IjvxOutputConnectorSelect* ocon,
		AYF::IjvxConnectionMaster* master, const std::string& dbgHint)
	{
		oneInputConnectorElement newElmIn;
		newElmIn.theConnector = icon;
		oneOutputConnectorElement newElmOut;
		newElmOut.theConnector = ocon;

		_common_set_conn_factory.input_connectors[newElmIn.theConnector] = newElmIn;
		_common_set_conn_factory.output_connectors[newElmOut.theConnector] = newElmOut;
		AYF::CjvxConnectorFactory::_activate_factory(objRef); 
	};

	void deactivate()
	{
		AYF::CjvxConnectorFactory::_deactivate_factory();
		_common_set_conn_factory.input_connectors.clear();
		_common_set_conn_factory.output_connectors.clear();
	};

#include "codeFragments/simplify/jvxConnectorFactory_simplify.h"

	virtual jvxErrorType JVX_CALLINGCONVENTION request_reference_object(AYF::IjvxObject** obj)override
	{
		if (obj)
		{
			*obj = objRef;
		}
		return JVX_NO_ERROR;
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_object(AYF::IjvxObject* obj) override
	{
		if (obj == objRef)
		{
			return JVX_NO_ERROR;
		}
		return JVX_ERROR_INVALID_ARGUMENT;
	};
};

class CjvxSimpleConnectionMasterFactory: public AYF::IjvxConnectionMasterFactory, public AYF::CjvxConnectionMasterFactory
{
private:
	AYF::IjvxObject * objRef = nullptr;
public:
	CjvxSimpleConnectionMasterFactory(AYF::IjvxObject* objArg) : objRef(objArg) {};

	void activate(const std::string& name, AYF::IjvxConnectionMaster* mas)
	{
		oneMasterElement newElm;
		newElm.descror = "default";
		newElm.theMaster = mas;
		_common_set_conn_master_factory.masters[newElm.theMaster] = newElm;
		_activate_master_factory(objRef);
	};

	void deactivate()
	{
		_deactivate_master_factory();
		_common_set_conn_master_factory.masters.clear();		
	};

#include "codeFragments/simplify/jvxConnectorMasterFactory_simplify.h"

	virtual jvxErrorType JVX_CALLINGCONVENTION request_reference_object(AYF::IjvxObject** obj)override
	{
		if (obj)
		{
			*obj = objRef;
		}
		return JVX_NO_ERROR;
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_object(AYF::IjvxObject* obj) override
	{
		if (obj == objRef)
		{
			return JVX_NO_ERROR;
		}
		return JVX_ERROR_INVALID_ARGUMENT;
	};
};

class CayfComponentLib :
	public AYF::IjvxNode,
	public AYF::CjvxObject,

	// Input connector, output connector
	public AYF::IjvxInputConnector, public AYF::IjvxOutputConnector, 
	public AYF::CjvxInputOutputConnector,

	// master
	public AYF::IjvxConnectionMaster, public AYF::CjvxConnectionMaster,

	public AYF::IjvxProperties, public AYF::CjvxProperties,

	//public IjvxComponentLib,

	public genComponentLib
{
public:
	template <class T> class _oneSubModule
	{
	public:
		AYF::IjvxObject* obj = nullptr;		
		T* specObj = nullptr;
	};

	template <class T> class _oneSubModule_tp : public _oneSubModule<T>
	{
	public:
		jvxComponentIdentification tp;
	};

private:
	
	AYF::IjvxObject* mainObj = nullptr;
	std::list< AYF::IjvxObject*> subsequentComponents;
	
	// jvxBool delayedStartExpectingStep = false;
	jvxBool activatedDeployAndStart = false;
	jvxBool startCbCalled = false;

protected:
	
	//std::string modName = "CayfComponentLib";
	//std::string regToken = "CayfComponentLib";

	std::string chainName = "CayfComponentLibChain";
	std::string mainNodeName = "CayfComponentLibMainNode";

	CayfComponentLibContainer* parent = nullptr;
	AYF::IjvxConfigProcessor* confProcHdl = nullptr;
	jvxConfigData* cfgDataInit = nullptr;

	jvxBool exposeFactories = true;
	CjvySimpleConnectorFactory* optConFactory = nullptr;
	CjvxSimpleConnectionMasterFactory* optMasFactory = nullptr;
	
	std::string conToName = "default";
	std::string conFromName = "default";

	class oneNodeSequence
	{
	public:
		AYF::IjvxNode* nodePtr = nullptr;
		jvxState nodeStat = JVX_STATE_NONE;
		jvxState statOnInit = JVX_STATE_NONE;
		jvxBool nodeReady = false;
		jvxSize nodeBridgeId = JVX_SIZE_UNSELECTED;		
		AYF::IjvxConnectorFactory* iFac = nullptr;
		AYF::IjvxInputConnectorSelect* icon = nullptr;
		AYF::IjvxOutputConnectorSelect* ocon = nullptr;
		jvxBool isEntryNode = false;
		jvxBool attachToHost = true;
		void reset()
		{
			nodePtr = nullptr;
			nodeStat = JVX_STATE_NONE;
			nodeReady = false;
			nodeBridgeId = JVX_SIZE_UNSELECTED;
			iFac = nullptr;
			icon = nullptr;
			ocon = nullptr;
			isEntryNode = false;
			attachToHost = false;
		};
	};

protected:

	// AYF::IjvxNode* mainNode = nullptr;
	std::list<oneNodeSequence> mainNodes;

	ayfHostBindingReferences* binding = nullptr;
	ayfHostBindingReferencesMinHost* bindingMinHost = nullptr;
	ayfHostBindingReferencesEmbHost* bindingEmbHost = nullptr;
	ayfHostBindingReferencesTxtCommand* bindingTxtCmdHost = nullptr;

private:
	
	enum class ayfTextIoStatus
	{
		AYF_TEXT_IO_STATUS_INIT,
		AYF_TEXT_IO_STATUS_COLLECTING,
		AYF_TEXT_IO_STATUS_RESPONDING,
		AYF_TEXT_IO_STATUS_DONE
	};


	AYF::IjvxMinHost* minHostRef = nullptr; 
	AYF::IjvxHiddenInterface* hostRef = nullptr;

	jvxSize uId_process = JVX_SIZE_UNSELECTED;

	struct _procParams
	{
		jvxSize numInChans = 0;
		jvxSize numOutChans = 0;
		jvxSize bSize = 0;
		jvxSize sRate = 0;
		jvxDataFormat format = JVX_DATAFORMAT_NONE;
		jvxDataFormatGroup formGroup = JVX_DATAFORMAT_GROUP_NONE;
		void reset()
		{
			numInChans = 0;
			numOutChans = 0;
			bSize = 0;
			sRate = 0;
			format = JVX_DATAFORMAT_NONE;
			formGroup = JVX_DATAFORMAT_GROUP_NONE;
		}
	};
	_procParams procParams;
	AYF::CjvxNegotiate_input neg_input;
	AYF::CjvxNegotiate_output neg_output;

	std::string txtMessageCollect;
	std::string txtMessageResponse;
	ayfTextIoStatus txtMessageStatus = ayfTextIoStatus::AYF_TEXT_IO_STATUS_INIT;

	myLocalHost* locHost = nullptr;
	AYF::IjvxHiddenInterface* localAllocatedHost = nullptr;

	struct
	{
		jvxComponentIdentification tp = JVX_COMPONENT_CONFIG_PROCESSOR;
		refComp<AYF::IjvxConfigProcessor> retCfgProc;
		AYF::IjvxHost* hostRef = nullptr;
	} embHost;

public:
	CayfComponentLib(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE, CayfComponentLibContainer* parent);
	~CayfComponentLib();

	// Static functions to initialize embedding system
	static jvxErrorType populateBindingRefs(
		const std::string& myRegisterName, 
		const std::string& rootPath, 
		ayfHostBindingReferences*& bindOnReturn, 
		const char* fNameIniDirect = nullptr, const char* fNameDllProxy= nullptr,
		jvxBool doNotLoadProxy = false);
	static jvxErrorType unpopulateBindingRefs();

	virtual jvxErrorType JVX_CALLINGCONVENTION initialize(AYF::IjvxHiddenInterface* hostRef) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION initialize(AYF::IjvxMinHost* hostRef, AYF::IjvxConfigProcessor* confProc, const std::string& realRegName);
	
	virtual jvxErrorType JVX_CALLINGCONVENTION terminate()override;
	virtual jvxErrorType JVX_CALLINGCONVENTION terminate(ayfHostBindingReferencesMinHost*& bindOnReturn);

	/*
	virtual jvxErrorType JVX_CALLINGCONVENTION select(AYF::IjvxObject* theObj) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unselect() override;
	*/

	virtual jvxErrorType JVX_CALLINGCONVENTION activate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION deactivate() override;

	// ===============================================================
	// Interface <IjvxComponentLibCore>
	// ===============================================================
	virtual jvxErrorType deployProcParametersStartProcessor(
		jvxSize numInChans, jvxSize numOutChans, 
		jvxSize bSize, jvxSize sRate, 
		jvxDataFormat format, jvxDataFormatGroup formGroup,
		std::function<jvxErrorType(AYF::IjvxDataConnectionProcess* pExt)> cbBeforeStart = nullptr,
		jvxCBool deployAndStart = c_true);

	jvxErrorType triggerStart(std::function<jvxErrorType(AYF::IjvxDataConnectionProcess* pExt)> cbBeforeStart);
	jvxErrorType triggerStop(std::function<void(AYF::IjvxDataConnectionProcess* pExt)> cbStopped);

	jvxErrorType readBackProcessingParameters(
			int& numInChans,int& numOutChans,
			int& bSize, int& sRate,
			jvxDataFormat& format, jvxDataFormatGroup formGroup);

	virtual jvxErrorType process_one_buffer_interleaved(
		jvxData* inInterleaved, jvxSize numSamplesIn, jvxSize numChannelsIn, 
		jvxData* outInterleaved, jvxSize numSamlesOut, jvxSize numChannelsOut);

	jvxErrorType process_one_buffer_noninterleaved(
		jvxData** inInterleaved, jvxSize numSamplesIn, jvxSize numChannelsIn,
		jvxData** outInterleaved, jvxSize numSamplesOut, jvxSize numChannelsOut);

	virtual jvxErrorType stopProcessor(std::function<void(AYF::IjvxDataConnectionProcess* pExt)> cbStopped);
	
	jvxErrorType is_ready(jvxApiString& reason_if_not_astr);

	// ===============================================================
	// ===============================================================

	jvxErrorType add_text_message_token(const std::string& txtIn);
	jvxErrorType new_text_message_status(int value, char* fldRespond, jvxSize szRespond, int* newStatOnReturn);

	jvxErrorType post_allocate_one_main_node(AYF::IjvxNode* mainNode, jvxState& statNodeInit);
	jvxErrorType pre_deallocate_one_main_node(AYF::IjvxNode* mainNode, jvxState& statNodeInit);

#define JVX_INPUT_OUTPUT_CONNECTOR_MASTER
#define JVX_CONNECTION_MASTER_SKIP_TEST_CONNECT_ICON
#define JVX_CONNECTION_MASTER_SKIP_TRANSFER_BACKWARD_OCON
#include "codeFragments/simplify/jvxInputOutputConnector_simplify.h"
#undef JVX_CONNECTION_MASTER_SKIP_TRANSFER_BACKWARD_OCON
#undef JVX_CONNECTION_MASTER_SKIP_TEST_CONNECT_ICON
#undef JVX_INPUT_OUTPUT_CONNECTOR_MASTER

	virtual jvxErrorType JVX_CALLINGCONVENTION test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION transfer_backward_ocon(jvxLinkDataTransferType tp, jvxHandle* JVX_CONNECTION_FEEDBACK_TYPE_A(var)) override;

	// =====================================================================
	// Link to default master factory and master implementations
	// =====================================================================
// #include "codeFragments/simplify/jvxConnectorMasterFactory_simplify.h"
	// =====================================================================
	// =====================================================================

	// Callback to report that the system is ready now
	virtual jvxErrorType JVX_CALLINGCONVENTION system_ready() override;

	// Callback to report that the system is about to shutdown
	virtual jvxErrorType JVX_CALLINGCONVENTION system_about_to_shutdown() override;

	// =====================================================================
	// Master interface: Default implementation requires to find current settings
	// =====================================================================
//#define JVX_CONNECTION_MASTER_SKIP_TEST
#include "codeFragments/simplify/jvxConnectionMaster_simplify.h"
//#undef JVX_CONNECTION_MASTER_SKIP_TEST

	// =====================================================================
	// =====================================================================

		// =====================================================================
	// Activate the relevant hidden interfaces
	// =====================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION request_hidden_interface(jvxInterfaceType tp, jvxHandle** hdl)override
	{
		jvxErrorType res = JVX_NO_ERROR;

		switch (tp)
		{
		case JVX_INTERFACE_PROPERTIES:
			*hdl = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxProperties*>(this));
			break;

		case JVX_INTERFACE_CONNECTOR_FACTORY:
			*hdl = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxConnectorFactory*>(optConFactory));
			break;

		case JVX_INTERFACE_CONNECTOR_MASTER_FACTORY:
			*hdl = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxConnectionMasterFactory*>(optMasFactory));
			break;

		default:
			res = _request_hidden_interface(tp, hdl);
		}
		return(res);
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION return_hidden_interface(jvxInterfaceType tp, jvxHandle* hdl)override
	{
		jvxErrorType res = JVX_NO_ERROR;

		switch (tp)
		{
		case JVX_INTERFACE_PROPERTIES:
			if (hdl == reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxProperties*>(this)))
			{
				res = JVX_NO_ERROR;
			}
			else
			{
				res = JVX_ERROR_INVALID_ARGUMENT;
			}
			break;

		case JVX_INTERFACE_CONNECTOR_FACTORY:
			if (hdl == reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxConnectorFactory*>(optConFactory)))
			{
				res = JVX_NO_ERROR;
			}
			else
			{
				res = JVX_ERROR_INVALID_ARGUMENT;
			}
			break;
		case JVX_INTERFACE_CONNECTOR_MASTER_FACTORY:
			if (hdl == reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxConnectionMasterFactory*>(optMasFactory)))
			{
				res = JVX_NO_ERROR;
			}
			else
			{
				res = JVX_ERROR_INVALID_ARGUMENT;
			}
			break;

		default:
			res = _return_hidden_interface(tp, hdl);
		}
		return(res);
	};

	jvxErrorType
		object_hidden_interface(AYF::IjvxObject** objRef) override
	{
		if (objRef)
		{
			*objRef = static_cast<AYF::IjvxObject*>(this);
		}
		return JVX_NO_ERROR;
	};






#define JVX_STATEMACHINE_FULL_SKIP_INIT_TERM
#define JVX_STATE_MACHINE_DEFINE_PREPAREPOSTPROCESS
#define JVX_STATE_MACHINE_DEFINE_STARTSTOP
#define JVX_STATE_MACHINE_DEFINE_READY
#include "codeFragments/simplify/jvxStateMachine_simplify.h"
#undef JVX_STATE_MACHINE_DEFINE_READY
#undef JVX_STATE_MACHINE_DEFINE_PREPAREPOSTPROCESS
#undef JVX_STATE_MACHINE_DEFINE_STARTSTOP
#undef JVX_STATEMACHINE_FULL_SKIP_INIT_TERM

#include "codeFragments/simplify/jvxObjects_simplify.h"

#include "codeFragments/simplify/jvxProperties_simplify.h"
#include "codeFragments/simplify/jvxInterfaceReference_simplify.h"

	/*
	virtual jvxErrorType attachAllSubModules(IjvxPropertyExtenderChainControl* propExtSpec) = 0;
	virtual jvxErrorType detachAllSubModules(IjvxPropertyExtenderChainControl* propExtSpec) = 0;
	*/

	// Interface function to involve a node in this chain
	virtual jvxErrorType allocate_nodes(ayfConnectArgAllocateDeallocate& arg /*AYF::IjvxObject*& mainObj, std::list< AYF::IjvxObject*>& subsequentComponents, void_pvoid_callback ptr_callback_multipurpose = NULL, void* prv_callback_multipurpose = NULL */) = 0;
	virtual jvxErrorType deallocate_nodes(ayfConnectArgAllocateDeallocate& arg /*AYF::IjvxObject*& mainObj, std::list< AYF::IjvxObject*>& subsequentComponents, void_pvoid_callback ptr_callback_multipurpose = NULL, void* prv_callback_multipurpose = NULL */) = 0;

	virtual jvxErrorType on_node_state_switch(AYF::IjvxHiddenInterface* hostRef, AYF::IjvxNode* node, jvxStateSwitch sw);
	virtual jvxErrorType before_node_state_switch(AYF::IjvxHiddenInterface* hostRef, AYF::IjvxNode* node, jvxStateSwitch sw);
	// virtual jvxErrorType on_entry_node_started() { return JVX_NO_ERROR; };

	jvxErrorType passConfigSection(AYF::IjvxSimpleNode* node, const std::string& moduleName);

};

#endif
