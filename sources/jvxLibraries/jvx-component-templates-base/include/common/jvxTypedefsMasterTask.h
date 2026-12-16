#ifndef __JVXTYPEDEFSMASTERTASK_H__
#define __JVXTYPEDEFSMASTERTASK_H__

namespace AYF {

struct jvxOneMasterTask
	{
		std::string nmMaster;
		std::string nmConnector;
		jvxSize idCntxt;
		AYF::IjvxConnectionMaster* theMaster;
	public:
		jvxOneMasterTask()
		{
			idCntxt = JVX_SIZE_UNSELECTED;
			theMaster = NULL;
		};
	} ;
	
	typedef struct
	{
		JVX_MUTEX_HANDLE mut_hookup;
		jvxBitField flags_hookup;

		std::vector<jvxOneMasterTask> fixedMaster;
		// std::vector<jvxOneVariableConnectorTaskDefinition> variableTasksDefines;
	} jvxOneMasterCollection;
	

} // namespace AYF
#endif