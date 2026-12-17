#ifndef __HJVXCOMPONENTPRESELECTION_H__
#define __HJVXCOMPONENTPRESELECTION_H__

#include "jvx-helpers.h"

// ===================================================================
void jvx_getReferenceComponentType(const jvxComponentIdentification& tp, AYF::IjvxObject*& theObj, bool addressesStandardComponent, AYF::IjvxHost* hostRef);

void jvx_returnReferenceComponentType(const jvxComponentIdentification& tp, AYF::IjvxObject* theObj, bool addressesStandardComponent, AYF::IjvxHost* hostRef);

//void jvx_requestLinkDataSlaveRef(AYF::IjvxDataProcessor* procRef, IjvxLinkDataSlave** slvRefPtr, jvxComponentIdentification* tpRet);
//void jvx_returnLinkDataSlaveRef(AYF::IjvxDataProcessor* procRef, IjvxLinkDataSlave* slvRef);

#endif
