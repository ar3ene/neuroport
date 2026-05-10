//#if !defined(AFX_DLGPROGRESSXJ_H__4ABC4A4B_BE4D_11D4_8620_444553540001__INCLUDED_)
//#define AFX_DLGPROGRESSXJ_H__4ABC4A4B_BE4D_11D4_8620_444553540001__INCLUDED_
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//// DlgProgressxj.h : header file
////
#pragma once

#include "../CommonUIDll/resourceCommonUIDll.h" //jing
#define WMU_PROGRESSXJ_RNG  (WM_APP+8)  // WMU-> window message user;
#define WMU_PROGRESSXJ_CRNT  (WM_APP+9)  // WMU-> window message user;


class CDlgProgressxj : public CDialog
{
// Construction
public:
	CDlgProgressxj(CWnd* pParent = NULL);   // standard constructor
public:	
	int setPosition(int pos);
	int setRange(int low, int high);

// Dialog Data
	//{{AFX_DATA(CDlgProgressxj)
	enum { IDD = IDD_PROGRESSXJ };
	CProgressCtrl	m_ctlProgressSign;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgProgressxj)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgProgressxj)
		// NOTE: the ClassWizard will add member functions here
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	//afx_msg void OnBnClickedBtnCancel();
	//int* m_pnCancel;
	//afx_msg void OnBnClickedCancel();
	int m_nPositLow;
	int m_nPositHigh;
	int m_nPositCrnt;
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};
//
////{{AFX_INSERT_LOCATION}}
//// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
//
//#endif // !defined(AFX_DLGPROGRESSXJ_H__4ABC4A4B_BE4D_11D4_8620_444553540001__INCLUDED_)
