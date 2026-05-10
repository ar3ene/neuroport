#if !defined(AFX_DLGSPTRIGDIAGNOSIS_H__2D689802_3CBA_11D4_8620_444553540001__INCLUDED_)
#define AFX_DLGSPTRIGDIAGNOSIS_H__2D689802_3CBA_11D4_8620_444553540001__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CDlgSpTrigDiagnosis.h : header file
//
#include "SerialPortxj5trigger.h"	// Added by ClassView
#include "StaticSerialPortLog.h" //by jing
#include "../SerialPortxjDll/Resource.h" //by jing
#define TIME_PORTLOG 200 //show serial port status;

/////////////////////////////////////////////////////////////////////////////
// CDlgSpTrigDiagnosis dialog

class  CDlgSpTrigDiagnosis : public CDialog //can't be AFX_EXT_CLASS 
{
// Construction
public:
	CDlgSpTrigDiagnosis(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSpTrigDiagnosis)
	enum { IDD = IDD_DLG_SERIAL_TRIGSET };
	CButton	m_radioSetPin;
	CButton	m_radioPin1;
	CButton	m_ckTrigRun;
	CStaticSerialPortLog	m_staticSPLog;
	CComboBox	m_cbPortName;
	int		m_nStep;
	UINT	m_uInterval;
	int		m_nTrials;
	UINT	m_uTrigger;
	DWORD	m_wSPortAddress;
	int		m_uTrigWay;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSpTrigDiagnosis)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgSpTrigDiagnosis)
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnComOpen();
	afx_msg void OnBtnComClose();
	afx_msg void OnRadioPin1();
	afx_msg void OnRadioPin2();
	afx_msg void OnRadioPin3();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnSendcmd();
	afx_msg void OnTest();
	afx_msg void OnRadioPinClean();
	afx_msg void OnRadioTurnPin();
	afx_msg void OnRadioPulse();
	afx_msg void OnRadioSpdata();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnRadioSpnumber();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	//CString m_sPortNameCrnt;
	CSerialPortxj5trigger *m_pSerialPortxj5trigger;
	friend class CSerialPortxj5trigger;

public:
	afx_msg void OnStnClickedStaticSplog2();
	int _data2dlg(void);
	int _dlg2data(void);
	//afx_msg void OnCbnSelchangeComboPort();
	afx_msg void OnCbnSelchangeComboPort();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPTRIGDIAGNOSIS_H__2D689802_3CBA_11D4_8620_444553540001__INCLUDED_)
