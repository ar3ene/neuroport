#pragma once
#include <afxdialogex.h>
#include "MeAcqDataxj.h"
#include "resource.h"

class CDlgAcqElectrodeSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgAcqElectrodeSetup)

public:
	CDlgAcqElectrodeSetup(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgAcqElectrodeSetup();

// Dialog Data
	enum { IDD = IDD_EEG_ELECTRODE_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CMeAcqDataxj* m_pMegData;
	CMeAcqTrialxj* m_pMDTrial;
	CEEGelectrodexj* m_pElectrode;
	CWnd* m_pViewer;

	CComboBox m_cmbEegChnlType;
	int m_nEegType;

	CString m_sEegChnlName;
	double m_dElectrodePosX;
	double m_dElectrodePosY;
	double m_dElectrodePosZ;
	double m_dElectrodeOrnX;
	double m_dElectrodeOrnY;
	double m_dElectrodeOrnZ;

	BOOL m_bCnnelVisible;

	int m_nSeegProbeID;
	int m_nSeegContactID;

	int m_nChnlIDcurrent;
	int m_nChnlIDnew;
	BOOL m_bEditChnlOrder4AllTrials;

	CListCtrl* m_pListEegElct;
public:
	int _data2dlg();
	int _dlg2data();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeComboElectrodTypeSelect();
	afx_msg void OnBnClickedBtnGetMsiIeeg();
	afx_msg void OnBnClickedBtnApplyToData();
	afx_msg void OnBnClickedBtnUpdate();
	afx_msg void OnBnClickedBtnExchangeId();
	afx_msg void OnBnClickedBtnSetNewId();
	afx_msg void OnBnClickedBtnGetSeegProbeSelectContact();
};
