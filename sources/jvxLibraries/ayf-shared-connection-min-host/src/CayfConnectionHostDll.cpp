#include "CayfGlobalHostClass.h"
CayfGlobalHostClass globalHostInstance;

extern "C"
{
	jvxErrorType ayf_register_object_host(const char* nm, jvxApiString& nmAsRegistered, AYF::IjvxObject* regMe, AYF::IjvxMinHost** hostOnReturn, AYF::IjvxConfigProcessor** cfgOnReturn)
	{
		return globalHostInstance.register_module_host(nm, nmAsRegistered, regMe, hostOnReturn, cfgOnReturn);
	}

	jvxErrorType ayf_unregister_object_host(AYF::IjvxObject* regMe)
	{
		return globalHostInstance.unregister_module_host(regMe);
	}

	jvxErrorType ayf_load_config_content(AYF::IjvxObject* priObj, jvxConfigData** datOnReturn, const char* fName)
	{
		return globalHostInstance.load_config_content(priObj, datOnReturn, fName);
	}

	jvxErrorType ayf_release_config_content(AYF::IjvxObject* priObj, jvxConfigData* datOnReturn)
	{
		return globalHostInstance.release_config_content(priObj, datOnReturn);
	}

	jvxErrorType ayf_attach_component_module(const char* nm, AYF::IjvxObject* priObj, AYF::IjvxObject* attachMe)
	{
		return globalHostInstance.attach_component_module(nm,  priObj,  attachMe);
	}

	jvxErrorType ayf_detach_component_module(const char* nm, AYF::IjvxObject* priObj)
	{
		return globalHostInstance.detach_component_module(nm, priObj);
	}

	jvxErrorType ayf_forward_text_command(const char* command, AYF::IjvxObject* priObj, jvxApiString& astr)
	{
		return globalHostInstance.forward_text_command(command, priObj, astr);
	}
}
