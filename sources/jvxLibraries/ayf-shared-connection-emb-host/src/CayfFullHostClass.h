#ifndef __CAYFGLOBALHOSTCLASS_H__
#define __CAYFGLOBALHOSTCLASS_H__

#include "jvx.h"
#include "CjvxHostJsonCommandsProperties.h"
#include "CjvxHostJsonCommandsConfigShow.h"

class CayfFullHostClass : public CjvxHostJsonCommandsProperties, public AYF::IjvxExternalModuleFactory, public AYF::IjvxEventLoop_frontend_ctrl
{
private:

	class oneRegisteredFactory
	{
	public:
		std::string name;
		std::string nameAsRegistered;
		AYF::IjvxExternalModuleFactory* theFactory;
	};

	std::list<oneRegisteredFactory> factories_pending;
	std::list<oneRegisteredFactory> factories_active;
	std::list<oneRegisteredFactory> factories_remove;

	jvxBool firstRunExternalFacs = false;
	jvxBool shutDownProcess = false;
	JVX_THREAD_ID requestThread = JVX_THREAD_ID_INVALID;

	AYF::IjvxHiddenInterface* hHost = nullptr;

	// Member variables for additional frontend functionality
	// JVX_MUTEX_HANDLE safeAccessFrontend; <- re-use the safeAccess mutex as it separates main event loop and external thread
	AYF::IjvxEventLoop* evLoop = nullptr;
	AYF::IjvxEventLoop_backend_ctrl* priBeHandle = nullptr;
	std::string tmpOutputOnCommand;
	jvxSize messageId = JVX_SIZE_UNSELECTED;

public:

	jvxBool hostStarted = false;
	JVX_THREAD_HANDLE hdlHostThread = JVX_NULLTHREAD;
	JVX_THREAD_ID idHostThread = 0;

	jvxApiStringList astrlArgv;

	JVX_MUTEX_HANDLE safeAccess;

	/*
	class oneEntryAttachedComponent
	{
	public:
		std::string nm;
		jvxBool includeConfig = true;
		AYF::IjvxObject* theObj = nullptr;
	};
		
	class oneEntryHostList
	{
	public:
		AYF::IjvxObject* obj;
		std::string nmRegistered;
		std::string cfgFName;
		std::list<std::string> cfgAddPaths;
		jvxConfigData* cfgHandleInUse = nullptr;
		jvxErrorType resConfig = JVX_ERROR_NOT_READY;
		std::string errTxt;
		std::map<std::string, oneEntryAttachedComponent> attachedModules;
	};

	std::map<AYF::IjvxObject*, oneEntryHostList> registeredModules;

	AYF::IjvxObject* globalHostObj = nullptr;
	AYF::IjvxMinHost* globalHostRef = nullptr;

	AYF::IjvxObject* confProcObj = nullptr;
	AYF::IjvxConfigProcessor* confProcHdl = nullptr;

	// This pointer is reserved for the functions in the <CjvxHostJsonCommandsProperties>
	// base class to address a component if we are not in the scheme with components located 
	// in the component grid.
	AYF::IjvxObject* cpOfInterest = nullptr;
	*/
	CjvxHostJsonCommandsConfigShow config_show;

	CayfFullHostClass();
	~CayfFullHostClass();

	jvxErrorType register_factory_host(
		const char* nm, jvxApiString& nmAsRegistered, 
		AYF::IjvxExternalModuleFactory* regMe,
		int argc, const char* argv[]);
	jvxErrorType unregister_factory_host( AYF::IjvxExternalModuleFactory* regMe);
	JVX_THREAD_EXIT_CODE mainThreadLoop();

	virtual jvxErrorType requestReferencePropertiesObject(jvx_propertyReferenceTriple& theTriple, const jvxComponentIdentification& tp) override;
	virtual jvxErrorType returnReferencePropertiesObject(jvx_propertyReferenceTriple& theTriple, const jvxComponentIdentification& tp) override;

	jvxErrorType load_config_content(AYF::IjvxExternalModuleFactory* priIf, jvxConfigData** datOnReturn, const char* fName);
	jvxErrorType release_config_content(AYF::IjvxExternalModuleFactory* priIf, jvxConfigData* datOnReturn);

	jvxErrorType invite_external_components(AYF::IjvxHiddenInterface* hostRef, jvxBool isInvite) override;
	void setHost(AYF::IjvxHiddenInterface* hHostArg) { hHost = hHostArg; };

	jvxErrorType forward_text_command(const char* command, AYF::IjvxObject* priObj, jvxApiString& astr);

	// ===============================================================================================
	// Interface to act as an additional frontend
	// ===============================================================================================
	
	// Here, we can add and obtain command line arguments
	//! Register additional command line arguments 
	jvxErrorType report_register_fe_commandline(AYF::IjvxCommandLine* comLine) override;

	//! Read out those command line arguments
	jvxErrorType report_readout_fe_commandline(AYF::IjvxCommandLine* comLine) override;

	//! This indicates an incoming request from the event loop. Backends can trigger calls to frontends.
	jvxErrorType report_process_event(TjvxEventLoopElement* theQueueElement) override;

	//! This indicates a cancelled request from the event loop. 
	jvxErrorType report_cancel_event(TjvxEventLoopElement* theQueueElement) override;

	//! Here, an output from a request is associated. Different types of outputs are possible. The output caused by one frontend will be 
	//! forwarded to all frontends. Make sure you grab only the output for this frontend if you are not the primary frontend 
	jvxErrorType report_assign_output(TjvxEventLoopElement* theQueueElement, jvxErrorType sucOperation, jvxHandle* priv) override;

	//! Report any kind of special event
	jvxErrorType report_special_event(TjvxEventLoopElement* theQueueElement, jvxHandle* priv) override;

	jvxErrorType report_want_to_shutdown_ext(jvxBool restart) override;
	jvxErrorType query_property(jvxFrontendSupportQueryType tp, jvxHandle* load) override;
	jvxErrorType trigger_sync(jvxFrontendTriggerType tp, jvxHandle* load, jvxBool blockedRun) override;

	//! We may assign an interface to forward system mesages from the primary backend. This would allow to forward CjvxCommandRequest events to this frontend - which we do not need here!
	jvxErrorType request_if_command_forward(AYF::IjvxReportSystemForward** fwdCalls) override;

	//! Set the reference to the primary backend. All input address the primary backend
	jvxErrorType set_pri_reference_event_backend(AYF::IjvxEventLoop_backend_ctrl* theBackend) override;

	//! Reset the reference to the primary backend. 
	jvxErrorType clear_pri_reference_event_backend(AYF::IjvxEventLoop_backend_ctrl* theBackend) override;
	jvxErrorType add_sec_reference_event_backend(AYF::IjvxEventLoop_backend* theBackend) override;
	jvxErrorType clear_sec_reference_event_backend(AYF::IjvxEventLoop_backend* theBackend) override;
	jvxErrorType returns_from_start(jvxBool* doesReturn) override;
	
	//! Reference to event loop passed to frontend. We may trigger calls whenever we got the event loop
	jvxErrorType add_reference_event_loop(AYF::IjvxEventLoopObject* eventLoop) override;

	//! Opposite of the function to add the event loop
	jvxErrorType clear_reference_event_loop(AYF::IjvxEventLoopObject* eventLoop) override;

	//! Frontend functionality started 
	jvxErrorType start(int argc, char* argv[]) override;
	
	//! Frontend functionality stopped
	jvxErrorType stop() override;

	//! Check if this frontend wants a restart
	jvxErrorType wants_restart(jvxBool* wantsRestart) override;

};

#endif
