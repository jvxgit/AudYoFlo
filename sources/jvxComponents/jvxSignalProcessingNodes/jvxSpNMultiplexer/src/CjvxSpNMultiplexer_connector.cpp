#include "CjvxSpNMultiplexer.h"

CjvxSpNMultiplexerOutputConnector::CjvxSpNMultiplexerOutputConnector(CjvxSpNMultiplexer* parentArg, jvxSize idxArg) :
	AYF::CjvxSingleOutputConnector(false), parent(parentArg), idx(idxArg)
{
	// Each connector can be connected exactly once
	allowSingleConnect = true;
}

jvxErrorType
CjvxSpNMultiplexerOutputConnector::available_to_connect_ocon()
{
	jvxErrorType res = parent->check_output_connector_available(this, nullptr);
	if (res == JVX_NO_ERROR)
	{
		res = AYF::CjvxSingleOutputConnector::available_to_connect_ocon();
	}
	return res;
}

jvxErrorType
CjvxSpNMultiplexerOutputConnector::select_connect_ocon(AYF::IjvxConnectorBridge* obj, AYF::IjvxConnectionMaster* master,
	AYF::IjvxDataConnectionCommon* ass_connection_common, AYF::IjvxOutputConnector** replace_connector)
{
	jvxErrorType res = parent->check_output_connector_available(this, ass_connection_common);
	if (res == JVX_NO_ERROR)
	{
		res = AYF::CjvxSingleOutputConnector::select_connect_ocon(obj, master, ass_connection_common, replace_connector);
	}
	return res;
}
