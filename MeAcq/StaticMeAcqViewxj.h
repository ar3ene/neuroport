#pragma once
#include "StaticMeAcqView09Acq.h"

class CStaticMeAcqViewxj : public CStaticMeAcqView09Acq
{
	DECLARE_DYNAMIC(CStaticMeAcqViewxj)

public:
	CStaticMeAcqViewxj();
	virtual ~CStaticMeAcqViewxj();

protected:
	DECLARE_MESSAGE_MAP()
public:
	int _redraw4MainDataChange();
	int onDrawPrepareMemo(CDC* pDC, CRect r);


public:
	afx_msg void OnPaint();
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};


