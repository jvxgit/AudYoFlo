#include "myCentralWidget.h"
#include "jvxQtMeasureAudioWidget.h"
#include "jvxQtOpenGlVideoWidget.h"

#ifdef JVX_PROJECT_NAMESPACE
namespace JVX_PROJECT_NAMESPACE {
#endif

void
myCentralWidget::init_submodule(AYF::IjvxHost* theHost)
{
	QWidget* theQWidget = NULL;

	mainCentral_host_ww::init_submodule(theHost);
	this->setupUi(this);

	myWidgetAudioSpectrum = NULL;
	init_jvxQtMeasureAudioSpectrum(&myWidgetAudioSpectrum, static_cast<QWidget*>(this));
	myWidgetAudioSpectrum->init(theHost);
	myWidgetAudioSpectrum->getMyQWidget(&theQWidget);
	// https://stackoverflow.com/questions/31323749/easiest-way-for-offscreen-rendering-with-qopenglwidget
	tabWidget->addTab(theQWidget, "Real-time Audio Spectrum");

	myWidgetVideoSignal = NULL;
	theQWidget = NULL;
	ayfGlPropertyConnectCongig vidCfg;
	vidCfg.prop_rtrgt = "/rendering_target";

	init_jvxQtOpenGlVideoWidget(&myWidgetVideoSignal, static_cast<QWidget*>(this));
	myWidgetVideoSignal->init_cfg(&vidCfg, theHost);
	myWidgetVideoSignal->getMyQWidget(&theQWidget);
	// https://stackoverflow.com/questions/31323749/easiest-way-for-offscreen-rendering-with-qopenglwidget
	tabWidget->addTab(theQWidget, "Video Display");

	JVX_MAIN_CENTRAL_ATTACH_TREE_WIDGET(propertyTreeWidget, tabWidget);
}

void 
myCentralWidget::terminate_submodule()
{
	JVX_MAIN_CENTRAL_DETACH_TREE_WIDGET(propertyTreeWidget, tabWidget);

	myWidgetVideoSignal->terminate();
	terminate_jvxQtOpenGlVideoWidget(myWidgetVideoSignal);
	myWidgetVideoSignal = nullptr;

	myWidgetAudioSpectrum->terminate();
	terminate_jvxQtMeasureAudioSpectrum(myWidgetAudioSpectrum);
	myWidgetAudioSpectrum = nullptr;

	mainCentral_host_ww::terminate_submodule();
}

// ===================================================================================

void 
myCentralWidget::inform_active(const jvxComponentIdentification& tp, AYF::IjvxAccessProperties* theProps)
{
	mainCentral_host_ww::inform_active(tp, theProps);
	std::string tag_cp = jvxComponentIdentification_txt(tp);

	JVX_MAIN_CENTRAL_TREE_WIDGET_ACTIVE(theProps, propertyTreeWidget);
		
	switch (tp.tp)
	{
	case JVX_COMPONENT_AUDIO_NODE:
	{
		auto elm = thePropRefs_algo.find(tp);
		assert(elm == thePropRefs_algo.end());

		thePropRefs_algo[tp] = theProps;
		myWidgetWrapper.associateAutoWidgets(tab, theProps, static_cast<IjvxQtSaWidgetWrapper_report*>(this), "audio_node", true);
		if (tp.slotid == 2)
		{
			thePropRef_analyze = theProps;
			if (thePropRef_analyze)
			{
				jvxBool isValidPropRef = false;
				thePropRef_analyze->reference_status(NULL, &isValidPropRef);
				if (isValidPropRef)
				{
					tag_analyze = tag_cp;
					myWidgetAudioSpectrum->addPropertyReference(thePropRef_analyze);
					myWidgetAudioSpectrum->activate();
					myWidgetWrapper.associateAutoWidgets(static_cast<QWidget*>(this), thePropRef_analyze,
						static_cast<IjvxQtSaWidgetWrapper_report*>(this), tag_analyze.c_str(), true,
						JVX_WW_WIDGET_SEARCH_ALL_CHILDREN, "", ""); // Associate but step up in widget hierarchie first
				}
			}
		}
		break;
	}
	// case JVX_COMPONENT_DYNAMIC_NODE:
	case JVX_COMPONENT_VIDEO_NODE:
	{
		auto elm = thePropRefs_vid.find(tp);
		assert(elm == thePropRefs_vid.end());
		thePropRefs_vid[tp] = theProps;
		
		// if (tp.slotid == 1)
		if (tp.slotid == 0)
		{
			thePropRef_vid = theProps;
			if (thePropRef_vid)
			{
				jvxBool isValidPropRef = false;
				thePropRef_vid->reference_status(NULL, &isValidPropRef);
				if (isValidPropRef)
				{
					myWidgetVideoSignal->addPropertyReference(thePropRef_vid);
					myWidgetVideoSignal->activate();
				}
			}
		}
		break;
	}
	default:
		break;
	}
}

void 
myCentralWidget::inform_inactive(const jvxComponentIdentification& tp, AYF::IjvxAccessProperties* theProps)
{
	std::string tag_cp = jvxComponentIdentification_txt(tp);
	mainCentral_host_ww::inform_inactive(tp, theProps);

	JVX_MAIN_CENTRAL_TREE_WIDGET_INACTIVE(theProps, propertyTreeWidget);

	switch (tp.tp)
	{
	case JVX_COMPONENT_AUDIO_NODE:
	{
		auto elm = thePropRefs_algo.find(tp);
		assert(elm != thePropRefs_algo.end());

		myWidgetWrapper.deassociateAutoWidgets(tag_cp);

		if (tp.slotid == 2)
		{
			myWidgetAudioSpectrum->deactivate();
			myWidgetAudioSpectrum->removePropertyReference(thePropRef_analyze);
			thePropRef_analyze = nullptr;
			tag_analyze.clear();
		}

		thePropRefs_algo.erase(elm);

		break;
	}
	// case JVX_COMPONENT_DYNAMIC_NODE:
	case JVX_COMPONENT_VIDEO_NODE:
	{
		auto elm = thePropRefs_vid.find(tp);
		assert(elm != thePropRefs_vid.end());
		
		// if (tp.slotid == 1)
		if (tp.slotid == 0)
		{
			myWidgetVideoSignal->deactivate();
				myWidgetVideoSignal->removePropertyReference(thePropRef_vid);
		}
		thePropRefs_vid.erase(elm);
		break;
	}
	default:
		break;
	}
}

void 
myCentralWidget::inform_sequencer_about_to_start()
{
	mainCentral_host_ww::inform_sequencer_about_to_start();
	if (thePropRef_analyze)
	{
		myWidgetAudioSpectrum->processing_started();		
	}
	if (thePropRef_vid)
	{
		myWidgetVideoSignal->processing_started();
	}
}

void 
myCentralWidget::inform_sequencer_stopped()
{
	mainCentral_host_ww::inform_sequencer_stopped();
	if (thePropRef_analyze)
	{
		myWidgetAudioSpectrum->processing_stopped();
	}
	if (thePropRef_vid)
	{
		myWidgetVideoSignal->processing_stopped();
	}
}


void 
myCentralWidget::inform_update_window(jvxCBitField prio)
{
	jvxErrorType res = JVX_NO_ERROR;
	mainCentral_host_ww::inform_update_window(prio);
	JVX_MAIN_CENTRAL_TREE_WIDGET_UPDATE_WINDOW(propertyTreeWidget, prio);
	if (thePropRef_analyze)
	{
		myWidgetAudioSpectrum->update_window();
	}
	if (thePropRef_vid)
	{
		myWidgetVideoSignal->update_window();
	}
	
	myWidgetWrapper.trigger_updateWindow(tag_analyze);
}

void
myCentralWidget::inform_update_window_periodic()
{

	jvxErrorType res = JVX_NO_ERROR;
	mainCentral_host_ww::inform_update_window_periodic();
	JVX_MAIN_CENTRAL_TREE_WIDGET_UPDATE_WINDOW_PERIODIC(propertyTreeWidget);
	if (thePropRef_analyze)
	{
		myWidgetAudioSpectrum->update_window_periodic();
	}
	if (thePropRef_vid)
	{
		myWidgetVideoSignal->update_window_periodic();
	}
	myWidgetWrapper.trigger_updateWindow_periodic(tag_analyze);
}

void 
myCentralWidget::reportCloseEventTriggered()
{
	jvxCBitField prio;
	jvx_bitFClear(prio);
	jvx_bitSet(prio, JVX_REPORT_REQUEST_UPDATE_WINDOW_SHIFT);
	inform_update_window(prio);
}

void myCentralWidget::reportUpdateWindow()
{
	jvxCBitField prio;
	jvx_bitFClear(prio);
	jvx_bitSet(prio, JVX_REPORT_REQUEST_UPDATE_WINDOW_SHIFT);
	inform_update_window(prio);
}

void
myCentralWidget::preferredSize(jvxInt32& height, jvxInt32& width)
{
	QWidget* widg = NULL;
	QSize sz = this->size();
	//myWidgetJitterMeasure->getMyQWidget(&widg);
	//height = widg->minimumHeight();
	//width = widg->minimumWidth();
	height = sz.height();
	width = sz.width();
}

void 
myCentralWidget::report_widget_closed(QWidget* theClosedWidget)
{
}

void 
myCentralWidget::report_widget_specific(jvxSize id, jvxHandle* spec)
{
}

jvxErrorType
myCentralWidget::report_command_request(const CjvxReportCommandRequest& req)
{
	auto ptrIf = castCommandRequest<CjvxReportCommandRequest_id>(req);
	auto reqTp = req.request();
	auto dtTp = req.datatype();
	auto orig = req.origin();

	jvxApiString astr;
	switch (dtTp)
	{
	case jvxReportCommandDataType::JVX_REPORT_COMMAND_TYPE_IDENT:
		switch (reqTp)
		{
		case jvxReportCommandRequest::JVX_REPORT_COMMAND_REQUEST_UPDATE_PROPERTY:
			assert(ptrIf);
			ptrIf->ident(&astr);
			std::cout << "Request to update property from <" << jvxComponentIdentification_txt(orig) << ">: " << astr.std_str() << std::endl;

			propertyTreeWidget.widget->fwd_command_request(req);
			break;
		}
		break;

	case jvxReportCommandDataType::JVX_REPORT_COMMAND_TYPE_UID:
		switch (reqTp)
		{
		case jvxReportCommandRequest::JVX_REPORT_COMMAND_REQUEST_REPORT_PROCESS_CONNECTED:			
		case jvxReportCommandRequest::JVX_REPORT_COMMAND_REQUEST_REPORT_PROCESS_DISCONNECT_COMPLETE:

			propertyTreeWidget.widget->fwd_command_request(req);
			break;
		}
		break;
	default:
		break;
	}
	return JVX_NO_ERROR;
}

#ifdef JVX_PROJECT_NAMESPACE
}
#endif
