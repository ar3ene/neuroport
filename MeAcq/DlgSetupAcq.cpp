// DlgSetupAcq.cpp : implementation file
//

#include "pch.h"  
#include "MeAcq.h"
#include "DlgSetupAcq.h"
#include "afxdialogex.h"


// CDlgSetupAcq dialog

IMPLEMENT_DYNAMIC(CDlgSetupAcq, CDialogEx)

CDlgSetupAcq::CDlgSetupAcq(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSetupAcq::IDD, pParent)
	, m_nIntervalPoints(0)
	, m_nPreTrigPoints(0)
	, m_dPreTrigTime(0)
	, m_nRecordMode(ACQRCDTYPE_TIME_LIMIT)
	, m_nSampleRateScale(1)
	, m_pFaceMeAcqxj(NULL)
	, m_pMegData(NULL)
	, m_nFirstTime(true)
	, m_pStaticMeAcqView(NULL)
	, m_sFirstName(_T("Given Name"))
	, m_sMiddleName(_T("Middle Name"))
	, m_sLastName(_T("Family Name"))
	, m_nDay(0)
	, m_nMonth(1)
	, m_nYear(2020)
	, m_sSex(_T("Female"))
	, m_sPatientNote(_T("Healthy Control"))
	, m_nDatasetID(_T("01"))
	, m_sAccessionID(_T("ME"))
	, m_sRunTitle(_T("Recording"))
	, m_sProcedure(_T("Data acquisition"))
	, m_sRunStep(_T("Noise Test"))
	, m_sProtocolDescription(_T("MEG/EEG data tests"))
{
	AfxInitRichEdit2();

	m_bLengthSecond = TRUE;
	m_nTotalTest = 0;
	m_fSampleRate = 300;
	m_nTrial = ACQ_TRIAL;
	m_nTrialPoints = ACQ_SAMPL;// *ACQ_CHANL;
	float length = 60 * 60;//1 hour;
	m_fTrialTime = length;
	m_fIntervalTime = 0.0f;


	m_sDiagnosis = _T("Normal");
	m_sHospitalName = _T("Hospital");
	m_sKeywords = _T("MEG,EEG,Brain");
	m_sOperatorName = _T("Technician");

	m_sFileDir = AfxGetApp()->GetProfileString(ACQMEGX_FILEDIR_SECTION, ACQMEGX_FILEDIR_KEY, _T("C:\\MEGDatabase\\"));
	m_nPatientID = AfxGetApp()->GetProfileInt(ACQMEGX_SUBJECTID_SECTION, ACQMEGX_SUBJECTID_KEY, 1);

	updateDataFold4date();


}

CDlgSetupAcq::~CDlgSetupAcq()
{
	AfxGetApp()->WriteProfileString(ACQMEGX_FILEDIR_SECTION, ACQMEGX_FILEDIR_KEY, m_sFileDir);
	AfxGetApp()->WriteProfileInt(ACQMEGX_SUBJECTID_SECTION, ACQMEGX_SUBJECTID_KEY, m_nPatientID);

	m_pMegData = NULL;
	m_pFaceMeAcqxj = NULL;
}

