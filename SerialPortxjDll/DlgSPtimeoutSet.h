#if !defined(AFX_DLGSPTIMEOUTSET_H__7D55EFE4_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_DLGSPTIMEOUTSET_H__7D55EFE4_EE98_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSPtimeoutSet.h : header file
//

#include "Resource.h" //by jing
#include "SerialPortxj4Default.h"	// Added by ClassView
#include "MegSerialPort06ReadOL.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgSPtimeoutSet dialog

class CDlgSPtimeoutSet : public CDialog
{
// Construction
public:
	CDlgSPtimeoutSet(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSPtimeoutSet)
	enum { IDD = IDD_SP_SET_TIMEOUT };
	DWORD	m_dwW_TT_multipler;
	DWORD	m_dwW_TT_constant;
	DWORD	m_dwR_TT_multipler;
	DWORD	m_dwR_TT_constant;
	DWORD	m_dwR_interval_t;
	DWORD	m_dwReadBuff;
	DWORD	m_dwWriteBuff;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSPtimeoutSet)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int setSPtimeout();
	int setSPbuff();
	int getSPtimeout();
	int getSPbuff();

	// Generated message map functions
	//{{AFX_MSG(CDlgSPtimeoutSet)
	afx_msg void OnBtnSetNewtb();
	afx_msg void OnBtnGetOldtb();
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	CSerialPortxj4Write *m_pSerialPortxj4Default;
 	CMegSerialPort06ReadOL* m_pMegSerialPort06ReadOL;
	int m_bSerialPort4MegEeg;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPTIMEOUTSET_H__7D55EFE4_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
