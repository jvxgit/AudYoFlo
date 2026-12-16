#include "jvx.h"
#include "common/CjvxSingleInputConnector.h"


namespace AYF {

jvxErrorType
CjvxSingleInputTriggerConnector::trigger(jvxTriggerConnectorPurpose purp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	switch (purp)
	{
	case jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_BACKWARD_:
		// not in use!!
		break;
	default:
		res = JVX_ERROR_UNSUPPORTED;
	}
	return res;
}

jvxErrorType
CjvxSingleInputTriggerConnector::latest_result_data()
{
	if (bwdRef)
	{
		jvxErrorType res = JVX_NO_ERROR;
		if (bwdRef->linkageIoActive)
		{
			res = bwdRef->resLatestGetData;
			bwdRef->resLatestGetData = JVX_ERROR_UNKNOWN;
		}
		return res;
	}
	return JVX_ERROR_UNKNOWN;
}

// =====================================================================================

CjvxSingleInputConnector::CjvxSingleInputConnector(jvxBool withTriggerConnectorArg):
	CjvxConnector<CjvxInputConnectorLink, CjvxSingleInputTriggerConnector>(withTriggerConnectorArg)
{
	if (withTriggerConnector)
	{
		JVX_SAFE_ALLOCATE_OBJECT(trig_con, CjvxSingleInputTriggerConnector);
		trig_con->bwdRef = this;
	}
}

CjvxSingleInputConnector::~CjvxSingleInputConnector()
{
	assert(_common_set_icon.conn_in == nullptr);
	assert(_common_set_icon.theCommon_to == nullptr);	
	if (withTriggerConnector)
	{
		JVX_SAFE_DELETE_OBJECT(trig_con);
	}
}

jvxErrorType 
CjvxSingleInputConnector::activate(AYF::IjvxObject* theObj, 
	AYF::IjvxConnectorFactory* conFac, const std::string& nm,
	CjvxSingleConnector_report<CjvxSingleInputConnector>* reportArg,
	jvxSize conIdArg)
{
	jvxErrorType res = JVX_NO_ERROR;
	res = CjvxInputOutputConnectorCore::activate(theObj, conFac, nullptr, nm);
	assert(res == JVX_NO_ERROR);

	res = CjvxInputConnectorCore::activate(this, this);
	assert(res == JVX_NO_ERROR);

	this->report = reportArg;
	conId = conIdArg;
	return res;
}

jvxErrorType
CjvxSingleInputConnector::deactivate()
{
	jvxErrorType res = JVX_NO_ERROR;
	res = CjvxInputOutputConnectorCore::deactivate();
	assert(res == JVX_NO_ERROR);

	res = CjvxInputConnectorCore::deactivate();
	assert(res == JVX_NO_ERROR);

	return res;
}

jvxErrorType
CjvxSingleInputConnector::connect_connect_icon(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	_connect_connect_icon(theData, false JVX_CONNECTION_FEEDBACK_CALL_A(fdb));	

	// If we have set a trigger forward, follow it but ONLY with the link data type for linkage!!
	if (
		trig_con && 
		trig_con->linked_ref)
	{
		jvxChainConnectArguments args;
		args.theMaster = theData->con_link.master;
		args.uIdConnection = theData->con_link.uIdConn;		
		res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_CONNECT, &args JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	}

	if (this->request_real_master)
	{
		if (_common_set_icon.theData_in->con_link.connect_from)
		{
			_common_set_icon.theData_in->con_link.connect_from->transfer_backward_ocon(jvxLinkDataTransferType::JVX_LINKDATA_TRANSFER_REQUEST_REAL_MASTER, &cpIdRealMaster  JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		}
		if (report)
		{
			report->report_real_master_connect(this);
		}
	}
	return res;
};

jvxErrorType
CjvxSingleInputConnector::disconnect_connect_icon(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;

	if (this->request_real_master)
	{
		if (report)
		{
			report->report_real_master_disconnect(this);
		}
		cpIdRealMaster.reset();
	};

	// If we have set a trigger forward, follow it but ONLY with the link data type for linkage!!
	if (
		trig_con &&
		trig_con->linked_ref)
	{
		jvxChainConnectArguments args;
		args.theMaster = theData->con_link.master;
		args.uIdConnection = theData->con_link.uIdConn;
		res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_DISCONNECT, &args JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	}

	_disconnect_connect_icon(theData, false JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

	return res;
}

// ================================================================================================

jvxErrorType 
CjvxSingleInputConnector::number_next(jvxSize* num) 
{
	*num = 0;
	if (trig_con)
	{
		*num = 1;
	}
	return JVX_NO_ERROR;
}

jvxErrorType 
CjvxSingleInputConnector::reference_next_handle(jvxSize idx, AYF::IjvxConnectionIterator** onReturn, jvxApiString* nmOcon, jvxApiString* nmIcon)
{
	*onReturn = nullptr;
	if (
		trig_con &&
		trig_con->linked_ref)
	{
		CjvxIteratorOconIcon onReturnPtr;
		onReturnPtr.idx = idx;
		onReturnPtr.nmIcon = nmIcon;
		onReturnPtr.nmOcon = nmOcon;
		onReturnPtr.onReturn = onReturn;
		trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_ITERATOR_NEXT_HANDLE_ICON_OCON, &onReturnPtr JVX_CONNECTION_FEEDBACK_CALL_A_NULL);
	}
	return JVX_NO_ERROR;
}

/*
jvxErrorType
CjvxSingleInputConnector::reference_next_ocon_name(jvxSize idx, jvxApiString* onReturn)
{
	*onReturn = nullptr;
	if (
		trig_con &&
		trig_con->linked_ref)
	{
		trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_ITERATOR_NEXT_OCON_NAME, onReturn JVX_CONNECTION_FEEDBACK_CALL_A_NULL);
	}
	return JVX_NO_ERROR;
}
*/

jvxErrorType
CjvxSingleInputConnector::reference_component(AYF::IjvxObject** ptrObjRet, jvxApiString* linkName)
{
	return _reference_component(ptrObjRet, linkName);
}

jvxErrorType
CjvxSingleInputConnector::return_reference_component(AYF::IjvxObject*ptrObjRet)
{
	return _return_reference_component(ptrObjRet);
}

jvxErrorType 
CjvxSingleInputConnector::updateFixedProcessingArgs(const jvxLinkDataDescriptor_con_params& params, jvxBool acceptSmallerNumberChannels)
{
	// We only accept ONE setting!!
	neg_input._update_parameters_fixed(params.number_channels,
		params.buffersize, params.rate,
		params.format, params.format_group,
		JVX_DATAFLOW_PUSH_ON_PULL, nullptr);
	channelWidthMax = params.number_channels;
	if (acceptSmallerNumberChannels)
	{
		neg_input.preferred.number_channels.min = 0;
	}
	return JVX_NO_ERROR;
}

jvxErrorType
CjvxSingleInputConnector::test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	if (_common_set_icon.theData_in->con_params.format_group != JVX_DATAFORMAT_GROUP_TRIGGER_ONLY)
	{
		if (report)
		{
			report->report_test_connector(this  JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
			jvxSize chanMax = chanSetting.channel_num;
			if (JVX_CHECK_SIZE_SELECTED(chanMax))
			{
				chanMax = JVX_MIN(chanMax, channelWidthMax - chanSetting.idxOffset);
				neg_input.preferred.number_channels.max = chanMax;
			}
		}

		res = neg_input._negotiate_connect_icon(_common_set_icon.theData_in, nullptr, "none" JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	}
	if (res == JVX_NO_ERROR)
	{
		// Yes, we forward but this will end up in test_connect_forward where nothing really happens
		res = _test_connect_icon(true JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

		if (trig_con &&
			trig_con->linked_ref)
		{
			res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_TEST, nullptr JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		}		
	}
	return res;
}

// ===============================================================================================

jvxErrorType
CjvxSingleInputConnector::prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = _prepare_connect_icon(true JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	if (res == JVX_NO_ERROR)
	{
		// Set the minimum number of buffers and clear the relevant flags to disable all zerocopy processing
		jvx_constrainIconOnPrepare(_common_set_icon.theData_in, true);

		res = jvx_allocate_pipeline_and_buffers_prepare_to(_common_set_icon.theData_in
#ifdef JVX_GLOBAL_BUFFERING_VERBOSE
			, _common_set_ldslave.descriptor.c_str()
#endif
		);

		if (trig_con &&
			trig_con->linked_ref)
		{
			res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_PREPARE, nullptr JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		}
	}
	return res;
}

jvxErrorType
CjvxSingleInputConnector::postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	if (res == JVX_NO_ERROR)
	{
		if (trig_con &&
			trig_con->linked_ref)
		{
			res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_POSTPROCESS, nullptr JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		}
		_postprocess_connect_icon(true JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		res = jvx_deallocate_pipeline_and_buffers_postprocess_to(_common_set_icon.theData_in);
	}
	return res;
}

// ===============================================================================================

jvxErrorType
CjvxSingleInputConnector::start_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	// Request a unique pipeline id
	if (report)
	{
		report->request_unique_id_start(this, &_common_set_io_common_ptr->_common_set_io_common.myRuntimeId);
	}
	
	jvxErrorType res = _start_connect_icon(true, _common_set_io_common_ptr->_common_set_io_common.myRuntimeId JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	if (res == JVX_NO_ERROR)
	{
		if (report)
		{
			report->report_started_connector(this);
		}
	}

	if (trig_con &&
		trig_con->linked_ref)
	{
		res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_START, nullptr JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	}
	resLatestGetData = JVX_ERROR_UNKNOWN;
	return res;
}

jvxErrorType 
CjvxSingleInputConnector::stop_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = JVX_NO_ERROR;
	if (res == JVX_NO_ERROR)
	{
		resLatestGetData = JVX_ERROR_UNKNOWN;

		if (trig_con &&
			trig_con->linked_ref)
		{
			res = trig_con->linked_ref->trigger(jvxTriggerConnectorPurpose::JVX_CONNECTOR_TRIGGER_STOP, nullptr JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		}

		res = _stop_connect_icon(true, &_common_set_io_common_ptr->_common_set_io_common.myRuntimeId JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

		if (report)
		{
			report->report_stopped_connector(this);
			report->release_unique_id_stop(this, _common_set_io_common_ptr->_common_set_io_common.myRuntimeId);
		}
	}
	return res;
}

jvxErrorType 
CjvxSingleInputConnector::trigger_get_data()
{
	jvxErrorType res = JVX_ERROR_NOT_READY;
	if (_common_set_icon.theData_in)
	{
		if (_common_set_icon.theData_in->con_link.connect_from)
		{
			res = _common_set_icon.theData_in->con_link.connect_from->transfer_backward_ocon(JVX_LINKDATA_TRANSFER_REQUEST_DATA, nullptr JVX_CONNECTION_FEEDBACK_CALL_A_NULL);
		}
	}
	return res;
}

jvxErrorType 
CjvxSingleInputConnector::process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage)
{
	jvxHandle** buffers_in = nullptr; 
	jvxSize idx_stage_local = idx_stage;
	
	if (report)
	{
		// Some devices may not have any input. Those are "trigger only" devices with no valid processing parameters!!
		if (_common_set_icon.theData_in->con_params.format_group != JVX_DATAFORMAT_GROUP_TRIGGER_ONLY)
		{
			report->report_process_buffers(this, *_common_set_icon.theData_in, idx_stage);
		}
	}

	// Forward chaining, will end up immediately in _process_buffers_icon anyway
	return _process_buffers_icon(mt_mask, idx_stage);
}

jvxErrorType 
CjvxSingleInputConnector::request_trigger_otcon(AYF::IjvxTriggerOutputConnector** otcon) 
{
	if (trig_con)
	{
		*otcon = trig_con;
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxSingleInputConnector::return_trigger_otcon(AYF::IjvxTriggerOutputConnector* otcon) 
{
	if (trig_con)
	{
		if (otcon == trig_con)
		{
			return JVX_NO_ERROR;
		}
		return JVX_ERROR_ELEMENT_NOT_FOUND;
	}
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxSingleInputConnector::available_to_connect_icon()
{
	if (allowSingleConnect)
	{
		if (_common_set_icon.theCommon_to == NULL)
		{
			return JVX_NO_ERROR;
		}
		return JVX_ERROR_ALREADY_IN_USE;
	}
	return JVX_ERROR_UNSUPPORTED;
}

void 
CjvxSingleInputConnector::setLatestResultGetData(jvxErrorType resLatestGetDataArg)
{
	resLatestGetData = resLatestGetDataArg;
}

jvxErrorType 
CjvxSingleInputConnector::transfer_forward_icon(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) 
{
	jvxErrorType res = JVX_ERROR_UNSUPPORTED;

	res = _transfer(tp, data JVX_CONNECTION_FEEDBACK_CALL_A(fdb));

	if (report_trans)
	{
		return report_trans->report_transfer_connector(this, tp, data JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
	}

	return res;
};

jvxErrorType
CjvxSingleInputConnector::read_connect_parameters_icon(jvxConnectionParams* str)
{
	if (str)
	{
		jvx_neutralDataLinkDescriptor_params(*str);
		if (_common_set_icon.theData_in)
		{
			*str = _common_set_icon.theData_in->con_params;
		}
	}
	return JVX_NO_ERROR;
}

// ===============================================================================================
// ===============================================================================================

jvxErrorType 
CjvxSingleInputConnectorMulti::available_to_connect_icon() 
{
	if (numConnectorsInUse < acceptNumberConnectors)
	{
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_ALREADY_IN_USE;
}

jvxErrorType 
CjvxSingleInputConnectorMulti::select_connect_icon(AYF::IjvxConnectorBridge* obj, AYF::IjvxConnectionMaster* master,
	AYF::IjvxDataConnectionCommon* ass_connection_common, AYF::IjvxInputConnector** replace_connector) 
{
	CjvxSingleInputConnector* newConnector = nullptr;
	if (numConnectorsInUse < acceptNumberConnectors)
	{
		JVX_SAFE_ALLOCATE_OBJECT(newConnector, CjvxSingleInputConnector(withTriggerConnector));

		jvx::helper::random_id_init(JVX_RAND_INIT_TOKEN);
		char out[5];
		jvx::helper::generate_random_id(out, 5);
		newConnector->setUToken((const char*)out);

		newConnector->select_connect_icon(obj, master, ass_connection_common, replace_connector);
		newConnector->activate(_common_set_io_common_ptr->_common_set_io_common.object,
			_common_set_io_common_ptr->_common_set_io_common.myParent,
			_common_set_io_common_ptr->_common_set_io_common.descriptor,
			report, allocatedConnectors.size());
	}
	else 
	{
		return JVX_ERROR_ALREADY_IN_USE;
	}

	if (newConnector)
	{
		*replace_connector = newConnector;
		allocatedConnectors[*replace_connector] = newConnector;

		if (report)
		{
			report->report_selected_connector(newConnector);
		}
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_ELEMENT_NOT_FOUND;
}

jvxErrorType
CjvxSingleInputConnectorMulti::unselect_connect_icon(AYF::IjvxConnectorBridge* obj,
	AYF::IjvxInputConnector* replace_connector) 
{
	jvxErrorType res = JVX_NO_ERROR;
	CjvxSingleInputConnector* remConnector = nullptr;

	auto elm = allocatedConnectors.find(replace_connector);
	if (elm != allocatedConnectors.end())
	{
		if (report)
		{
			report->report_unselected_connector(elm->second);
		}

		assert(replace_connector != static_cast<AYF::IjvxInputConnector*>(this));

		elm->second->deactivate();

		// If it is one of the additional connectors, unselect and delete
		res = elm->second->unselect_connect_icon(obj, replace_connector);
		JVX_SAFE_DELETE_OBJ(elm->second);	

		allocatedConnectors.erase(elm);
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_ELEMENT_NOT_FOUND;
}

AYF::IjvxInputConnectorMulti* 
CjvxSingleInputConnectorMulti::request_references_icon(jvxHandle** ctx)
{
	return static_cast<AYF::IjvxInputConnectorMulti*>(this);
}

jvxErrorType 
CjvxSingleInputConnectorMulti::return_references_icon(AYF::IjvxInputConnectorMulti* ptr, jvxHandle* ctx)
{
	if (ptr == static_cast<AYF::IjvxInputConnectorMulti*>(this))
	{
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_ELEMENT_NOT_FOUND;
}

jvxSize
CjvxSingleInputConnectorMulti::number_connected_icon(jvxConnectorSelectType sel, jvxHandle* ctx)
{
	jvxSize num = 0;
	switch (sel)
	{
	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTABLE:
		return CjvxConnectorMulti< AYF::IjvxInputConnector, CjvxSingleInputConnector>::number_connected_icon(sel, ctx);
		break;		 
	}
	for (auto& elm : allocatedConnectors)
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		elm.second->associated_connection_icon(&refDat);
		if (refDat)
		{
			num++;
		}
	}
	return num;
}

AYF::IjvxInputConnector* 
CjvxSingleInputConnectorMulti::reference_connected_icon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctx)
{
	AYF::IjvxInputConnector* retVal = nullptr;
	jvxSize num = 0;
	switch (sel)
	{
	case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTABLE:
		return CjvxConnectorMulti< AYF::IjvxInputConnector, CjvxSingleInputConnector>::reference_connected_icon(idx, sel, ctx);
		break;
	}
	for (auto& elm : allocatedConnectors)
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		elm.second->associated_connection_icon(&refDat);
		if (refDat)
		{
			if (idx == num)
			{
				retVal = elm.first;
				break;
			}
			num++;
		}
	}
	return retVal;
}

jvxErrorType 
CjvxSingleInputConnectorMulti::return_connected_icon(AYF::IjvxInputConnector* icon, jvxConnectorSelectType sel, jvxHandle* ctx)
{
	for (auto& elm : allocatedConnectors)
	{
		AYF::IjvxDataConnectionCommon* refDat = nullptr;
		elm.second->associated_connection_icon(&refDat);
		if (refDat)
		{
			if (elm.first == icon)
			{
				return JVX_NO_ERROR;
			}
		}
	}
	return CjvxConnectorMulti< AYF::IjvxInputConnector, CjvxSingleInputConnector>::return_connected_icon(icon, sel, ctx);
}

} // namespace AYF