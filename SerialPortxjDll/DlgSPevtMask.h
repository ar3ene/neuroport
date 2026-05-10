#if !defined(AFX_DLGSPEVTMASK_H__7D55EFE2_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
#define AFX_DLGSPEVTMASK_H__7D55EFE2_EE98_11D3_9702_C79E030D6C08__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSPevtMask.h : header file
//

#include "Resource.h" //by jing
#include "SerialPortxj4Default.h"	// Added by ClassView
#include "MegSerialPort06ReadOL.h"
/////////////////////////////////////////////////////////////////////////////
// CDlgSPevtMask dialog

class CDlgSPevtMask : public CDialog
{
// Construction
public:
	CDlgSPevtMask(CWnd* pParent = NULL);   // standard constructor
 
	enum { IDD = IDD_SP_EVT_MASK };
	DECLARE_MESSAGE_MAP()

public:
	CButton	m_ckSendAll;
	CButton	m_ckRLSDchange;
	CButton	m_ckRingDectected;
	CButton	m_ckPrintErr;
	CButton	m_ckFull80percent;
	CButton	m_ckEvtCharReceived;
	CButton	m_ckEvt2;
	CButton	m_ckEvt1;
	CButton	m_ckErrOccured;
	CButton	m_ckDSRchanged;
	CButton	m_ckCTSchanged;
	CButton	m_ckCharReceived;
	CButton	m_ckBreak;

	int m_bSerialPort4MegEeg;
	CSerialPortxj4Write *m_pSerialPortxj4Default;
	CMegSerialPort06ReadOL* m_pMegSerialPort06ReadOL;

public:
	int DlgCtl2SpEvtMask();
	int spEvtMask2DlgCtl();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
 	virtual void OnCancel();
	virtual BOOL OnInitDialog();

protected:
 
	afx_msg void OnBtnSetEvtMask();
	afx_msg void OnBtnGetEvtMask();
 


public:
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPEVTMASK_H__7D55EFE2_EE98_11D3_9702_C79E030D6C08__INCLUDED_)
