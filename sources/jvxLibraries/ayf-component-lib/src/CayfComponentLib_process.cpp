#include "CayfComponentLib.h"

jvxErrorType
CayfComponentLib::readBackProcessingParameters(
	int& numInChans,
	int& numOutChans,
	int& bSize,
	int& sRate,
	jvxDataFormat& format,
	jvxDataFormatGroup formGroup)
{
	bSize = procParams.bSize;
	numInChans = procParams.numInChans;
	numOutChans = procParams.numOutChans;
	sRate = procParams.sRate;
	format = procParams.format;
	formGroup = procParams.formGroup;
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLib::is_ready(jvxApiString& reason_if_not_astr)
{
	jvxErrorType res = JVX_ERROR_NOT_READY;
	AYF::IjvxDataConnections* theConnections = NULL;
	
	theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
	if (theConnections)
	{
		res = theConnections->ready_for_start(uId_process, &reason_if_not_astr);
		retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
	}
	return res;
}

jvxErrorType
CayfComponentLib::deployProcParametersStartProcessor(jvxSize numInChans, 
	jvxSize numOutChans, jvxSize bSize, jvxSize sRate,
	jvxDataFormat format, jvxDataFormatGroup formGroup,
	std::function<jvxErrorType(AYF::IjvxDataConnectionProcess* pExt)> cbBeforeStart,
	jvxCBool deployAndStart)
{
	jvxErrorType resC = JVX_NO_ERROR;
	JVX_CONNECTION_FEEDBACK_TYPE_DEFINE(fdb);
	AYF::IjvxDataConnections* theConnections = NULL;
	AYF::IjvxDataConnectionProcess* theProc = NULL;
	jvxApiString astr;
	theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
	if (theConnections)
	{
		resC = theConnections->reference_connection_process_uid(uId_process, &theProc);
		if (resC != JVX_NO_ERROR)
		{
			goto exit_error;
		}

		procParams.bSize = bSize;
		procParams.numInChans = numInChans;
		procParams.numOutChans = numOutChans;
		procParams.sRate = sRate;
		
		procParams.format = format;
		procParams.formGroup = formGroup;		

		_common_set_ocon.theData_out.con_params.buffersize = procParams.bSize;
		_common_set_ocon.theData_out.con_params.segmentation.x = procParams.bSize;
		_common_set_ocon.theData_out.con_params.number_channels = procParams.numInChans;
		_common_set_ocon.theData_out.con_params.segmentation.y = 1;
		_common_set_ocon.theData_out.con_params.rate = procParams.sRate;

		// To enter the AudYoFLo system, use these parameters
		_common_set_ocon.theData_out.con_params.format = JVX_DATAFORMAT_DATA;
		_common_set_ocon.theData_out.con_params.format_group = JVX_DATAFORMAT_GROUP_AUDIO_PCM_NONINTERLEAVED;

		// Take over processing parameters
		neg_input._set_parameters_fixed(procParams.numOutChans, procParams.bSize, procParams.sRate, JVX_DATAFORMAT_DATA,
			JVX_DATAFORMAT_GROUP_AUDIO_PCM_NONINTERLEAVED);

		neg_output._set_parameters_fixed(procParams.numInChans, procParams.bSize, procParams.sRate, JVX_DATAFORMAT_DATA,
			JVX_DATAFORMAT_GROUP_AUDIO_PCM_NONINTERLEAVED);

		// resC = theProc->test_chain(true JVX_CONNECTION_FEEDBACK_CALL_A(fdb));
		jvxSize numTested = 0;
		resC = theConnections->add_process_test(uId_process, &numTested, true);
		if (resC != JVX_NO_ERROR)
		{
			goto exit_error;
		}

		/*
		if (this->)
		{
			ptr_callback_multipurpose(ayfVoidPvoidDefinition::AYF_VOID_PVOID_ID_BEFORE_START, prv_callback_multipurpose, process);
		*/
		genComponentLib::status.errorcode_test.value = jvxErrorType_descr(resC);
		genComponentLib::status.errordescription_test.value.clear();

		resC = theConnections->ready_for_start(uId_process , &astr);
		if (resC != JVX_NO_ERROR)
		{
			std::cout << "Subsystem not ready, reason: <" << astr.std_str() << ">." << std::endl;
			genComponentLib::status.errorcode_test.value = jvxErrorType_descr(resC);
			genComponentLib::status.errordescription_test.value = astr.std_str();
			goto exit_error;
		}
		else
		{
			std::cout << "Subsystem ready for processing!" << std::endl;
		}

		// =============================================================================
		// Here, we may playce a point to divide startup into two phases
		// =============================================================================
		activatedDeployAndStart = false;
		if (deployAndStart == c_true)
		{
			if (cbBeforeStart)
			{
				AYF::IjvxDataConnectionProcess* proc = nullptr;
				theConnections->reference_connection_process_uid(uId_process, &proc);
				if (proc)
				{
					cbBeforeStart(proc);
					theConnections->return_reference_connection_process(proc);
				}
			}
			startCbCalled = true;

			resC = this->prepare();
			assert(resC == JVX_NO_ERROR);
			resC = theProc->prepare_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
			if (resC != JVX_NO_ERROR)
			{
				goto exit_error;
			}

			resC = this->start();
			assert(resC == JVX_NO_ERROR);
			resC = theProc->start_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
			if (resC != JVX_NO_ERROR)
			{
				goto exit_error;
			}

			activatedDeployAndStart = true;
		}
		theConnections->return_reference_connection_process(theProc);
		retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);

		// this->on_entry_node_started();
	}
	return JVX_NO_ERROR;

exit_error:
	if (theConnections)
	{
		if (theProc)
		{
			theConnections->return_reference_connection_process(theProc);
		}
		retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
	}
	return resC;
}

