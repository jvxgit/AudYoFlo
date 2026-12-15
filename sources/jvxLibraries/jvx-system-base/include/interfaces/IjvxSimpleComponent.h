#ifndef __IJVXSIMPLECOMPONENT_H__
#define __IJVXSIMPLECOMPONENT_H__

JVX_INTERFACE IjvxSimpleComponent : public AYF::IjvxInterfaceFactory, public IjvxCoreStateMachine, public AYF::IjvxSystemStatus
{
public:

	virtual JVX_CALLINGCONVENTION ~IjvxSimpleComponent() {};
};

#endif
