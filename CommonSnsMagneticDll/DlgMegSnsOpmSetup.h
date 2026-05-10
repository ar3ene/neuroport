#pragma once
#include "MEGSensor09File.h"
#include "resource.h"
#include "afxwin.h"

class CDlgMegSnsOpmSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgMegSnsOpmSetup)

public:
	CDlgMegSnsOpmSetup(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgMegSnsOpmSetup();

// Dialog Data
	enum { IDD = IDD_DLG_MEG_SNS_OPM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CMEGSensor09File* m_pMEGSensor;
	CComboBox m_cmbVapors;
	CComboBox m_cmbMegSnsType;

	CString m_sNameVapor;
	CString m_sNameGradOpm;
	double m_dPositionX;
	double m_dPositionY;
	double m_dPositionZ;
	double m_dDirectionX;
	double m_dDirectionY;
	double m_dDirectionZ;

	double m_dProperGain;
public:

	int _data2dlg();
	int _dlg2data();
	afx_msg void OnBnClickedAddVapor();
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeComboVapors();
	afx_msg void OnCbnSelchangeComboSnsType();
	afx_msg void OnBnClickedOk();
};
