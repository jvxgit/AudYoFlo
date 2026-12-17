#ifndef TJVXFRONTENDBACKEND_H__
#define TJVXFRONTENDBACKEND_H__

class jvxOneFrontendAndState
{
public:

	AYF::IjvxEventLoop_frontend* fe = nullptr;
	jvxState st = JVX_STATE_NONE;
	AYF::IjvxReportSystemForward* fwd = nullptr;

	jvxOneFrontendAndState()
	{
		fe = nullptr;
		st = JVX_STATE_NONE;
		fwd = nullptr;
	};

	bool operator == (AYF::IjvxEventLoop_frontend* compareThat)
	{
		if (fe == compareThat)
		{
			return true;
		}
		return false;
	};
};



// ==============================================================

class jvxOneBackendAndState
{
public:

	AYF::IjvxEventLoop_backend* be;
	jvxState st;

	jvxOneBackendAndState()
	{
		be = NULL;
		st = JVX_STATE_NONE;
	};

	bool operator == ( AYF::IjvxEventLoop_backend* compareThat)
	{
		if (be == compareThat)
		{
			return true;
		}
		return false;
	};
};

class jvxOnePriBackendAndState
{
public:

	AYF::IjvxEventLoop_backend_ctrl* be;
	jvxState st;

	jvxOnePriBackendAndState()
	{
		be = NULL;
		st = JVX_STATE_NONE;
	};

	bool operator == (AYF::IjvxEventLoop_backend_ctrl* compareThat)
	{
		if (be == compareThat)
		{
			return true;
		}
		return false;
	};
};

#endif