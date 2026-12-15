#ifndef JVX_STATEMACHINE_FULL_SKIP_INITIALIZE
virtual jvxErrorType JVX_CALLINGCONVENTION initialize(AYF::IjvxHiddenInterface* hostRef)override
{
	return(AYF::CjvxObject::_initialize(hostRef));
};
#endif

#ifndef JVX_STATEMACHINE_FULL_SKIP_SELECT_UNSELECT
virtual jvxErrorType JVX_CALLINGCONVENTION select(AYF::IjvxObject* owner)override
{
	return(AYF::CjvxObject::_select(owner));
};

virtual jvxErrorType JVX_CALLINGCONVENTION unselect()override
{
	if (_common_set_min.theState == JVX_STATE_ACTIVE)
	{
		deactivate();
	}
	return(AYF::CjvxObject::_unselect());
};
#endif

virtual jvxErrorType JVX_CALLINGCONVENTION terminate()override
{
	jvxErrorType res = AYF::CjvxObject::_terminate();

#ifdef JVX_RESET_PROPERTIES_ON_TERMINATE

	// This option should not be used anymore since properties may be associated in state NONE already!
	assert(0);
	// If we have a static library, the properties need to be reset in case of object termination
	if (res == JVX_NO_ERROR)
	{
		_reset_properties(); // Works only if object is derived from CjvxProperties
	}
#endif
	return(res);
};

// ====================================================================
// ====================================================================
// ====================================================================

#ifndef JVX_STATE_MACHINE_DEFINE_SKIP_ACTIVATE_DEACTIVATE

virtual jvxErrorType JVX_CALLINGCONVENTION activate()override
{
	return(_activate());
}

virtual jvxErrorType JVX_CALLINGCONVENTION deactivate()override
{
	return(_deactivate());
}

#endif

virtual jvxErrorType JVX_CALLINGCONVENTION owner(AYF::IjvxObject** ownerOnRet) override
{
	return(AYF::CjvxObject::_owner(ownerOnRet));
};



