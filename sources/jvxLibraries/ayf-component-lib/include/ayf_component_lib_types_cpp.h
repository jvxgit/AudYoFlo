#ifndef __AYF_COMPONENT_LIB_TYPES_CPP_H__
#define __AYF_COMPONENT_LIB_TYPES_CPP_H__

struct ayfConnectArgAllocateDeallocate
{
	AYF::IjvxObject*& entryObj;
	std::list< AYF::IjvxObject*>& subsequentComponents;
	jvxBool& attachToHostRef;
	void_pvoid_callback ptr_callback_multipurpose = NULL;
	void* prv_callback_multipurpose = NULL;
	jvxHandle* embeddingInfo = NULL;


	ayfConnectArgAllocateDeallocate(AYF::IjvxObject*& mainObjRef, 
		std::list< AYF::IjvxObject*>& subsequentComponentsRef, jvxBool& attachToHostRefArg,
		void_pvoid_callback ptr_callback_multipurposeArg = NULL, void* prv_callback_multipurposeArg = NULL,
		jvxHandle* embeddingInfoArg = NULL) :
		entryObj(mainObjRef), subsequentComponents(subsequentComponentsRef), attachToHostRef(attachToHostRefArg),
		ptr_callback_multipurpose(ptr_callback_multipurposeArg), prv_callback_multipurpose(prv_callback_multipurposeArg), embeddingInfo(embeddingInfoArg) {
	};
};

#endif
