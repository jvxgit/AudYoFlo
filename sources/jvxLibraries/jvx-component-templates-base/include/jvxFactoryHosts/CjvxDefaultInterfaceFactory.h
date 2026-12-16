#ifndef __CJVXDEFAULTINTERFACEFACTORY_H__
#define __CJVXDEFAULTINTERFACEFACTORY_H__

#include "jvx.h"
#include "common/CjvxObject.h"
#include "jvxHosts/CjvxMinHost.h"
#include "jvxHosts/CjvxUniqueId.h"


// T = AYF::IjvxFactoryHost or AYF::IjvxHost
namespace AYF {

template <class T>
class CjvxDefaultInterfaceFactory: public T, public CjvxObject, public CjvxMinHost,
	public AYF::IjvxUniqueId, public CjvxUniqueId
{
protected:
	jvxBool hostReady = false;

public:
	// ===================================================================================================
	// ===================================================================================================
	JVX_CALLINGCONVENTION CjvxDefaultInterfaceFactory(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE):
		CjvxObject(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
	{
		_common_set.theComponentType.unselected(JVX_COMPONENT_FACTORY_HOST);
		_common_set.theObjectSpecialization = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxInterfaceFactory*>(this));
		_common_set.thisisme = static_cast<AYF::IjvxObject*>(this);
	};

	virtual JVX_CALLINGCONVENTION ~CjvxDefaultInterfaceFactory() {};

	virtual jvxErrorType JVX_CALLINGCONVENTION status_system_ready(jvxBool* bootCompleteReturn) override
	{
		if (bootCompleteReturn)
		{
			*bootCompleteReturn = hostReady;
		}
		return JVX_NO_ERROR;
	}

	// ===================================================================================================

#include "codeFragments/simplify/jvxObjects_simplify.h"
#include "codeFragments/simplify/jvxHiddenInterface_simplify.h"
#include "codeFragments/simplify/jvxMinHost_simplify.h"

#include "codeFragments/simplify/jvxUniqueId_simplify.h"

};



} // namespace AYF
#endif

