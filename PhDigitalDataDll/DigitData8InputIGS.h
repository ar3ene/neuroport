#pragma once
#include "digitdata8inputa.h"

class  AFX_EXT_CLASS CDigitData8Mimport :public CDigitData8Inputa
{
public:
	CDigitData8Mimport(void);
	~CDigitData8Mimport(void);

protected:
public:
	int import4DMSIHeadshapeFile(CString& sPath);
	static int coordinateMEG2xj_float(float& x, float& y, float& z);
};
