#ifndef __CJVXSINGLEINPUTCONNECTOR_H__
#define __CJVXSINGLEINPUTCONNECTOR_H__

#include "jvx.h"
#include "common/CjvxInputConnectorLink.h"
#include "common/CjvxSingleConnectorReport.h"
#include "common/CjvxSingleConnectorCommon.h"
#include "common/CjvxNegotiate.h"

namespace AYF {

class CjvxSingleInputConnector;

// ==================================================================================

class CjvxSingleInputTriggerConnector : public CjvxSingleTriggerConnector<AYF::IjvxTriggerOutputConnector, AYF::IjvxTriggerInputConnector>
{
public:
	CjvxSingleInputConnector* bwdRef = nullptr;
public:
	virtual jvxErrorType trigger(jvxTriggerConnectorPurpose purp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;
	virtual jvxErrorType latest_result_data() override;
};

class CjvxSingleInputConnector: public AYF::IjvxInputConnector, public CjvxConnector<CjvxInputConnectorLink, CjvxSingleInputTriggerConnector>
{
	friend class CjvxSingleInputTriggerConnector;

public:

	CjvxSingleConnector_report<CjvxSingleInputConnector>* report = nullptr;
	CjvxSingleConnectorTransfer_report<CjvxSingleInputConnector>* report_trans = nullptr;
	CjvxNegotiate_input neg_input;
	jvxErrorType resLatestGetData = JVX_ERROR_UNKNOWN;

public:
	CjvxSingleInputConnector(jvxBool withTriggerConnectorArg);
	~CjvxSingleInputConnector();

	jvxErrorType activate(AYF::IjvxObject* theObj, AYF::IjvxConnectorFactory* conFac,
		const std::string& nm, 
		CjvxSingleConnector_report<CjvxSingleInputConnector>* reportArg, jvxSize idCon);
	jvxErrorType deactivate();

	jvxErrorType connect_connect_icon(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;
	jvxErrorType disconnect_connect_icon(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	jvxErrorType test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	jvxErrorType prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	jvxErrorType postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	jvxErrorType start_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;
	jvxErrorType stop_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;

	jvxErrorType process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage)override;

	jvxErrorType number_next(jvxSize*) override;
	jvxErrorType reference_next_handle(jvxSize, AYF::IjvxConnectionIterator**, jvxApiString*, jvxApiString*) override;
	jvxErrorType reference_component(AYF::IjvxObject** objRefRet, jvxApiString*)override;
	jvxErrorType return_reference_component(AYF::IjvxObject* objRefRet)override;

	jvxErrorType available_to_connect_icon() override;

	jvxErrorType updateFixedProcessingArgs(const jvxLinkDataDescriptor_con_params& params, jvxBool acceptSmallerNumberChannels = true);

	// Request for a PUSH from the connected async connection!!
	jvxErrorType trigger_get_data();

	virtual jvxErrorType request_trigger_otcon(AYF::IjvxTriggerOutputConnector** otcon) override;
	virtual jvxErrorType return_trigger_otcon(AYF::IjvxTriggerOutputConnector* otcon) override;

	void setLatestResultGetData(jvxErrorType resLatestGetData);

	 jvxErrorType  transfer_forward_icon(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	 jvxErrorType read_connect_parameters_icon(jvxConnectionParams* str) override;

	 // =======================================================================================

#define JVX_INPUT_CONNECTOR_WITH_UID
#define JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AUTOSTART
#define JVX_CONNECTOR_NOT_DERIVED_FROM_OBJECT
#define JVX_INPUTOUTPUT_CONNECTOR_OBJECT_REFERENCE nullptr
#define JVX_CONNECTION_MASTER_SKIP_TRANSFER_FORWARD_ICON
#define JVX_CONNECTION_MASTER_SKIP_TEST_CONNECT_ICON
#define JVX_INPUT_OUTPUT_SUPPRESS_START_STOP_TO
#define JVX_INPUT_OUTPUT_SUPPRESS_PROCESS_BUFFERS_TO
#define JVX_INPUT_OUTPUT_SUPPRESS_TRIGGER_CONNECTOR
#define JVX_CONNECTION_MASTER_SKIP_CONNECT_CONNECT_ICON
#define JVX_CONNECTION_MASTER_SKIP_DISCONNECT_CONNECT_ICON
#define JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AVAILABLE
#include "codeFragments/simplify/jvxInputConnector_simplify.h"
#include "codeFragments/simplify/jvxConnectorCommon_simplify.h"
#undef JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AUTOSTART
#undef JVX_CONNECTOR_NOT_DERIVED_FROM_OBJECT
#undef JVX_INPUTOUTPUT_CONNECTOR_OBJECT_REFERENCE
#undef JVX_CONNECTION_MASTER_SKIP_TRANSFER_FORWARD_ICON
#undef JVX_CONNECTION_MASTER_SKIP_TEST_CONNECT_ICON
#undef JVX_INPUT_OUTPUT_SUPPRESS_START_STOP_TO
#undef JVX_INPUT_OUTPUT_SUPPRESS_PROCESS_BUFFERS_TO
#undef JVX_INPUT_OUTPUT_SUPPRESS_TRIGGER_CONNECTOR
#undef JVX_CONNECTION_MASTER_SKIP_CONNECT_CONNECT_ICON
#undef JVX_CONNECTION_MASTER_SKIP_DISCONNECT_CONNECT_ICON
#undef JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AVAILABLE
#undef JVX_INPUT_CONNECTOR_WITH_UID
};

// =======================================================================================

class CjvxSingleInputConnectorMulti: public CjvxConnectorMulti< AYF::IjvxInputConnector, CjvxSingleInputConnector>
{
public:

	CjvxSingleInputConnectorMulti(jvxBool withTriggerConnectorArg): 
		CjvxConnectorMulti< AYF::IjvxInputConnector, CjvxSingleInputConnector>(withTriggerConnectorArg) {};

	jvxErrorType available_to_connect_icon() override;

	jvxErrorType select_connect_icon(AYF::IjvxConnectorBridge* obj, AYF::IjvxConnectionMaster* master,
		AYF::IjvxDataConnectionCommon* ass_connection_common, AYF::IjvxInputConnector** replace_connector) override;

	jvxErrorType unselect_connect_icon(AYF::IjvxConnectorBridge* obj,
		AYF::IjvxInputConnector* replace_connector) override;

	virtual AYF::IjvxInputConnectorMulti* request_references_icon(jvxHandle** ctx) override;
	virtual jvxErrorType return_references_icon(AYF::IjvxInputConnectorMulti* ptr, jvxHandle* ctx) override;

	virtual jvxSize number_connected_icon(jvxConnectorSelectType sel, jvxHandle* ctx) override;
	virtual AYF::IjvxInputConnector* reference_connected_icon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctx) override;
	virtual jvxErrorType return_connected_icon(AYF::IjvxInputConnector* icon, jvxConnectorSelectType sel, jvxHandle* ctx) override;
};




} // namespace AYF
#endif
