// DlgDigitDataAcquirePolhemus.cpp : implementation file
//

#include "pch.h"
#include "CDlgAcqPolhemusPro.h"
#include  "..\PhDigitalDataDll\DlgDigitDataManager.h"
#include "..\PhDigitalDataDll\DigitTrackFacexj.h"
#include "..\CommonDIDllxj\LxyzRxyz.h"
#include "CDlgPolhemusConnectBsc.h"
#include "CDlgPolhemusConnectPro.h" 

static bool g_bFindFiduial = false;
CDlgAcqPolhemusPro* g_pDlgPA = NULL;
CDigitData9File* g_pD9F = NULL;
CAdcPhComxj* g_DTACD = NULL;

//tracking functions;
int (* g_updtCbk)(float x, float y, float z);
static bool g_bDigitPortReadingStop=false;
static HANDLE  g_hDigitPortReading = NULL;
DWORD g_DwWaitTime  = 8; //, 120 Hz, ms; 
DWORD g_dwWaitDelay = 10;

//called by read new Pts;
UINT digit_process_newPt_updateViewers(LPVOID pPE){
	ASSERT(g_DTACD);
	float postOrnt[3] = {0,0,0};
	int r = g_DTACD->processNewPt(postOrnt);
	if(r == 1){//has data;
		if(g_updtCbk){
			g_updtCbk(postOrnt[0],postOrnt[1],postOrnt[2]);
			//TRACE(_T("IGT Trak Callbak \n"));
		}
	}
	return true;
}

//called by digitalizing sensors, shapes and tracking;
static bool g_bReadingOk = false;
int g_nReadResult = -2;
UINT digit_read_newPt(LPVOID pPE){

	if(!ResetEvent(g_hDigitPortReading)){
		::AfxMessageBox(_T("Reset port reading handle error!"));
		return false;
	}
	CString sMsg;
	g_bDigitPortReadingStop = false;
	bool g_bReadingOk = true;
	do{
		if(!g_DTACD) break;

		g_nReadResult = g_DTACD->readNewPt(sMsg);
		switch(g_nReadResult){
			case 1:
				//has data processes it;
				::AfxBeginThread(digit_process_newPt_updateViewers,NULL);
				break;
			case 0:
				//no process;
				break;
			case -1:
				/*
				if(IDYES == ::AfxMessageBox(_T("Reading error! Would you like to stop?"), MB_YESNO)){
					g_bReadingOk = false;
				}
				*/
				break;
			default:
				g_nReadResult = -2;
		}
		//TRACE(_T("Digit reading :%d \n"), r);
	}while((!g_bDigitPortReadingStop)  && g_bReadingOk);

	g_nReadResult = -2;//no reading;
	g_bDigitPortReadingStop = true;
	if(!::SetEvent(g_hDigitPortReading)){
		::AfxMessageBox(_T("Set port reading handle error!"));
		return false;
	}
	return g_bReadingOk;
}

CString initName(_T("DigitDataPhXj.ini"));


/////////////////////////////////////////////////////////////////////////////
// CDlgAcqPolhemusPro dialog

CDlgAcqPolhemusPro::CDlgAcqPolhemusPro(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgAcqPolhemusPro::IDD, pParent)
	, m_updtCbk(NULL)
	, m_sFilePath(_T(""))
	, m_pDlgDigitDataManagerSensor(NULL)
	, m_pDlgDigitDataManagerShape(NULL)
	, m_pDlgDigitDataManagerFiducial(NULL)
	, m_pDigitTrackADCxj(NULL)
	, m_pDigitTrackFace9File(NULL)
	, m_sAcqWndTitle(_T("AcqPro:"))
	, m_bStylusDrive(FALSE)
	,m_pDlgPhmsCnctBsc(NULL)
	, m_pDlgPhmsCnctPro(NULL)
{
 

	this->m_pDigitData9File = NULL;
	this->m_nFlash = 0;
	this->m_nRunTime = 0;
	::AfxInitRichEdit();

	m_bStylusDrive = true;
	m_nTextSize = 0;
	m_nTextLimit = 0x5000;//?
}
CDlgAcqPolhemusPro::~CDlgAcqPolhemusPro()
{
	if (m_pDlgPhmsCnctBsc) {
		CDlgPolhemusConnectBsc* pDlgSST = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgSST) {
			delete pDlgSST;
		} else {
			delete m_pDlgPhmsCnctBsc;
		}
		this->m_pDlgPhmsCnctBsc = NULL;
	}
	if (m_pDlgPhmsCnctPro) {
		CDlgPolhemusConnectPro* pDlgSST = (CDlgPolhemusConnectPro*)this->m_pDlgPhmsCnctPro;
		if (pDlgSST) {
			delete pDlgSST;
		} else {
			delete m_pDlgPhmsCnctPro;
		}
		this->m_pDlgPhmsCnctPro = NULL;
	}

}

void CDlgAcqPolhemusPro::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BTN_ELECTRODE, m_btnSensor);
	DDX_Control(pDX, IDC_BTN_HEADSHAPE, m_btnShape);
	DDX_Control(pDX, IDC_BTN_OPEN, m_btnOpenPort);
	DDX_Control(pDX, IDC_BTN_FIDUCIALPT, m_btnFiducial);

	DDX_Control(pDX, IDC_BTN_TRACKING, m_btnTrace);
	DDX_Control(pDX, IDC_BTN_SERIALPORT_SET, m_btnSettings);
	DDX_Control(pDX, IDC_BTN_STOP, m_btnStop);
	DDX_Control(pDX, IDC_BTN_EXIT, m_btnExit);
	DDX_Control(pDX, IDC_BTN_REST, m_btnRest);
	DDX_Control(pDX, IDC_STATIC_READING_FLAG, m_staticReadFlag);
	DDX_Control(pDX, IDC_CMB_TRACKSYSTEM_SELECT, m_cmbTrackSystem);
	DDX_Check(pDX, IDC_STYLUS_DRIVE, m_bStylusDrive);
	DDX_Control(pDX, IDC_EDIT_MSG_OUTPUT, m_editMsgOutput);
}


