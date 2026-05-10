#pragma once
#include <afxdialogex.h>
#include "..\CommonDIDllxj\LxyzRxyz.h"
#include "PADK140/Inc/PDI.h"
#include "resource.h"

class CDlgPolhemusConnectPro : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgPolhemusConnectPro)

public:
	CDlgPolhemusConnectPro(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgPolhemusConnectPro();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_PHFASTRAK_CONNECT_PRO };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:

 	INT m_nTextSize;
	INT m_nTextLimit;
	int m_nStylusMode;
	float m_fIncrement;

	CPDIfastrak	m_ft;
	CPDImdat    m_pdiMDat;//[FT_MAX_SENSORS];
	CPDIbiterrFT m_cBE;
	PDI3vec m_vecHemisphere;
	PDIori	m_oriSrcRot;

	PDIori m_oriBore;
	PDI3vec m_vecAlignO;
	PDI3vec m_vecAlignX;
	PDI3vec m_vecAlignY;
	CPDIfilter m_AttFilter;
	CPDIfilter m_PosFilter;

	BOOL m_bHemTrack;
	int m_nSta;
	bool m_bAllStations;

	CString m_csBITErrDisplay;
	BOOL m_bTxtCmdCR;
	int m_nSyncMode;
	int m_nFilterPreset;
	
	BOOL m_bUsePDISockList;// // Configure DataList for PDIsock consumption

	PDIpos m_posTipOff;
	BOOL m_bDatPos;
	BOOL m_bDatEuler;
	BOOL m_bDatDirCos;
	BOOL m_bDatQuat;
	BOOL m_bDatStylus;
	CString m_csTxtCmd;

	CString m_csCfgLabel;
	INT_PTR m_nFRate;
	BOOL m_bCont;
	UINT m_nLastHostFrameCount;
	CString m_csMaxSensorsDisplay;
	CString m_csTrackerTypeDisplay;
	CString m_csStationCountDisplay;
	BOOL m_bPipeExport;
	BOOL m_bSockExport;

	CString m_csWhoAmI;
	BOOL m_bConnected;
	int m_nPosUnits;
	int m_Sta[FT_MAX_SENSORS];
	int m_DetectedSta[FT_MAX_SENSORS];


	CFont m_font;
	HICON m_hIcon;
	CButton m_btnCont;
	CButton m_btnPipe;
	CButton m_btnSock;
	CButton m_btnSetPresetFilters;
	CButton m_btnClearDisplay;

	CEdit m_edtOutput;


public:
	void	Disconnect();
	void	InitializeDisplay();
	VOID    AddMsg(CString&);
	VOID	AddResultMsg(LPCTSTR, INT nSta = 0);
	void ParseFrame(PBYTE pBuf, DWORD dwSize);
	void GetDetectedStationMap();
	void EnableStation(int nSta);
	void PeekCont();
	INT ParseStaSelection(BOOL);
	void	PositionDlgItems();
	void DisplayMDat(CPDImdat& mdat);
	void BuildMDat(CPDImdat& mdat);
	void SelectStations(INT);
	void EnableFilterItems();
public:
	virtual BOOL OnInitDialog();
	virtual void PostNcDestroy();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg LRESULT	OnDataStarted(WPARAM wP, LPARAM lP);
	afx_msg LRESULT	OnDataStopped(WPARAM wP, LPARAM lP);
	afx_msg LRESULT	OnDataError(WPARAM wP, LPARAM lP);

	afx_msg void OnPaint();
	afx_msg void OnClose();
	afx_msg void OnBnClickedDiscoverCnx();
	afx_msg void OnBnClickedClearDisplay();
	afx_msg void OnBnClickedGetAttFilter();
	afx_msg void OnBnClickedGetPosFilter();
	afx_msg void OnBnClickedSetAttFilter();
	afx_msg void OnBnClickedSetPosFilter();
	afx_msg void OnBnClickedSingle();
	afx_msg void OnBnClickedUnits();
	afx_msg void OnBnClickedGetMetric();
	afx_msg void OnBnClickedGetStationMap();
	afx_msg void OnBnClickedEnableStation1();
	afx_msg void OnBnClickedEnableStation2();
	afx_msg void OnBnClickedEnableStation3();
	afx_msg void OnBnClickedEnableStation4();
	afx_msg void OnBnClickedSetStationMap();
	afx_msg void OnBnClickedWhoAmI();
	afx_msg void OnBnClickedGetBITErr();
	afx_msg void OnBnClickedClearBITErr();
	afx_msg void OnBnClickedDisableAttFilter();
	afx_msg void OnBnClickedDisablePosFilter();
	afx_msg void OnBnClickedSetCfgLabel();
	afx_msg void OnBnClickedGetCfgLabel();
	afx_msg void OnBnClickedResetCfg();
	afx_msg void OnBnClickedSaveStartupCfg();
	afx_msg void OnBnClickedResetTracker();
	afx_msg void OnBnClickedGetFrameRate();
	afx_msg void OnBnClickedStartContPno();
	afx_msg void OnBnClickedStartPipeExport();
	afx_msg void OnBnClickedStartSockExport();
	afx_msg void OnBnClickedSetSStylusMode();
	afx_msg void OnBnClickedGetSStylusMode();
	afx_msg void OnBnClickedCfgStations();
	afx_msg void OnBnClickedGetSIncrement();
	afx_msg void OnBnClickedSetSIncrement();
	afx_msg void OnBnClickedGetSBoresight();
	afx_msg void OnBnClickedSetSBoresight();
	afx_msg void OnBnClickedClearSBoresight();
	afx_msg void OnBnClickedSetSBAngles();
	afx_msg void OnBnClickedBoresightSta();
	afx_msg void OnBnClickedGetSHemisphere();
	afx_msg void OnBnClickedSetSHemisphere();
	afx_msg void OnBnClickedGetSSourceFrame();
	afx_msg void OnBnClickedSetSSourceFrame();
	afx_msg void OnBnClickedGetSAlignment();
	afx_msg void OnBnClickedSetSAlignment();
	afx_msg void OnBnClickedResetSAlignment();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBnClickedGetSTipOffset();
	afx_msg void OnBnClickedSetSTipOffset();
	afx_msg void OnBnClickedGetSDataList();
	afx_msg void OnBnClickedSetSDataList();
	afx_msg void OnBnClickedTxtCmd();
	afx_msg void OnBnClickedPreset();
	afx_msg void OnBnClickedSetSyncMode();
	afx_msg void OnBnClickedBtnGetsyncmode();
	afx_msg void OnBnClickedBtnFiltpreSet();

	afx_msg void OnBnClickedButtonExit();
	afx_msg void OnBnClickedPolhemusProPeekconnect();
};
//float m_fSrcRotAz;
//float m_fBoreVecAz;
//float m_fAlignOx;
//float m_fAlignXx;
//float m_fAlignYx;