#pragma once
#include "afxwin.h"

#include "QuSpinDriver09Acq.h"
#include "MfcListMagsnsxj.h"

#include "resource.h"

#define MONITOR_QUSPIN_DEVICE 200

class CDlgSetupQuSpinMagsns : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSetupQuSpinMagsns)

public:
	CDlgSetupQuSpinMagsns(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSetupQuSpinMagsns();

// Dialog Data
	enum { IDD = IDD_DLG_QUSPIN_MEG_SETUP };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	DECLARE_MESSAGE_MAP()

public:
	CQuSpinDriver09Acq* m_pQuSpinDriver;
	CMfcListMagsnsxj m_listMagsns;

	CComboBox m_cmbAnalogOutputGain;
	int m_nAnalogOutputGainType;
	CString m_sActChnl;
 
	int m_nFlash;
	int m_bRecordCommandResponse;

	CButton m_btnMonitorSns;
	UINT m_nMonitUpdateTime;
	UINT_PTR m_uMonitorTimeID;

	CFont m_fontText;
	CButton* m_pBtnLastDraw;
	CButton m_btnAutoStart;
	CButton m_btnFieldZeroing;
	CButton m_btnFieldZeroOff;
	CButton m_btnCalibrate;
	CButton m_btnSteamStart;
	CButton m_btnStreamStop;
	CButton m_btnRescanHdwr;



public:
	int data2dlg();
	int dlg2data();
	int drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt);
	int hightWorkingButton();

public:
 
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeCmbAdcGain();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLvnItemchangedListSrPortItem(NMHDR *pNMHDR, LRESULT *pResult);
 	afx_msg void OnBnClickedBtnAutoStart();
	afx_msg void OnBnClickedBtnFieldZero();
	afx_msg void OnBnClickedBtnCalibrate();
	afx_msg void OnBnClickedBtnQuickCalibrate();
	afx_msg void OnBnClickedBtnFieldXyz();
	afx_msg void OnBnClickedBtnFieldYz();
	afx_msg void OnBnClickedBtnFieldReset();
	afx_msg void OnBnClickedBtnDualAxis();
	afx_msg void OnBnClickedBtnZAxis();
	afx_msg void OnBnClickedBtnYAxis();
	afx_msg void OnBnClickedBtnSendCommand2allChnl();
	afx_msg void OnBnClickedBtnSendCommand2selectChnl();
	afx_msg void OnEnChangeEditActChannel();
	afx_msg void OnEnChangeEditSendCommand2allChnl();
	afx_msg void OnEnChangeEditSendCommand2selectChnl();
	afx_msg void OnBnClickedBtnReboot();
	afx_msg void OnBnClickedBtnRescan();
	afx_msg void OnBnClickedBtnUpdate();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnMonitSns();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnCommandsQueryserialnumber();
	afx_msg void OnCommandsConfigureasmaster();
	afx_msg void OnCommandsConfigureasslave();
	afx_msg void OnOptionsRecordcommandresponses();
	afx_msg void OnBnClickedBtnFieldZeroOff();
	afx_msg void OnBnClickedBtnStreamStart();
	afx_msg void OnBnClickedBtnStreamStop();
	afx_msg void OnCommandsFirmwareinformation();
	afx_msg void OnInitMenu(CMenu* pMenu);
	afx_msg void OnBnClickedBtnClosePorts();
};