BEGIN_MESSAGE_MAP(CDlgAcqPolhemusPro, CDialog)
	ON_BN_CLICKED(IDC_BTN_SERIALPORT_SET, OnBtnPolhemusSet)
	ON_BN_CLICKED(IDC_BTN_FIDUCIALPT, OnBtnDigitFiducialPts)
	ON_BN_CLICKED(IDC_BTN_OPEN, OnBtnDigitPortReadingStart)
	ON_BN_CLICKED(IDC_BTN_HEADSHAPE, OnBtnDigitShapePts)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_EXIT, OnBtnExit)
	ON_BN_CLICKED(IDC_BTN_ELECTRODE, OnBtnDigitSensor)

	ON_BN_CLICKED(IDC_BTN_TRACKING, OnBtnDigitTrackPts)
	ON_BN_CLICKED(IDC_BTN_ACQ_RAW_INPUT, OnBnClickedBtnAcqFiducialInput)
	ON_BN_CLICKED(IDC_BTN_ACQ_SAVE_CONFIGINFO, OnBnClickedBtnAcqSaveConfiginfo)
	ON_BN_CLICKED(IDC_BTN_ACQ_OPEN_CONFIGINFO, OnBnClickedBtnAcqOpenConfiginfo)
	ON_BN_CLICKED(IDC_BTN_ACQ_SAVEAS_CONFIGINFO, OnBnClickedBtnAcqSaveasConfiginfo)
	ON_BN_CLICKED(IDC_BTN_ACQ_SENSOR_DATA_MANAGER, OnBnClickedBtnAcqSensorDataManager)
	ON_BN_CLICKED(IDC_BTN_ACQ_SHAPE_DATA_MANAGER, OnBnClickedBtnAcqShapeDataManager)
	ON_BN_CLICKED(IDC_BTN_STOP, OnBtnDigitPortReadingStop)
	ON_BN_CLICKED(IDC_BTN_PORT_RESET, OnBnClickedBtnPortReset)
	ON_BN_CLICKED(IDC_BTN_REST, OnBnClickedBtnRest)
	ON_BN_CLICKED(IDC_BTN_DIGITRACKER_SETTING, OnBnClickedBtnDigitrackerSetting)
	ON_BN_CLICKED(IDC_BTN_TRACKER_INIT, OnBnClickedBtnTrackerInit)
	ON_CBN_SELCHANGE(IDC_CMB_TRACKSYSTEM_SELECT, &CDlgAcqPolhemusPro::OnCbnSelchangeCmbTracksystemSelect)
	ON_BN_CLICKED(IDC_STYLUS_DRIVE, &CDlgAcqPolhemusPro::OnBnClickedStylusDrive)
	ON_BN_CLICKED(IDC_BTN_CLEAN, &CDlgAcqPolhemusPro::OnBnClickedBtnClean)
	ON_WM_SIZE()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgAcqPolhemusPro message handlers
int CDlgAcqPolhemusPro::acqSetSave()
{
	TCHAR *pWP = new TCHAR[MAX_PATH];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\%s"),pWP,initName);
	CFile myFile;
	CFileException fileException;
	
	
	if (myFile.Open(s, CFile::modeCreate | CFile::modeWrite, &fileException )){
		CArchive ar(&myFile, CArchive::store);
		this->m_nRunTime++;
		ar << this->m_nRunTime; 
		this->serializeConfigInfo(ar);
		ar.Flush();
		ar.Close();
		myFile.Close();
	}
	//		TRACE( "Can't creat and write file %s, error = %u\n"),s, fileException.m_cause );
	delete []pWP;
	
	//init CArchive;
	TRACE(_T("Run time:%d \n"), this->m_nRunTime);
		return true;

	
}

int CDlgAcqPolhemusPro::acqSetOpen()
{
	//find window system program location;

	//
	TCHAR *pWP = new TCHAR[MAX_PATH];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\%s"),pWP,initName);
	CFile myFile;
	CFileException fileException;
	TRY{
		if (myFile.Open(s, CFile::modeRead, &fileException )){
			//TRACE( "Can't open file %s, error = %u\n"),s, fileException.m_cause );
			//return false;
			CArchive ar(&myFile,CArchive::load);
			ar >> this->m_nRunTime;//this->m_nRunTime++;//count;
			this->serializeConfigInfo(ar);
			ar.Close();
			myFile.Close();
		}
	}CATCH(CFileException, e){
		
	}END_CATCH;
	//init CArchive;
	delete []pWP;
	if(this->m_nRunTime > 1000){
		::AfxMessageBox(_T("please update the software ! \n brainx@live.com"));
	}

	return true;

}

