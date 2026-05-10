#pragma once
#include "VirtMeSystem.h"
#include "resource.h"
//#include "afxwin.h"
#include "afxdialogex.h" 

class CDlgSimulSignalSet : public  CDialogEx
{
	DECLARE_DYNAMIC(CDlgSimulSignalSet)

public:
	CDlgSimulSignalSet(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSimulSignalSet();

// Dialog Data
	enum { IDD = IDD_DLG_SIMULATE_SIGNAL_SETTING };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CDriverVirtual* m_pVirtMeSystem;

	CComboBox m_cmbSimulSignalType;
	double m_dFreqHz;
	double m_dAmpMeg;
	double m_dAmpEeg;
	double m_dAmpTrig;
	double m_dAmpOther;

	CWnd* m_pView;
public:
	int _data2dlg();
	int _dlg2data();

public:

	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnUpdate();
	afx_msg void OnBnClickedBtnApply();
	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeCmbSimulateSignalType();
	BOOL m_bRandomizeAmplitudeSns;
	afx_msg void OnBnClickedCkRandomAmpSensor();
	BOOL m_bRandomizeAmpSpatiotemporally;
	afx_msg void OnBnClickedCkRandomAmpSpatiotemporal();
};
