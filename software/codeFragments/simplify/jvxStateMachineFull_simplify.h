#include "jvxStateMachine_simplify.h"

#ifndef JVX_STATEMACHINE_FULL_SKIP_ACTIVATE_DEACTIVATE
virtual jvxErrorType JVX_CALLINGCONVENTION activate()override
{return(AYF::CjvxObject::_activate());};
		
virtual jvxErrorType JVX_CALLINGCONVENTION deactivate()override
{return(AYF::CjvxObject::_deactivate());};
#endif

virtual jvxErrorType JVX_CALLINGCONVENTION is_ready(jvxBool* suc, jvxApiString* reasonIfNot)override
{return(AYF::CjvxObject::_is_ready(suc, reasonIfNot));};

#ifndef JVX_STATEMACHINE_FULL_SKIP_PREPARE_POSTPROCESS
virtual jvxErrorType JVX_CALLINGCONVENTION prepare()override
{
	return(AYF::CjvxObject::_prepare());
};

virtual jvxErrorType JVX_CALLINGCONVENTION postprocess()override
{
	return(AYF::CjvxObject::_postprocess());
};
#endif

virtual jvxErrorType JVX_CALLINGCONVENTION start()override
{return(AYF::CjvxObject::_start());};

virtual jvxErrorType JVX_CALLINGCONVENTION stop()override
{return(AYF::CjvxObject::_stop());};