int CDlgAcqPolhemusPro::enableAllButtons(bool bEnable)
{
	if(!g_hDigitPortReading){
		this->m_btnFiducial.EnableWindow(false);
		this->m_btnSensor.EnableWindow(false);
		this->m_btnShape.EnableWindow(false);
		this->m_btnTrace.EnableWindow(false);
		this->m_btnRest.EnableWindow(false);
		this->m_btnStop.EnableWindow(false);
		this->m_btnOpenPort.EnableWindow(true);
	}else{
		this->m_btnFiducial.EnableWindow(true);
		this->m_btnSensor.EnableWindow(true);
		this->m_btnShape.EnableWindow(true);
		this->m_btnTrace.EnableWindow(true);
		this->m_btnRest.EnableWindow(true);
		this->m_btnStop.EnableWindow(true);
		this->m_btnOpenPort.EnableWindow(false);
	}
	if(this->m_pDigitData9File){
		this->m_sAcqWndTitle.Format(_T("AcqPro:%s"), this->m_pDigitData9File->m_sNotes);
	}else{
		this->m_sAcqWndTitle = _T("AcqPro");
	}
	this->SetWindowText(this->m_sAcqWndTitle);
	this->UpdateData(false);
	return true;

	/*
	this->m_btnExit.EnableWindow(bEnable);
	if(!this->m_pDigitData9File) return false;
	this->m_btnSettings.EnableWindow(false);
	this->m_btnOpenPort.EnableWindow(bEnable);
	int nStage = m_pDigitData9File->m_nDigitStage;
	switch(nStage){
	case DIGIT_STAGE_PRE:
		//this->enableAllButtons(false);
		//this->enableAllButtons(false);
		//this->m_btnSettings.EnableWindow(true);
		//this->m_btnOpenPort.EnableWindow(true);
		//this->m_btnExit.EnableWindow(true);
		break;
	case DIGIT_STAGE_OPENPH:
		//this->enableAllButtons(false);
		//this->m_btnSettings.EnableWindow(true);
		//this->m_btnOpenPort.EnableWindow(true);
		//this->m_btnExit.EnableWindow(true);
		this->_00drawBtn(m_btnOpenPort,0x0000FFFF,0x0000FF00,"Open"));
		break;
	case DIGIT_STAGE_FIDUCIAL_BEGIN:
		//this->enableAllButtons(false);
		//this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x0000FF00,"Fiducial"));
		break;
	case DIGIT_STAGE_LEFT:
		//this->enableAllButtons(false);
		//this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,"Left"));
		break;
	case DIGIT_STAGE_RIGHT:
		//this->enableAllButtons(false);
		//this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,"Right"));
		break;
		//this->m_digitStage = _T("Right"));
	case  DIGIT_STAGE_FRONT:
		//this->enableAllButtons(false);
		//this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,"Front"));
		break;
	case DIGIT_STAGE_TOP:
		//this->enableAllButtons(false);
		//this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,"Top"));
		break;
	case DIGIT_STAGE_BACK:
		//this->enableAllButtons(false);
		//this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,"Back"));
		break;
	case DIGIT_STAGE_BOTTOM:
		this->enableAllButtons(false);
		this->m_btnFiducial.EnableWindow(true);
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,"Bottom"));
		break;
		//user can click sensor, shape and trace;
	case DIGIT_STAGE_FIDUCIALDONE:
		this->enableAllButtons(true);
		this->m_btnSettings.EnableWindow(false);
		this->m_btnOpenPort.EnableWindow(false);

		this->_00drawBtn(m_btnSensor,0x0000FFFF,0x0000FF00,"Sensor"));
		this->_00drawBtn(m_btnShape,0x0000FFFF,0x0000FF00,"Shape"));
		this->_00drawBtn(m_btnTrace,0x0000FFFF,0x0000FF00,"Tracing"));
		break;
	//specific task;
	case DIGIT_STAGE_SENSOR:
		this->enableAllButtons(true);
		this->m_btnSettings.EnableWindow(false);
		this->m_btnOpenPort.EnableWindow(false);
		this->_00drawBtn(m_btnSensor,0x0000FFFF,0x000000FF,"Sensor"));
		break;
	case DIGIT_STAGE_SHAPE:
		this->enableAllButtons(true);
		this->m_btnSettings.EnableWindow(false);
		this->m_btnOpenPort.EnableWindow(false);
		this->_00drawBtn(m_btnShape,0x0000FFFF,0x000000FF,"Shape"));
		break;
	case DIGIT_STAGE_TRACK:
		this->enableAllButtons(true);
		this->m_btnSettings.EnableWindow(false);
		this->m_btnOpenPort.EnableWindow(false);
		this->_00drawBtn(m_btnTrace,0x0000FFFF,0x000000FF,"Tracing"));
		break;
	case DIGIT_STAGE_REST:
		//flash the rest button;
		break;
	default:
		break;
	}
	this->UpdateData(false);
	//restore color;
	*/
}

int CDlgAcqPolhemusPro::_00drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt)
{

	CRect r;
	CDC *pDC;
	COLORREF oc;
	pDC = btn.GetDC();
	btn.GetClientRect(&r);
	r.DeflateRect(2,2);
	if(m_nFlash==2){
		pDC->FillSolidRect(r,colorBk);
		oc = pDC->SetTextColor(colorTxt);
	}else{
		pDC->FillSolidRect(r,colorTxt);
		oc = pDC->SetTextColor(colorBk);
	}
	pDC->DrawText(txt, r,DT_CENTER|DT_VCENTER);
	pDC->SetTextColor(oc);
	btn.ReleaseDC(pDC);

	return true;
}

int CDlgAcqPolhemusPro::hightWorkingButton()
{
	if(!this->m_pDigitData9File) return false;
	//the flag;20050808
	switch(g_nReadResult){
		case 1:
			this->m_staticReadFlag.m_nColorType = 0;//GREEN;
			this->m_staticReadFlag.Invalidate();
			break;
		case 0:
			this->m_staticReadFlag.m_nColorType = 1;//blue;
			this->m_staticReadFlag.Invalidate();
			break;
		case -1:
			this->m_staticReadFlag.m_nColorType = 2;//red;
			this->m_staticReadFlag.Invalidate();
			break;
		default:
			this->m_staticReadFlag.m_nColorType = 2;//red;
			break;
	}

	//
	if(this->m_nFlash >= 3){
		this->Invalidate(false);
		this->m_nFlash = 0;
	}else{
		this->m_nFlash++;
	}

	int nStage = m_pDigitData9File->m_nDigitStage;
	switch(nStage){
	case DIGIT_STAGE_PRE:
		break;
	case DIGIT_STAGE_OPENPH:
		this->_00drawBtn(m_btnOpenPort,0x0000FFFF,0x0000FF00,_T("Start"));
		break;
	case DIGIT_STAGE_FIDUCIAL_BEGIN:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x0000FF00,_T("Fiducial"));
		break;
	case DIGIT_STAGE_LEFT:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,_T("Left"));
		break;
	case DIGIT_STAGE_RIGHT:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,_T("Right"));
		break;
		//this->m_digitStage = _T("Right"));
	case  DIGIT_STAGE_FRONT:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,_T("Front"));
		break;
	case DIGIT_STAGE_TOP:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,_T("Top"));
		break;
	case DIGIT_STAGE_BACK:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,_T("Back"));
		break;
	case DIGIT_STAGE_BOTTOM:
		this->_00drawBtn(m_btnFiducial,0x0000FFFF,0x000000FF,_T("Bottom"));
		break;
		//user can click sensor, shape and trace;
	case DIGIT_STAGE_FIDUCIALDONE:
		this->_00drawBtn(m_btnSensor,0x0000FFFF,0x0000FF00,_T("Sensor"));
		this->_00drawBtn(m_btnShape,0x0000FFFF,0x0000FF00,_T("Shape"));
		this->_00drawBtn(m_btnTrace,0x0000FFFF,0x0000FF00,_T("Track"));
		break;
	//specific task;
	case DIGIT_STAGE_SENSOR:
		this->_00drawBtn(m_btnSensor,0x0000FFFF,0x000000FF,_T("Sensor"));
		break;
	case DIGIT_STAGE_SHAPE:
		this->_00drawBtn(m_btnShape,0x0000FFFF,0x000000FF,_T("Shape"));
		break;
	case DIGIT_STAGE_TRACK:
		this->_00drawBtn(m_btnTrace,0x0000FFFF,0x000000FF,_T("Track"));
		break;
	case DIGIT_STAGE_REST:
		//flash the rest button;
		this->_00drawBtn(this->m_btnRest,0x0000FFFF,0x0000FF00,_T("Rest"));
		break;
	default:
		break;
	}
	this->UpdateData(false);
	//restore color;

	return true;
}

