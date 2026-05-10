#pragma once
#include "afxwin.h"
#include "SerialPortxj.h"
#include "../SerialPortxjDll/Resource.h" //by jing

// CDlgSPTimeoutSelector dialog

class CDlgSPTimeoutSelector : public CDialog
{
	DECLARE_DYNAMIC(CDlgSPTimeoutSelector)

public:
	CDlgSPTimeoutSelector(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSPTimeoutSelector();

// Dialog Data
	enum { IDD = IDD_SP_TIMEOUT_SELECTOR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	int m_nReturnValue; /* the return value from the dialog, depending on the button pressed */

	virtual BOOL OnInitDialog();
	CStatic m_ctlDialogErrorIcon;
	afx_msg void OnBnClickedRetry();
	afx_msg void OnBnClickedRestart();
	afx_msg void OnBnClickedCloseapplication();
};
