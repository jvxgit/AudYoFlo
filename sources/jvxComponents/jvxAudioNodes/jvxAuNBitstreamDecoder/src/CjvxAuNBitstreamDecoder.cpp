#include "CjvxAuNBitstreamDecoder.h"
#include "jvx-helpers-cpp.h"

CjvxAuNBitstreamDecoder::CjvxAuNBitstreamDecoder(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE) :
	JVX_LOCAL_BASE_CLASS(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
	_common_set.theComponentType.unselected(JVX_NODE_TYPE_SPECIFIER_TYPE);
	_common_set.theComponentSubTypeDescriptor = JVX_NODE_TYPE_SPECIFIER_DESCRIPTOR;

	allowZeroCopyOnCondition = false;
	/*
	_common_set_node_base_1io.num_iochans = JVX_SIZE_UNSELECTED;
	_common_set_1io_zerocopy.bsize_io = JVX_SIZE_UNSELECTED;
	_common_set_1io_zerocopy.rate_io = JVX_SIZE_UNSELECTED;
	_common_set_1io_zerocopy.form_io = JVX_DATAFORMAT_DATA;
	_common_set_1io_zerocopy.subform_io = JVX_DATAFORMAT_GROUP_AUDIO_PCM_DEINTERLEAVED;
	*/
}

CjvxAuNBitstreamDecoder::~CjvxAuNBitstreamDecoder()
{
	
}

// ===================================================================

jvxErrorType
CjvxAuNBitstreamDecoder::select(AYF::IjvxObject* parent)
{
	jvxErrorType res = AYF::CjvxBareNode1ioRearrange::select(parent);
	if (res == JVX_NO_ERROR)
	{
		genBitstreamDecoder_node_select::init_all();
		genBitstreamDecoder_node_select::allocate_all();
		genBitstreamDecoder_node_select::register_all(this);

		genBitstreamDecoder_node_select::ext_tools_host.ex_interface.ptr = static_cast<AYF::IjvxPropertyExtender*>(this);
	}
	return res;
}

jvxErrorType
CjvxAuNBitstreamDecoder::unselect()
{
	jvxErrorType res = AYF::CjvxBareNode1ioRearrange::_pre_check_unselect();
	if (res == JVX_NO_ERROR)
	{
		genBitstreamDecoder_node_select::ext_tools_host.ex_interface.ptr = nullptr;
		genBitstreamDecoder_node_select::unregister_all(this);
		genBitstreamDecoder_node_select::deallocate_all();

		res = AYF::CjvxBareNode1ioRearrange::unselect();
	}
	return res;
}

// ===============================================================================

jvxErrorType
CjvxAuNBitstreamDecoder::supports_prop_extender_type(jvxPropertyExtenderType tp)
{
	if (tp == jvxPropertyExtenderType::JVX_PROPERTY_EXTENDER_SIMPLE_TOOLS_HOST)
	{
		return JVX_NO_ERROR;
	}
	return JVX_LOCAL_BASE_CLASS::supports_prop_extender_type(tp);
};

jvxErrorType
CjvxAuNBitstreamDecoder::prop_extender_specialization(jvxHandle** prop_extender, jvxPropertyExtenderType tp)
{
	jvxErrorType res = JVX_ERROR_UNSUPPORTED;
	switch (tp)
	{
	case jvxPropertyExtenderType::JVX_PROPERTY_EXTENDER_SIMPLE_TOOLS_HOST:
		if (prop_extender)
		{
			*prop_extender = static_cast<AYF::IjvxPropertyExtenderSimpleToolsHostInstall*>(this);
		}
		res = JVX_NO_ERROR;
		break;
	default:
		return JVX_LOCAL_BASE_CLASS::prop_extender_specialization(prop_extender, tp);
	}
	return res;
};

jvxErrorType
CjvxAuNBitstreamDecoder::install(AYF::IjvxPropertyExtenderSimpleToolsHost* installThis)
{
	jvxErrorType res = JVX_ERROR_DUPLICATE_ENTRY;
	if (registeredToolsHost == nullptr)
	{
		registeredToolsHost = installThis;
		res = JVX_NO_ERROR;
	}
	return res;
}

jvxErrorType
CjvxAuNBitstreamDecoder::uninstall(AYF::IjvxPropertyExtenderSimpleToolsHost* uninstallThis)
{
	jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;
	if (registeredToolsHost == uninstallThis)
	{
		registeredToolsHost = nullptr;
		res = JVX_NO_ERROR;
	}
	return res;
}

// ===================================================================

