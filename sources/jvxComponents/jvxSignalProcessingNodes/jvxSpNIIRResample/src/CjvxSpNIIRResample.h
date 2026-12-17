
#define JVX_NODE_TYPE_SPECIFIER_TYPE JVX_COMPONENT_SIGNAL_PROCESSING_NODE
#define JVX_NODE_TYPE_SPECIFIER_DESCRIPTOR "signal_processing_node"

#include "jvxNodes/CjvxBareNode1ioRearrange.h"

#include "common/CjvxInputOutputSettings.h"
#include "CjvxDigitalFilter.h"

// Selectable IIR filter designs used for the anti-aliasing / anti-imaging lowpass filter.
// These map directly onto the technology tokens understood by CjvxDigitalFilter::initialize().
enum class jvxIIRResamplerFilterTechnology
{
	JVX_IIR_RESAMPLER_FILTER_BUTTERWORTH,
	JVX_IIR_RESAMPLER_FILTER_ELLIPTIC,
	JVX_IIR_RESAMPLER_FILTER_CHEBYSHEV1,
	JVX_IIR_RESAMPLER_FILTER_CHEBYSHEV2,
	JVX_IIR_RESAMPLER_FILTER_LIMIT
};

enum class jvxIIRResamplerFilterPresets
{	
	JVX_IIR_RESAMPLER_PRESET_BUTTER_LOW_QUALITY, 
	JVX_IIR_RESAMPLER_PRESET_BUTTER_MEDIUM_QUALITY,
	JVX_IIR_RESAMPLER_PRESET_BUTTER_HIGH_QUALITY, 
	JVX_IIR_RESAMPLER_PRESET_ELLIPTIC_LOW_QUALITY,
	JVX_IIR_RESAMPLER_PRESET_ELLIPTIC_MEDIUM_QUALITY, 
	JVX_IIR_RESAMPLER_PRESET_ELLIPTIC_HIGH_QUALITY,
	JVX_IIR_RESAMPLER_PRESET_CHEBYI_LOW_QUALITY, 
	JVX_IIR_RESAMPLER_PRESET_CHEBYI_MEDIUM_QUALITY,
	JVX_IIR_RESAMPLER_PRESET_CHEBYI_HIGH_QUALITY, 
	JVX_IIR_RESAMPLER_PRESET_CHEBYII_LOW_QUALITY,
	JVX_IIR_RESAMPLER_PRESET_CHEBYII_MEDIUM_QUALITY, 
	JVX_IIR_RESAMPLER_PRESET_CHEBYII_HIGH_QUALITY,
	JVX_IIR_RESAMPLER_PRESET_LIMIT
};
#define JVX_IIR_RESAMPLER_PRESET_DEFAULT jvxIIRResamplerFilterPresets::JVX_IIR_RESAMPLER_PRESET_ELLIPTIC_HIGH_QUALITY

#include "pcg_exports_node.h"

/**
 * Signal processing node implementing a low-latency sample rate converter based on a
 * cascaded IIR (biquad) lowpass filter instead of a linear-phase polyphase FIR structure.
 *
 * Scope: the node only supports the simple case of a pure integer up- or downsampling
 * factor between the negotiated input and output samplerate (e.g. 48 kHz <-> 16 kHz), and
 * requires that the negotiated buffersizes always relate by exactly that integer factor
 * (no variable-framesize rebuffering for fractional remainders). A rational conversion
 * that requires both interpolation and decimation (e.g. 44.1 kHz <-> 48 kHz) is out of
 * scope and rejected during connect.
 */
class CjvxSpNIIRResample : public AYF::CjvxBareNode1ioRearrange,
	public genIIRResample_node
{
private:
	enum class ayfProcUseCase
	{
		AYF_PROCUSE_CASE_1_G1,
		AYF_PROCUSE_CASE_G1_G1,
		AYF_PROCUSE_CASE_G1_1
	};

	struct
	{
		jvxBool resampler_involved = false;

		jvxSize lenIntermediate = 0;
		jvxData** bufIntermediate = nullptr;

		jvxSize srateFilter = 0;
		jvxSize bsizeFilter = 0;

		/*
		jvxSize Up = 0;
		jvxSize Down = 0;
		*/

		ayfProcUseCase useCase;
		CjvxDigitalFilter filterObj;
	} runtime;

	jvxBool configAccepted = false;

	AYF::CjvxInputOutputSettings currNegoStat;

public:

	JVX_CALLINGCONVENTION CjvxSpNIIRResample(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	~CjvxSpNIIRResample();

	// ===================================================================================
	jvxErrorType activate()override;
	jvxErrorType deactivate()override;

	// ===================================================================================
	jvxErrorType test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	jvxErrorType transfer_backward_ocon(jvxLinkDataTransferType tp, jvxHandle* data JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))override;

	jvxErrorType accept_negotiate_output(jvxLinkDataTransferType tp, jvxLinkDataDescriptor* preferredByOutput JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;
	void from_input_to_output() override;
	jvxErrorType accept_input_parameters_start(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	void test_set_output_parameters() override;

	// ===================================================================================
	jvxErrorType prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	jvxErrorType postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;

	jvxErrorType process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage)override;

	jvxErrorType is_ready(jvxBool* suc, jvxApiString* reasonIfNot) override;

	jvxErrorType setup_filter(CjvxDigitalFilter& filt, jvxBool prepareAlso);
	jvxErrorType destroy_filter(CjvxDigitalFilter& filt, jvxBool postprocessAlso);
	void activate_preset(jvxIIRResamplerFilterPresets presetSel, jvxBool reportProps);

	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(set_mode);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(set_config);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(set_preset);

	virtual jvxErrorType JVX_CALLINGCONVENTION put_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionToContainAllSubsectionsForMe,
		const char* filename,
		jvxInt32 lineno)override;

	virtual jvxErrorType JVX_CALLINGCONVENTION get_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionWhereToAddAllSubsections)override;

};
