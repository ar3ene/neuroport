#pragma once
#include "ListBrainAreaPointxj.h"
#include "resourceCommonDIDllxj.h"
#include "afxcmn.h"
#include "afxwin.h"


class CDlgSetupBrainPointLabel : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSetupBrainPointLabel)

public:
	CDlgSetupBrainPointLabel(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSetupBrainPointLabel();

// Dialog Data
	enum { IDD = IDD_SETUP_BRAIN_REGION_AREA_POINT_LABEL };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CBrainRegion09File* m_pBrainRegion09File;

	CListBrainAreaPointxj m_listBal;
	CComboBox m_cmbBrainRegion;
	CComboBox m_cmbBrainArea;
	double m_dPointX;
	double m_dPointY;
	double m_dPointZ;
	double m_dRange;
	CString m_sLabel;
 	int m_nBrainPointID;

	int m_nBrainRegion;
	int m_nBrainArea;

public:
	int data2dlg();
	int dlg2data();
public:
	afx_msg void OnCbnSelchangeCmbBrainRegion();
	afx_msg void OnCbnSelchangeCmbBrainArea();
	afx_msg void OnBnClickedBtnAddPointLabel();
	afx_msg void OnBnClickedOk();
	afx_msg void OnLvnItemchangedListBrainAreaPoints(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnSaveBrainAreaLabel();
	afx_msg void OnBnClickedBtnOpenBrainAreaLabel();
	afx_msg void OnBnClickedBtnGetPoint4msi();
	afx_msg void OnBnClickedBtnDeletePointLabel();
	afx_msg void OnBnClickedBtnBrainAreaLabelApplys();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};
