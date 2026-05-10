#pragma once
#include "MEGSensor09File.h"

class  AFX_EXT_CLASS CMEGSensorxj : public CMEGSensor09File
{
public:
	CMEGSensorxj(void);
	~CMEGSensorxj(void);

public:
	CMEGSensorxj& operator =(const CMEGSensorxj &snsr);
	int setSensorParameters(CMEGSensorxj* pMEGSensorxj);
	int setupSensorOpm();
};
