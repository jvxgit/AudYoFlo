#ifndef __IJVXSIMPLENODE_H_
#define __IJVXSIMPLENODE_H_

namespace AYF {
	JVX_INTERFACE IjvxSimpleNode : public AYF::IjvxInterfaceFactory, public IjvxStateMachine
	{
	public:
		virtual JVX_CALLINGCONVENTION ~IjvxSimpleNode() {};
	};
}

#endif
