#include "jvx.h"
#include "jvxAudioNodes/CjvxAuN2AudioMixer.h"



namespace AYF {

CjvxAuN2AudioMixer::CjvxAuN2AudioMixer(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE):
	AYF::CjvxNVTasks(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
	_common_set.theComponentType.unselected(JVX_COMPONENT_AUDIO_NODE);
	_common_set.theObjectSpecialization = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxNode*>(this));
	_common_set.thisisme = static_cast<AYF::IjvxObject*>(this);	
	// mixBufferChannels = JVX_SIZE_UNSELECTED;
	
	// Add the primary mixbuffer - open minded for all parameters
	oneBufferDefinition bufDef;
	bufDef.id = 0; 
	bufDef.description = "Primary Buffer";
	bufDef.format = JVX_DATAFORMAT_DATA;
	bufDef.numChannels_fixed = 2; // <- Default: stereo output buffers
	mixBuffers[bufDef.id] = bufDef;
}

CjvxAuN2AudioMixer::~CjvxAuN2AudioMixer()
{
}

jvxErrorType 
CjvxAuN2AudioMixer::activate()
{
	jvxErrorType res = AYF::CjvxNVTasks::activate();
	if(res == JVX_NO_ERROR)
	{
		gen2AudioMixer_node::init_all();
		gen2AudioMixer_node::allocate_all();
		gen2AudioMixer_node::register_all(static_cast<CjvxProperties*>(this));

		gen2AudioMixer_node::register_callbacks(static_cast<CjvxProperties*>(this),
			set_extend_ifx_reference, 
			update_level_get, update_level_set,
			update_level_get, update_level_set,
			clear_storage, address_custom_profiles,
			address_generic_profiles,
			reinterpret_cast<jvxHandle*>(this),
			nullptr);

		update_profile_list_properties();

		for (jvxSize cnt = 0; cnt < numberGenericPresetProfiles; cnt++)
		{
			std::string token = generic_preset_profile_name(cnt);
			gen2AudioMixer_node::generic_profiles.generic_profile_list.value.entries.push_back(token);
		}
		if (numberGenericPresetProfiles)
		{
			jvx_bitZSet(gen2AudioMixer_node::generic_profiles.generic_profile_list.value.selection(), 0);
		}
	}
	return(res);
};

jvxErrorType 
CjvxAuN2AudioMixer::deactivate()
{
	jvxErrorType res = AYF::CjvxNVTasks::deactivate();
	if(res == JVX_NO_ERROR)
	{
		gen2AudioMixer_node::unregister_callbacks(static_cast<CjvxProperties*>(this), nullptr);
		gen2AudioMixer_node::unregister_all(static_cast<CjvxProperties*>(this));
		gen2AudioMixer_node::deallocate_all();

	}
	return(res);
};

jvxErrorType
CjvxAuN2AudioMixer::terminate()
{
	for (auto& elmI : inputChannelsInStorage)
	{
		for (auto& elmIc : elmI.second)
		{
			/*
			if (extender) extender->deallocateAttachChannelSpecific(elmIc.attSpecificPtr, true);
#ifdef JVX_AUDIOMIXER_DEBUG_SPECIFIC
			elmIc.attSpecificPtr = nullptr;
#endif
			*/
		}
	}

	for (auto& elmO : outputChannelsInStorage)
	{
		for (auto& elmOc : elmO.second)
		{
			/*
			if (extender) extender->deallocateAttachChannelSpecific(elmOc.attSpecificPtr, false);
#ifdef JVX_AUDIOMIXER_DEBUG_SPECIFIC
			elmOc.attSpecificPtr = nullptr;
#endif
			*/
		}
	}

	inputChannelsInStorage.clear();
	outputChannelsInStorage.clear();
	profileList.clear();

	AYF::CjvxNVTasks::terminate();

	return JVX_NO_ERROR;
}

jvxErrorType
CjvxAuN2AudioMixer::connect_connect_ntask(
	jvxLinkDataDescriptor* theData_in,
	jvxLinkDataDescriptor* theData_out,
	jvxSize idTask)
{
	jvxErrorType res = AYF::CjvxNVTasks::connect_connect_ntask(theData_in,
		theData_out, idTask);
	if (res == JVX_NO_ERROR)
	{
		jvxSize uId = theData_in->con_link.uIdConn;
		auto elmI = registeredChannelListInput.find(uId);
		if (elmI == registeredChannelListInput.end())
		{
			oneEntryProcessChannelList elmNew;
			elmNew.uIdConn = uId;
			JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			registeredChannelListInput[uId] = elmNew;
			mixer_input.associationValid = false;
			JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
		}
		auto elmO = registeredChannelListOutput.find(uId);
		if (elmO == registeredChannelListOutput.end())
		{
			oneEntryProcessChannelList elmNew;
			elmNew.uIdConn = uId;
			JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			registeredChannelListOutput[uId] = elmNew;
			mixer_output.associationValid = false;
			JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
		}
	}
	return res;
}

