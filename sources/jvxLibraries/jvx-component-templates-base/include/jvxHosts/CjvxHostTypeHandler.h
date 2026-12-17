#ifndef __CJVXHOSTTYPEHANDLER_H__
#define __CJVXHOSTTYPEHANDLER_H__

#include "jvx.h"
#include "CjvxHostInteraction.h"

	// >>>>>>>>>>>>>>>>>>>>>>>>

namespace AYF {

	struct oneTechnology
	{
		jvxOneComponentModuleWrap common;
		AYF::IjvxTechnology* theHandle_single; // In case multiple objects are not allowed, always return this, otherwise, always return a new instance
		oneTechnology()
		{
			theHandle_single = NULL;
		}
	} ;

	struct oneExternalTechnology
	{
		AYF::IjvxTechnology* theHandle_single; // In case multiple objects are not allowed, always return this, otherwise, always return a new instance
		oneExternalTechnology()
		{
			theHandle_single = NULL;
		}
	};

	struct oneSelectedDevice
	{
		AYF::IjvxDevice* dev;
		AYF::IjvxConnectorFactory* cfac;
		AYF::IjvxConnectionMasterFactory* mfac;
		jvxSize uid = JVX_SIZE_UNSELECTED;
		oneSelectedDevice()
		{
			dev = NULL;
			cfac = NULL;
			mfac = NULL;
		}
	} ;

	struct oneSelectedTechnology
	{
		AYF::IjvxTechnology* theHandle_shortcut_tech;
		jvxSize idSel;
		std::string nmExternal;
		jvxSize uid = JVX_SIZE_UNSELECTED;
		std::vector<oneSelectedDevice> theHandle_shortcut_dev;
		jvxSize numSubSlotsMax;
		oneSelectedTechnology()
		{
			theHandle_shortcut_tech = NULL;
			idSel = JVX_SIZE_UNSELECTED;
			numSubSlotsMax = 0;
		}
	};

	struct technologiesT
	{
		std::vector<oneTechnology> availableTechnologies;
		std::vector<oneExternalTechnology> externalTechnologies;
		std::vector<oneSelectedTechnology> selTech;
		jvxSize numSlotsMax;
		jvxSize numSubSlotsMaxDefault;

		// For slotId a number of subslots!
		// This field will be cleared when the hosttype handler is reallocated
		std::map<jvxSize, jvxSize> numSubSlotsMax_spec;
		technologiesT()
		{
			numSlotsMax = 0;
			numSubSlotsMaxDefault = 0;
		};
	};

	// >>>>>>>>>>>>>>>>>>>>>>>>
	// >>>>>>>>>>>>>>>>>>>>>>>>

	// ======================================================================

class CjvxHostTypeHandler: public CjvxHostInteraction
{
protected:

	struct oneExtComponent
	{
		AYF::IjvxObject* obj = nullptr;
		std::string registerToken;
	};

	struct oneDynExtModule
	{
		std::string moduleName;
		std::list<oneExtComponent> associatedExternalComponents;
	};

	struct oneDynExtCfg
	{
		std::string moduleName;
		std::string cfgString;
		std::string fName;
		int lineNo = 0;
		jvxSize refCnt = 0;
	};

	typedef struct
	{
		technologiesT technologyInstances;
		jvxComponentType selector[2];
		jvxComponentTypeClass classType;
		jvxComponentTypeClass childClassType;
		std::string description;
		std::string tokenInConfigFile;
	} oneTechnologyType;

	struct dynOrigin
	{
		jvxComponentType tp = JVX_COMPONENT_UNKNOWN;
		jvxSize idx = JVX_SIZE_UNSELECTED;
	};

	struct
	{
		std::vector<oneTechnologyType> registeredTechnologyTypes;
		std::vector<oneObjType<AYF::IjvxNode>> registeredNodeTypes;
		std::vector<oneObjType<AYF::IjvxSimpleComponent>> registeredSimpleTypes;
		
		// Extra node list for dynamic objects
		oneObjType<AYF::IjvxNode> storedDynNode;
		std::map<AYF::IjvxNode*, dynOrigin> dynNodesMapping;
	} _common_set_types;

	std::map<std::string, oneDynExtModule> extModuleDefinitions;
	std::map<std::string, oneDynExtCfg> extModulesConfigs;

public:

	CjvxHostTypeHandler();

	~CjvxHostTypeHandler();

	// =================================================================================

	jvxErrorType fwd_add_external_component(CjvxObject * meObj,
		AYF::IjvxObject * theObj, AYF::IjvxGlobalInstance * theGlob, const char* locationDescription, jvxBool allowMultipleInstance,
		jvxInitObject_tp funcInit, jvxTerminateObject_tp funcTerm, jvxComponentType tp) override;

	void fwd_remove_external_component(CjvxObject* meObj, AYF::IjvxObject* theObj) override;

	jvxErrorType fwd_load_all_components(jvxComponentType tp,
		jvxHandle* specCompAdd, jvxBool allowMultipleObjectsAdd,
		AYF::IjvxObject* newObjAdd, AYF::IjvxGlobalInstance* newGlobInstAdd,
		AYF::IjvxPackage* thePack, jvxSize thePackIdx,
		const std::string& fileName,
		jvxInitObject_tp funcInitAdd, jvxTerminateObject_tp funcTermAdd,
		JVX_HMODULE dllHandle, jvxBitField dllProps, jvxSize& numAdded) override;

	void fwd_pre_unload_all_components() override;

	void fwd_unload_all_components() override;

	// =================================================================================
	jvxErrorType _component_class(jvxComponentType tp, jvxComponentTypeClass& tpCls);
	jvxErrorType _add_type_host(AYF::IjvxObject* theObj, jvxComponentType* tp, jvxSize numtp, const char* description, 
		const char* tokenConfig, jvxComponentTypeClass classType, jvxSize numSlotsMax,
		jvxSize numSubSlotsMax, jvxComponentTypeClass childClassType);

	jvxErrorType _number_types_host(jvxSize* num, jvxComponentTypeClass classType);

	jvxErrorType _description_type_host(jvxSize idx, jvxApiString* theDescription, jvxApiString* theTokenInConfig, jvxComponentType* tp, 
		jvxSize numtp, jvxComponentTypeClass classType);

	jvxErrorType _remove_all_host_types();

	jvxErrorType _add_numsubslots_type_host(const jvxComponentIdentification& tp, jvxSize numSubSlotsMax);

};


} // namespace AYF
#endif
