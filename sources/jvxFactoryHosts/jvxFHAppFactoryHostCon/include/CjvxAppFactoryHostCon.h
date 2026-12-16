#ifndef CJVXCONNECTIONFHOST_H__
#define CJVXCONNECTIONFHOST_H__

#include "jvxHosts/CjvxFactoryHostTpl.h"

#include "CjvxAppFactoryHost.h"
#include "jvxHosts/CjvxDataConnections.h"
#include "jvxHosts/CjvxFactoryHostTpl.h"


class CjvxAppFactoryHostCon : public AYF::CjvxFactoryHostTpl< AYF::CjvxInterfaceHostTplConnections < AYF::IjvxFactoryHost, AYF::CjvxHostInteractionTools<AYF::CjvxHostInteraction> > >
{
public:
	JVX_CALLINGCONVENTION CjvxAppFactoryHostCon(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	virtual JVX_CALLINGCONVENTION ~CjvxAppFactoryHostCon();
};

#endif