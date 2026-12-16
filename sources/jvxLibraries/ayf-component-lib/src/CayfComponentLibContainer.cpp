#include "CayfComponentLibContainer.h"

CayfComponentLibContainer::CayfComponentLibContainer()
{
	JVX_INITIALIZE_MUTEX(safeAccess);
};

CayfComponentLibContainer::~CayfComponentLibContainer()
{
	JVX_TERMINATE_MUTEX(safeAccess);
};

void 
CayfComponentLibContainer::linkBinding(ayfHostBindingReferences* bindRef)
{
	if (bindRef)
	{
		bindRef->request_specialization(reinterpret_cast<jvxHandle**>(&bindRefsMinHost), ayfHostBindingType::AYF_HOST_BINDING_MIN_HOST);
		bindRef->request_specialization(reinterpret_cast<jvxHandle**>(&bindRefsEmbHost), ayfHostBindingType::AYF_HOST_BINDING_EMBEDDED_HOST);
	}
}

jvxErrorType 
CayfComponentLibContainer::requestPrivData(jvxHandle** ptrOnReturn)
{
	jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;
	if (prv_callback_multipurpose)
	{
		if (ptrOnReturn)
		{
			*ptrOnReturn = prv_callback_multipurpose;
		}
		res = JVX_NO_ERROR;
	}
	return res;
}

jvxErrorType
CayfComponentLibContainer::returnPrivData(jvxHandle* ptrToReturn)
{
	jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;
	if (prv_callback_multipurpose)
	{
		if (ptrToReturn == prv_callback_multipurpose)
		{
			res = JVX_NO_ERROR;
		}
	}
	return res;
}

void
CayfComponentLibContainer::reset()
{
	processorRef = nullptr;
	startParams.numInChans = 0;
	startParams.numOutChans = 0;
	startParams.bSize = 0;
	startParams.sRate = 0;
	startParams.format = JVX_DATAFORMAT_NONE;
	startParams.formatGrp = JVX_DATAFORMAT_GROUP_NONE;
	startParams.deployAndStart = true;
};

jvxErrorType
CayfComponentLibContainer::setReference(
	CayfComponentLib* procArg)
{
	JVX_LOCK_MUTEX(safeAccess);
	processorRef = procArg;
	JVX_UNLOCK_MUTEX(safeAccess);
	return JVX_NO_ERROR;
};

jvxErrorType
CayfComponentLibContainer::unsetReference()
{
	JVX_LOCK_MUTEX(safeAccess);
	processorRef = nullptr;
	JVX_UNLOCK_MUTEX(safeAccess);
	return JVX_NO_ERROR;
};

void
CayfComponentLibContainer::lock()
{
	JVX_LOCK_MUTEX(safeAccess);
};

void
CayfComponentLibContainer::unlock()
{
	JVX_UNLOCK_MUTEX(safeAccess);
};


jvxErrorType
CayfComponentLibContainer::deployProcParametersStartProcessor(CayfComponentLib* compProc)
{
	jvxErrorType res = JVX_ERROR_NOT_READY;
	if (compProc)
	{
		startParams_modified = startParams;
		res = compProc->deployProcParametersStartProcessor(
			startParams.numInChans,
			startParams.numOutChans,
			startParams.bSize,
			startParams.sRate,
			startParams.format,
			startParams.formatGrp,
			[&](AYF::IjvxDataConnectionProcess* process) -> jvxErrorType{
				if (ptr_callback_multipurpose)
				{
					ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_BEFORE_START, prv_callback_multipurpose, process);
				}
				return JVX_NO_ERROR;
			}, 
			startParams.deployAndStart);
		
		if (res == JVX_NO_ERROR)
		{
			compProc->readBackProcessingParameters(
				startParams_modified.numInChans,
				startParams_modified.numOutChans,
				startParams_modified.bSize,
				startParams_modified.sRate,
				startParams_modified.format,
				startParams_modified.formatGrp);
			if (ptr_callback_multipurpose)
			{
				ayfInitParamStruct params;
				AYF_INIT_PARAM_STRUCT_RESET(params);

				params.bSize = startParams_modified.bSize;
				params.numInChans = startParams_modified.numInChans;
				params.numOutChans = startParams_modified.numOutChans;
				params.sRate = startParams_modified.sRate;
				params.format = startParams_modified.format;

				ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_PROC_PARAMS, prv_callback_multipurpose, &params);
			}
		}
	}
	return res;
};

jvxErrorType
CayfComponentLibContainer::process_one_buffer_interleaved(
	jvxData* inInterleaved, jvxSize numSamplesIn, jvxSize numChannelsIn,
	jvxData* outInterleaved, jvxSize numSamlesOut, jvxSize numChannelsOut)
{
	jvxErrorType res = JVX_ERROR_NOT_READY;

	assert(startParams.format == JVX_DATAFORMAT_DATA);
	assert(
		(startParams.formatGrp == JVX_DATAFORMAT_GROUP_AUDIO_PCM_INTERLEAVED) ||
		(startParams.formatGrp == JVX_DATAFORMAT_GROUP_GENERIC_INTERLEAVED)
	);

	JVX_TRY_LOCK_MUTEX_RESULT_TYPE resMut = JVX_TRY_LOCK_MUTEX_NO_SUCCESS;
	JVX_TRY_LOCK_MUTEX(resMut, safeAccess);
	if (JVX_TRY_LOCK_MUTEX_TEST_SUCCESS(resMut))
	{
		if (processorRef)
		{
			res = processorRef->process_one_buffer_interleaved(
				inInterleaved, numSamplesIn, numChannelsIn,
				outInterleaved, numSamlesOut, numChannelsOut);
		}
		JVX_UNLOCK_MUTEX(safeAccess);
	}
	return res;
}