void CDlgAcqPolhemusPro::OnTimer(UINT_PTR nIDEvent) 
{
	if((nIDEvent == PA_TIME) && (m_pDigitData9File)){
		if(this->IsWindowVisible()){
			this->hightWorkingButton();
		}
		/*
		if(DIGIT_STAGE_FIDUCIALDONE == this->m_pDigitData9File->m_nDigitStage){
			this->m_pDigitData9File->m_nDigitStage++;
			this->m_btnShape.EnableWindow(true);

		}*/
	}

	CDialog::OnTimer(nIDEvent);
}


BOOL CDlgAcqPolhemusPro::OnInitDialog() 
{
	CDialog::OnInitDialog();
	this->m_staticReadFlag.set3Colors(0,RGB(0,255,0),RGB(0,200,0),RGB(0,128,0));
	this->m_staticReadFlag.set3Colors(1,RGB(0,0,255),RGB(0,0,200),RGB(0,0,128));
	this->m_staticReadFlag.set3Colors(2,RGB(255,0,0),RGB(200,0,0),RGB(128,0,0));

	m_cmbTrackSystem.ResetContent();
	m_cmbTrackSystem.InsertString(0, _T("PH FastRak2020"));
		m_cmbTrackSystem.SetCurSel(0);
	//m_cmbTrackSystem.InsertString(POLHEM_FASTRAK1999, _T("PH FastRak1999"));
	//m_cmbTrackSystem.InsertString(POLHEM_FASTSCAN, _T("PH FastScan"));
	//m_cmbTrackSystem.InsertString(ACCEDO_SYSTEM, _T("ND Accedo"));
	//m_cmbTrackSystem.InsertString(AURORA_SYSTEM, _T("ND Aurora"));
	//m_cmbTrackSystem.InsertString(POLARIS_SYSTEM, _T("ND Polaris"));
	//if (m_pDigitTrackADCxj) {
	//	m_cmbTrackSystem.SetCurSel(m_pDigitTrackADCxj->m_uDigiTrackSystem);
	//} else {
	//	m_cmbTrackSystem.SetCurSel(0);
	//}


	this->acqSetOpen();//restore previous information;
	

	g_pDlgPA = this;
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_OPENPH;
		g_pD9F = this->m_pDigitData9File;
	}
	

	this->SetTimer(PA_TIME,PA_TIME,NULL);

	UpdateData(false);

	return TRUE;  

}

void CDlgAcqPolhemusPro::OnBnClickedBtnPortReset()
{
	if(this->m_pDigitTrackADCxj){
		if (!this->m_pDigitTrackADCxj->_08SerialPortCloseCleanReset()) {
			CString s(_T("reset port failed"));
			addMsg2output(s);
		}
	}
}

void CDlgAcqPolhemusPro::OnBtnPolhemusSet() 
{
	//to avoid conflict
	if (this->m_pDlgPhmsCnctBsc) {
		CDlgPolhemusConnectBsc* pDlgPhmCntB = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (pDlgPhmCntB->IsWindowVisible()) {//if ((pDlgPhmCntB->m_bCont) || (pDlgPhmCntB->m_bCnxReady)) {
			if (IDYES == AfxMessageBox(_T("Close another hardware window?"), MB_YESNO)) {
				pDlgPhmCntB->Disconnect();
				pDlgPhmCntB->ShowWindow(SW_HIDE);
			}
		} else {
			pDlgPhmCntB->Disconnect();
		}
	}


	CDlgPolhemusConnectPro* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctPro) {
		pDlgPhmCnt = (CDlgPolhemusConnectPro*)this->m_pDlgPhmsCnctPro;
	} else {
		pDlgPhmCnt = new CDlgPolhemusConnectPro();
		pDlgPhmCnt->Create(IDD_PHFASTRAK_CONNECT_PRO);
		this->m_pDlgPhmsCnctPro = pDlgPhmCnt;
	}
	ASSERT(pDlgPhmCnt);

	//pDlgPhmCnt->m_pWaveViewer = pView;
	pDlgPhmCnt->ShowWindow(SW_SHOW);

}

