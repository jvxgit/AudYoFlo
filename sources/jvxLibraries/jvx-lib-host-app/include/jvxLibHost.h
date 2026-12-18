#include "jvx.h"
#include "jvx-helpers.h"
#include "CjvxAppHostProduct.h"
#include "common/CjvxProperties.h"
#include "pcg_exports_lib.h"
#include "typedefs/TpjvxPixBuffer.h"

#define JVX_NEW_COMMAND_HANDLING

#define FLUTTER_PIXBUF_OPEN_FUNCTION_NAME "openPixBuffer"

class CjvxPixBufPlotRendering;

class CjvxHostJsonCommandsActShow;
class jvxLibHost;
class jvxNativeHostSysPointers;

class callbacks_capi
{
public:

	// Asynchronous calls from backend to show simple text message
	jvxErrorType(*async_report_simple_text_message)(const char* txt, jvxReportPriority prio) = nullptr;
	
	// Asynchronous calls from backend to report a commend request
	jvxErrorType(*async_report_command_request)(
		jvxCBitField request,
		jvxHandle* caseSpecificData,
		jvxSize szSpecificData) = nullptr;

	// Function to pass alonmg system specific handles. At the moment, this function return JNI env pointer such as the VM
	jvxErrorType(*request_system_specific_handle)(jvxNativeHostSysPointers* ptrsOnReturn) = nullptr;

	// ===================================== Previous versions, no longer in use ==========================================
	// jvxErrorType(*request_command)(const CjvxReportCommandRequest& request, jvxBool forceAsync, jvxLibHost* backRef) = nullptr;
	/*
	 * Sync callbacks shall not be used, we therefore exclude the referencing code parts
	 *
	jvxErrorType(*sync_report_internals_have_changed)(const jvxComponentIdentification& thisismytype, AYF::IjvxObject* thisisme,
		jvxPropertyCategoryType cat, jvxSize propId, bool onlyContent, jvxSize offset_start, jvxSize numElements,
		const jvxComponentIdentification& tpTo, jvxPropertyCallPurpose callpurpose, jvxLibHost* backref) = nullptr;
	*/
	// ===================================== Previous versions ==========================================

};

// ==============================================================================

