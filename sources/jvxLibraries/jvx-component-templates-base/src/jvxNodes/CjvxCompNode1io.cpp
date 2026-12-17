#include "jvxNodes/CjvxCompNode1io.h"

namespace AYF {

CjvxCompNode1io::CjvxCompNode1io(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE):
	CjvxNodeBase1io(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
	//_common_set_ldslave.zeroCopyBuffering_cfg = false; <- preset in base class
}

CjvxCompNode1io::~CjvxCompNode1io()
{
}


jvxErrorType
CjvxCompNode1io::activate()
{
	jvxErrorType res = CjvxNodeBase1io::activate();

	if (res == JVX_NO_ERROR)
	{
		JVX_ACTIVATE_DEFAULT_ONE_IN_ONE_OUT_CONNECTORS(static_cast<AYF::IjvxDataProcessor*>(this) , static_cast<AYF::IjvxObject*>(this), 
			"default", NULL, _common_set.theModuleName.c_str());
	}
	return(res);
};

jvxErrorType
CjvxCompNode1io::prepare()
{
	jvxErrorType res = _prepare();
	if(res == JVX_NO_ERROR)
	{

	}
	return(res);
}

jvxErrorType
CjvxCompNode1io::prepare_lock()
{
	jvxErrorType res = _prepare_lock( );
	if(res == JVX_NO_ERROR)
	{
	}
	return(res);
}

jvxErrorType
CjvxCompNode1io::postprocess()
{
	jvxErrorType res = _postprocess();
	if (res == JVX_NO_ERROR)
	{

	}
	return(res);
}
jvxErrorType
CjvxCompNode1io::postprocess_lock()
{
	jvxErrorType res =_postprocess_lock();
	if(res == JVX_NO_ERROR)
	{
	}
	return res;
};

// ====================================================================================

jvxErrorType
CjvxCompNode1io::reference_object(AYF::IjvxObject** refObject)
{
	return(_reference_object(refObject));
};


jvxErrorType
CjvxCompNode1io::prepare_sender_to_receiver(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_ERROR_WRONG_STATE;
	if(_common_set_min.theState == JVX_STATE_PREPARED)
	{
		assert(0);
		/*
		if (_common_set_node_params_1io.acceptOnlyExactMatchLinkDataInput)
		{
			// Setup has been set in the properties - let us make sure that it really matches
			if(
				!(
				(_common_set_node_params_1io.processing.buffersize == theData->con_params.buffersize) &&
				(_common_set_node_params_1io.processing.number_input_channels == theData->con_params.number_channels) &&
				(_common_set_node_params_1io.processing.samplerate == theData->con_params.rate) &&
				(_common_set_node_params_1io.processing.format == theData->con_params.format)))
			{
				res = JVX_ERROR_INVALID_SETTING;
			}
			else
			{
				// Allocate memory
				res = allocate_pipeline_and_buffers_prepare_to();
			}
		}
		else
		{
		*/
			res = allocate_pipeline_and_buffers_prepare_to();
		// }
	}
	return(res);
};

jvxErrorType
CjvxCompNode1io::prepare_complete_receiver_to_sender(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	if(_common_set_min.theState == JVX_STATE_PREPARED)
	{
		assert(0);
		/*
		if (_common_set_node_params_1io.acceptOnlyExactMatchLinkDataOutput)
		{
			if(
				!(
				(_common_set_node_params_1io.processing.buffersize == theData->con_compat.buffersize) &&
				(_common_set_node_params_1io.processing.number_output_channels == theData->con_compat.number_channels) &&
				(_common_set_node_params_1io.processing.samplerate == theData->con_compat.rate) &&
				(_common_set_node_params_1io.processing.format == theData->con_compat.format)))
			{
				res = JVX_ERROR_INVALID_SETTING;
			}
			else
			{
				res = JVX_NO_ERROR;
			}
		}
		else
		{
			res = JVX_NO_ERROR;
		}
		*/
	}
	else
	{
		res = JVX_ERROR_WRONG_STATE;
	}
	return(res);
};

jvxErrorType
CjvxCompNode1io::supports_multithreading(jvxBool* supports)
{
	return(_supports_multithreading(supports));
};

/* TODO: Add member functions for multithreading negotiations */

jvxErrorType
CjvxCompNode1io::process_mt(jvxLinkDataDescriptor* theData, jvxSize idx_sender_to_receiver, jvxSize idx_receiver_to_sender, jvxSize* channelSelect , jvxSize numEntriesChannels, jvxInt32 offset_input, jvxInt32 offset_output, jvxInt32 numEntries)
{
	return(_process_mt(theData, idx_sender_to_receiver, idx_receiver_to_sender, channelSelect, numEntriesChannels, offset_input, offset_output, numEntries));
};

jvxErrorType
CjvxCompNode1io::reconfigured_receiver_to_sender(jvxLinkDataDescriptor* theData)
{
	return(JVX_NO_ERROR);
};

jvxErrorType
CjvxCompNode1io::process_st(jvxLinkDataDescriptor* theData, jvxSize idx_sender_to_receiver, jvxSize idx_receiver_to_sender)
{
	return(_process_st(theData, idx_sender_to_receiver, idx_receiver_to_sender));
};

jvxErrorType
CjvxCompNode1io::last_error_process(char* fld_text, jvxSize fldSize, jvxErrorType* err, jvxInt32* id_error, jvxLinkDataDescriptor* theData)
{
	return(_last_error_process(fld_text, fldSize, err, id_error, theData));
};

jvxErrorType
CjvxCompNode1io::postprocess_sender_to_receiver(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_ERROR_WRONG_STATE;
	if(_common_set_min.theState == JVX_STATE_PREPARED)
	{
		res = deallocate_pipeline_and_buffers_postprocess_to();
	}
	return(res);
};

jvxErrorType
CjvxCompNode1io::before_postprocess_receiver_to_sender(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	if(_common_set_min.theState == JVX_STATE_PREPARED)
	{
	}
	else
	{
		res = JVX_ERROR_WRONG_STATE;
	}

	return(res);
};

} // namespace AYF

