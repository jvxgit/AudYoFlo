#ifndef _AYF_CONNECTION_HOST_H__
#define _AYF_CONNECTION_HOST_H__
#include "jvx.h"

extern "C"
{
	jvxErrorType ayf_register_module_host(const char* nm, jvxApiString& nmAsRegistered, AYF::IjvxObject* regMe, 
		AYF::IjvxMinHost** hostOnReturn, AYF::IjvxConfigProcessor** confProcReturn);
	jvxErrorType ayf_unregister_module_host(AYF::IjvxObject* regMe);

	jvxErrorType ayf_load_config_content(AYF::IjvxObject* priObj, jvxConfigData** datOnReturn, const char* fName);
	jvxErrorType ayf_release_config_content(AYF::IjvxObject* priObj, jvxConfigData* datOnReturn);

	jvxErrorType ayf_attach_component_module(const char* nm, AYF::IjvxObject* priObj, AYF::IjvxObject* attachMe);
	jvxErrorType ayf_detach_component_module(const char* nm, AYF::IjvxObject* priObj);
	jvxErrorType ayf_forward_text_command(const char* command, AYF::IjvxObject* priObj, jvxApiString& astr);
};

#endif