#ifndef __JVX_CORE_HOST_LOOP_H__
#define __JVX_CORE_HOST_LOOP_H__

#include "jvx.h"

void jvx_core_host_loop(int argc, char* argv[], AYF::IjvxEventLoop_frontend_ctrl** fldAddFes = nullptr, jvxSize numAddFes = 0);
jvxErrorType jvx_core_host_loop_stop();
jvxErrorType jvx_core_host_loop_trigger_invite(AYF::IjvxExternalModuleFactory* trig_this, jvxBool blockedRun);
jvxErrorType jvx_core_host_loop_trigger_uninvite(AYF::IjvxExternalModuleFactory* trig_this, jvxBool blockedRun);
#endif
