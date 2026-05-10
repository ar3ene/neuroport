#if !defined(AFX_DLGSPWAITEVTLOG_H__7D55EFE1_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_DLGSPWAITEVTLOG_H__7D55EFE1_EE98_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSPwaitEvtLog.h : header file
//
#include "Resource.h" //by jing
#include "SerialPortxj5Read.h"	// Added by ClassView
#include "MegSerialPort05Event.h"

#define  TIME_WAIT_SPEVT 200

/////////////////////////////////////////////////////////////////////////////
// CDlgSPwaitEvtLog dialog

class CDlgSPwaitEvtLog : public CDialog
{
// Construction
public:
	CDlgSPwaitEvtLog(CWnd* pParent = NULL);   // standard constructor
 
	enum { IDD = IDD_SP_EVENT_WAIT_LOG };
 	DECLARE_MESSAGE_MAP()

public:
	BOOL m_bWaitCommEvt;
 	int m_bSerialPort4MegEeg;

	CSerialPortxj5PortEvents *m_pSerialPortxj4Default;
	CMegSerialPort07Xevent* m_pMegSerialPort06ReadOL;

	CString	m_strSPevtLog;
 
	public:
	int getPortEvt();
	virtual BOOL DestroyWindow();
 	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
 
public:
 
	afx_msg void OnBtnClear();
	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);


};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPWAITEVTLOG_H__7D55EFE1_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
