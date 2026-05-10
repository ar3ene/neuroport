#pragma once

#include "DigitData6Process.h" //jing
//#include "MEMCxyzFldataSet.h"	// Added by ClassView
//#include "PhRxxStrSet.h"	// Added by jing
//#include "PhRxxFloatSet.h" //


class AFX_EXT_CLASS CDigitData1BrainCenter  : public CDigitData0Process
{
public:
	CDigitData1BrainCenter();
	virtual ~CDigitData1BrainCenter();
public:
	int getAlignCenter(double& x, double& y, double& z);
	int setAlignCenter(double x=0, double y=0, double z=0);
	double getAlignRatio(void);
	int addAlignCenter(double aac[3]);
	int setAlignRatio(double nr);
	int headCenter(void);


protected:
	//HANDLE m_hDigitDataBusy;
public:
};
 