void CDlgSetupAcq::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_AC_FILE_BROWSER, m_btnFileBrowser);
	DDX_Control(pDX, IDC_BTN_ELECTRODS_SETUP, m_btnElectrodesSetup);
	DDX_Control(pDX, IDC_EDIT_AC_TRIAL_POINTS, m_editTrialPoints);
	DDX_Control(pDX, IDC_EDIT_AC_TRIAL_LENGTH, m_editTrialLength);
	DDX_Control(pDX, IDC_COMBO_SAMPLE_RATE, m_cbSampleRate);
	DDX_Text(pDX, IDC_EDIT_AC_DIAGNOSIS, m_sDiagnosis);
	DDX_Check(pDX, IDC_AC_CK_LENGTH_SECOND, m_bLengthSecond);

	DDX_Text(pDX, IDC_EDIT_AC_HOSPITAL_NAME, m_sHospitalName);
	DDX_Text(pDX, IDC_EDIT_AC_INTERVAL, m_fIntervalTime);
	DDX_Text(pDX, IDC_EDIT_AC_KEYWORD, m_sKeywords);
	DDX_Text(pDX, IDC_EDIT_AC_OPERATOR_NAME, m_sOperatorName);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_ID, m_nPatientID);
	//DDX_Text(pDX, IDC_EDIT_AC_PATIENT_NAME, m_sPatientName);
	DDX_Text(pDX, IDC_EDIT_AC_TRIAL, m_nTrial);
	DDX_Text(pDX, IDC_EDIT_AC_FILE_NAME, m_sFileName);
	DDX_Text(pDX, IDC_AC_STATIC_FILE_PATH, m_sFilePath);
	DDX_Text(pDX, IDC_EDIT_AC_FILE_DIR, m_sFileDir);
	DDX_Text(pDX, IDC_EDIT_AC_TRIAL_POINTS, m_nTrialPoints);
	DDX_Text(pDX, IDC_EDIT_AC_TRIAL_LENGTH, m_fTrialTime);

	DDX_Text(pDX, IDC_EDIT_INTERVAL_POINTS, m_nIntervalPoints);
	DDX_Text(pDX, IDC_EDIT_PRE_TRIGGER_POINTS, m_nPreTrigPoints);
	DDX_Text(pDX, IDC_EDIT_PRE_TRIGGER_TIME, m_dPreTrigTime);
	DDX_Control(pDX, IDC_COMBO_RECORD_MODE, m_cmRecordMode);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_NAME_GIVEN, m_sFirstName);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_NAME_MIDDLE, m_sMiddleName);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_NAME_FAMILY, m_sLastName);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_BIRTHDATE_DAY, m_nDay);
	DDV_MinMaxInt(pDX, m_nDay, 0, 31);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_BIRTHDATE_MONTH, m_nMonth);
	DDV_MinMaxInt(pDX, m_nMonth, 1, 12);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_BIRTHDATE_YEAR, m_nYear);
	DDX_Text(pDX, IDC_EDIT_AC_PATIENT_SEX, m_sSex);
	DDX_Text(pDX, IDC_RICHEDIT_NOTE_CLINICAL_RESEARCH, m_sPatientNote);
	DDX_Text(pDX, IDC_EDIT_AC_ACCESSION_NUMBER2, m_nDatasetID);
	DDX_Text(pDX, IDC_EDIT_AC_ACCESSION_NUMBER, m_sAccessionID);
	DDX_Text(pDX, IDC_EDIT_AC_RUN_TITLE, m_sRunTitle);
	DDX_Text(pDX, IDC_EDIT_AC_PROCEDURE, m_sProcedure);
	DDX_Text(pDX, IDC_EDIT_AC_STEP, m_sRunStep);
	DDX_Text(pDX, IDC_RICHEDIT_NOTE_CLINICAL_RESEARCH2, m_sProtocolDescription);
}


BEGIN_MESSAGE_MAP(CDlgSetupAcq, CDialogEx)
	ON_EN_CHANGE(IDC_EDIT_AC_FILE_NAME, OnChangeEditAcFileName)
	ON_EN_CHANGE(IDC_EDIT_AC_FILE_DIR, OnChangeEditAcFileDir)
	ON_EN_CHANGE(IDC_EDIT_AC_PATIENT_ID, OnChangeEditAcPatientId)
	ON_BN_CLICKED(IDC_AC_FILE_BROWSER, OnAcFileBrowser)
	ON_BN_CLICKED(IDC_AC_CK_LENGTH_SECOND, OnAcCkLengthSecond)

	ON_BN_CLICKED(IDOK, &CDlgSetupAcq::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_RECORD_MODE, &CDlgSetupAcq::OnCbnSelchangeComboRecordMode)
	ON_BN_CLICKED(IDC_BTN_ELECTRODS_SETUP, &CDlgSetupAcq::OnBnClickedBtnElectrodsSetup)
	ON_BN_CLICKED(IDC_BTN_CHNL_SETUP, &CDlgSetupAcq::OnBnClickedBtnChnlSetup)
	ON_CBN_SELCHANGE(IDC_COMBO_SAMPLE_RATE, &CDlgSetupAcq::OnCbnSelchangeComboSampleRate)
