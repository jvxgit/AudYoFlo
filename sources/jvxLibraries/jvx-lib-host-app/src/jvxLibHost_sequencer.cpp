#include "jvxLibHost.h"

jvxErrorType
jvxLibHost::sequencer_status(jvxSequencerStatus* stat)
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	if (synchronize_thread_enter())
	{
		AYF::IjvxSequencer* seqPtr = nullptr;
		if (involvedHost.hHost)
		{
			seqPtr = reqInterface<AYF::IjvxSequencer>(involvedHost.hHost);
			if (seqPtr)
			{
				res = seqPtr->status_process(stat, nullptr, nullptr, nullptr, nullptr);
				retInterface<AYF::IjvxSequencer>(involvedHost.hHost, seqPtr);
			}
		}
		synchronize_thread_leave();
	}
	return res;
}

jvxErrorType
jvxLibHost::sequencer_start(jvxSize granularity_state_report)
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	if (synchronize_thread_enter())
	{
		AYF::IjvxSequencer* seqPtr = nullptr;
		jvxSequencerStatus stat = JVX_SEQUENCER_STATUS_NONE;
		if (involvedHost.hHost)
		{
			seqPtr = reqInterface<AYF::IjvxSequencer>(involvedHost.hHost);
			if (seqPtr)
			{
				// Install the rendering targets of the existing plot textures. Textures created later
				// install their rendering targets themselves.
				pixbuffer_install_all();

				res = seqPtr->run_process(static_cast<AYF::IjvxSequencer_report*>(this),
					JVX_SEQUENCER_EVENT_REPORT_ALL,
					granularity_state_report);
				if (res == JVX_NO_ERROR)
				{
					extPixBuffer.processingActive = true;
				}
				else
				{
					pixbuffer_uninstall_all();
				}
				JVX_GET_TICKCOUNT_US_GET_CURRENT(&seq_timestap_data);
				retInterface<AYF::IjvxSequencer>(involvedHost.hHost, seqPtr);
			}
		}
		synchronize_thread_leave();
	}
	return res;
}

jvxErrorType 
jvxLibHost::sequencer_stop()
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	if (synchronize_thread_enter())
	{
		AYF::IjvxSequencer* seqPtr = nullptr;
		if (involvedHost.hHost)
		{
			seqPtr = reqInterface<AYF::IjvxSequencer>(involvedHost.hHost);
			if (seqPtr)
			{
				// Remove the rendering targets of plot textures before the stop is triggered
				pixbuffer_uninstall_on_stop();

				res = seqPtr->trigger_abort_process();
				retInterface<AYF::IjvxSequencer>(involvedHost.hHost, seqPtr);
			}
		}
		synchronize_thread_leave();
	}
	return res;
}

jvxErrorType
jvxLibHost::sequencer_ack_stop()
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	if (synchronize_thread_enter())
	{
		AYF::IjvxSequencer* seqPtr = nullptr;
		if (involvedHost.hHost)
		{
			seqPtr = reqInterface<AYF::IjvxSequencer>(involvedHost.hHost);
			if (seqPtr)
			{
				res = seqPtr->acknowledge_completion_process();
				retInterface<AYF::IjvxSequencer>(involvedHost.hHost, seqPtr);

				// Processing has stopped: release the rendering targets of plot textures
				if (res == JVX_NO_ERROR)
				{
					extPixBuffer.processingActive = false;
					pixbuffer_uninstall_all();
				}
			}
		}
		synchronize_thread_leave();
	}
	return res;
}

jvxErrorType
jvxLibHost::sequencer_trigger()
{
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	if (synchronize_thread_enter())
	{
		AYF::IjvxSequencer* seqPtr = nullptr;
		if (involvedHost.hHost)
		{
			jvxSequencerStatus stat = JVX_SEQUENCER_STATUS_NONE;
			seqPtr = reqInterface<AYF::IjvxSequencer>(involvedHost.hHost);
			if (seqPtr)
			{
				res = JVX_ERROR_WRONG_STATE;
				seqPtr->status_process(&stat, nullptr, nullptr, nullptr, nullptr);
				if (stat != JVX_SEQUENCER_STATUS_NONE)
				{
					jvxTick tt = JVX_GET_TICKCOUNT_US_GET_CURRENT(&seq_timestap_data);
					res = seqPtr->trigger_step_process_extern(tt);
					if ((res == JVX_ERROR_PROCESS_COMPLETE) || (res == JVX_ERROR_ABORT))
					{
						seqPtr->trigger_complete_process_extern(tt);
					}
				}
				retInterface<AYF::IjvxSequencer>(involvedHost.hHost, seqPtr);
			}
		}
		synchronize_thread_leave();
	}
	return res;
}
