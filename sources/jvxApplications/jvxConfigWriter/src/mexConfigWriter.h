#ifndef __MEXFILEWRITER_H__
#define __MEXFILEWRITER_H__

#include <vector>
#include "jvx.h"
#include "mexConstants.h"
#include "CjvxCToMatlabConverter.h"

/**
 * Object to wrap the fileReading functionality. This class dispatches 
 * MEX functioncalls to the underlying library component for fileReading
 *///=================================================================
class mexConfigWriter: public CjvxCToMatlabConverter
{
	struct
	{
		AYF::IjvxConfigProcessor* theHdl;
		AYF::IjvxObject* theObj;
	} theWriter;


public:

	//! Constructor
	mexConfigWriter(void);

	jvxErrorType init();
	//! Destructor
	~mexConfigWriter(void);

	jvxErrorType terminate();

	jvxErrorType produceFile(std::string fName, const mxArray* inputStruct, mxArray*& returnStruct, const std::string& fldName = "MAIN_SECTION");
	
	jvxErrorType writeStruct(const mxArray* inputStruct, AYF::IjvxConfigProcessor* process, jvxConfigData* theSectionAll);
	
	jvxErrorType writeNumeric(const mxArray* inputStruct, AYF::IjvxConfigProcessor* processor, jvxConfigData*& theSectionWriteTo, std::string name);

	jvxErrorType writeCharacter(const mxArray* inputStruct, AYF::IjvxConfigProcessor* processor, jvxConfigData*& theSectionWriteTo, std::string name);

	jvxErrorType writeCell(const mxArray* inputStruct, AYF::IjvxConfigProcessor* process, jvxConfigData*& theSectionWriteTo, std::string name);


	jvxErrorType decideType(const mxArray* inputStruct, AYF::IjvxConfigProcessor* processor, jvxConfigData*& theSectionProduce, std::string name);

};

#endif
