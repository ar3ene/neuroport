#pragma once
#include "EEGelectrode09File.h"
#include "resource.h"


class CDlgSnsElectrodGeom : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSnsElectrodGeom)

public:
	CDlgSnsElectrodGeom(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSnsElectrodGeom();

// Dialog Data
	enum { IDD = IDD_SENSOR_GEOM_ELECTRODE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CEEGelectrode09File* m_pElectrode;

	CComboBox m_cmbEegChnlType;
	int m_nEegType;

	CString m_sEegChnlName;
	double m_dElectrodePosX;
	double m_dElectrodePosY;
	double m_dElectrodePosZ;
	double m_dElectrodeOrnX;
	double m_dElectrodeOrnY;
	double m_dElectrodeOrnZ;

	CWnd* m_pViewer;
public:
	int _data2dlg();
	int _dlg2data();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeComboElectrodTypeSelect();
	afx_msg void OnBnClickedBtnApplyToData();
	afx_msg void OnBnClickedBtnUpdate();

};
