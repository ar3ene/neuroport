#pragma once
#include "../CommonDIDllxj/LxyzRxyz.h" //Added by jing
#include  "../CommonDIDllxj/PhRxxFloatSet.h"
#include "MEMC9Parms.h"	// Added by ClassView
#include "MEMCxyzFA.h"	// Added by ClassView

class  AFX_EXT_CLASS CDigitPt01
{
public:
	CDigitPt01(void);
	~CDigitPt01(void);

public:
	CPhRxxFloatSet m_RxxFloatSet;//keep the raw for recalculation;
	CLxyzRxyz m_ptARaw;
	CLxyzRxyz m_ptA;
	CString m_sLabel;
	BOOL m_bShow;

	int m_nListID;
	COLORREF m_color;
};