END_MESSAGE_MAP()


// CDlgSetupAcq message handlers


void CDlgSetupAcq::OnBnClickedOk()
{
	this->UpdateData();

	if (m_pFaceMeAcqxj) {
		m_nSampleRateScale = -1;
		m_fSampleRate = m_pFaceMeAcqxj->getSmpRate4scale(m_nSampleRateScale, &m_cbSampleRate);
	}

	if (this->m_bLengthSecond) {
		this->m_nTrialPoints = (this->m_fTrialTime*this->m_fSampleRate);///1000;//sampling rate is points per second;
	} else {
		this->m_fTrialTime = m_nTrialPoints / this->m_fSampleRate;
	}
	
	if (m_pMegData) {
		CMEGRecordInfoxj* pRecordInf = m_pMegData->getMEGRecordInfoxj();
		if (pRecordInf) {
			pRecordInf->m_dBkSamplRate = pRecordInf->m_dSampleRate = m_fSampleRate;

		}
	}

	if (m_pStaticMeAcqView) {	
	}

 	this->UpdateData(false);
	CDialogEx::OnOK();


   
	//if( 1 !=   _tscanf( this->m_sSampleRate,_T("%f"),&m_fSampleRate)){
	//	ASSERT(false);
	//}
	//this->sampleRate2scale();
	//Keep patient data;
	//if(m_pPatientRecordFacexj){
	//	m_pPatientRecordFacexj->m_patientData.m_sPatientName = this->m_sPatientName;
	//	m_pPatientRecordFacexj->m_patientData.m_dwHospitalID = this->m_nPatientID;
	//	m_pPatientRecordFacexj->m_hospitalRecord.m_sClinDiagnosis = this->m_sOperatorName;
	//	//this->m_s
	//	CMegEegRecordxj* mer = m_pPatientRecordFacexj->getMegEegRecordxj();
	//	ASSERT(mer);// return;
	//	mer->m_sEegPath = this->m_sFilePath;
	//	mer->m_sOperatorName = this->m_sOperatorName;
	//}


}


BOOL CDlgSetupAcq::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	this->SetIcon(::AfxGetApp()->LoadIcon(IDI_WAVEFORM), true);

	if (m_pFaceMeAcqxj) {
		m_pFaceMeAcqxj->setCombSamplingRate(m_cbSampleRate);
		m_nSampleRateScale = -1;
		m_fSampleRate = m_pFaceMeAcqxj->getSmpRate4scale(m_nSampleRateScale, &m_cbSampleRate);
	}
	m_cmRecordMode.ResetContent();
	//m_cmRecordMode.AddString(_T("Continue"));
	m_cmRecordMode.AddString(_T("Time Limits"));
	m_cmRecordMode.AddString(_T("Triggers Evoke"));
	if (m_pMegData) {
		m_nRecordMode = m_pMegData->m_nRecordMode;// CAcqDriverxj::getRecordType();
 	}
	m_cmRecordMode.SetCurSel(m_nRecordMode);


	CBitmap *pBM = new CBitmap();
	pBM->LoadBitmap(IDB_ELECTRODES);
	this->m_btnElectrodesSetup.SetBitmap((HBITMAP)(*pBM));

	CBitmap *pBM2 = new CBitmap();
	pBM2->LoadBitmap(_T("IDB_BROWSER_DIRU"));
	this->m_btnFileBrowser.SetBitmap((HBITMAP)(*pBM2));

	this->m_editTrialLength.EnableWindow();
	this->m_editTrialPoints.EnableWindow();
	this->m_fTrialTime = this->m_nTrialPoints / this->m_fSampleRate;


	firstInit();

	this->UpdateData(false);

	return TRUE;  

  /*
	if (this->m_bLengthSecond) {
		this->m_editTrialLength.EnableWindow();
		this->m_editTrialPoints.EnableWindow(false);
		this->m_fTrialTime = this->m_nTrialPoints / this->m_fSampleRate;
	} else {
		this->m_editTrialLength.EnableWindow(false);
		this->m_editTrialPoints.EnableWindow(true);
		this->m_nTrialPoints = this->m_fSampleRate*this->m_fTrialTime;
	}*/
	//
	//if (m_nFirstTime) {
	//	firstInit();
	//} else {
	//	m_cbSampleRate.SetCurSel(m_nSampleRateScale);
	//	m_cmRecordMode.SetCurSel(m_nRecordMode);
	//}
	//


}

