
//#define ALIGNLONG(i)   ((i+3)/4*4)
#pragma once
#include <mmsystem.h>

/////////////////////////////////////////////////////////////////////////////
// CWndApcnBmpxj window

class CWndApcnBmpxj : public CWnd
{
// Construction
public:
	CWndApcnBmpxj();
	virtual ~CWndApcnBmpxj();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CWndApcnBmpxj)
	//}}AFX_VIRTUAL

// Implementation
public:
	int setShowBmT(CBitmap *pBm,DWORD dwTime);
	int setShowBmTname(CBitmap *pBm, DWORD dwTime, CString sName);

	// Generated message map functions
protected:
	//{{AFX_MSG(CWndApcnBmpxj)
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	int m_nH;
	int m_nW;
	DWORD m_dwShowTime;
    DWORD m_dwTotalTime;
	DWORD m_dwTimeB;
	DWORD m_dwTimeE;

	CBitmap *m_pBitmap;
	UINT_PTR m_uTimeId;
private:

};
 