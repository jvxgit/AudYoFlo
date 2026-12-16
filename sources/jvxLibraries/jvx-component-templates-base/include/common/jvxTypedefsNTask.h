#ifndef _JVXTYPEDEFSNTASK_H__
#define _JVXTYPEDEFSNTASK_H__

namespace AYF {

struct jvxOneConnectorDefine
	{
		jvxSize idCon;
		std::string nmConnector;
		AYF::IjvxConnectionMaster* assocMaster;

		jvxOneConnectorDefine()
		{
			idCon = JVX_SIZE_UNSELECTED;
			assocMaster = NULL;
		}
	};

	class CjvxInputConnectorNtask;
	class CjvxOutputConnectorNtask;

	class jvxOneConnectorTask
	{
	public:
		jvxOneConnectorDefine inputConnector;
		jvxOneConnectorDefine outputConnector;
		CjvxInputConnectorNtask* icon;
		CjvxOutputConnectorNtask* ocon;

		jvxOneConnectorTask()
		{
			icon = NULL;
			ocon = NULL;
		};
	} ;

	

} // namespace AYF
#endif
	