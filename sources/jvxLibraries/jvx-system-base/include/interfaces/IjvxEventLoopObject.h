#ifndef __IJVX_EVENTLOOPOBJECT_H__
#define __IJVX_EVENTLOOPOBJECT_H__

// ==========================================================

namespace AYF {
	JVX_INTERFACE IjvxEventLoopObject: public IjvxEventLoop, public AYF::IjvxObject
	{
	public:
		virtual JVX_CALLINGCONVENTION ~IjvxEventLoopObject(){};
		
	};
}

#endif
