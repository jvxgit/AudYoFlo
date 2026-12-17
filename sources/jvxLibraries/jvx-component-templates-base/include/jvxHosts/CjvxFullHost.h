#ifndef __CJVXFULLHOST_H__
#define __CJVXFULLHOST_H__

#include "jvx.h"
#include "common/CjvxObject.h"
#include "common/CjvxProperties.h"

#include "common/CjvxSequencer.h"

#include "jvxHosts/CjvxHostTypeHandler.h"
#include "jvxHosts/CjvxHostInteraction.h"
#include "jvxHosts/CjvxComponentHostTools.h"
#include "jvxHosts/CjvxDataConnections.h"
#include "jvxHosts/CjvxMinHost.h"
#include "jvxHosts/CjvxUniqueId.h"	
#include "jvxHosts/CjvxInterfaceHostTpl.h"
#include "jvxFactoryHosts/CjvxDefaultInterfaceFactory.h"
#include "jvxFactoryHosts/CjvxInterfaceFactory.h"

#include "jvxHosts/CjvxComConHostTpl.h"

/*
#define JVX_HBDX1_CHECK_CALLING_THREAD_ID \
	JVX_THREAD_ID theThreadId = JVX_GET_CURRENT_THREAD_ID(); \
	if(this->_common_set_host.threadId_registered != theThreadId) \
	{ \
		return(JVX_ERROR_THREADING_MISMATCH); \
	}
*/
// CjvxConnectionFHost = AYF::IjvxDataConnections, CjvxDataConnections, CjvxToolsInterfaceFactory
// CjvxToolsInterfaceFactory = CjvxDefaultInterfaceFactory, AYF::IjvxToolsHost, AYF::IjvxUniqueId, CjvxUniqueId,
//			AYF::IjvxProperties, CjvxProperties,
//			CjvxHostInteraction, AYF::IjvxConfiguration, AYF::IjvxConfigurationExtender,
//			CjvxFactoryHost_genpcg

// ========================================================================================

namespace AYF {

class CjvxFullHost: public CjvxComConHostTpl< CjvxInterfaceHostTplConnections<AYF::IjvxHost, CjvxComponentHostTools>>,
	public AYF::IjvxSequencer, public CjvxSequencer,
	public AYF::IjvxPropertyAttach, public AYF::IjvxComponentHostExt
{
public:

	JVX_CALLINGCONVENTION CjvxFullHost(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	virtual JVX_CALLINGCONVENTION ~CjvxFullHost();

	// ================================================================================================
	// Interface AYF::IjvxCoreStateMachine
	// ================================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION initialize(AYF::IjvxHiddenInterface* theOtherHost) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION select(AYF::IjvxObject* theOwner) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION activate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION deactivate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unselect() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION terminate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION system_ready() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION system_about_to_shutdown() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION owner(AYF::IjvxObject** dependsOn) override;
	
	// ====================================================================================
	// Interface AYF::IjvxHiddenInterface
	// ====================================================================================
/*
* Implemented in <CjvxDefaultInterfaceFactory<AYF::IjvxHost> >
* #include "codeFragments/simplify/jvxObjects_simplify.h"
* #include "codeFragments/simplify/jvxMinHost_simplify.h"
*/
	// We define the functions from <jvxHiddenInterface_simplify> 
	virtual jvxErrorType JVX_CALLINGCONVENTION object_hidden_interface(AYF::IjvxObject** objRef) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION request_hidden_interface(jvxInterfaceType tp, jvxHandle** hdl) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_hidden_interface(jvxInterfaceType tp, jvxHandle* hdl) override;

	// ====================================================================================
	// Interface: IjvxPropertyExpose
	// ====================================================================================
	virtual jvxErrorType JVX_CALLINGCONVENTION attach_property_submodule(const char* prefix, AYF::IjvxProperties* props) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION detach_property_submodule(AYF::IjvxProperties* props) override;

	// ====================================================================================
	// Interface: AYF::IjvxComponentHostExt
	// ====================================================================================
	jvxErrorType attach_external_component(AYF::IjvxObject* toBeAttached, jvxComponentType cpTpOrig, const char* moduleGroup, const char* registerToken, jvxBool regConnFactory, jvxBool noCfgSave, jvxSize desiredSlotId, jvxSize desiredSlotSubId) override;
	jvxErrorType detach_external_component(AYF::IjvxObject* toBeDetached, const char* moduleGroup, jvxState statOnLeave) override;
	jvxErrorType load_config_content_module(const char* modName, jvxConfigData** cfgData) override;
	jvxErrorType release_config_content_module(const char* modName, jvxConfigData* cfgData) override;

#include "codeFragments/simplify/jvxSequencer_simplify.h"

protected:

	// =======================================================================================
	// Some private member functions
	// =======================================================================================

	//jvxErrorType prepareScannerDevice(IjvxScannerDevice* theDevice);
	//jvxErrorType prepareOneDevice(jvxComponentType tp);
	virtual jvxErrorType JVX_CALLINGCONVENTION sequencer_started(jvxInt64 timestamp_us) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION sequencer_step(jvxInt64 timestamp_us, jvxSize* delta_ms) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION sequencer_stopped(jvxInt64 timestamp_us) override;

	jvxErrorType unselectAllComponents();

	// These two functions extend the host to allow dynamic load of components
	virtual void load_dynamic_objects();
	virtual void unload_dynamic_objects();

	void add_self_reference();
	void remove_self_reference();

	// Overridden member function CjvxComponentHost
	jvxErrorType prerun_stateswitch(jvxStateSwitch ss, jvxComponentIdentification tp) override;
	jvxErrorType postrun_stateswitch(jvxStateSwitch ss, jvxComponentIdentification tp, jvxErrorType res) override;
	jvxErrorType connection_factory_to_be_added(jvxComponentIdentification tp_activated, AYF::IjvxConnectorFactory* add_this, AYF::IjvxConnectionMasterFactory* and_this) override;
	jvxErrorType connection_factory_to_be_removed(jvxComponentIdentification tp_activated, AYF::IjvxConnectorFactory* rem_this, AYF::IjvxConnectionMasterFactory* and_this) override;
	jvxState myState() override;
	void reportErrorDescription(const std::string& descr, jvxBool isWarning = false)override;
	jvxSize myRegisteredHostId() override;

	// A unique id to identify things within the host scope during one session. This id does not 
	// allow global and infinite identifiation as UUIDs do
	jvxSize myUniqueIdSelf;

	jvxBool process_to_be_controlled_in_sequencer(AYF::IjvxDataConnectionProcess* theProc);

private:

	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(cb_command_post_set);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(cb_command_pre_get);
	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(on_change_runtime_properties);

	
};


} // namespace AYF
#endif
