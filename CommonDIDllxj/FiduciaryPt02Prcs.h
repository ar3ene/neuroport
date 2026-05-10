#pragma once
#include "fiduciarypt.h"

class AFX_EXT_CLASS CFiduciaryPt02Prcs : public CFiduciaryPt
{
public:
	CFiduciaryPt02Prcs(void);
	~CFiduciaryPt02Prcs(void);
public:
	int flipY2Z();
	int flipX2Z();
	int flipX2Y();

};
