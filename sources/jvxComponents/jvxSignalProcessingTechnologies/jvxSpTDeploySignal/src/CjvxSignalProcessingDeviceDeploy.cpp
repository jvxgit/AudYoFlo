#include "CjvxSignalProcessingDeviceDeploy.h"

CjvxSignalProcessingDeviceDeploy::CjvxSignalProcessingDeviceDeploy(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE) :
	AYF::CjvxFullMasterDevice(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
	interactRef = NULL;
	JVX_INITIALIZE_MUTEX(safeAccessChain);
};

CjvxSignalProcessingDeviceDeploy::~CjvxSignalProcessingDeviceDeploy()
{
	JVX_TERMINATE_MUTEX(safeAccessChain);
}

jvxErrorType 
CjvxSignalProcessingDeviceDeploy::activate()
{
	jvxErrorType res = AYF::CjvxFullMasterDevice::activate();
	if (res == JVX_NO_ERROR)
	{
		CjvxSignalProcessingDeviceDeploy_genpcg::init_all();
		CjvxSignalProcessingDeviceDeploy_genpcg::allocate_all();
		CjvxSignalProcessingDeviceDeploy_genpcg::register_all(static_cast<AYF::CjvxProperties*>(this));
		CjvxSignalProcessingDeviceDeploy_genpcg::register_callbacks(static_cast<AYF::CjvxProperties*>(this),
			get_interface_ptr, reinterpret_cast<jvxHandle*>(this),
			NULL);
	}
	return res;
}

jvxErrorType 
CjvxSignalProcessingDeviceDeploy::deactivate()
{
	jvxErrorType res = AYF::CjvxFullMasterDevice::_pre_check_deactivate();
	if (res == JVX_NO_ERROR)
	{
		CjvxSignalProcessingDeviceDeploy_genpcg::unregister_callbacks(static_cast<AYF::CjvxProperties*>(this), NULL);
		CjvxSignalProcessingDeviceDeploy_genpcg::unregister_all(static_cast<AYF::CjvxProperties*>(this));
		CjvxSignalProcessingDeviceDeploy_genpcg::deallocate_all();

		res = AYF::CjvxFullMasterDevice::deactivate();
	}
	return res;
}

// ===============================================================================================

jvxErrorType
CjvxSignalProcessingDeviceDeploy::prepare()
{
	jvxErrorType res = AYF::CjvxFullMasterDevice::prepare();
	if (res == JVX_NO_ERROR)
	{
		jvxLinkDataAttachedLostFrames_allocateRuntime(
			lst_lost,
			reinterpret_cast<jvxHandle*>(this),
			static_release_lost_frames);
		lost_cnt_new = 0;
		lost_cnt_reported = 0;
	}
	return res;
}

jvxErrorType
CjvxSignalProcessingDeviceDeploy::postprocess()
{
	jvxErrorType res = AYF::CjvxFullMasterDevice::postprocess();
	if (res == JVX_NO_ERROR)
	{
		jvxLinkDataAttachedLostFrames_deallocateRuntime(
			lst_lost);
	}
	return res;
}

// ==================================================================================

jvxErrorType
CjvxSignalProcessingDeviceDeploy::test_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	res = AYF::CjvxFullMasterDevice::test_chain_master(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	return res;
}

jvxErrorType
CjvxSignalProcessingDeviceDeploy::start_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	JVX_LOCK_MUTEX(safeAccessChain);
	res = AYF::CjvxFullMasterDevice::start_chain_master(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	JVX_UNLOCK_MUTEX(safeAccessChain);
	return res;
}

jvxErrorType
CjvxSignalProcessingDeviceDeploy::stop_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	JVX_LOCK_MUTEX(safeAccessChain);
	res = AYF::CjvxFullMasterDevice::stop_chain_master(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	JVX_UNLOCK_MUTEX(safeAccessChain);
	return res;
}

jvxErrorType
CjvxSignalProcessingDeviceDeploy::process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage)
{
	jvxErrorType res = AYF::CjvxFullMasterDevice::process_buffers_icon(mt_mask, idx_stage);
	if (res == JVX_NO_ERROR)
	{
		JVX_PROCESS_BUFFERS_EXTRACT_IDX_INPUT(idx_stage_in, idx_stage, _common_set_icon.theData_in);

		if (_common_set_icon.theData_in->con_data.attached_buffer_single[idx_stage_in])
		{
			jvxLinkDataAttachedChain* ptr = _common_set_icon.theData_in->con_data.attached_buffer_single[idx_stage_in];
			jvxLinkDataAttachedBuffer* ptrBuf = ptr->if_buffer();
			if (ptrBuf)
			{
				ptrBuf->cb_release(ptrBuf->priv, ptrBuf);
			}
			_common_set_icon.theData_in->con_data.attached_buffer_single[idx_stage_in] = NULL;
		}
	}
	return res;
}

JVX_PROPERTIES_FORWARD_C_CALLBACK_EXECUTE_FULL(CjvxSignalProcessingDeviceDeploy, get_interface_ptr)
{
	const jPRG* ptr = castPropRawPointer<const jPRG>(rawPtr, JVX_DATAFORMAT_NONE);
	assert(ptr);
	IjvxSignalProcessingDeploy** fldIf = (IjvxSignalProcessingDeploy**)ptr->raw();
	if (fldIf)
		*fldIf = static_cast<IjvxSignalProcessingDeploy*>(this);

	return JVX_NO_ERROR;
}

JVX_ATTACHED_LINK_DATA_RELEASE_CALLBACK_DEFINE(CjvxSignalProcessingDeviceDeploy, release_lost_frames)
{
	jvxLinkDataAttachedLostFrames* bufLost = reinterpret_cast<jvxLinkDataAttachedLostFrames*>(elm->if_specific(JVX_LINKDATA_ATTACHED_REPORT_UPDATE_NUMBER_LOST_FRAMES));
	assert(bufLost);
	jvxLinkDataAttachedLostFrames_updateComplete(lst_lost, bufLost);
	return JVX_NO_ERROR;
}