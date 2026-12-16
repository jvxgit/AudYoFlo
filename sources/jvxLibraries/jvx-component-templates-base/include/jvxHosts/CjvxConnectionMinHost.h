#ifndef __CJVXCONNECTIONHOST_H__
#define __CJVXCONNECTIONHOST_H__

#include "jvx.h"
#include "common/CjvxObject.h"
#include "jvxHosts/CjvxDataConnections.h"
#include "jvxFactoryHosts/CjvxDefaultInterfaceFactory.h"
#include "jvxHosts/CjvxMinHost.h"
#include "jvxHosts/CjvxUniqueId.h"

namespace AYF {

class CjvxConnectionMinHost: 
	public CjvxDefaultInterfaceFactory<AYF::IjvxMinHost>,
	public AYF::IjvxDataConnections, public CjvxDataConnections,
	public AYF::IjvxReportSystem
{
public:

	JVX_CALLINGCONVENTION CjvxConnectionMinHost(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	virtual JVX_CALLINGCONVENTION ~CjvxConnectionMinHost();

	// ================================================================================================
	// Interface AYF::IjvxCoreStateMachine
	// ================================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION initialize(AYF::IjvxHiddenInterface* theOtherHost) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION select(AYF::IjvxObject* theOwner) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION activate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION deactivate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION unselect() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION terminate() override;
	virtual jvxErrorType JVX_CALLINGCONVENTION owner(AYF::IjvxObject** dependsOn) override;

	// ====================================================================================
	// Interface AYF::IjvxHiddenInterface
	// ====================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION object_hidden_interface(AYF::IjvxObject** objRef) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION request_hidden_interface(jvxInterfaceType tp, jvxHandle** hdl) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_hidden_interface(jvxInterfaceType tp, jvxHandle* hdl) override;

	// ====================================================================================
	// Interface AYF::IjvxReportSystem
	// ====================================================================================

	virtual jvxErrorType JVX_CALLINGCONVENTION request_command(const CjvxReportCommandRequest& request) override;

#include "codeFragments/simplify/jvxObjects_simplify.h"
#include "codeFragments/simplify/jvxDataConnections_simplify.h"
#include "codeFragments/simplify/jvxMinHost_simplify.h"
// #include "codeFragments/simplify/jvxUniqueId_simplify.h"


};


} // namespace AYF
#endif
