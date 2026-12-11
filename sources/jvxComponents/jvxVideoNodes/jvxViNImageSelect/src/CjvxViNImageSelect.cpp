#include "CjvxViNImageSelect.h"
#include "HjvxDataLinkDescriptor.h"

#ifdef JVX_PROJECT_NAMESPACE
namespace JVX_PROJECT_NAMESPACE {
#endif

CjvxViNImageSelect::CjvxViNImageSelect(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE) :
	AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_CALL)
{
	neg_output.negBehavior = AYF::CjvxNegotiate_common::negBehaviorType::JVX_BEHAVIOR_VIDEO;
}

CjvxViNImageSelect::~CjvxViNImageSelect()
{
}

jvxErrorType
CjvxViNImageSelect::activate()
{
	jvxErrorType res = AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>::activate();
	if (res == JVX_NO_ERROR)
	{
		genImageSelect_node::init_all();
		genImageSelect_node::allocate_all();
		genImageSelect_node::register_all(static_cast<AYF::CjvxProperties*>(this));
		genImageSelect_node::register_callbacks(static_cast<AYF::CjvxProperties*>(this), set_config, this, nullptr);
		update_config_runtime();
	}
	return res;
}

jvxErrorType
CjvxViNImageSelect::deactivate()
{
	jvxErrorType res = AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>::deactivate();
	if (res == JVX_NO_ERROR)
	{
		genImageSelect_node::unregister_callbacks(static_cast<AYF::CjvxProperties*>(this));
		genImageSelect_node::unregister_all(static_cast<AYF::CjvxProperties*>(this));
		genImageSelect_node::deallocate_all();
	}
	return res;
}

// ===================================================================================

jvxErrorType
CjvxViNImageSelect::accept_input_parameters_start(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>::accept_input_parameters_start(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	if (res == JVX_NO_ERROR)
	{
		const jvxLinkDataDescriptor_con_params& parIn = _common_set_icon.theData_in->con_params;
		if (parIn.format != JVX_DATAFORMAT_BYTE)
		{
			JVX_CONNECTION_FEEDBACK_SET_ERROR_STRING(fdb, "Image select node only supports input format JVX_DATAFORMAT_BYTE.", JVX_ERROR_INVALID_FORMAT);
			return JVX_ERROR_INVALID_FORMAT;
		}
		if ((parIn.format_group != JVX_DATAFORMAT_GROUP_VIDEO_RGBA32_Z_DEPTH) &&
			(parIn.format_group != JVX_DATAFORMAT_GROUP_VIDEO_RGBA32))
		{
			JVX_CONNECTION_FEEDBACK_SET_ERROR_STRING(fdb, "Image select node only supports input format groups RGBA32_Z_DEPTH and RGBA32.", JVX_ERROR_INVALID_FORMAT);
			return JVX_ERROR_INVALID_FORMAT;
		}
		if (parIn.number_channels < 1)
		{
			JVX_CONNECTION_FEEDBACK_SET_ERROR_STRING(fdb, "Image select node requires at least one input channel.", JVX_ERROR_INVALID_SETTING);
			return JVX_ERROR_INVALID_SETTING;
		}
	}
	return res;
}

void
CjvxViNImageSelect::from_input_to_output()
{
	// Start with the input parameters: image size, rate, format and data flow are kept
	AYF::CjvxBareNode1ioRearrange::update_output_params_from_input_params();

	// Output is always one RGBA32 image
	jvxLinkDataDescriptor_con_params parOut = _common_set_icon.theData_in->con_params;
	parOut.number_channels = 1;
	parOut.format_group = JVX_DATAFORMAT_GROUP_VIDEO_RGBA32;
	parOut.buffersize = jvx_derive_buffersize(parOut);

	node_output._common_set_node_params_a_1io.number_channels = 1;
	node_output._common_set_node_params_a_1io.subformat = JVX_DATAFORMAT_GROUP_VIDEO_RGBA32;
	node_output._common_set_node_params_a_1io.buffersize = (jvxInt32)parOut.buffersize;

	// The node neither scales nor converts sizes: the successor must accept exactly this setting
	neg_output._update_parameters_fixed(
		1,
		parOut.buffersize,
		node_output._common_set_node_params_a_1io.samplerate,
		(jvxDataFormat)node_output._common_set_node_params_a_1io.format,
		JVX_DATAFORMAT_GROUP_VIDEO_RGBA32,
		(jvxDataflow)node_output._common_set_node_params_a_1io.data_flow,
		nullptr,
		node_output._common_set_node_params_a_1io.segmentation.x,
		node_output._common_set_node_params_a_1io.segmentation.y);
}

// ===================================================================================

jvxErrorType
CjvxViNImageSelect::prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	// Never zero copy: the output is always a separate single channel buffer
	_common_set_ldslave.zeroCopyBuffering_cfg = false;
	_common_set_ldslave.num_min_buffers_out = _common_set_icon.theData_in->con_data.number_buffers;

	runtime.width = _common_set_icon.theData_in->con_params.segmentation.x;
	runtime.height = _common_set_icon.theData_in->con_params.segmentation.y;
	runtime.numChannelsIn = _common_set_icon.theData_in->con_params.number_channels;
	runtime.szFldIn = jvx_derive_buffersize_bytes(_common_set_icon.theData_in->con_params);
	runtime.szFldOut = jvx_derive_buffersize_bytes(_common_set_ocon.theData_out.con_params);

	if ((runtime.width != _common_set_ocon.theData_out.con_params.segmentation.x) ||
		(runtime.height != _common_set_ocon.theData_out.con_params.segmentation.y) ||
		(_common_set_ocon.theData_out.con_params.format_group != JVX_DATAFORMAT_GROUP_VIDEO_RGBA32) ||
		(_common_set_ocon.theData_out.con_params.number_channels != 1))
	{
		JVX_CONNECTION_FEEDBACK_SET_ERROR_STRING(fdb, "Image select node: output must be one RGBA32 channel with the input image size.", JVX_ERROR_INVALID_SETTING);
		return JVX_ERROR_INVALID_SETTING;
	}

	update_config_runtime();

	return AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>::prepare_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
}

