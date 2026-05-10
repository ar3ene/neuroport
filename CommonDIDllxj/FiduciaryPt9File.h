#pragma once
#include "FiduciaryPt02Prcs.h"

class  AFX_EXT_CLASS CFiduciaryPt9File :public CFiduciaryPt02Prcs
{
public:
	CFiduciaryPt9File(void);
	~CFiduciaryPt9File(void);
public:
	int serialize(CArchive &ar);
private:
	int serialize20100626(CArchive &ar);
 

	int serialize20110218(CArchive& ar);
public:
	int serialize20160218(CArchive& ar);
};