void CDlgSetupAcq::OnChangeEditAcFileName()
{
	this->UpdateData();

	this->m_sFilePath = this->m_sFileDir + this->m_sFileName;

	this->UpdateData(false);
}

void CDlgSetupAcq::OnChangeEditAcFileDir()
{
	this->UpdateData();

	this->m_sFileDir += _T("\\");
	while (this->m_sFileDir.Replace(_T("//"), _T("\\")) > 1);
	while (this->m_sFileDir.Replace(_T("\\\\"), _T("\\")) > 1);
	this->m_sFilePath = this->m_sFileDir + this->m_sFileName;

	this->UpdateData(false);
}
//
//void CDlgSetupAcq::OnChangeEditAcPatientName()
//{
//	this->UpdateData();
//
//	this->m_sFileName.Format(_T("%s_%d.exg"), this->m_sPatientName, this->m_nPatientID);
//	this->m_sFilePath = this->m_sFileDir + this->m_sFileName;
//
//	this->UpdateData(false);
//}

void CDlgSetupAcq::OnChangeEditAcPatientId()
{
	this->UpdateData();
//	this->m_sFileName.Format(_T("%s_%d.exg"), this->m_sPatientName, this->m_nPatientID);
	this->m_sFilePath = this->m_sFileDir + this->m_sFileName;
	this->UpdateData(false);
}

