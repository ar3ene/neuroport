#pragma once

#include <afxdialogex.h>

#include "MeAcqDataxj.h"
#include "ListAcqElectrodexj.h"
#include "resource.h"

class CDlgAcqEegManager : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgAcqEegManager)

public:
	CDlgAcqEegManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgAcqEegManager();

// Dialog Data
	enum { IDD = IDD_EEG_CHANNEL_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CMeAcqDataxj *m_pMegData;
	CWnd* m_pView;

	CListAcqElectrodexj m_listEegElectrode;

	CString m_sName;
	double m_dPosX;
	double m_dPosY;
	double m_dPosZ;
	double m_dImpedance;
	BOOL m_bShowEegOnly;
	BOOL m_bEegSnsor;
	BOOL m_bVisible;
	BOOL m_bIeeg;
	BOOL m_bSeeg;

	BOOL m_bDynamicUpdateSetupDlg;
	CDialog* m_pDlgEegElectrodeSetup;

public:
	int data2dlg();
	int dlg2data();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnEegPmtApply();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLvnItemchangedListMedSensors(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnEegPmtGetstd();
	afx_msg void OnBnClickedBtnEegPmtUpdate();
	afx_msg void OnMedSensorEdit();
	afx_msg void OnBnClickedCheckShowEeg();
	afx_msg void OnBnClickedCheckShowEegSensor();
	afx_msg void OnBnClickedCheckShowEegVisible();
	afx_msg void OnBnClickedCheckShowIeeg();
	afx_msg void OnBnClickedCheckShowSeeg();
	afx_msg void OnEditDynamicupdatesetupdialog();
	afx_msg void OnFileSaveelectrodefile();
	afx_msg void OnFileOpenelectrodefile();
	afx_msg void OnFileOpenelectrodefiletoalltrials();
	afx_msg void OnFileImportElectrodeFile();
	afx_msg void OnEditRemovespaceinchannelname();

};
