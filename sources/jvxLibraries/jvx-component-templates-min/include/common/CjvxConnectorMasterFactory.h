#ifndef __CJVXCONNECTORMASTERFACTORY_H__
#define __CJVXCONNECTORMASTERFACTORY_H__

#include "jvx.h"
#include <map>

namespace AYF {

class CjvxConnectionMasterFactory
{
private:

protected:
	struct oneMasterElement
	{
		AYF::IjvxConnectionMaster* theMaster;
		std::string descror;
		jvxSize refCnt;
	public:
		oneMasterElement()
		{
			theMaster = NULL;
			refCnt = 0;
		};
	} ;
	
	struct
	{
		std::map<AYF::IjvxConnectionMaster*, oneMasterElement> masters;
		jvxState theStatus;
	} _common_set_conn_master_factory;

	CjvxConnectionMasterFactory();
	
	~CjvxConnectionMasterFactory();

	jvxErrorType _activate_master_factory(AYF::IjvxObject* theRefObject);

	jvxErrorType _deactivate_master_factory();

	jvxErrorType _number_connector_masters(jvxSize* num_masters);

	jvxErrorType _reference_connector_master(jvxSize idx, AYF::IjvxConnectionMaster** ref);

	jvxErrorType _return_reference_connector_master(AYF::IjvxConnectionMaster* ref);
};

#define JVX_ACTIVATE_DEFAULT_ONE_CONNECTOR_MASTER(obj, name) \
	{ \
		AYF::CjvxConnectionMaster::_init_master(obj, name, static_cast<AYF::IjvxConnectionMasterFactory*>(this)); \
		oneMasterElement newElm; \
		newElm.descror = "default"; \
		newElm.theMaster = static_cast<AYF::IjvxConnectionMaster*>(this); \
		_common_set_conn_master_factory.masters[newElm.theMaster] = newElm; \
		AYF::CjvxConnectionMasterFactory::_activate_master_factory(static_cast<AYF::IjvxObject*>(this)); \
	}


#define JVX_DEACTIVATE_DEFAULT_ONE_CONNECTOR_MASTER() \
	{ \
		AYF::CjvxConnectionMasterFactory::_deactivate_master_factory(); \
		_common_set_conn_master_factory.masters.clear(); \
		AYF::CjvxConnectionMaster::_terminate_master(); \
	}



} // namespace AYF
#endif
