#include "CjvxOfflineAudioTechnology.h"


CjvxOfflineAudioTechnology::CjvxOfflineAudioTechnology(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE): 
	AYF::CjvxAudioTechnology(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
	_common_set.theObjectSpecialization = reinterpret_cast<jvxHandle*>(static_cast<AYF::IjvxTechnology*>(this));
	_common_set.thisisme = static_cast<AYF::IjvxObject*>(this);
}

CjvxOfflineAudioTechnology::~CjvxOfflineAudioTechnology()
{
}

jvxErrorType
CjvxOfflineAudioTechnology::activate()
{
	jvxErrorType res = JVX_NO_ERROR;
	res = AYF::CjvxAudioTechnology::activate();
	if(res == JVX_NO_ERROR)
	{
		std::string device_name = "The Offline Device";
		std::string descriptor = "JVX_OFFLINE_AUDIO_DEVICE";
		CjvxOfflineAudioDevice* ptrDev = new CjvxOfflineAudioDevice(device_name.c_str(), false, 
			descriptor.c_str(), _common_set.theFeatureClass, _common_set.theModuleName.c_str(), 
			JVX_COMPONENT_ACCESS_SUB_COMPONENT, JVX_COMPONENT_AUDIO_DEVICE, "", NULL);
		AYF::CjvxTechnology::oneDeviceWrapper elm;
		elm.hdlDev = ptrDev;
		_common_tech_set.lstDevices.push_back(elm);
	}
	return(res);
}

jvxErrorType
CjvxOfflineAudioTechnology::deactivate()
{
	jvxSize i;
	jvxErrorType res = AYF::CjvxAudioTechnology::deactivate();
	if(res == JVX_NO_ERROR)
	{
		auto elm = _common_tech_set.lstDevices.begin();
		for (; elm != _common_tech_set.lstDevices.end(); elm++)
		{
			delete(elm->hdlDev);
		}
		_common_tech_set.lstDevices.clear();
	}
	return(res);
}