jvxErrorType
CjvxAuN2AudioMixer::disconnect_connect_ntask(
	jvxLinkDataDescriptor* theData_in,
	jvxLinkDataDescriptor* theData_out,
	jvxSize idTask)
{
	jvxErrorType res = AYF::CjvxNVTasks::disconnect_connect_ntask(theData_in,
		theData_out, idTask);
	if (res == JVX_NO_ERROR)
	{
		jvxSize uId = theData_in->con_link.uIdConn;
		auto elmI = registeredChannelListInput.find(uId);
		if (elmI != registeredChannelListInput.end())
		{
			for (auto& elmIc : elmI->second.channels)
			{
				/*
				if (extender) extender->deallocateAttachChannelSpecific(elmIc.attSpecificPtr, true);
#ifdef JVX_AUDIOMIXER_DEBUG_SPECIFIC
				elmIc.attSpecificPtr = nullptr;
#endif
				*/
			}
			JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			registeredChannelListInput.erase(uId);
			mixer_input.associationValid = false;
			JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
		}

		auto elmO = registeredChannelListOutput.find(uId);
		if (elmO != registeredChannelListOutput.end())
		{
			for (auto& elmOc : elmO->second.channels)
			{
				/*
				if (extender) extender->deallocateAttachChannelSpecific(elmOc.attSpecificPtr, false);
#ifdef JVX_AUDIOMIXER_DEBUG_SPECIFIC
				elmOc.attSpecificPtr = nullptr;
#endif
				*/
			}
			JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			registeredChannelListOutput.erase(uId);
			mixer_output.associationValid = false;
			JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
		}
		new_setup_to_properties(true, true);
	}
	return res;
}

// ====================================================================================================
// =====================================================================================================

jvxErrorType
CjvxAuN2AudioMixer::connect_connect_icon_vtask(
	jvxSize ctxtId,
	jvxSize ctxtSubId
	JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = AYF::CjvxNVTasks::connect_connect_icon_vtask(ctxtId,
		ctxtSubId
		JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	if (res == JVX_NO_ERROR)
	{
		jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;

		std::list<AYF::oneConnectorVTask_use<AYF::CjvxOutputConnectorVtask, AYF::CjvxNegotiate_output>* > ocon;
		AYF::oneConnectorVTask_use<AYF::CjvxInputConnectorVtask, AYF::CjvxNegotiate_input>* icon = NULL;

		res = find_i_map(ctxtId, ctxtSubId, icon, ocon);
		if (res == JVX_NO_ERROR)
		{
			jvxLinkDataDescriptor* datIn = icon->con->_common_set_icon_nvtask.theData_in;
			jvxLinkDataDescriptor* datOut = nullptr;
			if (ocon.size())
			{
				auto elmCon = ocon.begin();
				if ((*elmCon)->con)
				{
					datOut = &(*elmCon)->con->_common_set_ocon_nvtask.theData_out;
				}
			}

			jvxSize uId = datIn->con_link.uIdConn;
			auto elmI = registeredChannelListInput.find(uId);
			if (elmI == registeredChannelListInput.end())
			{
				oneEntryProcessChannelList elmNew;
				elmNew.uIdConn = uId;
				JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
				registeredChannelListInput[uId] = elmNew;
				mixer_input.associationValid = false;
				JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			}

			if (datOut)
			{
				uId = datOut->con_link.uIdConn;
			}

			auto elmO = registeredChannelListOutput.find(uId);
			if (elmO == registeredChannelListOutput.end())
			{
				oneEntryProcessChannelList elmNew;
				elmNew.uIdConn = uId;
				JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
				registeredChannelListOutput[uId] = elmNew;
				mixer_output.associationValid = false;
				JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			}
		}
	}
	return res;
}

jvxErrorType
CjvxAuN2AudioMixer::disconnect_connect_icon_vtask(
	jvxSize ctxtId,
	jvxSize ctxtSubId
	JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = AYF::CjvxNVTasks::disconnect_connect_icon_vtask(
		ctxtId,
		ctxtSubId
		JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	if (res == JVX_NO_ERROR)
	{
		jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;

		std::list<AYF::oneConnectorVTask_use<AYF::CjvxOutputConnectorVtask, AYF::CjvxNegotiate_output>* > ocon;
		AYF::oneConnectorVTask_use<AYF::CjvxInputConnectorVtask, AYF::CjvxNegotiate_input>* icon = NULL;

		res = find_i_map(ctxtId, ctxtSubId, icon, ocon);
		if (res == JVX_NO_ERROR)
		{
			jvxLinkDataDescriptor* datIn = icon->con->_common_set_icon_nvtask.theData_in;
			jvxLinkDataDescriptor* datOut = nullptr;
			if (ocon.size())
			{
				auto elmCon = ocon.begin();
				datOut = &(*elmCon)->con->_common_set_ocon_nvtask.theData_out;
			}

			jvxSize uId = datIn->con_link.uIdConn;
			auto elmI = registeredChannelListInput.find(uId);
			if (elmI != registeredChannelListInput.end())
			{
				JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
				registeredChannelListInput.erase(uId);
				mixer_input.associationValid = false;
				JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			}

			// Here, we use the uId from the input side. The uId from the output side 
			// is reset on <CjvxAuN2AudioMixer::disconnect_connect_icon_vtask> since the 
			// connected branch is already disconnected.
			// Alternatively, we could also store the uId before the call - but we would need more code
			// to split up input and output side.
			// uId = datOut->con_link.uIdConn;

			auto elmO = registeredChannelListOutput.find(uId);
			if (elmO != registeredChannelListOutput.end())
			{
				JVX_LOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
				registeredChannelListOutput.erase(uId);
				mixer_output.associationValid = false;
				JVX_UNLOCK_MUTEX(_common_set_nv_proc.safeAcces_proc_tasks);
			}

			// once we have disconnected a device, we need to update the exposed channel list
			new_setup_to_properties(true, true);
		}
	}
	return res;
}
// ===========================================================================================

} // namespace AYF
