#include "CjvxLogRemoteHandler.h"

namespace _myJvxTools {

	CjvxLogRemoteHandler::CjvxLogRemoteHandler(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE) :
		AYF::CjvxObject(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
	{
		_common_set.theComponentType.unselected(JVX_COMPONENT_LOGREMOTEHANDLER);
		_common_set.theObjectSpecialization = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxLogRemoteHandler*>(this));
		_common_set.thisisme = static_cast<AYF::IjvxObject*>(this);
	}
	
	CjvxLogRemoteHandler::~CjvxLogRemoteHandler(void)
	{
	}

	jvxErrorType 
		CjvxLogRemoteHandler::initialize(AYF::IjvxHiddenInterface* hostRef)
	{
		jvxErrorType res = AYF::CjvxObject::_initialize(hostRef);
		if (res == JVX_NO_ERROR)
		{
			res = AYF::CjvxObject::_select();
		}
		if (res == JVX_NO_ERROR)
		{
			res = AYF::CjvxObject::_activate();
		}

		if (res != JVX_NO_ERROR)
		{
			terminate();
		}
		return res;
	}

	jvxErrorType
		CjvxLogRemoteHandler::terminate()
	{
		if (_common_set_min.theState == JVX_STATE_ACTIVE)
		{
			AYF::CjvxObject::_deactivate();
		}

		if (_common_set_min.theState == JVX_STATE_SELECTED)
		{
			AYF::CjvxObject::_unselect();
		}
		return AYF::CjvxObject::_terminate();
	}

	void 
	CjvxLogRemoteHandler::configure(const char* logTagModule, jvxLogLevel levArg)
	{
		logDescriptor = logTagModule;
		embLog.jvxrtst_bkp.set_module_name(logDescriptor);
		lev = levArg;
	}

	std::ostream* CjvxLogRemoteHandler::log_str()
	{
		return &embLog.jvxrtst;
	}


#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
	jvxErrorType
	CjvxLogRemoteHandler::start_lock(const std::string& tag)
#else
	jvxErrorType 
	CjvxLogRemoteHandler::start_lock()
#endif
	{
		jvxSize logLev = jvxLogLevel2Id(this->lev);
		if(embLog.jvxrtst_bkp.theTextLogger_hdl && embLog.jvxrtst_bkp.theTextLogger_hdl->check_log_output(nullptr, logLev, nullptr))
		{
#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
			jvx_lock_text_log(embLog, logLev, tag );
#else
			jvx_lock_text_log(embLog, logLev);
#endif
			isLocked = true;

#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
			add_tag_lock(("Position <START_LOCK#0>- isLocked = " + jvx_int2String(isLocked)).c_str());
#endif

			return JVX_NO_ERROR;
		}
		return JVX_ERROR_INVALID_SETTING;
	}

#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
	
	jvxErrorType
	CjvxLogRemoteHandler::add_tag_lock(const std::string& tag)
	{
		jvx_lock_text_log_add_tag(embLog, tag + " -- " + jvx_int2String(isLocked));
		return JVX_NO_ERROR;
	}

#endif

#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
	void
		CjvxLogRemoteHandler::stop_lock(const std::string& tag)
#else
	void 
	CjvxLogRemoteHandler::stop_lock()
#endif
	{
#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
		add_tag_lock(("Position <STOP_LOCK#0>- isLocked = " + jvx_int2String(isLocked)).c_str());
#endif
		if (!isLocked)
		{
			assert(isLocked);
		}

#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
		add_tag_lock(("Position <STOP_LOCK#1> - isLocked = " + jvx_int2String(isLocked)).c_str());
#endif

		// This must be within the critical section!!!
		isLocked = false;

#ifdef JVX_PROFILE_TEXT_LOG_LOCK 
		jvx_unlock_text_log(embLog, tag);
#else
		jvx_unlock_text_log(embLog);
#endif

	}
} // namespace
