#ifndef _AYFCONNECTFILEOUTPUT_H__ 
#define _AYFCONNECTFILEOUTPUT_H__

#include "CayfComponentLib.h"
#include "CayfComponentLibContainer.h"

class CayfConnectFileOutputContainer : public CayfComponentLibContainer
{
public:
	CayfConnectFileOutputContainer();

	CayfComponentLib* allocateDeviceObject(int passthroughMode, CayfComponentLibContainer* parent, const char* regToken)override;
	void deallocateDeviceObject(CayfComponentLib* delMe)override;
};

class CayfConnectFileOutput : public CayfComponentLib
{
public:
	jvxBool passthroughMode = true;
	// CayfComponentLib::_oneSubModule subModMixOut;
	AYF::IjvxObject* priObj = nullptr;
	AYF::IjvxObject* secObj = nullptr;


	CayfConnectFileOutput(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE, jvxBool passthgroughModeArg, CayfComponentLibContainer* parent, const char* regTokenArg);

	// ================================================================
	// Interface for subclass <CayfComponentLib>
	// ================================================================

	jvxErrorType allocate_nodes(ayfConnectArgAllocateDeallocate& arg) override;
	jvxErrorType deallocate_nodes(ayfConnectArgAllocateDeallocate& arg) override;

	jvxErrorType on_node_state_switch(AYF::IjvxHiddenInterface* hostRef, AYF::IjvxNode* node, jvxStateSwitch sw) override;
	
};

#endif
