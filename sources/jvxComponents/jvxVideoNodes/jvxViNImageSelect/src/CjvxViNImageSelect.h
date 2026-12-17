#ifndef __CJVXVINIMAGESELECT_H__
#define __CJVXVINIMAGESELECT_H__

#include "jvxNodes/CjvxBareNode1ioRearrange.h"
#include "jvxVideoNodes/CjvxVideoNodeTpl.h"

#include "pcg_exports_node.h"

#ifdef JVX_PROJECT_NAMESPACE
namespace JVX_PROJECT_NAMESPACE {
#endif

/*
 * Video node to select one image of a multi channel video stream and forward it as a
 * single channel RGBA32 image.
 *
 * Input:
 * - format JVX_DATAFORMAT_BYTE
 * - format group JVX_DATAFORMAT_GROUP_VIDEO_RGBA32_Z_DEPTH (e.g. Kinect: channel #0 color RGBA,
 *   channel #1 depth as uint16 in mm in the first half of the channel buffer) or
 *   JVX_DATAFORMAT_GROUP_VIDEO_RGBA32 with one or more channels
 *
 * Output:
 * - format JVX_DATAFORMAT_BYTE, format group JVX_DATAFORMAT_GROUP_VIDEO_RGBA32, 1 channel,
 *   same image size and rate as the input
 *
 * The forwarded channel is selected by property config.channel_select and can be changed while processing.
 * Channel #1 (depth) is either converted to a grayscale image or copied unmodified (config.depth_mapping).
 */
class CjvxViNImageSelect : public AYF::CjvxVideoNodeTpl<AYF::CjvxBareNode1ioRearrange>, public genImageSelect_node
{
private:

	enum class depthMappingType
	{
		JVX_DEPTH_MAPPING_GRAYSCALE = 0,
		JVX_DEPTH_MAPPING_RAW = 1
	};

	// Copies of the properties, updated in property callback and on prepare. Read in the processing thread.
	struct
	{
		jvxSize idxChannel = 0;
		depthMappingType depthMapping = depthMappingType::JVX_DEPTH_MAPPING_GRAYSCALE;
		jvxSize maxDepthMm = 5000;
	} cfgRt;

	struct
	{
		jvxSize width = 0;
		jvxSize height = 0;
		jvxSize numChannelsIn = 0;
		jvxSize szFldIn = 0;
		jvxSize szFldOut = 0;
	} runtime;

	void update_config_runtime();
	void depth_to_gray(const jvxByte* in, jvxByte* out);

public:

	JVX_CALLINGCONVENTION CjvxViNImageSelect(JVX_CONSTRUCTOR_ARGUMENTS_MACRO_DECLARE);
	virtual JVX_CALLINGCONVENTION ~CjvxViNImageSelect();

	jvxErrorType activate() override;
	jvxErrorType deactivate() override;

	jvxErrorType accept_input_parameters_start(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	void from_input_to_output() override;

	jvxErrorType prepare_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	jvxErrorType postprocess_connect_icon(JVX_CONNECTION_FEEDBACK_TYPE(fdb)) override;
	jvxErrorType process_buffers_icon(jvxSize mt_mask, jvxSize idx_stage) override;

	JVX_PROPERTIES_FORWARD_C_CALLBACK_DECLARE(set_config);
};

#ifdef JVX_PROJECT_NAMESPACE
}
#endif

#endif
