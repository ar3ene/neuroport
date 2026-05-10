#pragma once
#include "afxdialogex.h"
//#include "..\MeAcqDataDllxj\MeAcqDataxj.h"
#include "ListAcqChnlxj.h"


#include "resource.h"

class CDlgHdwrChnlGeomManager : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgHdwrChnlGeomManager)

public:
	CDlgHdwrChnlGeomManager(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgHdwrChnlGeomManager();

// Dialog Data
	enum { IDD = IDD_ACQ_CHNL_GEOM_MANAGER };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
 	CListHdwrChnlGeomxj m_listMedSensors;
	CWnd* m_pViewer;
	BOOL m_bAcgeomEanble;
	BOOL m_bAcgeomBad;
	BOOL m_bAcgeomShow;

	HICON m_hIcon;

public:

	int data2dlg();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEditAddmegsens();
	afx_msg void OnEditAddeegelectrode();
	afx_msg void OnEditAddtrigger();
	afx_msg void OnViewRefresh();
	afx_msg void OnLvnItemchangedListChannels(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedBtnApply();
	afx_msg void OnBnClickedCheckEnable();
	afx_msg void OnBnClickedCheckBad();
	afx_msg void OnBnClickedCheckShow();
	afx_msg void OnEditEdit();
	afx_msg void OnEditDelete();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnHardwareMegmode();
	afx_msg void OnHardwareEegmodule19s2g4e1t();
	afx_msg void OnFileOpenhardwarechannels();
	afx_msg void OnFileSavechannels();
	afx_msg void OnBnClickedBtnGetPositionSnsDigitizer();
};
