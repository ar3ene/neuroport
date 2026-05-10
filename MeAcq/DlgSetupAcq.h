#pragma once
#include "afxwin.h"
#include "..\MeAcqControllerDllxj\FaceMeAcqxj.h"
#include "..\MeAcqControllerDllxj\AcqProtocolData.h"
//#include "StaticMeAcqViewxj.h"

#define ACQMEGX_FILEDIR_SECTION  _T("ACQMEGXJ_FILEDIR_SETTING")
#define ACQMEGX_FILEDIR_KEY  _T("FILE_FOLD")

#define ACQMEGX_SUBJECTID_SECTION  _T("ACQMEGXJ_SUBJECTID_SETTING")
#define ACQMEGX_SUBJECTID_KEY  _T("PATIENT_ID")


class CDlgSetupAcq : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgSetupAcq)

public:
	CDlgSetupAcq(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDlgSetupAcq();

// Dialog Data
	enum { IDD = IDD_SETUP_ACQ };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CButton	m_btnFileBrowser;
	CButton	m_btnElectrodesSetup;
	CString	m_sDiagnosis;
	CString	m_sHospitalName;
	CString	m_sKeywords;
	CString	m_sOperatorName;
	int		m_nTotalTest;
	//CString	m_sPatientName;
	CString	m_sFileDir;
	int	m_nPatientID;

	CString	m_sFileDirDate;
	CString	m_sFileName;
	CString	m_sFilePath;

	BOOL	m_bLengthSecond;
	CEdit	m_editTrialPoints;
	CEdit	m_editTrialLength;

	CComboBox m_cmRecordMode;
	int m_nRecordMode;   //time-limit, continue, trigger evoke 

	CComboBox	m_cbSampleRate;
	int m_nSampleRateScale;  //shall determined by hardware?
	double m_fSampleRate;
	__int64 m_nSoftSampleRate;

	__int64		m_nTrial;
	__int64	m_nTrialPoints;
	double	m_fTrialTime;
	double	m_fIntervalTime;
	__int64 m_nIntervalPoints;
	__int64 m_nPreTrigPoints;
	double m_dPreTrigTime;

	CString m_sFirstName;
	CString m_sMiddleName;
	CString m_sLastName;
	int m_nDay;
	int m_nMonth;
	int m_nYear;
	CString m_sSex;
	CString m_sPatientNote;
	CString m_nDatasetID;
	CString m_sAccessionID;
	CString m_sRunTitle;
	CString m_sProcedure;
	CString m_sRunStep;
	CString m_sProtocolDescription;

	int m_nFirstTime;
	CFaceMeAcqxj* m_pFaceMeAcqxj;
	CMeAcqDataxj* m_pMegData;

	CStatic* m_pStaticMeAcqView; //CStaticMeAcqViewxj
public:
	int firstInit();
	int data2dlg();
	int dlg2data();
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnChangeEditAcFileName();
	afx_msg void OnChangeEditAcFileDir();
	afx_msg void OnChangeEditAcPatientId();
	afx_msg void OnAcFileBrowser();
	afx_msg void OnAcCkLengthSecond();
	afx_msg void OnCbnSelchangeComboRecordMode();
	afx_msg void OnBnClickedBtnElectrodsSetup();
	afx_msg void OnBnClickedBtnChnlSetup();
	afx_msg void OnCbnSelchangeComboSampleRate();
	int updateDataFold4date();
};

/*
 1.channels are setup with hardware, channel manager;
	//int m_nChannel;

*/