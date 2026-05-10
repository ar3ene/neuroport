#pragma once

#include "afxwin.h"
#include "afxdialogex.h"
#include "..\SerialPortxjDll\staticserialportlog.h"
#include "..\CommonDIDllxj\CLxyzRxyzSets.h"
#include "..\PhDigitalDataDll\DigitTrackFace9File.h"
#include "..\PhDigitalDataDll\digittrackfacexj.h"	// Added by ClassView
#include "..\PhDigitalDataDll\DlgDigitDataManager.h"
//#include "CAdcPhUsbComxj.h"
#include "CUsbComPhFastRakxj.h"
#include "resource.h"

#define PA_TIME 600

class CDlgAcqPolhemusStd : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgAcqPolhemusStd)

public:
	CDlgAcqPolhemusStd(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgAcqPolhemusStd();
 
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ACQUIRE_POLHEMUS_STD };// Dialog Data
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CButton m_btnOpenConnect;
	CButton m_btnCloseConnect;

	CButton	m_btnStartDigit;
	CButton	m_btnFiducial;
 	CButton	m_btnSensor;
	CButton	m_btnShape;
	CButton m_btnTrackNavigate;	 //== nevigation
	CButton m_btnRest;	 //no data processing
	CButton m_btnStop;
	CButton m_btnExit;

	int m_nRunTime;
	int(*m_updtCbk)(float x, float y, float z);

	int m_nFlash;
	CString m_sFilePath;

	CUsbComPhFastRakxj* m_pPhFastrak;

	CDigitDataxj* m_pDigitDataxj;
	CDigitTrackFacexj* m_pDigitTrackFace;//contain the digitdata;

	//CDlgDigitDataManager* m_pDlgDigitDataManagerFiducial;
	//CDlgDigitDataManager* m_pDlgDigitDataManagerSensor;
	//CDlgDigitDataManager* m_pDlgDigitDataManagerShape;
	//CDlgDigitDataManager* m_pDlgDigitDataManagerTrack;//navigation
	CStaticSerialPortLog m_staticReadFlag;
	CString m_sAcqWndTitle;

	CComboBox m_cmbDataInputMode;
	int m_nDataInputMode;
	int m_nReadResult;

	CEdit m_editMsgOutput;
	INT m_nTextSize;
	INT m_nTextLimit;

	BOOL m_bAutoSetInputMode;
	UINT_PTR m_uTimeEventID;
	int m_nDataSendDurationMs;
private:
	int acqSetOpen();
	int acqSetSave();
public:
	CUsbComPhFastRakxj* checkInitPh(int bInit);
	int cleanPhUsbComFastrak();

	int setUpdateInputDataMode(int nStage);

	int _01OpenConnect();

	int _02setStylusSendData();
	int _03setContinueSendData();
	int _04setTimedSendData();
	int _05setClickReadData();
	int _06setReadLastData();

	int _07CloseDisconnect();
	int _08ResetOpenConnect();

	int isReadyForRead(void);
	int isReady4digit(void);





public:
	int timerSetEvent();
	int timerKillEvent();
	int serialize20060606(CArchive& ar);
	int serializeConfigInfo(CArchive& ar);
	int addMsg2output(CString& csMsg);
	int hightWorkingButton();
	int enableAllButtons(bool bEnable);
	int _00drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt);
	int getSnsPosition(double* pdXyzOrn6);
protected:
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
public:
	afx_msg void OnBnClickedBtnOpenConnect();
	afx_msg void OnBnClickedBtnCloseConnect();
	afx_msg void OnBtnStartDigitize();

	afx_msg void OnBtnDigitFiducialPts();
	afx_msg void OnBtnDigitSensor();
	afx_msg void OnBtnDigitShapePts();
	afx_msg void OnBtnDigitTrackNavigate();

	afx_msg void OnCbnSelchangeCmbDataInputMode();

	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnExit();

	afx_msg void OnBnClickedBtnAcqSensorDataManager();
	afx_msg void OnBnClickedBtnAcqShapeDataManager();
	afx_msg void OnBtnDigitPortReadingStop();
	afx_msg void OnBnClickedBtnAcqFiducialInput();
	afx_msg void OnBnClickedBtnAcqSaveConfiginfo();
	afx_msg void OnBnClickedBtnAcqOpenConfiginfo();
	afx_msg void OnBnClickedBtnAcqSaveasConfiginfo();
	afx_msg void OnBnClickedBtnRest();
	afx_msg void OnBnClickedBtnClean();
	afx_msg void OnBnClickedBtnReadOne();
	afx_msg void OnBnClickedBtnReadLast();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	afx_msg void OnBnClickedBtnAcqTrackDataManager();
	afx_msg void OnEnChangeEditCapinputDuration();
};
	//afx_msg void OnBnClickedBtnDigitrackerSetting();
	//afx_msg void OnBtnPolhemusSet();
  //	CAdcPhUsbComxj* m_pAdcPhFstrk;