void CDlgSetupAcq::OnAcFileBrowser()
{
	UpdateData();

	TCHAR szFilter[] = _T("Acquisition Data(*.mega)|*.mega|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
 	if (FileDlg.DoModal() != IDOK) return;

	//check path, in case not file extension;
	CString path = FileDlg.GetPathName();
	if (-1 == path.Find(_T(".mega"))) {
		path += _T(".mega");
	}
	int i = path.ReverseFind('\\');
	int r = path.GetLength() - i - 1;
	this->m_sFilePath = path;
	this->m_sFileDir = FileDlg.GetFolderPath();// path.Left(i);
	this->m_sFileName = path.Right(r);

	AfxGetApp()->WriteProfileString(ACQMEGX_FILEDIR_SECTION, ACQMEGX_FILEDIR_KEY, m_sFileDir);
	this->UpdateData(false);

	/*
	this->m_sFilePath;
	if(!::CreateDirectory(m_sFilePath,NULL)){
	DWORD dwError = ::GetLastError();
	CString s;
	s.Format("Create Directory error:%d\n", dwError);
	::AfxMessageBox(s);
	return ;
	}
	*/

}

void CDlgSetupAcq::OnAcCkLengthSecond()
{
	this->UpdateData();

	if (this->m_bLengthSecond) {
		this->m_fTrialTime = this->m_nTrialPoints / this->m_fSampleRate;
	} else {
		this->m_nTrialPoints = this->m_fSampleRate*this->m_fTrialTime;
	}
	this->UpdateData(false);

	//this->m_editTrialLength.EnableWindow();
		//this->m_editTrialPoints.EnableWindow(false);	
	//this->m_editTrialLength.EnableWindow(false);
		//this->m_editTrialPoints.EnableWindow(true);
	//updata sampling rate;
	//if( 1 != _tscanf( this->m_sSampleRate,_T("%f"),&m_fSampleRate)){
	//	ASSERT(false);
	//}
}


void CDlgSetupAcq::OnCbnSelchangeComboRecordMode()
{
	int nMode = m_cmRecordMode.GetCurSel();
	int nTotal = m_cmRecordMode.GetCount();
	if (nMode < ACQRCDTYPE_TIME_LIMIT) return;
	if (nMode > ACQRCDTYPE_TRIG_EVOKE) return;

	m_nRecordMode = nMode;
	if (m_pMegData) {
		m_pMegData->m_nRecordMode = m_nRecordMode;
	}
	//CAcqDriverxj::setRecordtype(m_nRecordMode);
	//if (m_pFaceMeAcqxj) {
	//

 //	}
}

void CDlgSetupAcq::OnCbnSelchangeComboSampleRate()
{
	if (m_pFaceMeAcqxj) {
		m_nSampleRateScale = -1;
		m_fSampleRate = m_pFaceMeAcqxj->getSmpRate4scale(m_nSampleRateScale, &m_cbSampleRate);

		//int nScale = 0;
		//m_pFaceMeAcqxj->getSmpRate4scale(nScale, &m_cbSampleRate);
	}
}


int CDlgSetupAcq::firstInit()
{
	if (!m_nFirstTime) return false;

	if (m_pFaceMeAcqxj) {
		m_pFaceMeAcqxj->setCombSamplingRate(m_cbSampleRate);
		m_nSampleRateScale = -1;
		m_fSampleRate = m_pFaceMeAcqxj->getSmpRate4scale(m_nSampleRateScale, &m_cbSampleRate);
	}

	m_nFirstTime = false;

	return m_nFirstTime;
}


void CDlgSetupAcq::OnBnClickedBtnElectrodsSetup()
{
	// TODO: Add your control notification handler code here
}


void CDlgSetupAcq::OnBnClickedBtnChnlSetup()
{
	if (!m_pStaticMeAcqView) return ;
	if (!m_pFaceMeAcqxj) {
		AfxMessageBox(_T("No CFaceMeAcq?!"));
		return;	 //only use the passed face;
	}
 	m_pFaceMeAcqxj->setupChnl(m_pStaticMeAcqView, this);


 
}


int CDlgSetupAcq::data2dlg()
{
	if (m_pFaceMeAcqxj) {
		m_pFaceMeAcqxj->setCombSamplingRate(m_cbSampleRate);
		m_nSampleRateScale = -1;
		m_fSampleRate = m_pFaceMeAcqxj->getSmpRate4scale(m_nSampleRateScale, &m_cbSampleRate);
	}
	return true;
}


int CDlgSetupAcq::dlg2data()
{
	if (m_pFaceMeAcqxj) {
 		m_nSampleRateScale = -1;
		m_fSampleRate = m_pFaceMeAcqxj->getSmpRate4scale(m_nSampleRateScale, &m_cbSampleRate);
	}

	return true;
}


int CDlgSetupAcq::updateDataFold4date()
{
	CTime t = CTime::GetCurrentTime();
	CString sTime;
	sTime.Format(_T("%d%d%d%d%d"), t.GetYear(), t.GetMonth(), t.GetDay(), t.GetHour(), t.GetMinute());
	m_sFileDirDate = m_sFileDir + "\\" + sTime;
	if (m_nPatientID >= INT_MAX) {
		m_nPatientID = 1;
	} else {
		m_nPatientID++;
	}
	m_sFileName.Format(_T("Patient%d"), m_nPatientID);
	m_sFilePath = m_sFileDirDate + m_sFileName;

	return true;
}
