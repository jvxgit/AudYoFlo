#ifndef __CJVXSPNMEASUREIR_ONEMEASUREMENT_H__
#define __CJVXSPNMEASUREIR_ONEMEASUREMENT_H__

#include "jvx.h"
extern "C"
{
#include "jvx_generator_wave.h"
#include "jvx_measure_ir.h"
#include "jvx_measure_ir_reg.h"
};

#include "jvxSpNMeasureIr_oneMeasurementChannel.h"

#define JVX_COMPOSE_CHANNEL_NAME(id) ("channel_" + jvx_size2String(id))
#define JVX_WAV_READ_WRITE_INTERNAL_BSIZE 1024
#define JVX_NORMALIZE_MIN 0.01
#define JVX_NORMALIZE_MAX_AMP 0.95

//===========================================================================

JVX_INTERFACE IjvxSpNMeasureIr_oneMeasurement_report
{
public:
	virtual ~IjvxSpNMeasureIr_oneMeasurement_report() {};
	virtual void jvxSpNMeasureIr_reportText(const std::string& txt) = 0;
};

class oneInput
{
public:
	jvxBool active;
	jvxSize id;
	jvxMeasureIr oneMeasure;
	struct jvx_measure_ir_reg oneMeasure_sec;
	jvxSize offBuf;
	oneInput()
	{
		active = false;
		id = 0;
		jvx_measure_ir_initConfig(&oneMeasure);
		jvx_measure_ir_reg_cfg_init(&oneMeasure_sec);
		offBuf = 0;
	};
};
	 
class oneOutput
{
public:
	jvxBool active;
	jvxSize id;
	oneOutput()
	{
		active = false;
		id = 0;
	};
};

class oneMeasurementResult
{
public:
	std::string nameMeasure;
	std::string tokenMeasure;
	std::string tagMeasure;
	jvxSize rate;
	jvxBool storeConfig;
	std::string pathStoreFolder;
	std::string pathStoreProto;
	std::list<oneMeasurementChannel> resultsChannel;
	jvxData* freq_buf;
	jvxData* gain_buf;
	jvxSize freq_gain_len;

	jvxData amplitude;
	jvxData freq_low_hz_start;
	jvxData freq_low_hz_stop;
	jvxData freq_up_hz_start;
	jvxData freq_up_hz_stop;
	jvxData length_seconds;
	jvxData silence_start_seconds;
	jvxData silence_stop_seconds;
	jvxSize loop_count;
	jvxSize skip_eval;

	jvxData regMin;
	jvxData regMax;
	jvxBool runSecEvaluation;
	jvxData exponent; 

	oneMeasurementResult()
	{
		rate = 0;
		storeConfig = true;
		freq_buf = NULL;
		gain_buf = NULL;
		freq_gain_len = 0;

		amplitude = 0;
		freq_low_hz_start = 0;
		freq_low_hz_stop = 0;
		freq_up_hz_start = 0;
		freq_up_hz_stop = 0;
		length_seconds = 0;
		silence_start_seconds = 0;
		silence_stop_seconds = 0;
		loop_count = 0;
		skip_eval = 0;

		regMin = 1e-16;
		regMax = 1e-6;
		runSecEvaluation = false;
		exponent = 4;
	};
};

//===========================================================================

class CjvxSpNMeasureIr_oneMeasurement
{
public:
	typedef enum
	{
		JVX_ONE_MEASUREMENT_WAIT,
		JVX_ONE_MEASUREMENT_PRODUCE,
		JVX_ONE_MEASUREMENT_EVALUATE,
		JVX_ONE_MEASUREMENT_STORE
	} measurementState;

	measurementState currentStatus;
	std::map<jvxSize, oneInput> inputs;
	std::map<jvxSize, oneOutput> outputs;
	std::string description;
	jvxSize rate;
	jvxSize internal_buffersize;
	jvx_generatorWave theGenerator;
	std::string pathStoreFolder;
	std::string pathStoreProto;

	jvxData* freq_buf;
	jvxData* gain_buf;
	jvxSize freq_gain_len;

	jvxBool measurementComplete;
	struct
	{
		jvxGeneratorWaveType tpWave;
		jvxInt32 seed_noise;
		jvxData amplitude;
		jvxGeneratorWaveNoiseType noise_type;
		jvxData length_seconds;
		jvxSize loop_count;
		jvxData silence_start_seconds;
		jvxData silence_stop_seconds;

		jvxData freq_low_hz_start;
		jvxData freq_low_hz_stop;

		jvxData freq_up_hz_start;
		jvxData freq_up_hz_stop;
	} generator;

	struct
	{
		jvxSize skip_eval;
		jvxBool derive_ir;
		jvxBool store_data;
	} evaluation;

	struct
	{
		jvxBool runSecEvaluation = false;
		jvxData regMin = 0;
		jvxData regMax = 1e-6;
		jvxData exponent = 4;
	} evaluation_options;

	CjvxSpNMeasureIr_oneMeasurement();

	void allocate_one_measurement(jvxSize rate_measure, jvxSize buffersize_store, jvxSize* numResults);

	void evaluate_measurement();

	jvxErrorType copy_measurement_channel(
		jvxSize cnt, 
		oneMeasurementChannel* oneChan);	
		jvxErrorType copy_measurement(
		oneMeasurementResult* res);

	void write_data(
		const std::string& token, 
		const std::string& tag,
		AYF::IjvxRtAudioFileWriter* fWriter,
		AYF::IjvxConfigProcessor* proc, 
		IjvxSpNMeasureIr_oneMeasurement_report* rep);

	static jvxErrorType read_measurement(
		oneMeasurementResult* oneResult,
		const std::string& fNameNew, 
		AYF::IjvxRtAudioFileReader* theReader,
		AYF::IjvxConfigProcessor* confHdl, 
		jvxSize internal_bsize);

	void deallocate_one_measurement();

	void addData(
		jvxData** bufsOut,
		jvxSize numChansOut,
		jvxData** bufsIn,
		jvxSize numChansIn,
		jvxSize off, jvxSize* numW, 
		jvxSize bsize,
		jvxBool& src_complete,
		jvxData* progress_loop = NULL, 
		jvxData* progress_in_period = NULL);

private:

	jvxErrorType writeOneFile(
		const std::string& storeName, 
		const std::string& pathStore,
		const std::string& cf_token_prefix,
		jvxData* fldBufferTestSignal, 
		jvxSize lRecording, AYF::IjvxConfigProcessor* proc, 
		jvxConfigData* datSubSec,
		jvxSize rate, 
		AYF::IjvxRtAudioFileWriter* fWriter);

	static jvxErrorType readOneFile_allocate(
		const std::string& tokenPrefix,
		const std::string& pathExpr, 
		jvxSize* lBuf, jvxData** buf, jvxSize* rate,
		AYF::IjvxConfigProcessor* confHdl,
		jvxConfigData* datSubSec,
		AYF::IjvxRtAudioFileReader* theReader,
		jvxSize internal_bsize);
};


#endif
