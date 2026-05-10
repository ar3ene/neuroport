#pragma once
#include <afxdialogex.h>
#include "..\CommonDIDllxj\LxyzRxyz.h"
#include "..\CommonDIDllxj\CLxyzRxyzSets.h"
#include "..\CommonDIDllxj\PhRxxFloatSet.h"
#include "PADK140/Inc/PDI.h"
#include "resource.h"

class CDlgPolhemusConnectBsc : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgPolhemusConnectBsc)

public:
	CDlgPolhemusConnectBsc(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgPolhemusConnectBsc();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_POLHEMUS_CONNECT_BSC};
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CButton	m_btnSinglePno;
	CButton	m_chkCapture;
	CEdit	m_edtStylus;
	CButton	m_chkStyPno;
	CButton	m_chkCont;
	CButton	m_chkConnect;
	CEdit	m_edtOutput;

	BOOL	m_bCnxReady;
	BOOL	m_bCont;
	CString	m_csFCount;
	BOOL	m_bStyPno;
	BOOL	m_bCapture;
	int		m_nStylus;
	CPDIdev* m_pDev;
	CPDIdev			m_pdiDev;
	CPDIg4			m_pdiG4;
	CPDIfastrak		m_pdiFT;
	CPDImdat		m_pdiMDat;
	CPDImdat		m_pdiMDat_forSock;
	CPDIser			m_pdiSer;
	DWORD			m_dwFrameSize;
	ePiTrackerType	m_eTrackerType;

	UINT_PTR m_uIDTimer;

	INT m_nTextSize;
	INT m_nTextLimit;
	DWORD m_dwContFrameCount;
	DWORD m_dwOverflowCount;
	DWORD m_dwFramesDisplayed;
	DWORD m_dwContSize;
	DWORD m_dwStationMap;

	CTime m_timeStart;
	CTime m_timeStop;

	CFont m_font;
	HICON m_hIcon;

	BOOL m_bSockExport;
	int m_nDuration;
	BOOL m_bSec;
	BOOL m_bUsePDIsockList;
	CString m_csElapsed;
	CButton m_btnSock;

	//added by jing
	PBYTE		m_pLastBuf;
	CString m_sDlgPhBscTitle;
	CString m_sDevice;
	CString m_sLink;

	CDialog* m_pDlgParent;
public:
	VOID    AddMsg(CString&);
	VOID	AddResultMsg(LPCTSTR);

	VOID    Connect();
	VOID    Disconnect();
	VOID	SetupDataList(VOID);
	VOID    SetupDevice(VOID);
	VOID	UpdateStationMap();
	VOID	ClearStyMode(VOID);


	VOID    ToggleCont(VOID);
	VOID    StartCont(VOID);
	VOID    StopCont(VOID);

	VOID    ToggleStyPno(VOID);
	VOID	StartStyPno(VOID);
	VOID	StopStyPno(VOID);

	VOID	ToggleCapture(VOID);
	VOID	StartCapture(VOID);	  //Continuous with timer;
	VOID	StopCapture(VOID);

	VOID	StartCaptureTimer(VOID); //called by OnDataStarted
	VOID	StopCaptureTimer(VOID);	 //called by OnTimer and/or StopCapture

	void	startSockExport();
	void	stopSockExport();

	VOID	PositionDlgItems(VOID);
	VOID	EnableButtons(VOID);

	VOID	ParseFrame(PBYTE pBuf, DWORD dwSize, BOOL bToFile = FALSE);
	int readOnePnoBuf(CLxyzRxyz& poq,CPhRxxFloatSet& rxxFloatSet  , CString& sData);
public:

public:
	virtual BOOL OnInitDialog();
	afx_msg LRESULT	OnRawDataReady(WPARAM wP, LPARAM lP);
	afx_msg LRESULT	OnDataStarted(WPARAM wP, LPARAM lP);
	afx_msg LRESULT	OnDataStopped(WPARAM wP, LPARAM lP);
	afx_msg LRESULT	OnDataError(WPARAM wP, LPARAM lP);
	afx_msg LRESULT	OnDataWarning(WPARAM wP, LPARAM lP);
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnPaint();
	afx_msg void OnBtnPno();
	afx_msg void OnChkCont();
	afx_msg void OnChkConnect();
	afx_msg VOID OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnCancelMode();
	afx_msg void OnChkStypno();
	afx_msg void OnChkCapture();
	afx_msg void OnBnSockExport();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnClear();

	afx_msg void OnBnClickedPolhemusBskPeek();
	afx_msg void OnBnClickedChkDisconnect();
};
//afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
