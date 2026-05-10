#pragma once
#include <afxdialogex.h>
#include "MeAcqDataxj.h"
#include "resource.h"

// CDlgAcqMagsensorSetup dialog

class CDlgAcqMagsensorSetup : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgAcqMagsensorSetup)

public:
	CDlgAcqMagsensorSetup(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgAcqMagsensorSetup();

// Dialog Data
	enum { IDD = IDD_MEG_SENSOR_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CMeAcqDataxj* m_pMEGData9File;
	CMeAcqTrialxj *m_pMDTrial;
	CMeAcgChannelxj* m_pMeAcgChnl;
	CWnd* m_pViewer;

	int m_nOriginRunNum;
	CComboBox m_cbCoilArray;
	CString m_sRawName;
	CString m_sShowName;
	double m_dProperGain;
	double m_dqGain;
	double m_dIOGain;
	double m_dIoOffSet;
	int m_nTotalCoils;
	int m_nGradOrderNo;
	int m_nStimPolarity;
	double m_dEEGImpedance;
	int m_nCoilTurns;
	double m_dCoilArea;
	double m_fCoilPositionX;
	double m_fCoilPositionY;
	double m_fCoilPositionZ;
	double m_fCoilDirectionX;
	double m_fCoilDirectionY;
	double m_fCoilDirectionZ;
	int m_nHDCoilturns;
	double m_fHDCoilArea;
	double m_fHDCoilPositionX;
	double m_fHDCoilPositionY;
	double m_fHDCoilPositionZ;
	double m_fHDCoilDirectionX;
	double m_fHDCoilDirectionY;
	double m_fHDCoilDirectionZ;
	int m_nCurrentCoil;
	CString m_sSensorType;
	CString m_sSnsrCoilType;
public:

	int _dlg2data();
	int _data2dlg();
public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnSelchangeCbChannelType();
	afx_msg void OnCbnSelchangeComboCoilSelect();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEditHdSensorPsnx();
	int updateChnl();
};
