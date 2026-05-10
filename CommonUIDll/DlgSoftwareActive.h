#pragma once

#include "SoftwareCheck06Mail.h"
#include "resourceCommonUIDll.h"

class CDlgSoftwareActive : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSoftwareActive)

public:
	CDlgSoftwareActive(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSoftwareActive();

// Dialog Data
	enum { IDD = IDD_POWERDOC_ACTIVATE_SOFTWARE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	CSoftwareCheck06Mail* m_pSoftwareCheck06Mail;
	CString m_sCpuProductID;
	CString m_sActCpuKey;
	int m_bActiveProduct;

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedMfclinkEmailProductId();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnSendProductId4key();
	afx_msg void OnBnClickedBtnSendCheckActive();
	afx_msg void OnEnChangeRicheditProductUid();
};