jvxErrorType
CayfComponentLibContainer::process_one_buffer_noninterleaved(
	jvxData** inNonInterleaved, jvxSize numSamplesIn, jvxSize numChannelsIn,
	jvxData** outNonInterleaved, jvxSize numSamlesOut, jvxSize numChannelsOut)
{
	jvxErrorType res = JVX_ERROR_NOT_READY;

	assert(startParams.format == JVX_DATAFORMAT_DATA);
	assert(
		(startParams.formatGrp == JVX_DATAFORMAT_GROUP_AUDIO_PCM_NONINTERLEAVED) ||
		(startParams.formatGrp == JVX_DATAFORMAT_GROUP_GENERIC_NONINTERLEAVED)
	);

	JVX_TRY_LOCK_MUTEX_RESULT_TYPE resMut = JVX_TRY_LOCK_MUTEX_NO_SUCCESS;
	JVX_TRY_LOCK_MUTEX(resMut, safeAccess);
	if (JVX_TRY_LOCK_MUTEX_TEST_SUCCESS(resMut))
	{
		if (processorRef)
		{
			res = processorRef->process_one_buffer_noninterleaved(
				inNonInterleaved, numSamplesIn, numChannelsIn,
				outNonInterleaved, numSamlesOut, numChannelsOut);
		}
		JVX_UNLOCK_MUTEX(safeAccess);
	}
	return res;
}
jvxErrorType
CayfComponentLibContainer::stopProcessor(CayfComponentLib* compProc)
{
	jvxErrorType res = JVX_ERROR_NOT_READY;
	if (compProc)
	{
		res = compProc->stopProcessor(
			[&](AYF::IjvxDataConnectionProcess* process) {
				if (ptr_callback_multipurpose)
				{
					ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_STOPPED, prv_callback_multipurpose, process);
				}});
	}
	return res;
};

jvxErrorType
CayfComponentLibContainer::startBindingInner(AYF::IjvxHost* hostRef) 
{
	jvxApiString realRegName = modName;
	AYF::IjvxMinHost* minHostRef = nullptr;
	AYF::IjvxConfigProcessor* confProcHdl = nullptr;
	jvxComponentIdentification cpTpOrig;

	CayfComponentLib* deviceEntryObject = allocateDeviceObject(startParams.passthroughMode, this, regToken.c_str());

	if (hostRef)
	{		
		deviceEntryObject->initialize(hostRef);
	}
	else
	{		
		if (bindRefsMinHost)
		{
			bindRefsMinHost->ayf_register_object_host_call(modName.c_str(), realRegName, deviceEntryObject, &minHostRef, &confProcHdl);
		}
		modName = realRegName.std_str();
		deviceEntryObject->initialize(minHostRef, confProcHdl, modName);
	}

	deviceEntryObject->request_specialization(nullptr, &cpTpOrig, nullptr, nullptr);
	deviceEntryObject->set_location_info(jvxComponentIdentification(JVX_COMPONENT_EXTERNAL_NODE, JVX_SIZE_SLOT_OFF_SYSTEM, JVX_SIZE_SLOT_OFF_SYSTEM, 0));
	deviceEntryObject->select(nullptr);
	deviceEntryObject->activate();

	// Add the new component to component host grid structure
	if (hostRef)
	{
		AYF::IjvxComponentHostExt* hostExt = nullptr;
		hostExt = reqInterface<AYF::IjvxComponentHostExt>(hostRef);
		if (hostExt)
		{
			hostExt->attach_external_component(deviceEntryObject, cpTpOrig.tp, modName.c_str(), regToken.c_str(), true, true, desiredSlotIdDev);
		}
	}

	jvxErrorType res = deployProcParametersStartProcessor(deviceEntryObject);
	if (res == JVX_NO_ERROR)
	{
		if(ptr_callback_multipurpose)
		{ 
			ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_STARTED, prv_callback_multipurpose, NULL);
		}
	}


	// This function is inside the lock
	setReference(deviceEntryObject);

	return res;
}