jvxErrorType
CjvxAuNBitstreamDecoder::activate()
{
	jvxErrorType res = JVX_LOCAL_BASE_CLASS::activate();
	if (res == JVX_NO_ERROR)
	{
		jvxSize num = 0;
		jvxSize i;
		if (registeredToolsHost)
		{
			registeredToolsHost->number_tools(JVX_COMPONENT_AUDIO_CODEC, &num);
			for (i = 0; i < num; i++)
			{
				refComp<AYF::IjvxAudioCodec> retI;
				retI = reqInstTool<AYF::IjvxAudioCodec, AYF::IjvxPropertyExtenderSimpleToolsHost>(registeredToolsHost, JVX_COMPONENT_AUDIO_CODEC, i);
				if (retI.cpPtr)
				{
					lstCodecInstances[i] = retI;
				}
			}
		}
		else if (_common_set.theToolsHost)
		{
			_common_set.theToolsHost->number_tools(JVX_COMPONENT_AUDIO_CODEC, &num);
			for (i = 0; i < num; i++)
			{
				refComp<AYF::IjvxAudioCodec> retI;
				retI = reqInstTool<AYF::IjvxAudioCodec, AYF::IjvxToolsHost>(_common_set.theToolsHost, JVX_COMPONENT_AUDIO_CODEC, i);
				if (retI.cpPtr)
				{
					lstCodecInstances[i] = retI;
				}
			}
		}

		genBitstreamDecoder_node::init_all();
		genBitstreamDecoder_node::allocate_all();
		genBitstreamDecoder_node::register_all(this);

		jvxApiStringList lst;
		for (auto elm : lstCodecInstances)
		{
			jvxApiString astr;
			elm.second.objPtr->description(&astr);
			genBitstreamDecoder_node::info.codecs.value.push_back(astr.std_str());
		}
	}
	return res;
}

jvxErrorType
CjvxAuNBitstreamDecoder::deactivate()
{
	jvxErrorType res = JVX_LOCAL_BASE_CLASS::_pre_check_deactivate();
	if (res == JVX_NO_ERROR)
	{	
		// Close any existing connection
		deactivate_decoder();

		// Delete list of shown codecs
		genBitstreamDecoder_node::info.codecs.value.clear();
		genBitstreamDecoder_node::unregister_all(this);
		genBitstreamDecoder_node::deallocate_all();

		// Delete the microconnection

		// Release all codecs
		if (registeredToolsHost)
		{
			// Release all codecs
			for (std::pair<jvxSize, refComp<AYF::IjvxAudioCodec>> elm : lstCodecInstances)
			{
				retInstTool<AYF::IjvxAudioCodec, AYF::IjvxPropertyExtenderSimpleToolsHost>(registeredToolsHost, JVX_COMPONENT_AUDIO_CODEC, elm.second, elm.first);
			}
		}
		else if (_common_set.theToolsHost)
		{
			for (std::pair<jvxSize, refComp<AYF::IjvxAudioCodec>> elm : lstCodecInstances)
			{
				retInstTool<AYF::IjvxAudioCodec, AYF::IjvxToolsHost>(_common_set.theToolsHost, JVX_COMPONENT_AUDIO_CODEC, elm.second, elm.first);
			}
		}

		lstCodecInstances.clear();
		JVX_LOCAL_BASE_CLASS::deactivate();
	}
	return res;
}

// ===================================================================
jvxErrorType 
CjvxAuNBitstreamDecoder::disconnect_connect_icon(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_LOCAL_BASE_CLASS::disconnect_connect_icon(theData JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	if (res == JVX_NO_ERROR)
	{
		// Close any existing connection
		deactivate_decoder();
	}
	return res;
}

jvxErrorType
CjvxAuNBitstreamDecoder::test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxSize i;
	std::string token;
	std::string tokenDecoder;
	jvxErrorType res = JVX_NO_ERROR;
	jvxBool err = false;
	jvxBool runloop = true;
	config_token = _common_set_icon.theData_in->con_params.format_spec.std_str();

	while (runloop)
	{
		if (theDecoder == nullptr)
		{
			id_selected = JVX_SIZE_UNSELECTED;
			for (std::pair<jvxSize, refComp<AYF::IjvxAudioCodec> > elm : lstCodecInstances)
			{
				jvxApiString astr;
				jvxBool compr = false;
				jvxErrorType resCompat = elm.second.cpPtr->accept_for_decoding(config_token.c_str(), &compr, &astr);
				if (resCompat == JVX_NO_ERROR)
				{
					id_selected = elm.first;
					break;
				}
			}

			if (JVX_CHECK_SIZE_SELECTED(id_selected))
			{
				activate_decoder();
				assert(theDecoder);

				// Specify a useful name 
				nmProcess = _common_set.theName + " MC";
				descrProcess = _common_set.theDescriptor + "_MC";
				descrorProcess = _common_set.theDescriptor + " MC";
				runloop = false;

			}
			else
			{
				res = JVX_ERROR_ELEMENT_NOT_FOUND;
				runloop = false;
			}
		}
		else
		{
			jvxApiString astr;
			jvxBool compr = false;
			jvxErrorType resCompat = lstCodecInstances[id_selected].cpPtr->accept_for_decoding(config_token.c_str(), &compr, &astr);
			if (resCompat != JVX_NO_ERROR)
			{
				// This will disenage the "local" connection 
				shutdown_connection(JVX_CONNECTION_FEEDBACK_CALL(fdb));
				deactivate_decoder();
			}
			else
			{
				runloop = false;
			}
		}
	}

	if (res == JVX_NO_ERROR)
	{
		// Configure the decoder
		res = theDecoder->set_configure_token(config_token.c_str());
		assert(res == JVX_NO_ERROR);

		// Test the connection. This will forward the request to the next element in the chain 
		// via the test_accept callback
		res = JVX_LOCAL_BASE_CLASS::test_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	}

	if (res == JVX_NO_ERROR)
	{
		// Update the parameters if test was successful			
		output_params_from_ldesc_on_test();
	}
	return res;
}

