#ifndef __CJVXSINGLEOUTPUTCONNECTOR_H__
#define __CJVXSINGLEOUTPUTCONNECTOR_H__

#include "jvx.h"
#include "common/CjvxOutputConnectorLink.h"
#include "common/CjvxSingleConnectorReport.h"
#include "common/CjvxSingleConnectorCommon.h"
#include "common/CjvxNegotiate.h"

namespace AYF {

class CjvxSingleOutputConnector;

class CjvxSingleOutputTriggerConnector : public CjvxSingleTriggerConnector<AYF::IjvxTriggerInputConnector, AYF::IjvxTriggerOutputConnector>
{
public:
	CjvxSingleOutputConnector* bwdRef = nullptr;
public:
	virtual jvxErrorType trigger(jvxTriggerConnectorPurpose purp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;
};

class CjvxSingleOutputConnector : public AYF::IjvxOutputConnector, public AYF::IjvxConnectionIterator, public CjvxConnector<CjvxOutputConnectorLink, CjvxSingleOutputTriggerConnector>
{
	friend class CjvxSingleOutputTriggerConnector;

public:

	CjvxSingleConnector_report< CjvxSingleOutputConnector>* report = nullptr;
	CjvxSingleConnectorTransfer_report< CjvxSingleOutputConnector>* report_trans = nullptr;
	CjvxNegotiate_output neg_output;

public:
	CjvxSingleOutputConnector(jvxBool withTriggerConnectorArg);
	~CjvxSingleOutputConnector();

	jvxErrorType connect_connect_ocon(const jvxChainConnectArguments& args  JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;
	jvxErrorType disconnect_connect_ocon(const jvxChainConnectArguments& args  JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	jvxErrorType activate(AYF::IjvxObject* theObj, AYF::IjvxConnectorFactory* conFac, const std::string& nm, 
		CjvxSingleConnector_report<CjvxSingleOutputConnector>* reportArg, jvxSize conIdArg);
	jvxErrorType deactivate();

	// =======================================================================================
	// =======================================================================================

	jvxErrorType start_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;
	jvxErrorType stop_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;

	jvxErrorType updateFixedProcessingArgs(const jvxConnectionParams& params);

	jvxErrorType trigger_put_data();

	virtual jvxErrorType request_trigger_itcon(AYF::IjvxTriggerInputConnector** otcon) override;
	virtual jvxErrorType return_trigger_itcon(AYF::IjvxTriggerInputConnector* otcon) override;

	jvxErrorType number_next(jvxSize*) override;
	jvxErrorType reference_next_handle(jvxSize, AYF::IjvxConnectionIterator**, jvxApiString* nmOcon, jvxApiString* nmIcon) override;
	jvxErrorType reference_component(AYF::IjvxObject** objRefRet, jvxApiString*)override;
	jvxErrorType return_reference_component(AYF::IjvxObject* objRefRet)override;

	jvxErrorType available_to_connect_ocon() override;

	jvxErrorType resultFromInputConnector();

	jvxErrorType test_connect_ocon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	jvxErrorType transfer_backward_ocon(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;
		
	jvxErrorType read_connect_parameters_ocon(jvxConnectionParams* str) override;

#define JVX_INPUT_CONNECTOR_WITH_UID
#define JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AUTOSTART
#define JVX_CONNECTOR_NOT_DERIVED_FROM_OBJECT
#define JVX_INPUTOUTPUT_CONNECTOR_OBJECT_REFERENCE nullptr
#define JVX_SUPPRESS_AUTO_READY_CHECK_ICON
#define JVX_INPUT_OUTPUT_SUPPRESS_TRIGGER_CONNECTOR
#define JVX_INPUT_OUTPUT_SUPPRESS_START_STOP
#define JVX_CONNECTION_MASTER_SKIP_TEST_CONNECT_OCON
#define JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AVAILABLE
#define JVX_CONNECTION_MASTER_SKIP_TRANSFER_BACKWARD_OCON
#define JVX_CONNECTION_MASTER_SKIP_CONNECT_CONNECT_OCON
#define JVX_CONNECTION_MASTER_SKIP_DISCONNECT_CONNECT_OCON
#include "codeFragments/simplify/jvxOutputConnector_simplify.h"
#include "codeFragments/simplify/jvxConnectorCommon_simplify.h"
#undef JVX_CONNECTION_MASTER_SKIP_CONNECT_CONNECT_OCON
#undef JVX_CONNECTION_MASTER_SKIP_DISCONNECT_CONNECT_OCON
#undef JVX_CONNECTION_MASTER_SKIP_TRANSFER_BACKWARD_OCON
#undef JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AUTOSTART
#undef JVX_CONNECTOR_NOT_DERIVED_FROM_OBJECT
#undef JVX_INPUTOUTPUT_CONNECTOR_OBJECT_REFERENCE
#undef JVX_SUPPRESS_AUTO_READY_CHECK_ICON
#undef JVX_INPUT_OUTPUT_SUPPRESS_TRIGGER_CONNECTOR
#undef JVX_INPUT_OUTPUT_SUPPRESS_START_STOP
#undef JVX_CONNECTION_MASTER_SKIP_TEST_CONNECT_OCON
#undef JVX_INPUT_OUTPUT_CONNECTOR_SUPPRESS_AVAILABLE
#undef JVX_INPUT_CONNECTOR_WITH_UID
};

class CjvxSingleOutputConnectorMulti : public CjvxConnectorMulti< AYF::IjvxOutputConnector, CjvxSingleOutputConnector>
{
public:
	CjvxSingleOutputConnectorMulti(jvxBool withTriggerConnectorArg) :
		CjvxConnectorMulti< AYF::IjvxOutputConnector, CjvxSingleOutputConnector>(withTriggerConnectorArg) {};

	jvxErrorType available_to_connect_ocon() override;

	virtual jvxErrorType JVX_CALLINGCONVENTION select_connect_ocon(AYF::IjvxConnectorBridge* obj, AYF::IjvxConnectionMaster* master,
		AYF::IjvxDataConnectionCommon* ass_connection_common, AYF::IjvxOutputConnector** replace_connector) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unselect_connect_ocon(AYF::IjvxConnectorBridge* obj,
		AYF::IjvxOutputConnector* replace_connector) override;

	virtual AYF::IjvxOutputConnectorMulti* request_references_ocon(jvxHandle** ctxt) override;
	virtual jvxErrorType return_references_ocon(AYF::IjvxOutputConnectorMulti* ocon, jvxHandle* ctxt) override;

	virtual jvxSize number_connected_ocon(jvxConnectorSelectType sel, jvxHandle* ctxt) override;
	virtual AYF::IjvxOutputConnector* reference_connected_ocon(jvxSize idx, jvxConnectorSelectType sel, jvxHandle* ctxt) override;
	virtual jvxErrorType return_connected_ocon(AYF::IjvxOutputConnector* icon, jvxConnectorSelectType sel, jvxHandle* ctxt) override;
};



} // namespace AYF
#endif
