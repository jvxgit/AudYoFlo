#define JVX_LOCAL_ASSERT_PROPERTIES_LEAVE true

#include "CjvxQtOpenGlVideoWidget.h"
#include <iostream>

#include <QtWidgets/QGridLayout>

#ifdef JVX_PROJECT_NAMESPACE
namespace JVX_PROJECT_NAMESPACE {
#endif

JVX_QT_WIDGET_INIT_DEFINE(IjvxQtOpenGlVideoWidget, jvxQtOpenGlVideoWidget, CjvxQtOpenGlVideoWidget)
JVX_QT_WIDGET_TERMINATE_DEFINE(IjvxQtOpenGlVideoWidget, jvxQtOpenGlVideoWidget)

/*jvxErrorType terminate_IjvxQtMeasureAudio_jitter(IjvxQtSpecificWidget* returnWidget)
{
	if(returnWidget)
	{
		delete(returnWidget);
		return(JVX_NO_ERROR);
	}
	return(JVX_ERROR_INVALID_ARGUMENT);
}
*/
// ====================================================================================

CjvxQtOpenGlVideoWidget::CjvxQtOpenGlVideoWidget(QWidget* parent): QWidget(parent)
{
	seqRunning = false;
	propRef = NULL;

	openGLWidget = NULL;
	glCfg.prop_segx = "/inout/system/segmentsizex"; 
	glCfg.prop_segy = "/inout/system/segmentsizey";
	glCfg.prop_frmt = "/inout/system/dataformat";
	glCfg.prop_sfrmt = "/inout/system/datasubformat";
	glCfg.prop_omode = "/expose_visual_if/operation_mode";
	glCfg.prop_nbufs = "/expose_visual_if/number_buffers";
	glCfg.prop_rtrgt = "/expose_visual_if/rendering_target";
}

CjvxQtOpenGlVideoWidget::~CjvxQtOpenGlVideoWidget()
{
}

void
CjvxQtOpenGlVideoWidget::init_cfg(const ayfGlPropertyConnectCongig* cfgProps, AYF::IjvxHost* theHost, jvxCBitField mode, jvxHandle* specPtr, AYF::IjvxQtSpecificWidget_report* bwd)
{
	if (cfgProps)
		glCfg = *cfgProps;

	this->init(theHost, mode, specPtr, bwd);
}
void
CjvxQtOpenGlVideoWidget::init(AYF::IjvxHost* theHostRef, jvxCBitField mode, jvxHandle* specPtr, AYF::IjvxQtSpecificWidget_report* bwd )
{
	jvxSize i;
	this->setupUi(this);

	theHost = theHostRef;
	seqRunning = false;

	openGLWidget = new CjvxMyGlWidget(this);
	QWidget* widgetRef = NULL;
	openGLWidget->getWidgetReferences(&widgetRef);
	assert(widgetRef);
	QLayout* lay = frame_glW->layout();
	assert(lay == NULL);
	QHBoxLayout* layN = new QHBoxLayout;
	layN->insertWidget(0, widgetRef);
	frame_glW->setLayout(layN);
}

void
CjvxQtOpenGlVideoWidget::getMyQWidget(QWidget**retWidget, jvxSize id)
{
	if(retWidget)
	{
		if (id == 0)
		{
			*retWidget = static_cast<QWidget*>(this);
		}
		else
		{
			*retWidget = NULL;
		}
	}
}

void
CjvxQtOpenGlVideoWidget::terminate()
{
	theHost = NULL;
}

jvxErrorType
CjvxQtOpenGlVideoWidget::addPropertyReference(AYF::IjvxAccessProperties* propRefIn, const std::string& prefixArg, const std::string& ident)
{
	if (propRef == NULL)
	{
		propRef = propRefIn;
		prefix = prefixArg;
		
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_WRONG_STATE;
}

void
CjvxQtOpenGlVideoWidget::activate()
{
	openGLWidget->setConnectLinks(propRef, &glCfg, jvx::JVX_EXTERNAL_BUFFER_SUB_2D_FULL);
}

void
CjvxQtOpenGlVideoWidget::deactivate()
{
	openGLWidget->clearConnectLinks();
}

jvxErrorType
CjvxQtOpenGlVideoWidget::removePropertyReference(AYF::IjvxAccessProperties* propRefIn)
{
	if (propRef)
	{
		propRef = NULL;
		return JVX_NO_ERROR;
	}
	return JVX_ERROR_WRONG_STATE;
	//jvx_initPropertyReferenceTriple(&theTripleAuN);
}

void
CjvxQtOpenGlVideoWidget::processing_started()
{
	jvxErrorType res = JVX_NO_ERROR;
	
	// Deactivate the axis overlay for video
	auto cfg = this->openGLWidget->overlayConfig();
	cfg.active = false;
	this->openGLWidget->setOverlayConfig(cfg);

	res = this->openGLWidget->inform_about_to_start();
	seqRunning = true;
}

void
CjvxQtOpenGlVideoWidget::processing_stopped()
{
	jvxErrorType res = JVX_NO_ERROR;
	res = openGLWidget->inform_stopped();
	seqRunning = false;
}

void
CjvxQtOpenGlVideoWidget::update_window(jvxCBitField prio, const char* propLst)
{
	jvxSelectionList selList;

}

jvxErrorType 
CjvxQtOpenGlVideoWidget::request_sub_interface(jvxQtInterfaceType, jvxHandle**)
{
	return JVX_ERROR_UNSUPPORTED;
}

jvxErrorType 
CjvxQtOpenGlVideoWidget::return_sub_interface(jvxQtInterfaceType, jvxHandle*)
{
	return JVX_ERROR_UNSUPPORTED;
}

void
CjvxQtOpenGlVideoWidget::update_window_periodic()
{
	jvxErrorType res = JVX_NO_ERROR;
}



#ifdef JVX_PROJECT_NAMESPACE
}
#endif
