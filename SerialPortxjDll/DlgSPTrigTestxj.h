#if !defined(AFX_DLGSPTRIGTESTXJ_H__421743A0_3FAD_11D4_8620_444553540001__INCLUDED_)
#define AFX_DLGSPTRIGTESTXJ_H__421743A0_3FAD_11D4_8620_444553540001__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DlgSPTrigTestxj.h : header file
//
#include "../SerialPortxjDll/Resource.h" //by jing
#include "SerialPortxj5trigger.h"	// Added by ClassView
#define NUM_PORTNAME  4

/////////////////////////////////////////////////////////////////////////////
// CDlgSPTrigTestxj dialog

class AFX_EXT_CLASS CDlgSPTrigTestxj : public CDialog
{
// Construction
public:
	CDlgSPTrigTestxj(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CDlgSPTrigTestxj)
	enum { IDD = IDD_SPTRIG_TESTXJ };
	CComboBox	m_cbPortName;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlgSPTrigTestxj)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDlgSPTrigTestxj)
	virtual BOOL OnInitDialog();
	afx_msg void OnOpen();
	afx_msg void OnClose();
	afx_msg void OnRadioPin1();
	afx_msg void OnRadioPin2();
	afx_msg void OnRadioPin3();
	afx_msg void OnRadioPin9();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()


public:
	CString m_aPortName[NUM_PORTNAME];
	CSerialPortxj5trigger m_serialPortxj5trigger;

};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLGSPTRIGTESTXJ_H__421743A0_3FAD_11D4_8620_444553540001__INCLUDED_)