jvxErrorType
CjvxViNImageSelect::postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb))
{
	jvxErrorType res = AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>::postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_CALL(fdb));
	runtime.width = 0;
	runtime.height = 0;
	runtime.numChannelsIn = 0;
	runtime.szFldIn = 0;
	runtime.szFldOut = 0;
	return res;
}

jvxErrorType
CjvxViNImageSelect::process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage)
{
	if (zeroCopyBuffering_rt)
	{
		// Should never happen, see prepare
		return fwd_process_buffers_icon(mt_mask, idx_stage);
	}

	jvxByte** bufsIn = jvx_process_icon_extract_input_buffers<jvxByte>(_common_set_icon.theData_in, idx_stage);
	jvxByte** bufsOut = jvx_process_icon_extract_output_buffers<jvxByte>(_common_set_ocon.theData_out);

	// Local copies, the property may be changed from another thread
	jvxSize idxChan = cfgRt.idxChannel;
	depthMappingType mapping = cfgRt.depthMapping;
	if (idxChan >= runtime.numChannelsIn)
	{
		// Requested channel not present (e.g. Kinect depth output off): forward the color image
		idxChan = 0;
	}

	if ((idxChan == 0) || (mapping == depthMappingType::JVX_DEPTH_MAPPING_RAW))
	{
		memcpy(bufsOut[0], bufsIn[idxChan], JVX_MIN(runtime.szFldIn, runtime.szFldOut));
	}
	else
	{
		depth_to_gray(bufsIn[idxChan], bufsOut[0]);
	}

	return fwd_process_buffers_icon(mt_mask, idx_stage);
}

void
CjvxViNImageSelect::depth_to_gray(const jvxByte* in, jvxByte* out)
{
	// Depth is uint16 in mm per pixel, w*h*2 bytes at the start of the channel buffer.
	// Near is bright; 0 (no valid depth) and everything at or beyond maxDepth is black.
	const jvxSize numPixels = runtime.width * runtime.height;
	const jvxSize maxDepth = JVX_MAX(cfgRt.maxDepthMm, (jvxSize)1);
	assert(numPixels * sizeof(jvxUInt16) <= runtime.szFldIn);
	assert(numPixels * 4 <= runtime.szFldOut);

	const jvxUInt16* ptrFrom = reinterpret_cast<const jvxUInt16*>(in);
	jvxUInt8* ptrTo = reinterpret_cast<jvxUInt8*>(out);
	for (jvxSize i = 0; i < numPixels; i++)
	{
		jvxSize d = ptrFrom[i];
		jvxUInt8 g = 0;
		if ((d > 0) && (d < maxDepth))
		{
			g = (jvxUInt8)(255 - (d * 255) / maxDepth);
		}
		ptrTo[0] = g;
		ptrTo[1] = g;
		ptrTo[2] = g;
		ptrTo[3] = 255;
		ptrTo += 4;
	}
}

// ===================================================================================

void
CjvxViNImageSelect::update_config_runtime()
{
	jvxSize idx = jvx_bitfieldSelection2Id(genImageSelect_node::config.channel_select.value.selection(),
		genImageSelect_node::config.channel_select.value.entries.size());
	cfgRt.idxChannel = JVX_CHECK_SIZE_SELECTED(idx) ? idx : 0;

	cfgRt.depthMapping = depthMappingType::JVX_DEPTH_MAPPING_GRAYSCALE;
	if (jvx_bitTest(genImageSelect_node::config.depth_mapping.value.selection(), 1))
	{
		cfgRt.depthMapping = depthMappingType::JVX_DEPTH_MAPPING_RAW;
	}

	cfgRt.maxDepthMm = genImageSelect_node::config.max_depth_mm.value;
}

JVX_PROPERTIES_FORWARD_C_CALLBACK_EXECUTE_FULL(CjvxViNImageSelect, set_config)
{
	update_config_runtime();
	return JVX_NO_ERROR;
}

#ifdef JVX_PROJECT_NAMESPACE
}
#endif
