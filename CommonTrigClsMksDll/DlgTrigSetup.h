
#pragma once
#include "resource.h"
#include "MarkerManager.h"	// Added by ClassView
#include "afxwin.h"
/////////////////////////////////////////////////////////////////////////////
// CDlgTrigSetup dialog

class CDlgTrigSetup : public CDialog
{
// Construction
public:
	CDlgTrigSetup(CWnd* pParent = NULL);   // standard constructor
	enum { IDD = IDD_TRIG_SETUP };

protected:
	DECLARE_MESSAGE_MAP()
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

public:
	CMarkerDataxj *m_pTrigparmxj;
	TrigScanParam* m_pTrigSP;
	CComboBox m_cbScanType;
	CComboBox m_cbPulseType;
	double m_dThreshold;
	CString m_sNameBsc;
 
	CString	m_sTrigName;
	int		m_nTrigValue;
	CString	m_sTrigComment;
protected:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
public:
 	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeComboScanType();
	afx_msg void OnCbnSelchangeComboTrigPointType();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.
//#if !defined(AFX_DLGTRIGSETUP_H__3C04429F_FD5D_4590_87C4_8084145A5BA1__INCLUDED_)
//#define AFX_DLGTRIGSETUP_H__3C04429F_FD5D_4590_87C4_8084145A5BA1__INCLUDED_
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//// DlgTrigSetup.h : header file
////
//#endif // !defined(AFX_DLGTRIGSETUP_H__3C04429F_FD5D_4590_87C4_8084145A5BA1__INCLUDED_)
