#include "jvxNodes/CjvxInputOutputConnector_NVtask.h"
#include "CjvxJson.h"

namespace AYF {

CjvxCommonNVtask::CjvxCommonNVtask(
	jvxSize ctxId, 
	const char* descr, 
	AYF::IjvxConnectorFactory* par,
	AYF::IjvxConnectionMaster* aM,
	AYF::IjvxObject* objRef,
	jvxSize ctxtSubId)
{
	_common_set_comnvtask.detectLoop = false;
	_common_set_comnvtask.object = objRef;
	_common_set_comnvtask.descriptor = descr;
	_common_set_comnvtask.myParent = par;
	_common_set_comnvtask.myRuntimeId = JVX_SIZE_UNSELECTED;
	_common_set_comnvtask.theCommon = NULL;
	_common_set_comnvtask.theMaster = NULL;
	_common_set_comnvtask.conBridge = NULL;
	_common_set_comnvtask.ctxtTypeId = ctxId; 
	_common_set_comnvtask.ctxtId = ctxId;
	_common_set_comnvtask.associatedMaster = aM;
	_common_set_comnvtask.ctxtSubId = ctxtSubId;
}

void
CjvxCommonNVtask::_modify_ctxtid(jvxSize cxtIdArg)
{
	_common_set_comnvtask.ctxtTypeId = cxtIdArg;
}

jvxErrorType
CjvxCommonNVtask::_descriptor_connector(jvxApiString* str)
{
	if (str)
	{
		str->assign(_common_set_comnvtask.descriptor);
	}
	return JVX_NO_ERROR;
}

jvxErrorType
CjvxCommonNVtask::_parent_factory(AYF::IjvxConnectorFactory** my_parent)
{
	if (my_parent)
	{
		*my_parent = _common_set_comnvtask.myParent;
	}
	return JVX_NO_ERROR;
}

jvxErrorType
CjvxCommonNVtask::_associated_connection(AYF::IjvxDataConnectionCommon** ref)
{
	if (ref)
	{
		*ref = _common_set_comnvtask.theCommon;
	}
	return JVX_NO_ERROR;
}

jvxErrorType
CjvxCommonNVtask::_available_to_connect()
{
	if (_common_set_comnvtask.theCommon == nullptr)
	{
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_ALREADY_IN_USE;
}

// ==========================================================

CjvxInputConnectorNVtask::CjvxInputConnectorNVtask()
{
	//std::vector<AYF::IjvxOutputConnector*> ocons;
	_common_set_icon_nvtask.theData_in = NULL;
	_common_nvtask = NULL;
}

jvxErrorType
CjvxInputConnectorNVtask::supports_connector_class_icon(
	jvxDataFormatGroup format_group,
	jvxDataflow data_flow)
{
	if (_common_set_icon_nvtask.caps_in.format_group != JVX_DATAFORMAT_GROUP_NONE)
	{
		if (_common_set_icon_nvtask.caps_in.format_group != format_group)
		{
			return JVX_ERROR_UNSUPPORTED;
		}
	}
	if (_common_set_icon_nvtask.caps_in.data_flow != JVX_DATAFLOW_DONT_CARE)
	{
		if (_common_set_icon_nvtask.caps_in.data_flow != data_flow)
		{
			return JVX_ERROR_UNSUPPORTED;
		}
	}
	return JVX_NO_ERROR;
}

jvxErrorType 
CjvxInputConnectorNVtask::connected_ocon(AYF::IjvxOutputConnector** ocon)
{
	if (ocon)
	{
		*ocon = nullptr;
		if (_common_set_icon_nvtask.theData_in)
		{
			*ocon = _common_set_icon_nvtask.theData_in->con_link.connect_from;
		}
	}
	return JVX_NO_ERROR;
}

AYF::IjvxInputConnector* 
CjvxInputConnectorNVtask::reference_icon()
{
	return this;
}

AYF::IjvxInputConnectorMulti* 
CjvxInputConnectorNVtask::request_references_icon(jvxHandle** ctx)
{
	return this;
}

jvxErrorType
CjvxInputConnectorNVtask::return_references_icon(AYF::IjvxInputConnectorMulti* ptr, jvxHandle* ctx)
{
	return JVX_NO_ERROR;
}

jvxSize 
CjvxInputConnectorNVtask::number_connected_icon(jvxConnectorSelectType sel, jvxHandle* ctxt)
{
	jvxSize nn = 1;
	switch (sel)
	{

	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		this->associated_connection_icon(&refDat);
		if (!refDat)
		{
			nn = 0;
		}
	}
	break;
	default:
		break;
	}
	return nn;
}

AYF::IjvxInputConnector* 
CjvxInputConnectorNVtask::reference_connected_icon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctxt)
{
	jvxSize nn = 0;
	AYF::IjvxInputConnector* retPtr = nullptr;
	switch (sel)
	{
	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTABLE:
		if (idx == 0)
			retPtr = this;
		break;

	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		this->associated_connection_icon(&refDat);
		if (refDat)
		{
			if (idx == 0)
			{
				retPtr = this;
				break;
			}
			idx++;
		}
	}
	break;
	}
	return retPtr;
}

