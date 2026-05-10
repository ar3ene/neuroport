#pragma once
#include "resource.h"
#include "MegSerialPort10File.h"

#include "StaticSerialPortLog.h" //by jing
#include "DlgSPcomstate.h"	// Added by ClassView
#include "DlgSPwaitEvtLog.h"	// Added by ClassView

#define TIME_EVT_CHECK_SP 200

class CDlgSerialPortSetup4MegEeg : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSerialPortSetup4MegEeg)

public:
	CDlgSerialPortSetup4MegEeg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSerialPortSetup4MegEeg();

// Dialog Data
	enum { IDD = IDD_SP_SET_MEGEEG };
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

public:
	CMegSerialPort10File *m_pSerialPortxj4Default;
	CDlgSPcomstate *m_pdlgSPcomstate;
	unsigned long m_uResetWaitTime;
	BOOL m_bHardwareShaking;
	BOOL m_bInitReset;
	CComboBox* m_pDigiTrackCB;
	UINT m_uCommEvtWaitTime;
 	CString m_aPortName[NUM_PORTNAME];
 
	CDlgSPwaitEvtLog *m_pDlgSPwaitEvtLog;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual BOOL DestroyWindow();
	virtual BOOL OnInitDialog();

public:

	int updateUI();
	int setCtlData2SPdcb();
	int initSPdcb2DlgCtl();

public:
	afx_msg void OnBtnComOpen();
	afx_msg void OnBtnComClose();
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
 
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnAppy();
	afx_msg void OnBnClickedBtnCancel();
	int getSerialPortSetting2Dlg(void);
	afx_msg void OnBnClickedBtnCleanReceiveData();
	afx_msg void OnEnChangeEditCommevtWaitTime();
	afx_msg void OnBnClickedBtnSaveReceiveData();

	UINT_PTR m_uTimeId4checkCom;
	int m_nTime4checkCom;
	afx_msg void OnPortsOpenAllPorts();
};
