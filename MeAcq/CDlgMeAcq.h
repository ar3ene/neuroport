#pragma once
#include "StaticMeAcqViewxj.h"
#include "StaticAcqFlag.h"

class CDlgMeAcq : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgMeAcq)

public:
	CDlgMeAcq(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CDlgMeAcq();

// Dialog Data
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MEACQX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	DECLARE_MESSAGE_MAP()
protected:
	CStaticMeAcqViewxj m_staticAcqView;
	CStaticAcqFlag m_staticFlag;

	HICON m_hIcon;

	CString m_sMeHardwarePath;
	CString m_sCurrentDir;
	CString m_sPath2ExeFile;

	CComboBox m_cmbShowType;
	CComboBox m_cmbShowTypeSub;
	CComboBox m_cmbShowChnlType;
	int m_nShowChnlType;

	CSpinButtonCtrl m_spinAmpSclMeg;
	CSpinButtonCtrl m_spinAmpSclEeg;
	CSpinButtonCtrl m_spinTimeSclX;
	double m_dAmpScaleYmeg;
	double m_dAmpScaleYeeg;
	double m_dTimeScaleX;

	CAcqTimeDhms* m_pAcqTimeDhms;

	UINT_PTR m_uAcqTime;
	int m_nActTimeIntvl;

	CButton m_btnAcqMonit;
	CButton m_btnAcqRecord;
	CString m_sDlgAcqTitalInfo;//hardware || current state || file pass

	CMeAcgChannelxj* m_pChnl4Impdnc;

	unsigned __int64 m_uAcqRepeat4Manage;	// ULLONG_MAX	 18446744073709551615 (0xffffffffffffffff)
	//__int64 m_nAcqRepeatRepeat;	   //LLONG_MAX 9223372036854775807
public:
	int _data2dlg();
	int _dlg2data();
	int checkInit();
	int cleanData();
	int getAppPath();
	int getCurrentDirect();
	int getHardWareInfo();
	int GetModuleBaseDir(CString& sModuleDir);
	int firstInit();
	int updateCombox4show();
	int _cleanAcqTime();
	CString getDlgTitleBasic();
	int addInfo2DlgTitle(CString sInfo);

	int acqManageGui(BOOL nLock);
	int autoDetectHdwr();

	//int m_bFirstFilter;
	int openConfigFile();
	int reset4acq();
public:
	afx_msg void OnHelpAbout();
	afx_msg void OnToolKillalltimers();

	afx_msg void OnCbnSelchangeCmbMegShowSubtype();
};
