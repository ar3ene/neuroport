#pragma once

#include "afxwin.h"
#include "..\SerialPortxjDll\staticserialportlog.h"
#include "..\CommonDIDllxj\CLxyzRxyzSets.h"
#include "..\PhDigitalDataDll\DigitData9File.h"	// Added by ClassView
#include "..\PhDigitalDataDll\DigitTrackFace9File.h"
#include "..\PhDigitalDataDll\DlgDigitDataManager.h"
#include "AdcPhComxj.h"
#include "resource.h"

#define PA_TIME 600


class CDlgAcqPolhemusPro : public CDialog
{
// Construction
public:
	CDlgAcqPolhemusPro(CWnd* pParent = NULL); 
	~CDlgAcqPolhemusPro();
	enum { IDD = IDD_ACQUIRE_POLHEMUS_PRO};

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	DECLARE_MESSAGE_MAP()

// Implementation
public:
	CButton	m_btnSensor;
	CButton	m_btnShape;
	CButton	m_btnOpenPort;
	CButton	m_btnFiducial;
	CButton m_btnTrace;
	CButton m_btnStop;
	CButton m_btnExit;
	CButton m_btnSettings;
	CButton m_btnRest;
	int m_nRunTime;
	int(*m_updtCbk)(float x, float y, float z);

	int m_nFlash;
	CString m_sFilePath;

	CDigitData9File *m_pDigitData9File;
	CAdcPhComxj* m_pDigitTrackADCxj;
	CDigitTrackFace9File* m_pDigitTrackFace9File;
	CDlgDigitDataManager* m_pDlgDigitDataManagerShape;
	CDlgDigitDataManager* m_pDlgDigitDataManagerSensor;
	CDlgDigitDataManager* m_pDlgDigitDataManagerFiducial;
	CStaticSerialPortLog m_staticReadFlag;
	CString m_sAcqWndTitle;

	CComboBox m_cmbTrackSystem;
	BOOL m_bStylusDrive;

	CEdit m_editMsgOutput;
	INT m_nTextSize;
	INT m_nTextLimit;

	//by jing , connection settings;
	CDialog* m_pDlgPhmsCnctBsc;		 //basic polhemus connector
	CDialog* m_pDlgPhmsCnctPro;		 //professional polhemus connector

private:
	int acqSetOpen();
	int acqSetSave();

protected:





public:
	int serializeConfigInfo(CArchive& ar);
	int hightWorkingButton();
	int enableAllButtons(bool bEnable);
	int _00drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt);
	int getSnsPosition(double* pdXyzOrn6);
	int serialize20060606(CArchive& ar);
protected:
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
public:
	afx_msg void OnBtnPolhemusSet();
	afx_msg void OnBtnDigitFiducialPts();
	afx_msg void OnBtnDigitPortReadingStart();
	afx_msg void OnBtnDigitShapePts();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnExit();
	afx_msg void OnBtnDigitSensor();

	afx_msg void OnBnClickedBtnAcqSensorDataManager();
	afx_msg void OnBnClickedBtnAcqShapeDataManager();
	afx_msg void OnBtnDigitPortReadingStop();
	afx_msg void OnBtnDigitTrackPts();
	afx_msg void OnBnClickedBtnAcqFiducialInput();
	afx_msg void OnBnClickedBtnAcqSaveConfiginfo();
	afx_msg void OnBnClickedBtnAcqOpenConfiginfo();
	afx_msg void OnBnClickedBtnAcqSaveasConfiginfo();
	afx_msg void OnBnClickedBtnPortReset();
	afx_msg void OnBnClickedBtnRest();
	afx_msg void OnBnClickedBtnDigitrackerSetting();
	afx_msg void OnBnClickedBtnTrackerInit();
	afx_msg void OnCbnSelchangeCmbTracksystemSelect();
	afx_msg void OnBnClickedStylusDrive();
	int addMsg2output(CString& csMsg);
	afx_msg void OnBnClickedBtnClean();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
};

//CString m_portNameCurrent;
//CString m_trckSystCurrent;
