
#define JVX_NODE_TYPE_SPECIFIER_TYPE JVX_COMPONENT_AUDIO_NODE
#define JVX_NODE_TYPE_SPECIFIER_DESCRIPTOR "audio_node"

#include "jvxNodes/CjvxBareNode1ioRearrange.h"
#include "pcg_exports_node.h"

class CjvxAuNChannelRearrange: public AYF::CjvxBareNode1ioRearrange, 
	
	public genChannelRearrange_node
{
private:

	jvxLockWithVariable<std::list<jvxSize> > mixer;

public:

	JVX_CALLINGCONVENTION CjvxAuNChannelRearrange(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	~CjvxAuNChannelRearrange();

#if 0
	virtual jvxErrorType JVX_CALLINGCONVENTION select(AYF::IjvxObject* owner)override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unselect()override;
#endif

	virtual jvxErrorType JVX_CALLINGCONVENTION activate()override;
	virtual jvxErrorType JVX_CALLINGCONVENTION deactivate()override;

	// ===================================================================================
	virtual jvxErrorType test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;

	jvxErrorType accept_input_parameters_start(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	// ===================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;
		virtual jvxErrorType JVX_CALLINGCONVENTION process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage)override;
	jvxErrorType transfer_backward_ocon(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))override;

	virtual jvxErrorType JVX_CALLINGCONVENTION put_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionToContainAllSubsectionsForMe,
		const char* filename,
		jvxInt32 lineno)override;

	virtual jvxErrorType JVX_CALLINGCONVENTION get_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionWhereToAddAllSubsections)override;

	void takeOverMixing(const std::string& expr);

	// ====================================================================================
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(get_level_pre);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(get_level_post);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(set_passthru);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(set_current_mixing);

};
