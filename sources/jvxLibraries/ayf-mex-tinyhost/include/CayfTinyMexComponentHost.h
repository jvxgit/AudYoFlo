#ifndef __CAYFTINYMEXCOMPONENTHOST_H__
#define __CAYFTINYMEXCOMPONENTHOST_H__
#include "jvx.h"

#include "localMexIncludes.h"
#include "CjvxCToMatlabConverter.h"
#include "CjvxMatlabToCConverter.h"
#include "CjvxPropertiesToMatlabConverter.h"

class CayfTinyMexComponentHost : 
	public CjvxCToMatlabConverter, public CjvxPropertiesToMatlabConverter,
	public AYF::IjvxHiddenInterface, public AYF::IjvxToolsHost
{
protected:

	jvxBool isTech = true;
	AYF::IjvxObject* theObjectMain = nullptr;
	AYF::IjvxTechnology* theTech = nullptr;
	AYF::IjvxDevice* theDev = nullptr;
	jvx_propertyReferenceTriple theTriple;

	AYF::IjvxObject* theGlobalConfigProcessor = nullptr;

#ifdef JVX_OS_WINDOWS
	jvxBool consoleAttached = false;
#endif

public:
	CayfTinyMexComponentHost();
	~CayfTinyMexComponentHost();
	void shutdownCore();

	void command(int nlhs, mxArray* plhs[], int nrhs, const mxArray* prhs[]);

	void print_usage();
	jvxErrorType init_component(int nlhs, mxArray* plhs[], int nrhs, const mxArray* prhs[], jvxBool& dedicatedReturn, int offsetlhs = 0, int offsetrhs = 0);
	jvxErrorType term_component(int nlhs, mxArray* plhs[], int nrhs, const mxArray* prhs[], jvxBool& dedicatedReturn, int offsetlhs = 0, int offsetrhs = 0);
	jvxErrorType props_component(int nlhs, mxArray* plhs[], int nrhs, const mxArray* prhs[], jvxBool& dedicatedReturn, int offsetlhs = 0, int offsetrhs = 0);
	jvxErrorType get_props_component(int nlhs, mxArray* plhs[], int nrhs, const mxArray* prhs[], jvxBool& dedicatedReturn, int offsetlhs = 0, int offsetrhs = 0);
	jvxErrorType set_props_component(int nlhs, mxArray* plhs[], int nrhs, const mxArray* prhs[], jvxBool& dedicatedReturn, int offsetlhs = 0, int offsetrhs = 0);

	// Interface == AYF::IjvxHiddenInterface ==
	jvxErrorType request_hidden_interface(jvxInterfaceType, jvxHandle**) override;
	jvxErrorType return_hidden_interface(jvxInterfaceType, jvxHandle*) override;
	jvxErrorType object_hidden_interface(AYF::IjvxObject** objRef) override;

	// Interface == AYF::IjvxToolsHost ==
	jvxErrorType number_tools(const jvxComponentIdentification&, jvxSize* num) override;
	jvxErrorType identification_tool(const jvxComponentIdentification&, jvxSize idx, jvxApiString* description, jvxApiString* descriptor, jvxBool* multipleInstances) override;
	jvxErrorType reference_tool(const jvxComponentIdentification&, AYF::IjvxObject** theObject,
		jvxSize filter_id, const char* filter_descriptor, jvxBitField filter_stateMask = (jvxBitField)JVX_STATE_DONTCARE,
		AYF::IjvxReferenceSelector* decider = nullptr) override;
	jvxErrorType return_reference_tool(const jvxComponentIdentification&, AYF::IjvxObject* theObject) override;
	jvxErrorType instance_tool(jvxComponentType, AYF::IjvxObject** theObject, jvxSize filter_id, const char* filter_descriptor) override;
	jvxErrorType return_instance_tool(jvxComponentType tp, AYF::IjvxObject* theObject, jvxSize filter_id, const char* filter_descriptor) override;

	jvxErrorType request_reference_object(AYF::IjvxObject** obj) override;
	jvxErrorType return_reference_object(AYF::IjvxObject* obj) override;

	virtual void init_tech_component() = 0;
	virtual void term_tech_component() = 0;


};

#endif