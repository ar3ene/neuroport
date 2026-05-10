#pragma once

#include "afxcmn.h"
#include "afxwin.h"
#include "ommandHandlxj.h"
#include "../SerialPortxjDll/Resource.h" //by jing

#define WM_FILL_LIST		WM_USER+1
#define WM_COM_PORT_TO		WM_USER+2
#define MODE_PRE_INIT		0x01
#define MODE_INIT			0x02
#define MODE_TRACKING		0x03
#define MODE_ACTIVATED		0x04

// CDlgDigitrackSettings dialog


class CDlgDigitrackSettings : public CDialog
{
	DECLARE_DYNAMIC(CDlgDigitrackSettings)

public:
	CDlgDigitrackSettings(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgDigitrackSettings();

// Dialog Data
	enum { IDD = IDD_SP_DIGITRACK_SETTINGS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedResetSystem();
	afx_msg void OnBnClickedInitializeSystem();
	afx_msg void OnBnClickedActivatePorts();
	afx_msg void OnBnClickedTrackingBut();



protected:
	CDigTrkCommandHandlxj* m_pCommandHandlxj;
	bool m_bResetHardware;		/* reset hardware variable */
	bool m_bSystemInitialized;	/* is the system initialized */
	bool m_bPortsActivated;		/* are ports activated */
	int  m_nCOMPort;				/* the current com port number */
	CMenu* pMainMenu;				/* point to the main menu for the form */
	HICON m_hIcon;
	HACCEL m_hAccel;				/* the main dialogs accelerator */
	CComboBox m_cbPortName;
	CComboBox m_cbTrackSystem;
	CString m_portNameA[NUM_PORTNAME];
	CString m_trackSystA[NUM_TRCKSYST];
	CString m_portNameCurnt;
	CString m_trckSystCurrent;
	unsigned int m_uDigiTrackSystem;

public:
	CListCtrl m_ctlTrackingList;
	CComboBox m_ctlPortHandleCB;
	CString m_szToolType;
	CString m_szManufID;
	CString m_szToolRev;
	CString m_szSystemMode;
	CString m_szSerialNo;
	CString m_szPhysicalPort;
	BOOL m_bPortInitialized;
	BOOL m_bPortEnabled;
	int m_nTrackingMode;
	BOOL m_bTrackOOV;
	CEdit m_ctlFrameNo;
	CString m_szFrameNumber;
	BOOL m_bPortUnoccupied;
	BOOL m_bInterference;
	BOOL m_bPortOccupied;

	int SetMode(int nMode);
	int nActivatePorts(void);
	int nStopTracking(void);
	int nStartTracking(void);
	afx_msg void OnBnClickedPortInit();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg void OnBnClickedPortEnabled();
	afx_msg void OnCbnSelchangePortHandles();
	afx_msg void OnFileExit();
	afx_msg void OnOptionsIlluminatorfiringrate();
	afx_msg void OnOptionsProgramoptions();
	afx_msg void OnSettingsComportsettings();
	afx_msg void OnSettingsRomfilesettings();
	afx_msg void OnSystemActivateports();
	afx_msg void OnSystemInitializesystem();
	afx_msg void OnSystemStarttracking();
	afx_msg void OnSystemStoptracking();
	afx_msg void OnViewSystemproperties();
	//int setSerialPortxjx(CSerialPortxjx* pSerialPortxjx);
	virtual BOOL DestroyWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg HCURSOR OnQueryDragIcon();
	//afx_msg LONG nGetSystemTransformData(UINT wParam, LONG lParam);
	//afx_msg LONG nComPortTimeout(UINT wParam, LONG lParam);
	int setDigTrkCommandHandlxj(CDigTrkCommandHandlxj* pDigTrkCommandHandlxj);
	int _data2dlg(void);
	int _dlg2data(void);
	CString getSPortName(bool bGet);
	CString getDigTrksystemName(bool bGet);
private:
	int _xsaveDigitTrackInit(void);
	int _xopenDigitTrackInit(void);
public:
	afx_msg void OnCbnSelchangeComboPortname();
	afx_msg void OnCbnSelchangeComboDigitrackType();
	afx_msg void OnBnClickedBtnOk();
};
