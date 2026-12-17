#ifndef __CJVXCONNECTIONMASTER_H__
#define __CJVXCONNECTIONMASTER_H__

#include "jvx.h"

namespace AYF {

class CjvxObject;
class CjvxConnectionMaster;

class CjvxConnectionMasterIterator : public AYF::IjvxConnectionIterator
{
protected:
	CjvxConnectionMaster* parentMaster = nullptr;
public:
	virtual jvxErrorType JVX_CALLINGCONVENTION number_next(jvxSize* num) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION reference_next_handle(jvxSize idx, AYF::IjvxConnectionIterator** next, jvxApiString* nmOcon, jvxApiString* nmIcon) override;
	// virtual jvxErrorType JVX_CALLINGCONVENTION reference_next_ocon_name(jvxSize idx, jvxApiString* next) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION reference_component(AYF::IjvxObject** objRef, jvxApiString* lContext) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_component(AYF::IjvxObject* objRef) override;

	void set_master(CjvxConnectionMaster* master);
};

class CjvxConnectionMaster
{
	friend class CjvxConnectionMasterIterator;

protected:

	AYF::IjvxDataConnectionCommon* theContext;
	struct
	{
		jvxState state;
		jvxBool isConnected;
		CjvxObject* object;
		std::string name;
		AYF::IjvxDataConnectionProcess* refProc;
		AYF::IjvxConnectionMasterFactory* myParent;

		AYF::IjvxOutputConnector* oconn;
		AYF::IjvxConnectionMaster* mas;

		jvxSize postpone_attempts_max;
		jvxCBitField supported_delivery_type;

		jvxComponentIdentification cpTpAss;
		std::string tagAss;
	} _common_set_ld_master;

	CjvxConnectionMasterIterator localIterator;

	// ======================================================
	CjvxConnectionMaster();
	
	~CjvxConnectionMaster();
	
	// ===========================================================================

	jvxErrorType _descriptor_master(jvxApiString* nm);

	// ============================================================================
	// INIT
	// ============================================================================

	jvxErrorType _init_master(CjvxObject* object, std::string name, AYF::IjvxConnectionMasterFactory* myParent);

	// ============================================================================
	// TERMINATE
	// ============================================================================

	jvxErrorType _terminate_master();

	// ============================================================================
	// NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME NAME
	// ============================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION _name_master(jvxApiString* str);

	// ============================================================================
	// DATA DELIVERY TYPE DATA DELIVERY TYPE DATA DELIVERY TYPE DATA DELIVERY TYPE
	// ============================================================================
	
	virtual jvxErrorType _data_delivery_type(jvxCBitField* deltp);

	// ============================================================================
	// SELECT SELECT SELECT SELECT SELECT SELECT SELECT SELECT SELECT SELECT SELECT
	// ============================================================================

	jvxErrorType _select_master(AYF::IjvxDataConnectionProcess* ref);

	// ============================================================================
	// UNSELECT
	// ============================================================================

	jvxErrorType _unselect_master();
	
	// ============================================================================
	// AVAILABLE
	// ============================================================================

	jvxErrorType _available_master(jvxBool* isAvail);

	// ============================================================================
	// PROCESS REFERENCE
	// ============================================================================
	jvxErrorType _associated_process(AYF::IjvxDataConnectionProcess** ref);

	// ============================================================================
	// ACTIVATE
	// ============================================================================

	jvxErrorType _activate_master(AYF::IjvxOutputConnector* conn_out, AYF::IjvxConnectionMaster* mas);

	// ============================================================================
	// DEACTIVATE
	// ============================================================================

	jvxErrorType _deactivate_master(AYF::IjvxOutputConnector* conn_out, AYF::IjvxConnectionMaster* mas);

	// ============================================================================
	// CONNECT
	// ============================================================================

	jvxErrorType _connect_chain_master(const jvxChainConnectArguments& args JVX_CONNECTION_FEEDBACK_TYPE_A(fdb));

	// ============================================================================
	// DISCONNECT
	// ============================================================================

	jvxErrorType _disconnect_chain_master(const jvxChainConnectArguments& args JVX_CONNECTION_FEEDBACK_TYPE_A(fdb));

	// ============================================================================
	// PREPARE PREPARE PREPARE PREPARE PREPARE PREPARE PREPARE PREPARE PREPARE PREPARE
	// ============================================================================

	jvxErrorType _prepare_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb));
	jvxErrorType _prepare_chain_master_no_link();

	// ============================================================================
	// POSTPROCESS POSTPROCESS POSTPROCESS POSTPROCESS POSTPROCESS POSTPROCESS POSTPROCESS
	// ============================================================================

	jvxErrorType _postprocess_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb));
	jvxErrorType _postprocess_chain_master_no_link();
	jvxBool _check_postprocess_chain_master();

	// ============================================================================
	// START START START START START START START START START START START START START
	// ============================================================================

	jvxErrorType _start_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb));
	jvxErrorType _start_chain_master_no_link();

	// ============================================================================
	// STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP STOP
	// ============================================================================

	jvxErrorType _stop_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb));
	jvxErrorType _stop_chain_master_no_link();
	jvxBool _check_stop_chain_master();

	// ============================================================================
	// ============================================================================
	// ============================================================================
	// ============================================================================
	// ============================================================================

	jvxErrorType _parent_master_factory(AYF::IjvxConnectionMasterFactory** my_parent);
	// ===========================================================================

	jvxErrorType _inform_changed_master(jvxMasterChangedEventType tp JVX_CONNECTION_FEEDBACK_TYPE_A(fdb));

	// ===========================================================================

	jvxErrorType _transfer_chain_forward_master(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb));

	// ===========================================================================

	jvxErrorType _transfer_chain_backward_master(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb));

	// ===========================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION _test_chain_master(JVX_CONNECTION_FEEDBACK_TYPE(fdb));

	// =====================================================================================
	
	virtual jvxErrorType JVX_CALLINGCONVENTION _iterator_chain(AYF::IjvxConnectionIterator** it);
	
	// =====================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION _set_connection_context(AYF::IjvxDataConnectionCommon* ctxt);
	virtual jvxErrorType JVX_CALLINGCONVENTION _connection_context(AYF::IjvxDataConnectionCommon** ctxt);

	// =====================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION _connection_association(jvxApiString* astr, jvxComponentIdentification* cpId);
};



} // namespace AYF
#endif
