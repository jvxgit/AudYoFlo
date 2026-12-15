#ifndef __SHOWINFORMATION_H__
#define __SHOWINFORMATION_H__

#include "jvx.h"
#include "ui_showInformation.h"

class showInformation: public QDialog, public Ui::Dialog_showInfo
{
	struct
	{
		AYF::IjvxObject* theObj;
	} runtime;

public:
	
	showInformation(AYF::IjvxObject* theObj);

	void init();
	void updateWindow();

};

#endif