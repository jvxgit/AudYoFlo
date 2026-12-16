#include "common/CjvxOutputConnectorLink.h"

namespace AYF {

CjvxOutputConnectorLink::CjvxOutputConnectorLink()
{

}

jvxErrorType 
CjvxOutputConnectorLink::_check_common_ocon(AYF::IjvxDataConnectionCommon*, AYF::IjvxConnectionMaster*)
{
	return JVX_NO_ERROR;
}

jvxErrorType 
CjvxOutputConnectorLink::_transfer_backward_backward(jvxLinkDataTransferType, jvxHandle* JVX_CONNECTION_FEEDBACK_TYPE_A(fdb))
{
	return JVX_NO_ERROR;
}

} // namespace AYF
