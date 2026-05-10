#pragma once
#include "MeAcgChannel00SensorInfo.h"
class  AFX_EXT_CLASS CMeAcgChannel02Acq : public CMeAcgChannel00SensorInfo {
public:
	CMeAcgChannel02Acq();
	~CMeAcgChannel02Acq();
public:
	int reset4record();
	int update(const CNeuromoreTime& elapsed, const CNeuromoreTime& delta);
	int sync(const CNeuromoreTime& time, bool usePadding);
	int setDriftCorrectEnable(int bEnable);
};

