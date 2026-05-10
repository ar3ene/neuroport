#if !defined(AFX_DLGSPSET_H__7D55EFE3_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_DLGSPSET_H__7D55EFE3_EE98_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSPset.h : header file
//
#include "../SerialPortxjDll/Resource.h" //by jing
#include "SerialPortxj5Read.h"	// Added by ClassView
#include "StaticSerialPortLog.h" //by jing
#include "DlgSPcomstate.h"	// Added by ClassView
#include "DlgSPwaitEvtLog.h"	// Added by ClassView

#define CHECK_SP 200

/////////////////////////////////////////////////////////////////////////////
// CDlgSerialPortSetup dialog

class CDlgSerialPortSetup : public CDialog
{
// Construction
public:
	CDlgSerialPortSetup(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSerialPortSetup)
	enum { IDD = IDD_SP_SET_DLG };
	DECLARE_MESSAGE_MAP()

public:

	CButton	m_btnComProp;
	CStaticSerialPortLog	m_staticSPLog;
	CButton	m_comClose;
	CButton	m_comOpen;
	CComboBox	m_cbComStopbit;
	CComboBox	m_cbPortName;
	CComboBox	m_cbComParity;
	CComboBox	m_cbComDataBits;
	CComboBox	m_cbComBaud;
	CString	m_srSPInfo;
	CString	m_sCommand;
	CString	m_sReceivData;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSerialPortSetup)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CDlgSPwaitEvtLog *m_pDlgSPwaitEvtLog;
	int updateUI();
	int setCtlData2SPdcb();
	int initSPdcb2DlgCtl();

	// Generated message map functions
	//{{AFX_MSG(CDlgSerialPortSetup)
	afx_msg void OnBtnComOpen();
	afx_msg void OnBtnComClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnCommunicateState();
	afx_msg void OnBtnCommunicateTime();
	afx_msg void OnBtnUpdate();
	afx_msg void OnBtnCleanLog();
	afx_msg void OnBtnComprop();
	afx_msg void OnBtnFlowctl();
	afx_msg void OnBtnEvtmask();
	afx_msg void OnBtnEvtlog();
	afx_msg void OnBtnSendFile();
	afx_msg void OnBtnSendCmd();
	afx_msg void OnBtnReceiveFile();
	afx_msg void OnBtnStopSending();
	//}}AFX_MSG

public:
	CSerialPortxj5PortEvents *m_pSerialPortxj4Default;
	CDlgSPcomstate *m_pdlgSPcomstate;
	unsigned long m_uResetWaitTime;
	BOOL m_bHardwareShaking;
	BOOL m_bInitReset;
	CComboBox* m_pDigiTrackCB;
	UINT m_uCommEvtWaitTime;

private:
	CString m_aPortName[NUM_PORTNAME];

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnAppy();
	afx_msg void OnBnClickedBtnCancel();
	int getSerialPortSetting2Dlg(void);
	afx_msg void OnBnClickedBtnCleanReceiveData();
	afx_msg void OnEnChangeEditCommevtWaitTime();
	afx_msg void OnBnClickedBtnSaveReceiveData();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPSET_H__7D55EFE3_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