jvxErrorType 
CjvxInputConnectorNVtask::return_connected_icon(AYF::IjvxInputConnector* icon, jvxConnectorSelectType sel, jvxHandle* ctxt)
{
	jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;
	if(icon == static_cast<AYF::IjvxInputConnector*>(this))
		res = JVX_NO_ERROR;
	return res;
}



jvxErrorType
CjvxInputConnectorNVtask::request_trigger_otcon(AYF::IjvxTriggerOutputConnector** otcon)
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType
CjvxInputConnectorNVtask::return_trigger_otcon(AYF::IjvxTriggerOutputConnector* otcon)
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType
CjvxInputConnectorNVtask::read_connect_parameters_icon(jvxConnectionParams* str)
{
	
	if (str)
	{
		jvx_neutralDataLinkDescriptor_params(*str);
		if (_common_set_icon_nvtask.theData_in)
		{
			*str = _common_set_icon_nvtask.theData_in->con_params;
		}
	}
	return JVX_NO_ERROR;
}

// ==========================================================

CjvxOutputConnectorNVtask::CjvxOutputConnectorNVtask()
{
	_common_nvtask = NULL;
}

jvxErrorType 
CjvxOutputConnectorNVtask::supports_connector_class_ocon(
	jvxDataFormatGroup format_group,
	jvxDataflow data_flow)
{
	if (_common_set_ocon_nvtask.caps_out.format_group != JVX_DATAFORMAT_GROUP_NONE)
	{
		if (_common_set_ocon_nvtask.caps_out.format_group != format_group)
		{
			return JVX_ERROR_UNSUPPORTED;
		}
	}
	if (_common_set_ocon_nvtask.caps_out.data_flow != JVX_DATAFLOW_DONT_CARE)
	{
		if (_common_set_ocon_nvtask.caps_out.data_flow != data_flow)
		{
			return JVX_ERROR_UNSUPPORTED;
		}
	}
	return JVX_NO_ERROR;
}

jvxErrorType 
CjvxOutputConnectorNVtask::connected_icon(AYF::IjvxInputConnector** icon)
{
	if (icon)
	{
		*icon = _common_set_ocon_nvtask.theData_out.con_link.connect_to;
	}
	return JVX_NO_ERROR;
}

AYF::IjvxOutputConnector* 
CjvxOutputConnectorNVtask::reference_ocon()
{
	return this;
}

AYF::IjvxOutputConnectorMulti*
CjvxOutputConnectorNVtask::request_references_ocon(jvxHandle** ctxt)
{
	return static_cast<AYF::IjvxOutputConnectorMulti*>(this);
}

