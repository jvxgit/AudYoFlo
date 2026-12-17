#ifndef _CJVXCOMPONENTHOSTTOOLS_H__
#define _CJVXCOMPONENTHOSTTOOLS_H__

#include "jvxHosts/CjvxComponentHost.h"
#include "jvxHosts/CjvxHostInteractionTools.h"

namespace AYF {

class CjvxComponentHostTools : public CjvxHostInteractionTools<CjvxComponentHost>
{
public:
	CjvxComponentHostTools();
	~CjvxComponentHostTools();

	virtual jvxErrorType JVX_CALLINGCONVENTION _number_tools(const jvxComponentIdentification& tp, jvxSize* num) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION _identification_tool(const jvxComponentIdentification&,
		jvxSize idx, jvxApiString* description,
		jvxApiString* descriptor, jvxBool* multipleInstances) override;
	
	virtual jvxErrorType JVX_CALLINGCONVENTION _reference_tool(const jvxComponentIdentification& tp, AYF::IjvxObject** theObject, jvxSize filter_id,
		const char* filter_descriptor, jvxBitField filter_stateMask = (jvxBitField)JVX_STATE_DONTCARE,
		AYF::IjvxReferenceSelector* decider = nullptr) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION _return_reference_tool(const jvxComponentIdentification&, 
		AYF::IjvxObject* theObject) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION _instance_tool(jvxComponentType, AYF::IjvxObject** theObject, 
		jvxSize filter_id, const char* filter_descriptor) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION _return_instance_tool(jvxComponentType tp, AYF::IjvxObject* theObject, 
		jvxSize filter_id, const char* filter_descriptor) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION map_reference_tool(const jvxComponentIdentification& tp, AYF::IjvxObject** theObject, jvxSize filter_id,
		const char* filter_descriptor, jvxBitField filter_stateMask = (jvxBitField)JVX_STATE_DONTCARE,
		AYF::IjvxReferenceSelector* decider = nullptr) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION map_return_reference_tool(const jvxComponentIdentification&,
		AYF::IjvxObject* theObject) override;

	// File CjvxHost-tpl.cpp
	template <class T> jvxErrorType t_reference_tool(
		std::vector<oneObjType<T>>& registeredTypes,
		const jvxComponentIdentification& tp,
		AYF::IjvxObject** theObject, jvxSize filter_id,
		const char* filter_descriptor,
		jvxBitField filter_stateMask,
		AYF::IjvxReferenceSelector* decider = nullptr);

	template <class T> jvxErrorType t_return_reference_tool(
		std::vector<oneObjType<T>>& registeredTypes,
		jvxComponentType tp,
		AYF::IjvxObject* theObject);
};


} // namespace AYF
#endif
