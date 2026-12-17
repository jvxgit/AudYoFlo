#include "CjvxAppFactoryHostCon.h"

CjvxAppFactoryHostCon::CjvxAppFactoryHostCon(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE) : 
	AYF::CjvxFactoryHostTpl< AYF::CjvxInterfaceHostTplConnections < AYF::IjvxFactoryHost, AYF::CjvxHostInteractionTools<AYF::CjvxHostInteraction> > >(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
}

CjvxAppFactoryHostCon::~CjvxAppFactoryHostCon()
{
}