class jvxLibHost : public JVX_APPHOST_PRODUCT_CLASSNAME,
	public AYF::IjvxReport, 
	public AYF::IjvxReportOnConfig,
	public AYF::IjvxSequencer_report,
	public AYF::IjvxCommandInterpreter,
	public AYF::IjvxSubReport,
	public AYF::IjvxProperties, public AYF::CjvxProperties, public AYF::CjvxObjectMin,
	public AYF::IjvxConfiguration,
	public genLibHost
{
private:
	
	AYF::CjvxCommandLine commLine;
	configureLibHost_features theHostFeatures;
	
	// Main thread id preset on initSystem!
	JVX_THREAD_ID mainThreadId = JVX_THREAD_ID_INVALID;
	JVX_MUTEX_HANDLE safeAccessEngineThreads;
	jvxBool init_done = false;
	callbacks_capi cbks_api;
	jvxNativeHostSysPointers sysRefs;
	jvxNativeHostSysPointers* sysRefPtr = nullptr;

	jvxHandle* showHandle = nullptr;

	jvxTimeStampData seq_timestap_data;
	
	class oneCheckoutPropReference
	{
	public:
		AYF::IjvxProperties* ptrProp = nullptr;
		AYF::IjvxObject* ptrObj = nullptr;
		jvxSize refCnt = 0;
	};
	std::map<jvxComponentIdentification, oneCheckoutPropReference> checkedOutPropReferences;

	class operationConfig
	{
	public:
		jvxBool reportOnSet = false;
		// jvxBool reportSyncDirect = true;
	} oConfig;

	JVX_MUTEX_HANDLE safeAccessSubReports;
	std::list< AYF::IjvxReportSystem*> subReports;

	// =====================================================================

	struct
	{
		std::string dllPixBufSystem = "";
		JVX_HMODULE dllHandlePixBuf = JVX_HMODULE_INVALID;
		pixbuffer_render_set_callback fptrPixBufSet = nullptr;
		pixbuffer_render_reset_callback fptrPixBufReset = nullptr;
		std::string symbPixBufSystemName = FLUTTER_PIXBUF_OPEN_FUNCTION_NAME;

		// Extension for renderers that produce complete images (plots), see TpjvxPixBuffer.h
		pixbuffer_render_set_callback_ext fptrPixBufSetExt = nullptr;
		PixelBufferTexturePluginPublishFrameCallback publish_cb = nullptr;
		std::map<int64_t, CjvxPixBufPlotRendering*> plots;

		// Plot textures created now install their rendering target: from start until stop is triggered
		jvxBool processingActive = false;

		// Processing thread may access plot buffers: from start until stop is acknowledged
		jvxBool processingRunning = false;

		// Plot buffers uninstalled while processing is running: the processing thread may still be
		// writing into the buffer when the property reference is removed, hence, the buffer is released
		// later (see jvxLibHost_pixbuf_plot.cpp). Second: time of uninstall in ms (steady clock)
		std::list<std::pair<jvxExternalBuffer*, int64_t>> plotBuffersRelease;
	} extPixBuffer;

	/*
	class systemParamsType
	{
	public:
		jvxBool auto_start = false;
		jvxBool auto_stop = false;		
	};
	systemParamsType systemParams;
	*/

	// Extending host properties
	jvxBool supports_shutdown;

public:
	jvxLibHost();

	~jvxLibHost();

	// =====================================================================================
#ifdef JVX_BINARY_API
	static void verify_binary_build() { std::cout << "jvxLibHost with binary api" << std::endl; };
#elif JVX_PLUGIN_API
	static void verify_plugin_build() { std::cout << "jvxLibHost with binary api" << std::endl; };
#else
#error Libhost App without API specification is not allowed!!
#endif
	// =====================================================================================

	jvxErrorType initSystem(const char* [], int, callbacks_capi* cbks = nullptr, bool executableInBinFolder = true);
	jvxErrorType terminateSystem();

	// Asynchronous forward functions to switch threads
	// ======================================================================
	jvxErrorType request_command_fwd(const CjvxReportCommandRequest& request, jvxBool async);
	jvxErrorType request_test_chain(const CjvxReportCommandRequest_uid& req);

	// ======================================================================
	jvxErrorType process_access(jvxSize uId, jvxSize* catId, jvxApiString* astr, AYF::IjvxConnectionIterator** itRet);
	jvxErrorType process_decode_iterator(AYF::IjvxConnectionIterator* it,
		jvxComponentIdentification* retCp, jvxSize* numBranch, jvxApiString* modName, jvxApiString* description, jvxApiString* lContext);
	jvxErrorType process_next_iterator_handle(AYF::IjvxConnectionIterator* it, AYF::IjvxConnectionIterator** next, jvxSize id, jvxApiString* nmOcon, jvxApiString* nmIcon);
	// jvxErrorType process_next_iterator_ocon_name(AYF::IjvxConnectionIterator* it, jvxApiString* nmVia, jvxSize id);
	jvxErrorType process_system_ready(jvxApiString* astr);

	// ======================================================================
	jvxErrorType sequencer_status(jvxSequencerStatus* stat);
	jvxErrorType sequencer_start(jvxSize granularity_state_report);
	jvxErrorType sequencer_stop();
	jvxErrorType sequencer_ack_stop();
	jvxErrorType sequencer_trigger();

	// ======================================================================
	jvxErrorType description_selected_component(jvxComponentIdentification cpTp, jvxApiString* astr);
	jvxErrorType number_components_system(jvxComponentIdentification cpTp, jvxSize* num);
	jvxErrorType number_devices_selected_technology(jvxComponentIdentification cpTp, jvxSize* num);
	jvxErrorType selection_component(const jvxComponentIdentification& tpGet, jvxSize* idx);
	jvxErrorType number_slots_component_system(const jvxComponentIdentification& tpGet, jvxSize* szSlots, jvxSize* szSubslots);
	
	jvxErrorType desciptor_device_selected_technology(jvxComponentIdentification cpTp, jvxSize idx, jvxApiString* descror);
	jvxErrorType desciption_device_selected_technology(jvxComponentIdentification cpTp, jvxSize idx, jvxApiString* description);
	jvxErrorType capability_device_selected_technology(jvxComponentIdentification cpTp, jvxSize idx, jvxDeviceCapabilities& caps, jvxComponentIdentification& tpId);
	jvxErrorType state_device_selected_technology(jvxComponentIdentification cpTp, jvxSize idx, jvxState* stat);

	jvxErrorType descriptor_component_system(jvxComponentIdentification cpTp, jvxSize idx, jvxApiString* descror);
	jvxErrorType description_component_system(jvxComponentIdentification cpTp, jvxSize idx, jvxApiString* description);

	// ======================================================================
	// Connectors (input/output) of the currently selected component
	jvxErrorType connectors_selected_component(jvxComponentIdentification cpTp, jvxConnectorSelectType sel, jvxBool isInput, jvxApiConnectorList* out);

	/*
	jvxErrorType number_input_connectors_selected_component(jvxComponentIdentification cpTp, jvxSize* num);
	jvxErrorType number_output_connectors_selected_component(jvxComponentIdentification cpTp, jvxSize* num);
	jvxErrorType descriptor_input_connector_selected_component(jvxComponentIdentification cpTp, jvxSize idx, jvxApiString* descror);
	jvxErrorType descriptor_output_connector_selected_component(jvxComponentIdentification cpTp, jvxSize idx, jvxApiString* descror);
	jvxErrorType connection_params_input_connector_selected_component(jvxComponentIdentification cpTp, jvxSize idx, jvxConnectionParams* params);
	jvxErrorType connection_params_output_connector_selected_component(jvxComponentIdentification cpTp, jvxSize idx, jvxConnectionParams* params);
	*/

	jvxErrorType save_config();
	
	jvxErrorType set_operation_flags(bool reportOnSet /*, bool reportSyncDirect*/);
	jvxErrorType get_compile_flags(jvxDataTypeSpec& dataTpFormat, jvxSize& num32BitWordsSelection);

	// ======================================================================
	
	jvxErrorType periodic_trigger();

	// ======================================================================
	void transfer_command(const std::string& cmd, jvxApiString* returnStr, bool json_out);

	// ======================================================================
	jvxSize translate_enum_string(const std::string& typeForm, const std::string& typeSelect);

	// ======================================================================
	jvxErrorType lookup_component_class(const jvxComponentType& cpTp, jvxComponentTypeClass& cls);

	// =====================================================================
	jvxErrorType select_component(jvxComponentIdentification& cpTp, jvxSize idx);
	jvxErrorType activate_selected_component(const jvxComponentIdentification& cpTp);
	jvxErrorType deactivate_selected_component(const jvxComponentIdentification& cpTp);
	jvxErrorType unselect_selected_component(jvxComponentIdentification& cpTp);

	// ======================================================================
	jvxErrorType property_request_handle(jvxComponentIdentification cpId,
		AYF::IjvxObject** obj_ptr,
		AYF::IjvxProperties** prop_ptr);
	jvxErrorType property_return_handle(jvxComponentIdentification cpId,
		AYF::IjvxObject* obj_ptr,
		AYF::IjvxProperties* prop_ptr);
	jvxErrorType verify_property_handle(jvxComponentIdentification cpId,
		AYF::IjvxObject* obj_ptr,
		AYF::IjvxProperties* prop_ptr);

	// ======================================================================
	// JVX_APP_FACTORY_HOST_CLASSNAME
	// ======================================================================
	virtual jvxErrorType boot_initialize_specific(jvxApiString* errloc) override;
	virtual jvxErrorType boot_specify_slots_specific() override;
	virtual jvxErrorType boot_prepare_specific(jvxApiString* errloc) override;
	virtual jvxErrorType boot_start_specific(jvxApiString* errloc) override;
	virtual jvxErrorType boot_activate_specific(jvxApiString* errloc) override;

	virtual jvxErrorType shutdown_terminate_specific(jvxApiString* errloc) override;
	virtual jvxErrorType shutdown_deactivate_specific(jvxApiString* errloc) override;
	virtual jvxErrorType shutdown_postprocess_specific(jvxApiString* errloc) override;
	virtual jvxErrorType shutdown_stop_specific(jvxApiString* errloc) override;
	// ======================================================================
	// ======================================================================

	jvxErrorType set_property(
		jvxCallManagerProperties& callGate, jvxComponentIdentification cpId,
		AYF::IjvxObject* objPtr, AYF::IjvxProperties* propPtr,		
		const jvx::propertyRawPointerType::IjvxRawPointerType& rawPtr,
		const jvx::propertyAddress::IjvxPropertyAddress& ident,
		const jvx::propertyDetail::CjvxTranferDetail& trans,
		AyfBackendReportPropertySet propSetType);
	
	jvxErrorType start_property_set_collect(jvxCallManagerProperties& callGate, jvxComponentIdentification cpId,
			AYF::IjvxObject* objPtr, AYF::IjvxProperties* propPtr);
	
	jvxErrorType stop_property_set_collect(jvxCallManagerProperties& callGate, jvxComponentIdentification cpId,
			AYF::IjvxObject* objPtr, AYF::IjvxProperties* propPtr);

	// ======================================================================

	// =============================================================================
	virtual void report_text_output(const char* txt, jvxReportPriority prio, jvxHandle* context) override;
	virtual void inform_config_read_start(const char* nmfile, jvxHandle* context) override;
	virtual void inform_config_read_stop(jvxErrorType resRead, const char* nmfile, jvxHandle* context) override;

	virtual void report_config_file_read_successful(jvxCallManagerConfiguration* callConf, const char* fName) override;

	virtual void get_configuration_specific_ext(jvxCallManagerConfiguration* callConf,
		AYF::IjvxConfigurationExtender* ext) override;
	virtual void get_configuration_specific(jvxCallManagerConfiguration* callConf,
		AYF::IjvxConfigProcessor* cfg, jvxConfigData* data) override;
	virtual void put_configuration_specific(jvxCallManagerConfiguration* callConf,
		AYF::IjvxConfigProcessor* cfg, jvxConfigData* data, const char* fName) override;
	virtual void put_configuration_specific_ext(jvxCallManagerConfiguration* callConf,
		AYF::IjvxConfigurationExtender* ext) override;

	// =============================================================================
	// Interface AYF::IjvxReportStateSwitch
	// =============================================================================
	virtual jvxErrorType JVX_CALLINGCONVENTION pre_hook_stateswitch(jvxStateSwitch ss, const jvxComponentIdentification& tp) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION post_hook_stateswitch(jvxStateSwitch ss, const jvxComponentIdentification& tp, jvxErrorType suc) override;
	// =============================================================================
	// =============================================================================

	// =============================================================================
	//	AYF::IjvxReport	AYF::IjvxReport	AYF::IjvxReport	AYF::IjvxReport	AYF::IjvxReport	AYF::IjvxReport	AYF::IjvxReport
	// =============================================================================
	virtual jvxErrorType JVX_CALLINGCONVENTION report_simple_text_message(const char* txt, jvxReportPriority prio) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_internals_have_changed(const jvxComponentIdentification& thisismytype, AYF::IjvxObject* thisisme,
		jvxPropertyCategoryType cat, jvxSize propId, bool onlyContent, jvxSize offset_start, jvxSize numElements,
		const jvxComponentIdentification& tpTo, jvxPropertyCallPurpose callpurpose = JVX_PROPERTY_CALL_PURPOSE_NONE_SPECIFIC)override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_take_over_property(const jvxComponentIdentification& thisismytype, AYF::IjvxObject* thisisme,
		jvxHandle* fld, jvxSize numElements, jvxDataFormat format, jvxSize offsetStart, jvxBool onlyContent,
		jvxPropertyCategoryType cat, jvxSize propId, const jvxComponentIdentification& tpTo, 
		jvxPropertyCallPurpose callpurpose = JVX_PROPERTY_CALL_PURPOSE_NONE_SPECIFIC)override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_command_request(jvxCBitField request,
		jvxHandle* caseSpecificData = NULL,
		jvxSize szSpecificData = 0) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_os_specific(jvxSize commandId, void* context) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION request_command(const CjvxReportCommandRequest& request) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION interface_sub_report(AYF::IjvxSubReport** subReport) override;

	// =============================================================================
	// =============================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION register_sub_report(AYF::IjvxReportSystem* request) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unregister_sub_report(AYF::IjvxReportSystem* request) override;

	// =============================================================================
	// =============================================================================

	// =============================================================================
	// AYF::IjvxReportOnConfig AYF::IjvxReportOnConfig AYF::IjvxReportOnConfig AYF::IjvxReportOnConfig AYF::IjvxReportOnConfig
	// =============================================================================
	virtual jvxErrorType JVX_CALLINGCONVENTION report_component_select_on_config(const jvxComponentIdentification& tp) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_component_active_on_config(const jvxComponentIdentification& tp) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_component_inactive_on_config(const jvxComponentIdentification& tp) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION report_component_unselect_on_config(const jvxComponentIdentification& tp) override;
	// =============================================================================
	// =============================================================================

	// =============================================================================
	// AYF::IjvxSequencer_report AYF::IjvxSequencer_report AYF::IjvxSequencer_report AYF::IjvxSequencer_report
	// =============================================================================	
	virtual jvxErrorType JVX_CALLINGCONVENTION report_event(jvxSequencerStatus stat, jvxCBitField event_mask, const char* description, jvxSize sequenceId, jvxSize stepId,
		jvxSequencerQueueType tp, jvxSequencerElementType stp, jvxSize fId, jvxSize current_state, jvxBool indicateFirstError) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION sequencer_callback(jvxSize sequenceId, jvxSize stepId, jvxSequencerQueueType tp, jvxSize functionId) override;
	// =============================================================================
	// =============================================================================

	// =============================================================================
	// AYF::IjvxReportStateSwitch AYF::IjvxReportStateSwitch AYF::IjvxReportStateSwitch AYF::IjvxReportStateSwitch
	// =============================================================================
	// virtual jvxErrorType JVX_CALLINGCONVENTION pre_hook_stateswitch(jvxStateSwitch ss, const jvxComponentIdentification& tp) override;
	// virtual jvxErrorType JVX_CALLINGCONVENTION post_hook_stateswitch(jvxStateSwitch ss, const jvxComponentIdentification& tp, jvxErrorType suc) override;
	// =============================================================================
	// =============================================================================
	bool thread_check_enter();
	void thread_check_leave();

	bool synchronize_thread_enter(jvxBool forceSync = false);
	void synchronize_thread_leave(jvxBool forceSync = false);

	/* These function require the preprocessor macro JVX_LIBHOST_WITH_JSON_SHOW to be set.
	 * If the macro is not set, the functions return errors and do not produce any reasonable 
	 * output as the command is ignored (empty implementation)
	 */
	jvxErrorType allocate_json_show_handle();
	jvxErrorType deallocate_json_show_handle();

	jvxErrorType set_request_command_handler(CjvxHandleRequestCommands_callbacks* refFwdReqCommands);

	jvxErrorType interpret_command(const char* command, jvxApiString* result, jvxBool jsonOut) override;
	// void run_direct_show_command(const std::string& command, jvxApiString* retVal = nullptr, jvxBool jsonOut = false);

	// ================================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION put_configuration(jvxCallManagerConfiguration* callMan, AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionToContainAllSubsectionsForMe, const char* filename = "", jvxInt32 lineno = -1) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION get_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor, jvxHandle* sectionWhereToAddAllSubsections) override;

	// ================================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION report_properties_modified(const char* props_set) override;

	// ================================================================================================

	virtual void command_line_specify_specific(AYF::IjvxCommandLine* cmdLine) override;
	virtual void command_line_read_specific(AYF::IjvxCommandLine* cmdLine) override;	

	// ================================================================================================

#ifdef JVX_ENABLE_PIXBUFFER
	static void pixbuffer_local_create_cb(
		int64_t texture_id,
		uint8_t** buffer, uint32_t width, uint32_t height,
		const char* id, const char* ctxt, const char* arg,
		PixelBufferTexturePluginFrameAvailableCallback frame_available_cb,
		PixelBufferTexturePluginNotifyCallback notify_cb, void* priv_data);
	static void pixbuffer_local_destroy_cb(int64_t texture_id, void* priv_data);
#endif

	// Plot renderers of the pixbuf connection (mode=plot_*), see jvxLibHost_pixbuf_plot.cpp
	static void pixbuffer_local_configure_cb(int64_t texture_id, const char* key, const char* value, void* priv_data);
	void pixbuffer_plot_create(int64_t texture_id, uint32_t width, uint32_t height,
		const char* id, const char* ctxt, const std::string& propInstall, const std::map<std::string, std::string>& propArgs);
	jvxBool pixbuffer_plot_destroy(int64_t texture_id);
	void pixbuffer_install_all();
	void pixbuffer_uninstall_all();
	void pixbuffer_uninstall_on_stop();
	void pixbuffer_plot_release_all();
	jvxErrorType pixbuffer_plot_install(CjvxPixBufPlotRendering* conn);
	void pixbuffer_plot_uninstall(CjvxPixBufPlotRendering* conn);
	void pixbuffer_plot_release_buffers(jvxBool all);
	void pixbuffer_plot_remove_parked();

	// ================================================================================================
#define JVX_OBJECT_ZERO_REFERENCE
#include "codeFragments/simplify/jvxInterfaceReference_simplify.h"
#undef JVX_OBJECT_ZERO_REFERENCE

#include "codeFragments/simplify/jvxProperties_simplify.h"


};