jvxErrorType
CayfComponentLibContainer::stopBindingInner(AYF::IjvxHost* hostRef)
{
	ayfHostBindingReferencesMinHost* bindOnReturn = nullptr;
	CayfComponentLib* deviceEntryObject = processorRef;

	// This removes the processing reference for procesing loop in a lock!!
	unsetReference();

	if (ptr_callback_multipurpose)
	{
		ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_BEFORE_STOP, prv_callback_multipurpose, nullptr);
	}

	stopProcessor(deviceEntryObject);

	// Add the new component to component host grid structure
	if (hostRef)
	{
		AYF::IjvxComponentHostExt* hostExt = nullptr;
		hostExt = reqInterface<AYF::IjvxComponentHostExt>(hostRef);
		if (hostExt)
		{
			hostExt->detach_external_component(deviceEntryObject, modName.c_str(), JVX_STATE_ACTIVE);
		}
	}

	deviceEntryObject->deactivate();
	deviceEntryObject->unselect();
	if (hostRef)
	{
		deviceEntryObject->terminate();
	}
	else
	{
		deviceEntryObject->terminate(bindOnReturn);
		if (bindOnReturn)
		{
			if (bindOnReturn->ayf_unregister_object_host_call)
			{
				bindOnReturn->ayf_unregister_object_host_call(deviceEntryObject);
			}
		}
	}
	this->deallocateDeviceObject(deviceEntryObject);
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLibContainer::startBinding(const std::string& modNameArg, struct ayfInitParamStruct* params, jvxSize* ayfIdentsPtr, int ayfIdentsNum,
	void_pvoid_callback ptr_callback_bwd_arg, void* prv_callback_arg)
{
	jvxErrorType res = JVX_NO_ERROR;
	jvxApiString realRegName;

	modName = modNameArg;
	regToken = modName;
	startParams = *params;
	
	desiredSlotIdNode = JVX_SIZE_DONTCARE;
	desiredSlotIdDev = JVX_SIZE_DONTCARE;

	// Copy callback references
	ptr_callback_multipurpose = ptr_callback_bwd_arg;
	prv_callback_multipurpose = prv_callback_arg;

	if (ayfIdentsNum > 0)
	{
		desiredSlotIdNode = ayfIdentsPtr[0];
	}
	if (ayfIdentsNum > 1)
	{
		desiredSlotIdDev = ayfIdentsPtr[1];
	}
	if (bindRefsEmbHost)
	{
		jvxSize i;
		const char** argv = nullptr;
		int argc = bindRefsEmbHost->argsFullHost.ll();
		if (argc)
		{
			JVX_DSP_SAFE_ALLOCATE_FIELD_CPP_Z(argv, const char*, argc);
			for (i = 0; i < argc; i++)
			{
				argv[i] = bindRefsEmbHost->argsFullHost.c_str_at(i);
			}
		}

		// If we register multiple factories in the same module, we get different regTokens
		bindRefsEmbHost->ayf_register_factory_host_call(modName.c_str(), realRegName, this, argc, argv);
		regToken = realRegName.std_str();
		if (argc)
		{
			JVX_DSP_SAFE_DELETE_FIELD(argv);
		}
	}
	else
	{
		// res = startBindingInner(nullptr);
		res = startBindingInner(startParams.hostRef);
	}
	return res;
}

jvxErrorType
CayfComponentLibContainer::triggerStart()
{
	jvxErrorType res = JVX_ERROR_UNSUPPORTED;
	if (!bindRefsEmbHost)
	{
		res = JVX_ERROR_NOT_READY;
		if (processorRef)
		{
			res = processorRef->triggerStart(
				[&](AYF::IjvxDataConnectionProcess* process) -> jvxErrorType {
					if (ptr_callback_multipurpose)
					{
						ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_BEFORE_START, prv_callback_multipurpose, process);
					}
					return JVX_NO_ERROR;
				});
		}
	}
	return res;
}

jvxErrorType
CayfComponentLibContainer::triggerStop()
{
	jvxErrorType res = JVX_ERROR_UNSUPPORTED;
	if (!bindRefsEmbHost)
	{
		res = JVX_ERROR_NOT_READY;
		if (processorRef)
		{
			processorRef->triggerStop(
				[&](AYF::IjvxDataConnectionProcess* process) {
					if (ptr_callback_multipurpose)
					{
						ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_STOPPED, prv_callback_multipurpose, process);
					}});
		}
	}
	return res;
}

jvxErrorType
CayfComponentLibContainer::stopBinding()
{
	if (bindRefsEmbHost)
	{
		bindRefsEmbHost->ayf_unregister_factory_host_call(this);
	}
	else
	{
		stopBindingInner(startParams.hostRef);
	}

	if (ptr_callback_multipurpose)
	{
		ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_TERMINATE, prv_callback_multipurpose, nullptr);
	}

	ptr_callback_multipurpose = nullptr;
	prv_callback_multipurpose = nullptr;

	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLibContainer::invite_external_components(AYF::IjvxHiddenInterface* hostRefIf, jvxBool inviteToJoin)
{
 	AYF::IjvxHost* hostRef = reqInterface<AYF::IjvxHost>(hostRefIf);
	if (hostRef)
	{
		if (inviteToJoin)
		{
			// The start binding involves the lock internally!
			startBindingInner(hostRef);
		}
		else
		{
			// The stop binding involves the lock internally!
			stopBindingInner(hostRef);
		}
	}
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLibContainer::is_ready(jvxApiString& reasoIfNot)
{
	jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;
	if (processorRef)
	{
		res = processorRef->is_ready(reasoIfNot);
	}
	return res;
}
