
#pragma once
#include "WndApcnBmpxj.h"	// Added by ClassView

class  AFX_EXT_CLASS CScrnFlash  
{
public:
	CScrnFlash();
	virtual ~CScrnFlash();
protected:
	CWndApcnBmpxj m_wndApBmp;

public:
	DWORD getShowTime() const;
	int setShowBmS(CString s,DWORD dwTime);
	int setShowBmU(UINT uID,DWORD dwTime);
	int setForeground();
	int setShowBm(CBitmap *pBm,DWORD dwTime);
	int setShowBmName(CBitmap *pBm,DWORD dwTime, CString nWndName);

};
