#ifndef __MYCENTRALWIDGET_H__
#define __MYCENTRALWIDGET_H__

#include "jvx.h"
#include "interfaces/qt/mainWindow_UiExtension.h"
#include "ui_myMainWidget.h"
#include <qpixmap.h>

#include "mainCentral_host_ww.h"

#include "MjvxCentralWidgetMacros.h"
#include "jvxQtCentralWidgets.h" 
#include "jvxQtOpenGlVideoWidget.h"

#ifdef JVX_PROJECT_NAMESPACE
namespace JVX_PROJECT_NAMESPACE {
#endif

class myCentralWidget: public mainCentral_host_ww, public AYF::IjvxQtSpecificWidget_report, public Ui::Form_myMainWidget
{
private:

	AYF::IjvxQtSpecificHWidget* myWidgetAudioSpectrum;
	AYF::IjvxAccessProperties* thePropRef_analyze = nullptr;
	std::string tag_analyze;

	std::map<jvxComponentIdentification, AYF::IjvxAccessProperties*> thePropRefs_algo;
	std::map<jvxComponentIdentification, AYF::IjvxAccessProperties*> thePropRefs_vid;

	IjvxQtOpenGlVideoWidget* myWidgetVideoSignal;
	AYF::IjvxAccessProperties* thePropRef_vid = nullptr;
	// std::string tag_analyze;


	Q_OBJECT

	JVX_MAIN_CENTRAL_DECLARE_TREE_WIDGET(propertyTreeWidget);

public:

	myCentralWidget(QWidget* parent): mainCentral_host_ww(parent){};
	~myCentralWidget(){};

	virtual void init_submodule(AYF::IjvxHost* theHost)override; 
	virtual void terminate_submodule()override;

	virtual void inform_active(const jvxComponentIdentification& tp, AYF::IjvxAccessProperties* theProps)override;
	virtual void inform_inactive(const jvxComponentIdentification& tp, AYF::IjvxAccessProperties* theProps)override;

	virtual void inform_sequencer_about_to_start()override;
	virtual void inform_sequencer_stopped()override;

	virtual void inform_update_window(jvxCBitField prio = (jvxCBitField)1 << JVX_REPORT_REQUEST_UPDATE_WINDOW_SHIFT)override;
	virtual void inform_update_window_periodic() override;

	// =====================================================

	virtual void reportCloseEventTriggered();
	virtual void reportUpdateWindow();

	virtual void report_widget_closed(QWidget* theClosedWidget) override;
	virtual void report_widget_specific(jvxSize id, jvxHandle* spec) override;

	jvxErrorType report_command_request(const CjvxReportCommandRequest& req) override;

	void preferredSize(jvxInt32& height, jvxInt32& width);
signals:

public slots:


};

#ifdef JVX_PROJECT_NAMESPACE
}
#endif

#endif