void CDlgAcqPolhemusPro::OnBtnDigitPortReadingStart() 
{
	ASSERT(this->m_pDigitTrackADCxj);
	ASSERT(this->m_pDigitTrackFace9File);
	this->m_pDigitData9File = this->m_pDigitTrackFace9File->getCurrentDataset(-1,true);
	ASSERT(this->m_pDigitData9File);
	CDigitTrackFacexj* pDTF = (CDigitTrackFacexj* ) this->m_pDigitTrackFace9File;
	ASSERT(pDTF);
 	pDTF->setAllDigitDataSetOffLine();
 	pDTF->updateDigiTrackRecordManager();

	m_pDigitTrackADCxj->setRecordDataset(m_pDigitData9File);
	m_pDigitTrackADCxj->checkInit(this);
 
	if (m_bStylusDrive) {//waiting for message to receive data;
		m_pDigitTrackADCxj->m_pDlgAcqParent = this;
		if (!this->m_pDigitTrackADCxj->_06SerialPortReadyForRead()) {
			if (!this->m_pDigitTrackADCxj->_02SerialPortOpenInit()) {
				return;
			}
		}
		this->m_pDigitTrackADCxj->_09serialPortStartReading(true);
		this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
		this->m_pDigitTrackADCxj->xCheckFiducialData4NewDigit();


	} else { //use thread to continously read data;
		//check condition;
		if (!g_hDigitPortReading) {
			g_hDigitPortReading = ::CreateEvent(NULL, TRUE, TRUE, _T("Tracking"));
			if (!g_hDigitPortReading) {
				::AfxMessageBox(_T("Initialize tracking handle error!"));
				return;
			}
		} else {
			//stop reading ;
			g_bDigitPortReadingStop = true;
			DWORD dr = ::WaitForSingleObject(g_hDigitPortReading, g_DwWaitTime * g_dwWaitDelay);
			switch (dr) {
			case WAIT_OBJECT_0:
				break;//ok;
			default://WAIT_TIMEOUT,WAIT_ABANDONED
				::AfxMessageBox(_T("The program is reading the port, could you please Press Stop button?"));
				return;
			}
		}

		//re-open port;
		//this->m_pDigitTrackADCxj->_01SerialPortCloseClean();//re-open;
		if (!this->m_pDigitTrackADCxj->_06SerialPortReadyForRead()) {
			if (!this->m_pDigitTrackADCxj->_02SerialPortOpenInit()) {
				return;
			}
		}
		this->m_pDigitTrackADCxj->_09serialPortStartReading(false);


		//prepare for reading port;
		this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
		this->m_pDigitTrackADCxj->xCheckFiducialData4NewDigit();
		g_DTACD = this->m_pDigitTrackADCxj;
		g_pD9F = this->m_pDigitData9File;
		g_pDlgPA = this;
		g_updtCbk = this->m_updtCbk;
		g_bDigitPortReadingStop = false;//tag;
		::AfxBeginThread(digit_read_newPt, NULL, THREAD_PRIORITY_HIGHEST);

	}
	this->enableAllButtons(true);
}

void CDlgAcqPolhemusPro::OnBtnDigitPortReadingStop()
{
	if(!g_hDigitPortReading){
		::AfxMessageBox(_T("The program is not reading the port!"));
		return;
	}
	//stop reading ;
	g_bDigitPortReadingStop = true;//no more call
	if(this->m_pDigitTrackADCxj){
		this->m_pDigitTrackADCxj->_04serialPortStopReading();//release wait;
	}
	if(g_hDigitPortReading){
		DWORD dr = ::WaitForSingleObject(g_hDigitPortReading, g_DwWaitTime*100);
		switch(dr){
		case WAIT_OBJECT_0:
			break;//ok;
		default://WAIT_TIMEOUT,WAIT_ABANDONED
			::AfxMessageBox(_T("The program cannot stop reading!"));
			return;
		}
		if(!::CloseHandle(g_hDigitPortReading)){
			::AfxMessageBox(_T("Closing port reading handle error!"));
			return;
		}
		g_hDigitPortReading = NULL;
	}
	
	//close the ports
	if(this->m_pDigitTrackADCxj){
		this->m_pDigitTrackADCxj->_01SerialPortCloseClean();
		this->m_pDigitTrackADCxj->_01initDigitBuff();
		this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_PRE;
		CDigitTrackFacexj* pDTF = (CDigitTrackFacexj* ) this->m_pDigitTrackFace9File;
		ASSERT(pDTF);
		pDTF->setAllDigitDataSetOffLine();
		m_pDigitTrackADCxj->setRecordDataset(NULL);
		pDTF->updateDigiTrackRecordManager();
	}
	this->enableAllButtons(true);
	//added 2005 07 02;



}


