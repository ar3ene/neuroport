#pragma once
#include "headlocalization.h"

class AFX_EXT_CLASS CHeadLocalization01Epoch : public CHeadLocalization
{
public:
	CHeadLocalization01Epoch(void);
	~CHeadLocalization01Epoch(void);
public:
	int setFidWorkMode(int nFidWorkMode);
};
