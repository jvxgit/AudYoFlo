#ifndef _CJVXINPUTOUTPUTCONNECTOR_H__
#define _CJVXINPUTOUTPUTCONNECTOR_H__

#include "jvx.h"

namespace AYF {

class CjvxInputOutputConnectorCore
{
public:
	class common_set_io_common_t
	{
	public:
		AYF::IjvxObject* object = nullptr;
		std::string descriptor;

		AYF::IjvxConnectorFactory* myParent = nullptr;
		AYF::IjvxConnectionMaster* theMaster = nullptr;
		jvxSize myRuntimeId = JVX_SIZE_UNSELECTED;

	};

	common_set_io_common_t _common_set_io_common;

	CjvxInputOutputConnectorCore();

	jvxErrorType _descriptor_connector(jvxApiString* str);
	jvxErrorType _set_parent_factory(AYF::IjvxConnectorFactory* my_parent);

	jvxErrorType _parent_factory(AYF::IjvxConnectorFactory** my_parent);

	jvxErrorType activate(AYF::IjvxObject* theObjRef,
		AYF::IjvxConnectorFactory* myPar,
		AYF::IjvxConnectionMaster* master,
		const std::string& descror);
	jvxErrorType deactivate();
};


} // namespace AYF
#endif
