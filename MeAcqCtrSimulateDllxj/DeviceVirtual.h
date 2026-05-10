#pragma once
#include "..\CommonHardwareMesDll\HardWareInfoxj.h"

class  AFX_EXT_CLASS CDeviceVirtual : public CHardWareInfoxj {
public:
	CDeviceVirtual();
	~CDeviceVirtual();
public:
	virtual int makeAcgSns(DEVICE_LINK_TYPE nDeviceType) override;

};

