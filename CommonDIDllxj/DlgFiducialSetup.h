#pragma once

#include "resourceCommonDIDllxj.h"

class CDlgFiducialSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgFiducialSetup)

public:
	CDlgFiducialSetup(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgFiducialSetup();

// Dialog Data
	enum { IDD = IDD_DLG_FIDUCIAL_POINT_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:

	double m_dPosx;
	double m_dPosy;
	double m_dPosz;
	CString m_sName;
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
