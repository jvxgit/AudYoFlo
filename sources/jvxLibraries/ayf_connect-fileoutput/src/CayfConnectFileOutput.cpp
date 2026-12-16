#include "CayfConnectFileOutput.h"
//  #include "ayfAuNMixer.h"
#include "jvxSpNMixChainEnterLeave.h"

// ========================================================================================================

#define AYF_BINDING_MODULE_NAME "CayfConnectFileOutput"
#define AYF_MODULE_CONTAINER_TYPE CayfConnectFileOutputContainer
#include "ayf-component-entries-tpl.h"

// ========================================================================================================

CayfConnectFileOutputContainer::CayfConnectFileOutputContainer()
{
}

CayfComponentLib*
CayfConnectFileOutputContainer::allocateDeviceObject(int passthroughMode, CayfComponentLibContainer* parent, const char* regTokenArg)
{
	// Embedding is online, let us check what we need to do now
	CayfConnectFileOutput* newInst = nullptr;
	JVX_SAFE_ALLOCATE_OBJECT(newInst, CayfConnectFileOutput(
		"Audio Device Object - LeaveChain", false,
		"audio_leavechain", 0, "ayfConnectLeaveChain",
		JVX_COMPONENT_ACCESS_DYNAMIC_LIB, JVX_COMPONENT_AUDIO_NODE,
		"audio_device/ayfConnectLeaveChain", nullptr, (passthroughMode != 0), parent, regTokenArg));
	return newInst;
}

void
CayfConnectFileOutputContainer::deallocateDeviceObject(CayfComponentLib* delMe)
{
	JVX_SAFE_DELETE_OBJECT(delMe);
}

// ========================================================================================================

CayfConnectFileOutput::CayfConnectFileOutput(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE, jvxBool passthroughModeArg, CayfComponentLibContainer* parent, const char* regTokenArg) :
	CayfComponentLib(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL, parent), passthroughMode(passthroughModeArg)
{
	/*
	modName = "CayfWeaverConnectStarter";
	regToken = modName;
	if (regTokenArg)
	{
		regToken = regTokenArg;
	}
	*/
	mainNodeName = "jvxSpNMixChainEnterLeave";
};

jvxErrorType
CayfConnectFileOutput::allocate_nodes(ayfConnectArgAllocateDeallocate& arg)
{
	jvxSpNMixChainEnterLeave_init(&priObj);
	arg.entryObj = priObj;
	jvxSpNMixChainEnterLeave_init(&secObj);
	arg.subsequentComponents.push_back(secObj);
	return JVX_NO_ERROR;

}

jvxErrorType
CayfConnectFileOutput::deallocate_nodes(ayfConnectArgAllocateDeallocate& arg)
{
	jvxSpNMixChainEnterLeave_terminate(priObj);
	arg.entryObj = nullptr;
	jvxSpNMixChainEnterLeave_terminate(secObj);
	arg.subsequentComponents.clear();
	return JVX_NO_ERROR;
}

jvxErrorType
CayfConnectFileOutput::on_node_state_switch(AYF::IjvxHiddenInterface* hostRef, AYF::IjvxNode* node, jvxStateSwitch sw)
{
	AYF::IjvxProperties* props = nullptr;
	AYF::IjvxManipulate* manIf = nullptr;
	jvxApiString astr;
	jvxVariant val;
	jPAD ident;
	jPD trans;
	jvxSelectionList sel;
	jvxErrorType resL = JVX_NO_ERROR;
	jvxCallManagerProperties callGate;

	switch (sw)
	{
	case JVX_STATE_SWITCH_SELECT:
	{
		// Get the number of output channels towards file output
		jvxSize numChannelsToFileOutput = parent->audio_parameter_on_start().numInChans;
		jvxSize numChannelsFromDevice = 0;

		// Add the sub components
		props = reqInterfaceObj<AYF::IjvxProperties>(node);
		manIf = reqInterfaceObj<AYF::IjvxManipulate>(node);

		assert(props);
		assert(manIf);

		if (node == priObj)
		{
			astr = "MixChain - File Output - mix-in";
			val.assign(&astr);
			resL = manIf->set_manipulate_value(JVX_MANIPULATE_DESCRIPTION, &val);

			ident.reset("/number_channels_side");
			resL = props->set_property(callGate, jPRIO<jvxSize>(numChannelsFromDevice), ident);
			assert(resL == JVX_NO_ERROR);

			jvx_bitZSet(sel.bitFieldSelected(), 0); // <- Input
			ident.reset("/operation_mode");
			resL = props->set_property(callGate, jPROSL(sel), ident, jPD(true));
			assert(resL == JVX_NO_ERROR);
		}

		if (node == secObj)
		{
			astr = "MixChain - File Output - mix-out";
			val.assign(&astr);
			resL = manIf->set_manipulate_value(JVX_MANIPULATE_DESCRIPTION, &val);

			ident.reset("/number_channels_side");
			resL = props->set_property(callGate, jPRIO<jvxSize>(numChannelsToFileOutput), ident);
			assert(resL == JVX_NO_ERROR);

			jvx_bitZSet(sel.bitFieldSelected(), 1); // <- Output
			ident.reset("/operation_mode");
			resL = props->set_property(callGate, jPROSL(sel), ident, jPD(true));
			assert(resL == JVX_NO_ERROR);
		}
	}break;
	}

	return JVX_NO_ERROR;
}
