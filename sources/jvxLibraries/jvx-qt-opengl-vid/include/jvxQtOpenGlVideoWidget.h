#ifndef __IJVXQTOPENGLVIDEOWIDGET_H__
#define __IJVXQTOPENGLVIDEOWIDGET_H__

#include "interfaces/qt/IjvxQtSpecificWidget.h"
#include "jvxQtSaGlWidget.h"

JVX_INTERFACE IjvxQtOpenGlVideoWidget : public IjvxQtSpecificHWidget
{
 public:
	virtual ~IjvxQtOpenGlVideoWidget() {};
	virtual void init_cfg(const ayfGlPropertyConnectCongig* cfgProps, IjvxHost* theHost, 
		jvxCBitField mode = 0, jvxHandle* specPtr = NULL, IjvxQtSpecificWidget_report* bwd = NULL) = 0;
};

JVX_QT_WIDGET_INIT_DECLARE(IjvxQtOpenGlVideoWidget, jvxQtOpenGlVideoWidget);
JVX_QT_WIDGET_TERMINATE_DECLARE(IjvxQtOpenGlVideoWidget, jvxQtOpenGlVideoWidget);

#endif
