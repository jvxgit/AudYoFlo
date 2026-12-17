#ifndef __CJVXDATACHAININTERCEPTOR_H__
#define __CJVXDATACHAININTERCEPTOR_H__

#include "common/CjvxInputOutputConnector.h"

namespace AYF {

typedef enum
{
	JVX_PROCESS_MARK_INOUT_CONNECTOR,
	JVX_PROCESS_MARK_ENTER_CONNECTOR,
	JVX_PROCESS_MARK_LEAVE_CONNECTOR
} jvxDataChainConnectorTag;

class CjvxDataChainInterceptor:	
	public AYF::IjvxInputConnector, public AYF::IjvxOutputConnector, public AYF::IjvxInputConnectorMulti, public AYF::IjvxOutputConnectorMulti
{
protected:

	AYF::IjvxDataChainInterceptorReport* myReport = nullptr;
	AYF::IjvxConnectorFactory* myParent = nullptr;
	
	AYF::IjvxToolsHost* toolsHost = nullptr;
	AYF::IjvxUniqueId* uniqueId = nullptr;

	AYF::IjvxConnectorBridge* conn_in = nullptr;
	AYF::IjvxConnectorBridge* conn_out = nullptr;

	AYF::IjvxInputConnector* icon = nullptr;
	AYF::IjvxOutputConnector* ocon = nullptr;

	jvxLinkDataDescriptor* theData_out = nullptr;
	jvxLinkDataDescriptor* theData_in = nullptr;

	AYF::IjvxConnectionMaster* theMaster_in = nullptr;
	AYF::IjvxConnectionMaster* theMaster_out = nullptr;

	AYF::IjvxDataConnectionCommon* theCommon_in = nullptr;
	AYF::IjvxDataConnectionCommon* theCommon_out = nullptr;

	std::string nm_process;
	std::string nm_bridge;
	jvxSize id_interceptor;

	std::string nm_ic;

	std::string nm_connect_to;

	jvxBool isBridgeIn;
	jvxBool isBridgeOut;
	jvxBool isProcess;

	AYF::IjvxObject* objParent = nullptr;

	jvxBool dedicatedThread;
	jvxBool boostThread;
	jvxDataChainConnectorTag my_tag;
	jvxSize idx_pipe_stage;

public:
	CjvxDataChainInterceptor(
		AYF::IjvxConnectorFactory* myParentRef, AYF::IjvxObject* objPar, 
		const std::string& name_connection, const std::string& name_bridge,
		jvxSize cnt_interceptor,
		AYF::IjvxDataChainInterceptorReport* repRef, jvxBool dedicatedThread = false, 
		jvxBool boostThread = false);

	~CjvxDataChainInterceptor();

	virtual jvxErrorType JVX_CALLINGCONVENTION supports_connector_class_icon(jvxDataFormatGroup format_group,
		jvxDataflow data_flow) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION supports_connector_class_ocon(jvxDataFormatGroup format_group,
		jvxDataflow data_flow) override;

	jvxErrorType check_master_common();
	jvxErrorType description_interceptor(jvxApiString* str);
	void set_tools_host(AYF::IjvxToolsHost* toolshost);
	void tag(jvxDataChainConnectorTag tagParam);

	void updateName(const char*  newNm);

	virtual AYF::IjvxInputConnector* reference_icon() override
	{
		return this;
	}

	virtual AYF::IjvxInputConnectorMulti* request_references_icon(jvxHandle** ctx) override
	{
		return this;
	}

	virtual jvxErrorType return_references_icon(AYF::IjvxInputConnectorMulti* ptr, jvxHandle* ctx) override
	{
		return JVX_NO_ERROR;
	}

	virtual AYF::IjvxOutputConnector* reference_ocon() override
	{
		return this;
	}

	virtual AYF::IjvxOutputConnectorMulti* request_references_ocon(jvxHandle** ctxt) override
	{
		return static_cast<AYF::IjvxOutputConnectorMulti*>(this);
	}

	virtual jvxErrorType return_references_ocon(AYF::IjvxOutputConnectorMulti* ocon, jvxHandle* ctxt) override
	{
		if (ocon == static_cast<AYF::IjvxOutputConnectorMulti*>(this))
		{
			return JVX_NO_ERROR;
		}
		return JVX_ERROR_ELEMENT_NOT_FOUND;
	}

	// =================================================================================
	virtual jvxSize number_connected_icon(jvxConnectorSelectType sel, jvxHandle* ctxt) override
	{
		jvxSize nn = 1;
		switch (sel)
		{
		case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
		{
			AYF::IjvxDataConnectionCommon* refDataConn = nullptr;
			this->associated_connection_icon(&refDataConn);
			if (!refDataConn)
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

	virtual AYF::IjvxInputConnector* reference_connected_icon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctxt) override
	{
		AYF::IjvxInputConnector* retPtr = this;
		if (idx == 0)
		{
			switch (sel)
			{
			case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
			{
				AYF::IjvxDataConnectionCommon* refDataConn = nullptr;
				this->associated_connection_icon(&refDataConn);
				if (!refDataConn)
				{
					retPtr = nullptr;
				}
				break;
			}

			default:
				break;
			}
		}
		return retPtr;
	}

	virtual jvxErrorType return_connected_icon(AYF::IjvxInputConnector* icon, jvxConnectorSelectType sel, jvxHandle* ctxt) override
	{
		if (icon == static_cast<AYF::IjvxInputConnector*>(this))
			return JVX_NO_ERROR;
		return JVX_ERROR_ELEMENT_NOT_FOUND;
	}

	// =================================================================================
	virtual jvxSize number_connected_ocon(jvxConnectorSelectType sel, jvxHandle* ctxt) override
	{
		jvxSize nn = 1;
		switch (sel)
		{
		case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
		{
			AYF::IjvxDataConnectionCommon* refDataConn = nullptr;
			this->associated_connection_icon(&refDataConn);
			if (!refDataConn)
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

	virtual AYF::IjvxOutputConnector* reference_connected_ocon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctxt) override
	{
		AYF::IjvxOutputConnector* retPtr = this;
		if (idx == 0)
		{
			switch (sel)
			{
			case jvxConnectorSelectType::JVX_CONNECTOR_SELECT_CONNECTED:
			{
				AYF::IjvxDataConnectionCommon* refDataConn = nullptr;
				this->associated_connection_icon(&refDataConn);
				if (!refDataConn)
				{
					retPtr = nullptr;
				}
				break;
			}

			default:
				break;
			}
		}
		return retPtr;
	}

	virtual jvxErrorType return_connected_ocon(AYF::IjvxOutputConnector* ocon, jvxConnectorSelectType sel, jvxHandle* ctxt) override
	{
		if (ocon == static_cast<AYF::IjvxOutputConnector*>(this))
			return JVX_NO_ERROR;
		return JVX_ERROR_ELEMENT_NOT_FOUND;
	}
	// =========================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION descriptor_connector(jvxApiString* str) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION parent_factory(AYF::IjvxConnectorFactory** my_parent) override;
	
	// =============================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION associated_connection_icon(AYF::IjvxDataConnectionCommon** ref) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION available_to_connect_icon() override;

	virtual jvxErrorType JVX_CALLINGCONVENTION select_connect_icon(AYF::IjvxConnectorBridge* obj, AYF::IjvxConnectionMaster* master, 
		AYF::IjvxDataConnectionCommon* ass_connection_common,
		AYF::IjvxInputConnector** replace_connector) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION unselect_connect_icon(AYF::IjvxConnectorBridge* obj,
		AYF::IjvxInputConnector* replace_connector) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION connect_connect_icon(jvxLinkDataDescriptor* theData 
		JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION disconnect_connect_icon(jvxLinkDataDescriptor* theData 
		JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(var)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION start_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION process_start_icon(
		jvxSize pipeline_offset = 0, 
		jvxSize* idx_stage = NULL,
		jvxSize tobeAccessedByStage = 0,
		callback_process_start_in_lock clbk = NULL,
		jvxHandle* priv_ptr = NULL) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION process_stop_icon(jvxSize idx_stage, 
		jvxBool shift_fwd, 
		jvxSize tobeAccessedByStage = 0,
		callback_process_stop_in_lock clbk = NULL, 
		jvxHandle* priv_ptr = NULL) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION stop_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION transfer_backward_icon(jvxLinkDataTransferType tp, jvxHandle* 
		JVX_CONNECTION_FEEDBACK_TYPE_A(var)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION transfer_forward_icon(jvxLinkDataTransferType tp, jvxHandle*
		JVX_CONNECTION_FEEDBACK_TYPE_A(var)) override;

	jvxErrorType read_connect_parameters_icon(jvxConnectionParams* str) override;

	// ====================================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION associated_connection_ocon(AYF::IjvxDataConnectionCommon** ref) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION available_to_connect_ocon() override;

	virtual jvxErrorType JVX_CALLINGCONVENTION select_connect_ocon(AYF::IjvxConnectorBridge* obj, AYF::IjvxConnectionMaster* master, 
		AYF::IjvxDataConnectionCommon* ass_connection_common,
		AYF::IjvxOutputConnector** replace_connector) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION unselect_connect_ocon(AYF::IjvxConnectorBridge* obj,
		AYF::IjvxOutputConnector* replace_connector) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION connect_connect_ocon(const jvxChainConnectArguments& args
		JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION disconnect_connect_ocon(const jvxChainConnectArguments& args
		JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION test_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(var))override;

	virtual jvxErrorType JVX_CALLINGCONVENTION prepare_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION postprocess_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION start_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;

	virtual jvxErrorType JVX_CALLINGCONVENTION stop_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION process_start_ocon(
		jvxSize pipeline_offset, 
		jvxSize* idx_stage,
		jvxSize tobeAccessedByStage = 0,
		callback_process_start_in_lock clbk = NULL,
		jvxHandle* priv_ptr = NULL) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION process_buffers_ocon(jvxSize mt_mask, jvxSize idx_stage) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION process_stop_ocon(
		jvxSize idx_stage, 
		jvxBool shift_fwd,
		jvxSize tobeAccessedByStage = 0,
		callback_process_stop_in_lock clbk = NULL,
		jvxHandle* priv_ptr = NULL) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION transfer_backward_ocon(jvxLinkDataTransferType tp, jvxHandle*
		JVX_CONNECTION_FEEDBACK_TYPE_A(var)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION transfer_forward_ocon(jvxLinkDataTransferType tp, jvxHandle* 
		JVX_CONNECTION_FEEDBACK_TYPE_A(var)) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION number_next(jvxSize* num) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION reference_next_handle(jvxSize idx, AYF::IjvxConnectionIterator** next, jvxApiString* nmOcon, jvxApiString* nmIcon) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION reference_component(AYF::IjvxObject** objRefRet, jvxApiString* lContext) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_component(AYF::IjvxObject* objRefRet) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION connected_icon(AYF::IjvxInputConnector** icon) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION connected_ocon(AYF::IjvxOutputConnector** ocon) override;

	jvxErrorType request_trigger_itcon(AYF::IjvxTriggerInputConnector** itcon) override;
	jvxErrorType return_trigger_itcon(AYF::IjvxTriggerInputConnector* itcon) override;
	jvxErrorType JVX_CALLINGCONVENTION request_trigger_otcon(AYF::IjvxTriggerOutputConnector** otcon)override;
	jvxErrorType JVX_CALLINGCONVENTION return_trigger_otcon(AYF::IjvxTriggerOutputConnector* otcon) override;

	virtual jvxErrorType try_run_processing(AYF::IjvxConnectionMaster* master_ref);

	jvxErrorType read_connect_parameters_ocon(jvxConnectionParams* str) override;
};


} // namespace AYF
#endif