jvxErrorType
CjvxOutputConnectorNVtask::return_references_ocon(AYF::IjvxOutputConnectorMulti* ocon, jvxHandle* ctxt)
{
	if (ocon == static_cast<AYF::IjvxOutputConnectorMulti*>(this))
	{
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_ELEMENT_NOT_FOUND;
}

jvxErrorType
CjvxOutputConnectorNVtask::_connect_connect_ocon(const jvxChainConnectArguments& args JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to == NULL)
	{
		if (_common_nvtask->_common_set_comnvtask.conBridge)
		{
			_common_nvtask->_common_set_comnvtask.conBridge->reference_connect_to(&_common_set_ocon_nvtask.theData_out.con_link.connect_to);
			assert(_common_set_ocon_nvtask.theData_out.con_link.connect_to);

			_common_set_ocon_nvtask.theData_out.con_link.uIdConn = args.uIdConnection;
			_common_set_ocon_nvtask.theData_out.con_link.master = args.theMaster;
			_common_set_ocon_nvtask.theData_out.con_link.connect_from = this;
			res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->connect_connect_icon(&_common_set_ocon_nvtask.theData_out JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
			if (res != JVX_NO_ERROR)
			{
				_common_nvtask->_common_set_comnvtask.conBridge->return_reference_connect_to(_common_set_ocon_nvtask.theData_out.con_link.connect_to);
				jvx_terminateDataLinkDescriptor(&_common_set_ocon_nvtask.theData_out);
			}
		}
	}
	else
	{
		std::string txt = "This output connector is not connected to a connection bridge.";
		JVX_CONNECTION_FEEDBACK_SET_ERROR_STRING(fdb, txt.c_str(), JVX_ERROR_NOT_READY);
		res = JVX_ERROR_NOT_READY;
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_disconnect_connect_ocon(const jvxChainConnectArguments& args JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		// Identify the connector from which we connected
		assert(_common_nvtask->_common_set_comnvtask.conBridge);

		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->disconnect_connect_icon(
			&_common_set_ocon_nvtask.theData_out JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

		_common_nvtask->_common_set_comnvtask.conBridge->return_reference_connect_to(_common_set_ocon_nvtask.theData_out.con_link.connect_to);
		jvx_terminateDataLinkDescriptor(&_common_set_ocon_nvtask.theData_out);
	}
	else
	{
		// No connection established before
	}
	return res;
}

// =================================================================================

jvxErrorType
CjvxOutputConnectorNVtask::_prepare_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->prepare_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_postprocess_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_start_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->start_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_stop_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->stop_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_process_start_ocon(jvxSize pipeline_offset, jvxSize* idx_stage, jvxSize tobeAccessedByStage,
	callback_process_start_in_lock clbk,
	jvxHandle* priv_ptr)
{
	jvxErrorType res = JVX_NO_ERROR;

	// Propagate to next object
	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->process_start_icon(pipeline_offset, idx_stage, tobeAccessedByStage, clbk, priv_ptr);
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_process_stop_ocon(jvxSize idx_stage, jvxBool shift_fwd,
	jvxSize tobeAccessedByStage,
	callback_process_stop_in_lock clbk,
	jvxHandle* priv_ptr)
{
	jvxErrorType res = JVX_NO_ERROR;

	// Propagate to next object
	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->process_stop_icon(
			idx_stage, shift_fwd,
			tobeAccessedByStage,
			clbk, priv_ptr);
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_process_buffers_ocon(
	jvxSize mt_mask,
	jvxSize idx_stage)
{
	jvxErrorType res = JVX_NO_ERROR;

	// Propagate to next object
	if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->process_buffers_icon(
			mt_mask,
			idx_stage);
	}

	return res;
}

jvxErrorType
CjvxOutputConnectorNVtask::_transfer_forward_ocon(jvxLinkDataTransferType tp, 
	jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	std::string locTxt;
	jvxApiString* str = (jvxApiString*)data;
	CjvxJsonElementList* jsonLst = (CjvxJsonElementList*)data;
	CjvxJsonElement jsonElm;
	switch (tp)
	{
	case JVX_LINKDATA_TRANSFER_COLLECT_LINK_STRING:

		locTxt = str->std_str();
		locTxt += "object output connector " + JVX_DISPLAY_CONNECTOR(this);

		if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
		{
			locTxt += JVX_TEXT_NEW_SEGMENT_CHAR_START;
			locTxt += "-<ext>->";
			locTxt += JVX_TEXT_NEW_SEGMENT_CHAR_START;
			str->assign(locTxt);

			res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->transfer_forward_icon(tp,
				data JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

			locTxt = str->std_str();
			locTxt += JVX_TEXT_NEW_SEGMENT_CHAR_STOP;
			locTxt += "<-<txe>-";
			locTxt += JVX_TEXT_NEW_SEGMENT_CHAR_STOP;
			str->assign(locTxt);
			return res;
		}
		locTxt += "-<not_connected>";
		str->assign(locTxt);
		break;
	case JVX_LINKDATA_TRANSFER_COLLECT_LINK_JSON:

		jsonElm.makeAssignmentString("ocon", JVX_DISPLAY_CONNECTOR(this));
		jsonLst->addConsumeElement(jsonElm);

		if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
		{
			CjvxJsonElementList jsonLstRet;
			res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->transfer_forward_icon(tp,
				&jsonLstRet JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

			if (res == JVX_NO_ERROR)
			{
				jsonElm.makeSection("connects_to", jsonLstRet);
			}
			else
			{
				jsonElm.makeAssignmentString("connects_error", jvxErrorType_txt(res));
			}
			jsonLst->addConsumeElement(jsonElm);
		}
		break;
	default:
		if (_common_set_ocon_nvtask.theData_out.con_link.connect_to)
		{
			res = _common_set_ocon_nvtask.theData_out.con_link.connect_to->transfer_forward_icon(tp,
				data JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		}
		break;
	}

	return res;
}

jvxErrorType 
CjvxOutputConnectorNVtask::request_trigger_itcon(AYF::IjvxTriggerInputConnector** itcon)
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxOutputConnectorNVtask::return_trigger_itcon(AYF::IjvxTriggerInputConnector* itcon)
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxOutputConnectorNVtask::read_connect_parameters_ocon(jvxConnectionParams* str) 
{	
	if (str)
	{
		jvx_neutralDataLinkDescriptor_params(*str);
		*str = _common_set_ocon_nvtask.theData_out.con_params;
	}
	return JVX_NO_ERROR;
}



jvxSize
CjvxOutputConnectorNVtask::number_connected_ocon(jvxConnectorSelectType sel, jvxHandle* ctxt)
{
	jvxSize nn = 1;
	switch (sel)
	{
	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		this->associated_connection_ocon(&refDat);
		if (!refDat)
		{
			nn = 0;
		}
	}
	break;
	default: 
		break;
	}
	return nn;
}

AYF::IjvxOutputConnector*
CjvxOutputConnectorNVtask::reference_connected_ocon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctxt)
{
	jvxSize nn = 0;
	AYF::IjvxOutputConnector* retPtr = nullptr;
	switch (sel)
	{
	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTABLE:
		if (idx == 0)
			retPtr = this;
		break;

	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		this->associated_connection_ocon(&refDat);
		if (refDat)
		{
			if (idx == 0)
			{
				retPtr = this;
				break;
			}
			idx++;
		}
	}
	break;
	}
	return retPtr;
}

jvxErrorType
CjvxOutputConnectorNVtask::return_connected_ocon(AYF::IjvxOutputConnector* icon, jvxConnectorSelectType sel, jvxHandle* ctxt)
{
	jvxErrorType res = JVX_ERROR_ELEMENT_NOT_FOUND;
	if (icon == static_cast<AYF::IjvxOutputConnector*>(this))
		res = JVX_NO_ERROR;
	return res;
}

} // namespace AYF



