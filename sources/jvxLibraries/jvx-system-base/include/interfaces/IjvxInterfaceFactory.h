#ifndef __IJVXINTERFACEFACTORY_H__
#define __IJVXINTERFACEFACTORY_H__

namespace AYF {

	JVX_INTERFACE IjvxInterfaceFactory : public IjvxObject, public IjvxHiddenInterface
	{
	public:

		virtual JVX_CALLINGCONVENTION ~IjvxInterfaceFactory() {};
	};
}

#endif	
