
#define JVX_NODE_TYPE_SPECIFIER_TYPE JVX_COMPONENT_AUDIO_NODE
#define JVX_NODE_TYPE_SPECIFIER_DESCRIPTOR "audio_node"

#include "jvxNodes/CjvxBareNode1ioRearrange.h"
#include "pcg_exports_node.h"
#include "pcg_exports_node_select.h"


#include "HjvxMicroConnection.h"

#include "CayfAuNFixedConnection.h"
#define JVX_LOCAL_BASE_CLASS AyfConnection::CayfAuNFixedConnection<AYF::CjvxBareNode1ioRearrange>

class CjvxAuNBitstreamDecoder: 
	public JVX_LOCAL_BASE_CLASS,
	public AYF::IayfConnectionStateSwitchNode,
	public genBitstreamDecoder_node,
	// public AYF::IjvxPropertyExtender, <- already implemented!!
	public AYF::IjvxPropertyExtenderSimpleToolsHostInstall,
	public genBitstreamDecoder_node_select
{
private:
	class audio_params
	{
	public:
		jvxSize rate = 0;
		jvxSize bsize = 0;
		jvxSize num_channels = 0;
	};
	
	struct audio_params_wav: public audio_params
	{
		jvxSize bitspersample = 16;
		jvxBool fixedpt = true;
		jvxBool lendian = true;
	};

	enum class jvxBiStreamClass
	{
		JVX_AUDIO_BITSTREAM_NONE,
		JVX_AUDIO_BITSTREAM_WAV
	};

	jvxBiStreamClass theBstreamClass = jvxBiStreamClass::JVX_AUDIO_BITSTREAM_NONE;
	audio_params_wav params_wav;

	std::map<jvxSize, refComp<AYF::IjvxAudioCodec> > lstCodecInstances;
	jvxSize id_selected = JVX_SIZE_UNSELECTED;

	std::string config_token;

	AYF::IjvxAudioCodec* ptrCodec = nullptr;
	AYF::IjvxAudioDecoder* theDecoder = nullptr;
	AYF::IjvxProperties* theDecoderProps = nullptr;

	jvxSize uIdl = JVX_SIZE_UNSELECTED;
	jvxSize refCountHost = 1;
	jvxLinkDataDescriptor decoderDescrIn;
	jvxLinkDataDescriptor decoderDescrOut;

	AYF::IjvxPropertyExtenderSimpleToolsHost* registeredToolsHost = nullptr;

public:

	JVX_CALLINGCONVENTION CjvxAuNBitstreamDecoder(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	~CjvxAuNBitstreamDecoder();

	virtual jvxErrorType JVX_CALLINGCONVENTION select(AYF::IjvxObject* owner)override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unselect()override;

	virtual jvxErrorType JVX_CALLINGCONVENTION activate()override;
	virtual jvxErrorType JVX_CALLINGCONVENTION deactivate()override;

	// ===================================================================================
	jvxErrorType disconnect_connect_icon(jvxLinkDataDescriptor* theData JVX_CONNECTION_FEEDBACK_TYPE_A(fdb)) override;

	// ===================================================================================
	virtual jvxErrorType test_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))override;

	// ===================================================================================

	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(get_processing_monitor);

	virtual jvxErrorType JVX_CALLINGCONVENTION put_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionToContainAllSubsectionsForMe,
		const char* filename,
		jvxInt32 lineno)override;

	virtual jvxErrorType JVX_CALLINGCONVENTION get_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionWhereToAddAllSubsections)override;

	// ==============================================================================
	
	jvxErrorType activate_decoder();
	jvxErrorType deactivate_decoder();

	virtual jvxErrorType runStateSwitch(jvxStateSwitch ss, AYF::IjvxSimpleNode* node, const char* moduleName, AYF::IjvxObject* theOwner = nullptr) override;
	virtual jvxErrorType componentsAboutToConnect() override;
	virtual jvxErrorType runTestChainComplete(jvxErrorType lastResult, AYF::IjvxSimpleNode* node, const char* moduleName, jvxSize uniqueId) override;

	// Interface AYF::IjvxPropertyExtender
	virtual jvxErrorType supports_prop_extender_type(jvxPropertyExtenderType tp) override;
	virtual jvxErrorType prop_extender_specialization(jvxHandle** prop_extender, jvxPropertyExtenderType tp)override;

	// Interface IjvxPropertyExtenderSimpleToolsHostInstall
	virtual jvxErrorType install(AYF::IjvxPropertyExtenderSimpleToolsHost* installThis) override;
	virtual jvxErrorType uninstall(AYF::IjvxPropertyExtenderSimpleToolsHost* uninstallThis) override;

};