void CDlgAcqPolhemusPro::OnBtnDigitFiducialPts() 
{
	//check condition
	if ((!this->m_pDigitData9File) || (!m_pDigitTrackADCxj)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	
	if (m_bStylusDrive) {
		m_pDigitTrackADCxj->m_pDlgAcqParent = this;
		if (!m_pDigitTrackADCxj->_09serialPortStartReading(true)) {
			AfxMessageBox(_T("Please start the device first!"));
		}
	} else {
		//make sure it is reading;
		if ((!g_hDigitPortReading) || (g_bDigitPortReadingStop)) {
			::AfxMessageBox(_T("Please start port reading first!"));
			return;
		}
	}


	this->m_pDigitTrackADCxj->xCheckFiducialData4NewDigit();
	this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_LEFT;
}



void CDlgAcqPolhemusPro::OnBtnDigitSensor() 
{
	//check condition
	if ((!this->m_pDigitData9File) || (!m_pDigitTrackADCxj)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	if (m_bStylusDrive) {
		m_pDigitTrackADCxj->m_pDlgAcqParent = this;
		if (!m_pDigitTrackADCxj->_09serialPortStartReading(true)) {
			AfxMessageBox(_T("Please start the device first!"));
		}
	} else {
		//make sure it is reading;
		if ((!g_hDigitPortReading) || (g_bDigitPortReadingStop)) {
			::AfxMessageBox(_T("Please start port reading first!"));
			return;
		}
	}

	if(this->m_pDigitData9File->m_nDigitStage < DIGIT_STAGE_FIDUCIALDONE){
		if (IDNO == ::AfxMessageBox(_T("Fiducial points have not defined! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		} 
	}
	if(m_pDigitData9File->m_nFiducialPt < 5) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points are less than 5! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
 	}
	//check data;
	if(!this->m_pDigitTrackADCxj->xCheckSensorData4NewDigit()) return;
	this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_SENSOR;
}

void CDlgAcqPolhemusPro::OnBtnDigitShapePts() 
{
	//check condition
	if ((!this->m_pDigitData9File) || (!m_pDigitTrackADCxj)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	if (m_bStylusDrive) {
		m_pDigitTrackADCxj->m_pDlgAcqParent = this;
		if (!m_pDigitTrackADCxj->_09serialPortStartReading(true)) {
			AfxMessageBox(_T("Please start the device first!"));
		}
	} else {
		//make sure it is reading;
		if ((!g_hDigitPortReading) || (g_bDigitPortReadingStop)) {
			::AfxMessageBox(_T("Please start port reading first!"));
			return;
		}
	}

	if (this->m_pDigitData9File->m_nDigitStage < DIGIT_STAGE_FIDUCIALDONE) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points have not defined! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}
	if (m_pDigitData9File->m_nFiducialPt < 5) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points are less than 5! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}
	if(!this->m_pDigitTrackADCxj->xCheckShapeData4NewDigit()) return;
	this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_SHAPE;//simple change;
}



void CDlgAcqPolhemusPro::OnBtnDigitTrackPts()
{
	//check condition
	if ((!this->m_pDigitData9File) || (!m_pDigitTrackADCxj)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	if (m_bStylusDrive) {
		m_pDigitTrackADCxj->m_pDlgAcqParent = this;
		if (!m_pDigitTrackADCxj->_09serialPortStartReading(true)) {
			AfxMessageBox(_T("Please start the device first!"));
		}
	} else {
		//make sure it is reading;
		if ((!g_hDigitPortReading) || (g_bDigitPortReadingStop)) {
			::AfxMessageBox(_T("Please start port reading first!"));
			return;
		}
	}
	if (this->m_pDigitData9File->m_nDigitStage < DIGIT_STAGE_FIDUCIALDONE) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points have not defined! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}
	if (m_pDigitData9File->m_nFiducialPt < 5) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points are less than 5! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}
	this->m_pDigitTrackADCxj->xCheckTrackData4NewDigit();
	this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_TRACK;
}

void CDlgAcqPolhemusPro::OnBtnExit() 
{
	if(g_hDigitPortReading){
		if(IDYES == ::AfxMessageBox(_T("Would you like to stop digitalization?"), MB_YESNO)){
			this->OnBtnDigitPortReadingStop();
		}
	}

	//this->KillTimer(PA_TIME);
	this->acqSetSave();
	CDialog::OnOK();	
}

void CDlgAcqPolhemusPro::PostNcDestroy()
{
	
	::CloseHandle(g_hDigitPortReading);
	g_hDigitPortReading = NULL;
	//this->KillTimer(PA_TIME);

	if(this->m_pDlgDigitDataManagerSensor){
		delete this->m_pDlgDigitDataManagerSensor;
		this->m_pDlgDigitDataManagerSensor = NULL;
	}
	if(this->m_pDlgDigitDataManagerShape){
		delete this->m_pDlgDigitDataManagerShape;
		this->m_pDlgDigitDataManagerShape = NULL;
	}

	CDialog::PostNcDestroy();
}

void CDlgAcqPolhemusPro::OnBnClickedBtnAcqFiducialInput()
{
	//CDlgDigitDataManager dm;
	if(!this->m_pDlgDigitDataManagerFiducial){
		this->m_pDlgDigitDataManagerFiducial = new CDlgDigitDataManager();
		this->m_pDlgDigitDataManagerFiducial->m_sWindowText = _T("Digital Fiducial Manager");
		this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_sListPtName  = _T("Fiducial");
		this->m_pDlgDigitDataManagerFiducial->Create(IDD_DIGITDATA_POINTS_MANAGER);
		this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW,IDI_ICON_SENSOR_HIDE);
	}
	this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_pDlgDigitDataManager =  m_pDlgDigitDataManagerFiducial;
	this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitData9File->m_nFiducialPt;//m_nSensorPt;
	this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitData9File->m_fiducialPts[0];//m_sensorPts[0];
	this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.upDateAllDigitPts();
	this->m_pDlgDigitDataManagerFiducial->ShowWindow(SW_SHOW);

	/*
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->showFiducialDataInfo();
		this->m_pDigitData9File->showDigitData();
	}
	*/
}

void CDlgAcqPolhemusPro::OnBnClickedBtnAcqSaveConfiginfo()
{
	if(this->m_sFilePath.IsEmpty()){
		this->OnBnClickedBtnAcqSaveasConfiginfo();
	}else{
		CFile file;
		CFileException fe;
		TRY{
			CFile f(m_sFilePath, CFile::modeCreate | CFile::modeWrite );
			CArchive ar(&f, CArchive::store);
			this->serializeConfigInfo(ar);
			ar.Flush();
			ar.Close();
			f.Close();
		}CATCH( CFileException, e ){
			::AfxMessageBox(_T("File could not be opened "));
			return;
		}
		END_CATCH
	}
}
void CDlgAcqPolhemusPro::OnBnClickedBtnAcqSaveasConfiginfo()
{
	
	TCHAR szFilter[] = _T("Guide Files(*.gci)|*.gci|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD) nIndex;
	if( FileDlg.DoModal() != IDOK ) return; //Save as has been cancelled;

	CString path = FileDlg.GetPathName();

	CString tmp = path;
	tmp.MakeLower();
	if(-1 == tmp.Find(_T(".gci"))){
		path += _T(".gci");//add extension;
	}
	
	CFile file;
	CFileException fe;
	TRY{
		CFile f(path, CFile::modeCreate | CFile::modeWrite );
		CArchive ar(&f, CArchive::store);
		this->serializeConfigInfo(ar);
		ar.Flush();
		ar.Close();
		f.Close();
	}CATCH( CFileException, e ){
		::AfxMessageBox(_T("File could not be opened "));
		return;
	}
	END_CATCH

	
}

void CDlgAcqPolhemusPro::OnBnClickedBtnAcqOpenConfiginfo()
{
	TCHAR szFilter[] = _T("Guide Files(*.gci)|*.gci|All Files(*.*)|*.*||");
	static int nIndex = 1;

	CFileDialog FileDlg( TRUE, NULL, NULL, OFN_ALLOWMULTISELECT, szFilter );
	FileDlg.m_ofn.nFilterIndex = (DWORD) nIndex;
	if( FileDlg.DoModal() != IDOK ) return;
 
	CString path = FileDlg.GetPathName();
	
	CFile file;
	CFileException fe;
	TRY{
		CFile f(path, CFile::modeRead);
		CArchive ar(&f, CArchive::load);
		this->serializeConfigInfo(ar);
		ar.Close();
		f.Close();
	}CATCH( CFileException, e ){
		::AfxMessageBox(_T("File could not be opened "));
		return;
	}
	END_CATCH



}


int CDlgAcqPolhemusPro::serializeConfigInfo(CArchive& ar)
{
	CString magic = _T("GUIDCONFIGDATA");
	DWORD version = 20060609;
	if(ar.IsStoring()){
		ar << magic;
		ar << version;
		this->serialize20060606(ar);
	}else{
		ar >> magic;
		if(0 != magic.Compare(_T("GUIDCONFIGDATA"))){
			::AfxMessageBox(_T("Wrong file format!"));
			return false;
		}
		ar >> version;
		switch(version){
			case 20060609:
				this->serialize20060606(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong file format!"));
				return false;
		}
	}
	return true;
}

int CDlgAcqPolhemusPro::serialize20060606(CArchive& ar)
{
	BOOL bHasData = false;
	if(ar.IsStoring()){
		ar << this->m_sFilePath;
		if(this->m_pDigitData9File){
			bHasData = true;
			ar << bHasData;
			this->m_pDigitData9File->_00serializeTransformParm(ar);
		}else{
			bHasData = false;
			ar << bHasData;
		}
	}else{
		ar >> this->m_sFilePath;
		ar >> bHasData;
		if((bHasData) && (this->m_pDigitData9File)){
			this->m_pDigitData9File->_00serializeTransformParm(ar);
		}
	}
	return true;
}

void CDlgAcqPolhemusPro::OnBnClickedBtnAcqSensorDataManager()
{
	//CDlgDigitDataManager dm;
	if(!this->m_pDlgDigitDataManagerSensor){
		this->m_pDlgDigitDataManagerSensor = new CDlgDigitDataManager();
		this->m_pDlgDigitDataManagerSensor->m_sWindowText = _T("Digital Sensor Manager");
		this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_sListPtName  = _T("Sensor");
		this->m_pDlgDigitDataManagerSensor->Create(IDD_DIGITDATA_POINTS_MANAGER);
		this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW,IDI_ICON_SENSOR_HIDE);
	}
	this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_pDlgDigitDataManager =  m_pDlgDigitDataManagerSensor;
	this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitData9File->m_nSensorPt;
	this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitData9File->m_sensorPts[0];
	this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.upDateAllDigitPts();
	this->m_pDlgDigitDataManagerSensor->ShowWindow(SW_SHOW);
	 
}

void CDlgAcqPolhemusPro::OnBnClickedBtnAcqShapeDataManager()
{
	//CDlgDigitDataManager dm;
	if(!this->m_pDlgDigitDataManagerShape){
		this->m_pDlgDigitDataManagerShape = new CDlgDigitDataManager();
		this->m_pDlgDigitDataManagerShape->m_sWindowText = _T("Digital Shape Manager");
		this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.m_sListPtName = _T("Shape");
		this->m_pDlgDigitDataManagerShape->Create(IDD_DIGITDATA_POINTS_MANAGER);
		this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW,IDI_ICON_SENSOR_HIDE);
	}

	this->m_pDlgDigitDataManagerShape->SetIcon(::AfxGetApp( )->LoadIcon(IDI_ICON_SENSOR_SHOW),true);
	this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitData9File->m_nShapePt;
	this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitData9File->m_shapePts[0];
	this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.upDateAllDigitPts();
	this->m_pDlgDigitDataManagerShape->ShowWindow(SW_SHOW);
}

void CDlgAcqPolhemusPro::OnBnClickedBtnRest()
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->m_nDigitStage = DIGIT_STAGE_REST;
	}
	
}