jvxErrorType
CayfComponentLib::triggerStart(std::function<jvxErrorType(AYF::IjvxDataConnectionProcess* pExt)> cbBeforeStart)
{
	jvxErrorType resC = JVX_ERROR_WRONG_STATE_SUBMODULE;
	JVX_CONNECTION_FEEDBACK_TYPE_DEFINE(fdb);
	AYF::IjvxDataConnections* theConnections = NULL;
	AYF::IjvxDataConnectionProcess* theProc = NULL;
	jvxApiString astr;

	theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
	if (theConnections)
	{
		if (!activatedDeployAndStart)
		{
			if (cbBeforeStart)
			{
				AYF::IjvxDataConnectionProcess* proc = nullptr;
				theConnections->reference_connection_process_uid(uId_process, &proc);
				if (proc)
				{
					cbBeforeStart(proc);
					theConnections->return_reference_connection_process(proc);
				}
			}
			startCbCalled = true;

			theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
			if (theConnections)
			{
				resC = theConnections->reference_connection_process_uid(uId_process, &theProc);
				if (resC != JVX_NO_ERROR)
				{
					goto exit_error;
				}

				resC = this->prepare();
				assert(resC == JVX_NO_ERROR);
				resC = theProc->prepare_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
				if (resC != JVX_NO_ERROR)
				{
					goto exit_error;
				}

				resC = this->start();
				assert(resC == JVX_NO_ERROR);
				resC = theProc->start_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
				if (resC != JVX_NO_ERROR)
				{
					goto exit_error;
				}

				theConnections->return_reference_connection_process(theProc);
			}
		}
		retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
	}
	return resC;

exit_error:
	if (theConnections)
	{
		if (theProc)
		{
			theConnections->return_reference_connection_process(theProc);
		}
		retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
	}
	return resC;
}

