#ifndef __CJVXDATACONNECTIONSGROUP_INOUT_H__
#define __CJVXDATACONNECTIONSGROUP_INOUT_H__

#include "common/CjvxConnectionMaster.h"
#include "common/CjvxInputOutputConnector.h"
#include "common/CjvxConnectorFactory.h"
#include "common/CjvxObject.h"

#include "jvxHosts/CjvxDataConnectionsGroup_types.h"

// ================================================================================================
namespace AYF {

template<class T> class oneIOConnector  
{
public:
	T* iocon;
	jvxSize refCnt;
	oneIOConnector()
	{
		iocon = NULL;
		refCnt = 0;
	};
};

class CjvxDataConnectionsGroup_external : public AYF::IjvxConnectorFactory
{
	friend class CjvxDataConnectionsGroup;

public:

private:
	
	AYF::IjvxObject* refObject;
	std::map<jvxHandle*, oneIOConnector<AYF::IjvxInputConnector> > input_connectors;
	std::map<jvxHandle*, oneIOConnector<AYF::IjvxOutputConnector> > output_connectors;

public:
	CjvxDataConnectionsGroup_external();
	~CjvxDataConnectionsGroup_external();

	jvxErrorType set_object_ref(AYF::IjvxObject* objRefPass);

	jvxErrorType add_outside_input_connector(AYF::IjvxInputConnector* icon);
	jvxErrorType add_outside_output_connector(AYF::IjvxOutputConnector* icon);

	jvxErrorType rem_outside_input_connector(AYF::IjvxInputConnector* icon);
	jvxErrorType rem_outside_output_connector(AYF::IjvxOutputConnector* ocon);

	virtual jvxErrorType JVX_CALLINGCONVENTION request_reference_object(AYF::IjvxObject** obj) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_object(AYF::IjvxObject* obj) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION number_input_connectors(jvxSize* num_in_connectors) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION reference_input_connector(jvxSize idx, AYF::IjvxInputConnectorSelect** ref)override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_input_connector(AYF::IjvxInputConnectorSelect* ref) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION number_output_connectors(jvxSize* num_out_connectors) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION reference_output_connector(jvxSize idx, AYF::IjvxOutputConnectorSelect** ref) override;
	virtual jvxErrorType JVX_CALLINGCONVENTION return_reference_output_connector(AYF::IjvxOutputConnectorSelect* ref) override;
};


} // namespace AYF
#endif