void CDlgAcqPolhemusPro::OnBnClickedBtnDigitrackerSetting()
{
	//to avoid conflict
	if (this->m_pDlgPhmsCnctPro) {
		CDlgPolhemusConnectPro* pDlgPhmCntP = (CDlgPolhemusConnectPro*)this->m_pDlgPhmsCnctPro;
		if (pDlgPhmCntP) {
			if (pDlgPhmCntP->IsWindowVisible()) {//(pDlgPhmCntP->m_bCont) || (pDlgPhmCntP->m_bConnected)) {
				if (IDYES == AfxMessageBox(_T("Close another hardware window?"), MB_YESNO)) {
					pDlgPhmCntP->Disconnect();
					pDlgPhmCntP->ShowWindow(SW_HIDE);
				}
			} else {
				pDlgPhmCntP->Disconnect();
			}
		}

	}

	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
	} else {
		pDlgPhmCnt = new CDlgPolhemusConnectBsc();
		pDlgPhmCnt->Create(IDD_POLHEMUS_CONNECT_BSC);
		this->m_pDlgPhmsCnctBsc = pDlgPhmCnt;
	}
	ASSERT(pDlgPhmCnt);

	pDlgPhmCnt->m_pDlgParent = this;
	pDlgPhmCnt->ShowWindow(SW_SHOW);
	if(this->m_pDigitTrackADCxj){
		this->m_pDigitTrackADCxj->m_pDlgPhmsCnctBsc= pDlgPhmCnt;
	}
	return;

	//in case source scan is in progress, don't bother!
	//if (pDlgPhmCnt->m_btnStart.IsWindowEnabled()) {//scan is no going on
	//	pDlgPhmCnt->updateMEGData();
	//	pDlgVolumLocalize->_data2dlg();
	//} else {//scan is going on
	//	if (IDYES == ::AfxMessageBox(_T("Source scanning in progress..., update settings?!"), MB_YESNO)) {
	//		pDlgVolumLocalize->updateMEGData();
	//		pDlgVolumLocalize->_data2dlg();
	//	}
	//}

}

