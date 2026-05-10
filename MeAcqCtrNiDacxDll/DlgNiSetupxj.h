#pragma once
#include "resource.h"
#include "afxwin.h"
#include "MeNicDaq9171Driver09Acq.h"

class CDlgNiSetupxj : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgNiSetupxj)

public:
	CDlgNiSetupxj(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgNiSetupxj();

// Dialog Data
	enum { IDD = IDD_SETUP_NI9205CDAQ9171 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	DECLARE_MESSAGE_MAP()
public:
	CString m_sConfigMeSystemType;
	CComboBox m_cmbLinkModeSampRate;
	CComboBox m_cmbNiDvcList;
	CComboBox m_cmbPin2ChnlList;
	int m_nSamplePerChnlTime;
	CMeNicDaq9171Driver09Acq* m_pMeNicDaq9171Driver;
public:
	int data2dlg();
	int dlg2data();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeCombLinkmodeSamprate();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEditSampleChnl();
	afx_msg void OnBnClickedButtonUpdate();
	afx_msg void OnBnClickedButtonApply();
	double m_dMeasureValueMin;
	double m_dMeasureValueMax;
	afx_msg void OnBnClickedButtonCreatTask();
	afx_msg void OnBnClickedButtonCleanTask();
};
