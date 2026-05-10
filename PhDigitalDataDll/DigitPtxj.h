#pragma once
#include "digitpt01.h"

class  AFX_EXT_CLASS CDigitPtxj :
	public CDigitPt01
{
public:
	CDigitPtxj(void);
	~CDigitPtxj(void);

public:
	int serialize(CArchive& ar);
	CDigitPtxj&  operator= (CDigitPtxj& digitPtxj);
};
