#if !defined(AFX_DLGSPCOMSTATE_H__7D55EFE0_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_DLGSPCOMSTATE_H__7D55EFE0_EE98_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSPcomstate.h : header file
//
#include "Resource.h" //by jing
#include "SerialPortxj4Default.h"	// Added by ClassView
#include "MegSerialPort06ReadOL.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgSPcomstate dialog

class CDlgSPcomstate : public CDialog
{
// Construction
public:
	CDlgSPcomstate(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSPcomstate)
	enum { IDD = IDD_SP_COM_MODEM_STATE };
	CButton	m_ckXOFFsent;
	CButton	m_ckXOFFhold;
	CButton	m_ckTXwait;
	CButton	m_ckRLSDhold;
	CButton	m_ckRSLDon;
	CButton	m_ckRingOn;
	CButton	m_ckEOFsent;
	CButton	m_ckDSRon;
	CButton	m_ckDSRhold;
	CButton	m_ckCTSon;
	CButton	m_ckCTShold;
	DWORD	m_dwInQue;
	DWORD	m_dwOutQue;
	CString	m_sSPerror;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSPcomstate)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	int SPModemStatus2DlgCtl();
	int SPComstate2DlgCtl();

	// Generated message map functions
	//{{AFX_MSG(CDlgSPcomstate)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


public:
	int refreshSPInfo();
	CSerialPortxj4Write *m_pSerialPortxj4Default;
 	CMegSerialPort06ReadOL* m_pMegSerialPort06ReadOL;
	int m_bCom4MegEeg;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPCOMSTATE_H__7D55EFE0_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
