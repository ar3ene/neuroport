#if !defined(AFX_DLGSERIALPORTFLOWCTL_H__31BD72E2_F26E_11D3_9702_F4B329023168__INCLUDED_)
#define AFX_DLGSERIALPORTFLOWCTL_H__31BD72E2_F26E_11D3_9702_F4B329023168__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSerialPortFlowCtl.h : header file
//

#include "Resource.h" //by jing
#include "SerialPortxj5Read.h"	// Added by ClassView
#include "MegSerialPort06ReadOL.h"

/////////////////////////////////////////////////////////////////////////////
// CDlgSerialPortFlowCtl dialog

class CDlgSerialPortFlowCtl : public CDialog
{
// Construction
public:
	CDlgSerialPortFlowCtl(CWnd* pParent = NULL);   // standard constructor
 
	enum { IDD = IDD_SP_FLOWCONTROL };
	DECLARE_MESSAGE_MAP()

public:
	CButton	m_ckTxSendXOff;
	CButton	m_ckXOnOffOut;
	CButton	m_ckXOnOffIn;
	CButton	m_ckDSRsensitivity;
	CButton	m_ckDSR;
	CButton	m_ckCTS;
	CComboBox	m_cbRTS;
	CComboBox	m_cbDTR;
	DWORD	m_dwXOffLimit;
	DWORD	m_dwXOnLimit;
	BYTE	m_cXOff;
	BYTE	m_cXOn;

	int m_bSerialPort4MegEeg;
 	CSerialPortxj5PortEvents *m_pSerialPortxj4Default;
	CMegSerialPort06ReadOL* m_pMegSerialPort06ReadOL;

 	public:
	int getSPDcb2DlgData();
	int setDlgData2SPDcb();
public:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnOK();
 protected:
 
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnRtsCts();
	afx_msg void OnBtnDtrDsr();
	afx_msg void OnBtnXonoff();
	afx_msg void OnBtnNone();


public:
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSERIALPORTFLOWCTL_H__31BD72E2_F26E_11D3_9702_F4B329023168__INCLUDED_)