jvxErrorType 
CayfComponentLib::process_one_buffer_interleaved(
	jvxData* inInterleaved, jvxSize numSamplesIn, jvxSize numChannelsIn,
	jvxData* outInterleaved, jvxSize numSamplesOut, jvxSize numChannelsOut)
{
	jvxSize i;
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	jvxState stat = JVX_STATE_NONE;
	this->state(&stat); 
	if (stat != JVX_STATE_PROCESSING)
	{
		return JVX_ERROR_NOT_READY;
	}

	// =======================================================================================================
	// Some basic integrity checking
	// =======================================================================================================
	assert(numSamplesIn ==
		(_common_set_ocon.theData_out.con_params.number_channels * _common_set_ocon.theData_out.con_params.buffersize));

	assert(numSamplesOut == 
		(_common_set_icon.theData_in->con_params.number_channels * _common_set_icon.theData_in->con_params.buffersize));

	assert(numChannelsIn == _common_set_ocon.theData_out.con_params.number_channels);
	assert(numChannelsOut == _common_set_icon.theData_in->con_params.number_channels);
	// =======================================================================================================

	if (_common_set_ocon.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon.theData_out.con_link.connect_to->process_start_icon();
		if (res == JVX_NO_ERROR)
		{
			jvxSize idxToProc = *_common_set_ocon.theData_out.con_pipeline.idx_stage_ptr;
			jvxData** bufsToNode = (jvxData**)_common_set_ocon.theData_out.con_data.buffers[idxToProc];

			// Interleaved to non-interleaved
			for (i = 0; i < numChannelsIn; i++)
			{
				jvx_convertSamples_from_to<jvxData>(inInterleaved, bufsToNode[i], procParams.bSize, i, numChannelsIn, 0, 1);
			}

			/*============ PASS SAMPLES TO PROCESSING UNIT ==================*/
			res = _common_set_ocon.theData_out.con_link.connect_to->process_buffers_icon();
			assert(res == JVX_NO_ERROR);

			jvxSize idxFromProc = *_common_set_icon.theData_in->con_pipeline.idx_stage_ptr;
			jvxData** bufsFromNode = (jvxData**)_common_set_icon.theData_in->con_data.buffers[idxFromProc];
			// Non-interleaved to interleaved
			for (i = 0; i < numChannelsOut; i++)
			{
				jvx_convertSamples_from_to<jvxData>(bufsFromNode[i], outInterleaved, procParams.bSize, 0, 1, i, numChannelsOut);
			}
			res = _common_set_ocon.theData_out.con_link.connect_to->process_stop_icon();
		}
	}
	assert(res == JVX_NO_ERROR);
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLib::process_one_buffer_noninterleaved(
	jvxData** inNonInterleaved, jvxSize numSamplesIn, jvxSize numChannelsIn,
	jvxData** outNonInterleaved, jvxSize numSamplesOut, jvxSize numChannelsOut)
{
	jvxSize i;
	jvxErrorType res = JVX_ERROR_INVALID_SETTING;
	jvxState stat = JVX_STATE_NONE;
	this->state(&stat);
	if (stat != JVX_STATE_PROCESSING)
	{
		return JVX_ERROR_NOT_READY;
	}

	// =======================================================================================================
	// Some basic integrity checking
	// =======================================================================================================
	assert(numSamplesIn == _common_set_ocon.theData_out.con_params.buffersize);
	assert(numSamplesOut == _common_set_icon.theData_in->con_params.buffersize);
	assert(numChannelsIn == _common_set_ocon.theData_out.con_params.number_channels);
	assert(numChannelsOut == _common_set_icon.theData_in->con_params.number_channels);
	// =======================================================================================================

	if (_common_set_ocon.theData_out.con_link.connect_to)
	{
		res = _common_set_ocon.theData_out.con_link.connect_to->process_start_icon();
		if (res == JVX_NO_ERROR)
		{
			jvxSize idxToProc = *_common_set_ocon.theData_out.con_pipeline.idx_stage_ptr;
			jvxData** bufsToNode = (jvxData**)_common_set_ocon.theData_out.con_data.buffers[idxToProc];

			// Interleaved to non-interleaved
			for (i = 0; i < numChannelsIn; i++)
			{
				jvx_convertSamples_from_to<jvxData>(inNonInterleaved[i], bufsToNode[i], procParams.bSize, i, 1, 0, 1);
			}

			/*============ PASS SAMPLES TO PROCESSING UNIT ==================*/
			res = _common_set_ocon.theData_out.con_link.connect_to->process_buffers_icon();
			assert(res == JVX_NO_ERROR);

			jvxSize idxFromProc = *_common_set_icon.theData_in->con_pipeline.idx_stage_ptr;
			jvxData** bufsFromNode = (jvxData**)_common_set_icon.theData_in->con_data.buffers[idxFromProc];
			// Non-interleaved to interleaved
			for (i = 0; i < numChannelsOut; i++)
			{
				jvx_convertSamples_from_to<jvxData>(bufsFromNode[i], outNonInterleaved[i], procParams.bSize, 0, 1, i, 1);
			}
			res = _common_set_ocon.theData_out.con_link.connect_to->process_stop_icon();
		}
	}
	assert(res == JVX_NO_ERROR);
	return JVX_NO_ERROR;
}

jvxErrorType
CayfComponentLib::triggerStop(std::function<void(AYF::IjvxDataConnectionProcess* pExt)> cbStopped)
{
	jvxErrorType resC = JVX_NO_ERROR;
	JVX_CONNECTION_FEEDBACK_TYPE_DEFINE(fdb);
	AYF::IjvxDataConnections* theConnections = NULL;
	AYF::IjvxDataConnectionProcess* theProc = NULL;
	jvxState stat = JVX_STATE_NONE;

	theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
	if (theConnections)
	{
		if (!activatedDeployAndStart)
		{
			theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
			assert(theConnections);

			this->state(&stat);
			if (stat > JVX_STATE_ACTIVE)
			{
				resC = theConnections->reference_connection_process_uid(uId_process, &theProc);
				assert(resC == JVX_NO_ERROR);
				assert(theProc);

				if (stat > JVX_STATE_PREPARED)
				{
					resC = theProc->stop_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
					assert(resC == JVX_NO_ERROR);
					resC = this->stop();
					assert(resC == JVX_NO_ERROR);
				}

				this->state(&stat);

				if (stat > JVX_STATE_ACTIVE)
				{
					resC = theProc->postprocess_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
					assert(resC == JVX_NO_ERROR);
					resC = this->postprocess();
					assert(resC == JVX_NO_ERROR);
				}

				if (startCbCalled)
				{
					if (cbStopped)
					{
						if (theProc)
						{
							cbStopped(theProc);
						}
					}
					startCbCalled = false;
				}
				theConnections->return_reference_connection_process(theProc);
			}
		}
		else
		{
			resC = JVX_ERROR_WRONG_STATE;
		}
	}
	retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
	return resC;
}

jvxErrorType
CayfComponentLib::stopProcessor(std::function<void(AYF::IjvxDataConnectionProcess* pExt)> cbStopped)
{
	jvxErrorType resC = JVX_NO_ERROR;
	JVX_CONNECTION_FEEDBACK_TYPE_DEFINE(fdb);
	AYF::IjvxDataConnections* theConnections = NULL;
	AYF::IjvxDataConnectionProcess* theProc = NULL;
	jvxState stat = JVX_STATE_NONE;

	theConnections = reqInterface<AYF::IjvxDataConnections>(this->hostRef);
	assert(theConnections);

	this->state(&stat);
	if (stat > JVX_STATE_ACTIVE)
	{
		resC = theConnections->reference_connection_process_uid(uId_process, &theProc);
		assert(resC == JVX_NO_ERROR);
		assert(theProc);

		if (stat > JVX_STATE_PREPARED)
		{
			resC = theProc->stop_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
			assert(resC == JVX_NO_ERROR);
			resC = this->stop();
			assert(resC == JVX_NO_ERROR);
		}

		this->state(&stat);

		if (stat > JVX_STATE_ACTIVE)
		{
			resC = theProc->postprocess_chain(JVX_CONNECTION_FEEDBACK_CALL(fdb));
			assert(resC == JVX_NO_ERROR);
			resC = this->postprocess();
			assert(resC == JVX_NO_ERROR);
		}
	
		if (startCbCalled)
		{
			if (cbStopped)
			{
				if (theProc)
				{
					cbStopped(theProc);
				}
			}
			startCbCalled = false;
		}
		theConnections->return_reference_connection_process(theProc);
	}

	retInterface<AYF::IjvxDataConnections>(this->hostRef, theConnections);
	procParams.reset();
	return JVX_NO_ERROR;
}

