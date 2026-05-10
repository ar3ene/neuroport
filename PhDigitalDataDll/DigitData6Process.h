#pragma once
#include "DigitData.h"
//#include "Transformxj.h"	// Added by ClassView
//#include "MEMCxyzFldataSet.h"	// Added by ClassView

class AFX_EXT_CLASS CDigitData0Process : public CDigitData  
{
public:
	CDigitData0Process();
	virtual ~CDigitData0Process();

public:
	int setRotateZ(float angle);
	int setRotateY(float angle);
	int setRotateX(float angle);
	int reverseZall();
	int reverseYall();
	int reverseXall();
	int flipY2Zall();
	int flipX2Zall();
	int flipX2Yall();

protected:
public:
	int setRotate(double dRotateX, double dRotateY, double dRotateZ);
	int getRotate(double& dRotateX, double& dRotateY, double& dRotateZ);
};
 