void CDlgAcqPolhemusPro::OnBnClickedBtnTrackerInit()
{
	if (!this->m_pDigitTrackADCxj->_02SerialPortOpenInit()) {
		AfxMessageBox(_T("Initialize port failed!"));
	 }
}


int CDlgAcqPolhemusPro::getSnsPosition(double* pdXyzOrn6)
{
	if (!pdXyzOrn6) return false;
	if (!m_pDlgDigitDataManagerSensor) return false;
	if (this->m_pDigitData9File->m_nSensorPt < 0) {
		AfxMessageBox(_T("No digitized sensor!"));
		return false;
	};
	int nSelect = m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_nSelectPt;
	if (nSelect >= m_pDigitData9File->m_nSensorPt) nSelect = m_pDigitData9File->m_nSensorPt - 1;
	if (nSelect < 0) nSelect = 0;

	pdXyzOrn6[0] = this->m_pDigitData9File->m_sensorPts[nSelect].m_ptA.m_fLX;
	pdXyzOrn6[1] = this->m_pDigitData9File->m_sensorPts[nSelect].m_ptA.m_fLY;
	pdXyzOrn6[2] = this->m_pDigitData9File->m_sensorPts[nSelect].m_ptA.m_fLZ;

	pdXyzOrn6[3] = this->m_pDigitData9File->m_sensorPts[nSelect].m_ptA.m_fRX;
	pdXyzOrn6[4] = this->m_pDigitData9File->m_sensorPts[nSelect].m_ptA.m_fRY;
	pdXyzOrn6[5] = this->m_pDigitData9File->m_sensorPts[nSelect].m_ptA.m_fRZ;

	return true;
}


void CDlgAcqPolhemusPro::OnCbnSelchangeCmbTracksystemSelect()
{
	int indx = m_cmbTrackSystem.GetCurSel();
	int nTotal = m_cmbTrackSystem.GetCount();
	if ((indx >= 0) && (indx < nTotal)) {
		m_pDigitTrackADCxj->m_uDigiTrackSystem = indx;
	}
 
}


void CDlgAcqPolhemusPro::OnBnClickedStylusDrive()
{
	UpdateData();
}


int CDlgAcqPolhemusPro::addMsg2output(CString& csMsg)
{
	if (!IsWindow(m_hWnd)) return false;
	if (!IsWindowVisible()) return false;

	m_nTextSize += csMsg.GetLength();

	INT		nCount = m_editMsgOutput.GetLineCount();
	INT		nLastLineIndex = m_editMsgOutput.LineIndex(nCount - 1);

	if (m_nTextSize >= m_nTextLimit)
	{
		//TRACE("Text Limit exceeded, textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
		// chop it in half by removing the first 50%
		m_editMsgOutput.SetSel(0, m_editMsgOutput.LineIndex(nCount / 2), TRUE);
		m_editMsgOutput.ReplaceSel(_T("\0"));

		nCount = m_editMsgOutput.GetLineCount();
		nLastLineIndex = m_editMsgOutput.LineIndex(nCount - 1);
		m_nTextSize = nLastLineIndex;
		//TRACE("Chopped: textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
	}

	// position cursor to end. 
	m_editMsgOutput.SetSel(nLastLineIndex, nLastLineIndex, TRUE);

	m_editMsgOutput.ReplaceSel(csMsg);
	nCount = m_editMsgOutput.GetLineCount();
	nLastLineIndex = m_editMsgOutput.LineIndex(nCount - 1);

	// position cursor at end again, and scroll
	m_editMsgOutput.SetSel(nLastLineIndex, nLastLineIndex);

	m_editMsgOutput.SetModify(FALSE);
	return true;
}


void CDlgAcqPolhemusPro::OnBnClickedBtnClean()
{
	m_editMsgOutput.SetWindowTextW(_T(""));
}


void CDlgAcqPolhemusPro::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	if (!(::IsWindow(m_editMsgOutput.m_hWnd)))
	{
		return;
	}
	RECT cr, ocr;
	RECT wr, owr;
	GetClientRect(&cr);
	GetWindowRect(&wr);
	m_editMsgOutput.GetClientRect(&ocr);
	m_editMsgOutput.GetWindowRect(&owr);
	INT vwm = wr.bottom - wr.top - cr.bottom;
	INT ooffset = owr.top - wr.top - vwm;

	ocr.top = owr.top - wr.top;
	ocr.left = owr.left - wr.left;
	ocr.right = cr.right - 25;
	ocr.bottom = cr.bottom - ooffset - vwm / 2;
	m_editMsgOutput.SetWindowPos(NULL, ocr.left, ocr.top, ocr.right, ocr.bottom, SWP_NOMOVE);

}


BOOL CDlgAcqPolhemusPro::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	switch (message) {
	case WM_TRACK_STYLUSPOX_SEND:
	{
		if (m_pDigitTrackADCxj) {
			int nCr = m_pDigitTrackADCxj->sendNewPt((CLxyzRxyz*)wParam, (CPhRxxFloatSet*)lParam);
			if (1 == nCr) {
				float postOrnt[3] = { 0,0,0 };
				int r = m_pDigitTrackADCxj->processNewPt(postOrnt);
				if (r == 1) {//has data;
					if (m_updtCbk) {
						m_updtCbk(postOrnt[0], postOrnt[1], postOrnt[2]);
						//TRACE(_T("IGT Trak Callbak \n"));
					}
				}
			}

		}
		CString s(_T("SendData"));
		addMsg2output(s);
	}
	break;
	case WM_TRACK_NATIVEDATA_READY:
	{


		return true;
	}
	break;
	case WM_TRACK_RAWDATA_READY:
	{


		return true;
	}
	break;
	case WM_TRACK_DATA_STARTED:
	{


		return true;
	}
	break;
	case WM_TRACK_DATA_INFO:
	{


		return true;
	}
	break;
	case WM_TRACK_DATA_STOPPED:
	{

		return true;
	}
	break;
	case WM_TRACK_RAWDATA_ERROR:
	{
	}
	break;
	case WM_TRACK_RAWDATA_WARNING:
	{

	}
	break;
	}


	return CDialog::OnWndMsg(message, wParam, lParam, pResult);
}
