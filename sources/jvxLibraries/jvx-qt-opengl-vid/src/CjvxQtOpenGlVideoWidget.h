#ifndef __CJVXQTOPENGLVIDEOWIDGET_H__
#define __CJVXQTOPENGLVIDEOWIDGET_H__

#include "ui_CjvxQtOpenGlVideoWidget.h"
#include "jvx.h"

#include "jvxQtOpenGlVideoWidget.h"
#include "interfaces/qt/IjvxQtSpecificWidget.h"

class CjvxQtOpenGlVideoWidget : public QWidget, public IjvxQtOpenGlVideoWidget, public Ui::widget_openGlWidget
{
public:

private:

	Q_OBJECT

	AYF::IjvxHost* theHost = nullptr;
	AYF::IjvxAccessProperties* propRef = nullptr;
	jvxBool seqRunning = false;;
	std::string prefix;

	CjvxMyGlWidget* openGLWidget = nullptr;
	ayfGlPropertyConnectCongig glCfg;
	

public:

	CjvxQtOpenGlVideoWidget(QWidget* parent);

	~CjvxQtOpenGlVideoWidget();
	
	virtual void init_cfg(const ayfGlPropertyConnectCongig* cfgProps, 
		AYF::IjvxHost* theHost, jvxCBitField mode = 0, jvxHandle* specPtr = NULL, AYF::IjvxQtSpecificWidget_report* bwd = NULL)override;
	virtual void init(AYF::IjvxHost* theHost, jvxCBitField mode = 0, jvxHandle* specPtr = NULL, AYF::IjvxQtSpecificWidget_report* bwd = NULL)override;

	virtual void getMyQWidget(QWidget** retWidget, jvxSize id)override;

	virtual void terminate()override;

	virtual jvxErrorType addPropertyReference(AYF::IjvxAccessProperties* propRefIn , const std::string& prefixArg = "", const std::string& identArg = "")override;

	virtual void activate()override;

	virtual void deactivate()override;

	virtual jvxErrorType removePropertyReference(AYF::IjvxAccessProperties* propRefIn)override;

	virtual void processing_started()override;

	virtual void processing_stopped()override;
	
	virtual void update_window(jvxCBitField prio = JVX_REPORT_REQUEST_UPDATE_DEFAULT, const char* propLst = nullptr)override;

	virtual void update_window_periodic()override;

	virtual jvxErrorType request_sub_interface(jvxQtInterfaceType, jvxHandle**) override;
	virtual jvxErrorType return_sub_interface(jvxQtInterfaceType, jvxHandle*) override;
	

private:

signals:

public slots:

};

#endif