// ===================================================================
// ===================================================================
// ===================================================================

jvxErrorType
CjvxAuNBitstreamDecoder::put_configuration(jvxCallManagerConfiguration* callMan,
	AYF::IjvxConfigProcessor* processor,
	jvxHandle* sectionToContainAllSubsectionsForMe,
	const char* filename,
	jvxInt32 lineno)
{
	jvxSize i;
	std::vector<std::string> warns;
	jvxErrorType res = JVX_NO_ERROR;
	
	return res;
}

jvxErrorType
CjvxAuNBitstreamDecoder::get_configuration(jvxCallManagerConfiguration* callMan,
	AYF::IjvxConfigProcessor* processor,
	jvxHandle* sectionWhereToAddAllSubsections)
{
	std::vector<std::string> warns;
	jvxErrorType res = JVX_NO_ERROR;
	
	return res;
}

JVX_PROPERTIES_FORWARD_C_CALLBACK_EXECUTE_FULL(CjvxAuNBitstreamDecoder, get_processing_monitor)
{
	return JVX_NO_ERROR;
}

// ==========================================================================================
// ==========================================================================================



// ==================================================================

jvxErrorType
CjvxAuNBitstreamDecoder::activate_decoder()
{
	jvxErrorType res = JVX_NO_ERROR;
	ptrCodec = lstCodecInstances[id_selected].cpPtr;

	res = ptrCodec->initialize(_common_set_min.theHostRef);
	assert(res == JVX_NO_ERROR);

	res = ptrCodec->select(nullptr);
	assert(res == JVX_NO_ERROR);

	res = ptrCodec->activate();
	assert(res == JVX_NO_ERROR);

	res = lstCodecInstances[id_selected].cpPtr->request_decoder(&theDecoder);
	assert(res == JVX_NO_ERROR);

	theDecoder->initialize(_common_set_min.theHostRef);
	assert(res == JVX_NO_ERROR);

	theDecoder->select();
	assert(res == JVX_NO_ERROR);

	theDecoder->activate();
	assert(res == JVX_NO_ERROR);

	// Integrate the decoder to become part of the bitstream component
	theDecoderProps = reqInterface<AYF::IjvxProperties>(theDecoder);
	if (theDecoderProps)
	{
		AYF::CjvxProperties::_register_sub_module(
			theDecoderProps,
			1024,
			"decoder",
			"decoder");
		_common_set_properties.propSetRevision++;
	}

	attach_component_chain("Decoder", theDecoder, nullptr);

	return res;
}

jvxErrorType 
CjvxAuNBitstreamDecoder::deactivate_decoder()
{
	jvxErrorType res = JVX_NO_ERROR;

	// =================================================================
	if (theDecoder && ptrCodec)
	{
		detach_component_chain("Decoder");

		if (theDecoderProps)
		{
			AYF::CjvxProperties::_unregister_sub_module("decoder");
			retInterface<AYF::IjvxProperties>(theDecoder, theDecoderProps);
		}
		
		res = theDecoder->deactivate();
		res = theDecoder->unselect();
		res = theDecoder->terminate();

		res = ptrCodec->return_decoder(theDecoder);
		theDecoder = nullptr;

		res = ptrCodec->deactivate();
		res = ptrCodec->unselect();
		res = ptrCodec->terminate();

		ptrCodec = nullptr;
	}
	return JVX_NO_ERROR;
}

// ===================================================================================================

jvxErrorType 
CjvxAuNBitstreamDecoder::runStateSwitch(jvxStateSwitch ss, AYF::IjvxSimpleNode* node, 
	const char* moduleName, AYF::IjvxObject* theOwner)
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxAuNBitstreamDecoder::componentsAboutToConnect()
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxAuNBitstreamDecoder::runTestChainComplete(jvxErrorType lastResult, AYF::IjvxSimpleNode* node, const char* moduleName, jvxSize uniqueId)
{
	return JVX_NO_ERROR;
}
