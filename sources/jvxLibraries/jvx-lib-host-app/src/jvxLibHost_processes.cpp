#include "jvxLibHost.h"

jvxErrorType
jvxLibHost::process_access(jvxSize uId, jvxSize* catId, jvxApiString* astr, AYF::IjvxConnectionIterator** itRet)
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	AYF::IjvxDataConnectionProcess* proc = nullptr;
	AYF::IjvxConnectionIterator* it = nullptr;
	if (synchronize_thread_enter())
	{
		AYF::IjvxDataConnections* datConnPtr = nullptr;
		if (involvedHost.hHost)
		{
			datConnPtr = reqInterface<AYF::IjvxDataConnections>(involvedHost.hHost);
			if (datConnPtr)
			{
				res = datConnPtr->reference_connection_process_uid(uId, &proc);
				if (proc)
				{
					proc->category_id(catId);
					proc->iterator_chain(itRet);
					proc->description(astr);
					datConnPtr->return_reference_connection_process(proc);
				}
				proc = nullptr;
				retInterface<AYF::IjvxDataConnections>(involvedHost.hHost, datConnPtr);
			}
		}
		synchronize_thread_leave();
	}
	return res;
}

jvxErrorType
jvxLibHost::process_decode_iterator(AYF::IjvxConnectionIterator* it, 
	jvxComponentIdentification* retCp, jvxSize* numBranch, jvxApiString* modName, jvxApiString* description, jvxApiString* lContext)
{
	jvx_reference_iterator_multi(it, retCp, modName, description, lContext);
	if (numBranch)
	{
		it->number_next(numBranch);
	}
	return JVX_NO_ERROR;
}

jvxErrorType
jvxLibHost::process_next_iterator_handle(AYF::IjvxConnectionIterator* it, AYF::IjvxConnectionIterator** next, jvxSize id, jvxApiString* nmOcon, jvxApiString* nmIcon)
{
	return it->reference_next_handle(id, next, nmOcon, nmIcon);
}

/*
jvxErrorType
jvxLibHost::process_next_iterator_ocon_name(AYF::IjvxConnectionIterator* it, jvxApiString* nmOcon, jvxSize id)
{
	return it->reference_next_ocon_name(id, nmOcon);
}
*/

jvxErrorType 
jvxLibHost::process_system_ready(jvxApiString* astr)
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	AYF::IjvxDataConnectionProcess* proc = nullptr;
	AYF::IjvxConnectionIterator* it = nullptr;
	if (synchronize_thread_enter())
	{
		AYF::IjvxDataConnections* datConnPtr = nullptr;
		if (involvedHost.hHost)
		{
			datConnPtr = reqInterface<AYF::IjvxDataConnections>(involvedHost.hHost);
			if (datConnPtr)
			{
				res = datConnPtr->ready_for_start(astr);
				retInterface<AYF::IjvxDataConnections>(involvedHost.hHost, datConnPtr);
			}
		}
		synchronize_thread_leave();
	}
	return res;
}