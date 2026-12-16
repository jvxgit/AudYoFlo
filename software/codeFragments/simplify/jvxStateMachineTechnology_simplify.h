
	virtual jvxErrorType JVX_CALLINGCONVENTION activate()override;

	virtual jvxErrorType JVX_CALLINGCONVENTION deactivate()override;

#include "codeFragments/simplify/jvxStateMachine_simplify.h"

	// ======================================================
	// Unsupported state transitions
	// ======================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION is_ready(jvxBool* suc, jvxApiString* reasonIfNot)override
	{
		return(JVX_ERROR_UNSUPPORTED);
	};


	virtual jvxErrorType JVX_CALLINGCONVENTION prepare()override
	{
		return(JVX_ERROR_UNSUPPORTED);
	};


	virtual jvxErrorType JVX_CALLINGCONVENTION start()override
	{
		return(JVX_ERROR_UNSUPPORTED);
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION stop()override
	{
		return(JVX_ERROR_UNSUPPORTED);
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION postprocess()override
	{
		return(JVX_ERROR_UNSUPPORTED);
	};

	// ======================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION request_device(jvxSize idx, AYF::IjvxDevice** dev, jvxCBitField requestFlags)override
	{
		return(AYF::CjvxTechnology::_request_device(idx, dev, requestFlags));
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION return_device(AYF::IjvxDevice* dev)override 
	{
		return(AYF::CjvxTechnology::_return_device(dev));
	};

	virtual jvxErrorType JVX_CALLINGCONVENTION ident_device(jvxSize* idx, AYF::IjvxDevice* dev)override
	{
		return(AYF::CjvxTechnology::_ident_device(idx, dev));
	};