#pragma once
#include "afxwin.h"
#include "..\CommonUIDll\RichInfoxj.h"


#include "ExgDriverBciOpen09Acq.h"
#include "MfcListOpenBciElctSnsxj.h"

#include "resource.h"
#include "afxcmn.h"

#define MONITOR_OPENBCI_DEVICE 200

class CDlgSetupOpenBciCytonDaisy : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSetupOpenBciCytonDaisy)

public:
	CDlgSetupOpenBciCytonDaisy(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSetupOpenBciCytonDaisy();

// Dialog Data
	enum { IDD = IDD_SETUP_OPENBCI_CYTON_DAISY_BOARD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CExgDriverBciOpen09Acq* m_pDriverBciOpen;
	CMfcListOpenBciElctSnsxj m_listOpenBciElectrodes;

	CComboBox m_cmbTestSignalType;

	CComboBox m_cmbAcqChnl;
	int m_nAcqChnlCurrent;
	int m_nTestSignalTypeAct;

	CComboBox m_cmbChnlGain;
	CComboBox m_cmbInputType;
	BOOL m_bPowerDown;
	BOOL m_bInBias;
	BOOL m_bToSRB2;
	BOOL m_bAllN2SRB1;
	int m_nImpdncMeasDuration;

	int m_nGainIdCurrent;
	int m_nADSinputTypeCurrent;

	CComboBox m_cmbReadStreamMode;
	int m_nReadStreamMode;
	BYTE m_nRadioChannel;
	BYTE m_ucPollTime;


	CComboBox m_cmbWorkModality;
	int m_nWorkModality;
	BOOL m_bOpenComSynch;
	CComboBox m_cmbSerialPorts;
	int m_nADSinputType;

	CButton m_btnDisconnectCloseSP;
	CButton m_btnConnect;
	CButton m_btnAutoFindHdwr;
	CComboBox m_cmbDeviceType;


	UINT_PTR m_uMonitorTimeID;
	UINT m_nMonitUpdateTime;
	CButton m_btnMonitorSns;

	int m_nFlash;
	CFont m_fontText;
	CButton* m_pBtnLastDraw;

	int m_bRecordCommandResponse;
	CString m_sActChnl;

	CComboBox m_cmbImpdnChnlType;
	int m_nImpdnChnlType;

	int m_nOpenComTryTime;

public:
	int setupAcqChnlCmb();
	int setupTestSignalCmd();
	int setupGain();
	int setupInputType();
	int updatePorts();

	int dlg2data();
	int data2dlg();
	int updateDeviceType();

	int drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt);
	int hightWorkingButton();

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeCmbAcqchnl();
	afx_msg void OnBnClickedBtnTurnOn();
	afx_msg void OnBnClickedBtnTurnOff();
	afx_msg void OnCbnSelchangeCmbTestSignalType();
	afx_msg void OnBnClickedTestSignals();
	afx_msg void OnCbnSelchangeCmbGainSet();
	afx_msg void OnCbnSelchangeCmbAdsinputType();
	afx_msg void OnBnClickedCkPowerDown();
	afx_msg void OnBnClickedCkPowerBiosSet();
	afx_msg void OnBnClickedCkPowerSbr2Set();
	afx_msg void OnBnClickedCkPowerSbr1Set();
	afx_msg void OnBnClickedSendChnlSettings();
	afx_msg void OnBnClickedSetAllChannelsDefault();
	afx_msg void OnBnClickedGetAllChannelsDefaultInfo();
	afx_msg void OnBnClickedImpedanceMeasureStart();
	afx_msg void OnBnClickedImpedanceMeasureStop();
	afx_msg void OnBnClickedImpedanceMeasureAllElectrodes();
	afx_msg void OnEnChangeEditImpedanceMeasureDuration();
	afx_msg void OnCbnSelchangeCmbReadStreamMode();
	afx_msg void OnBnClickedQueryRegisterSettings();
	afx_msg void OnBnClickedResetOpenbci();
	afx_msg void OnBnClickedAttachDaisyModule();
	afx_msg void OnBnClickedRemoveDaisyModule();
	afx_msg void OnBnClickedGetRadioChannel();
	afx_msg void OnBnClickedSetRadioChannel();
	afx_msg void OnBnClickedSetRadioPollTime();
	afx_msg void OnBnClickedGetRadioPollTime();
	afx_msg void OnEnChangeEditRadioPollTime();
	afx_msg void OnEnChangeEditRadioChannel();
	afx_msg void OnBnClickedDongleOpenbciboardConnect();
	afx_msg void OnCbnSelchangeCmbAcqModality();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPortsOpenallserialports();
	afx_msg void OnPortsCloseallserialports();
	afx_msg void OnBnClickedCkOpenSync();
	afx_msg void OnCbnSelchangeCmbSerialPorts();
	afx_msg void OnBnClickedBtnConnectComDevice();
	afx_msg void OnBnClickedBtnCloseComDevice();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedMonitorSnsStatus();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnCbnSelchangeCmbDeviceType();
	afx_msg void OnOptionRecordcommandresponses();
	afx_msg void OnInitMenu(CMenu* pMenu);
	afx_msg void OnBnClickedBtnTurnOnAllChnls();
	afx_msg void OnBnClickedBtnTurnOffAllChnls();
	afx_msg void OnBnClickedSendSettings2allchnl();
	afx_msg void OnLvnItemchangedListOpenbciElectrodes(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCbnSelchangeCmbImpedanceNptype();
	afx_msg void OnBnClickedBtnFindDevices();
	afx_msg void OnEnChangeEditOpencomTrytime();
};

//CString m_sModalityInstruction;
//CRichInfoxj m_richInfo;
//CRichEditCtrl m_reWorkModalityInstruct;
