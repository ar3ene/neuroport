// CDlgAcqPolhemusStd.cpp : implementation file
//

#include "pch.h" //StdAfx.h" //pch.h"
#include "afxdialogex.h"
#include "CDlgAcqPolhemusStd.h"
#include "..\PhDigitalDataDll\DlgDigitDataManager.h"
#include "..\PhDigitalDataDll\DigitTrackFacexj.h"
//
//bool g_bPhUsbFindFids = false;
//CDlgAcqPolhemusStd* g_pDlgPhUsb = NULL;
//CDigitData9File* g_pDigDat9Fusb = NULL;
//CAdcPhComxj* g_DTACD4Usb = NULL;
//
////tracking functions;
//int (*g_updtCbkUsb)(float x, float y, float z);
//bool g_bPhUsbReadingStop = false;
//HANDLE  g_hPhUsbReading = NULL;
//DWORD g_uWaitTime = 8; //, 120 Hz, ms; 
//DWORD g_uWaitDelay = 10;
//
////called by read new Pts;
//UINT phUsb_process_newPt_updateView(LPVOID pPE) {
//	ASSERT(g_DTACD4Usb);
//	float postOrnt[3] = { 0,0,0 };
//	int r = g_DTACD4Usb->processNewPt(postOrnt);
//	if (r == 1) {//has data;
//		if (g_updtCbkUsb) {
//			g_updtCbkUsb(postOrnt[0], postOrnt[1], postOrnt[2]);
//			//TRACE(_T("IGT Trak Callbak \n"));
//		}
//	}
//	return true;
//}
//
////called by digitalizing sensors, shapes and tracking;
//bool g_bReadUsbOk = false;
//int g_nReadUsbResult = -2;
//UINT phUsb_read_newPt(LPVOID pPE) {
//
//	if (!ResetEvent(g_hPhUsbReading)) {
//		::AfxMessageBox(_T("Reset port reading handle error!"));
//		return false;
//	}
//	CString sMsg;
//	g_bPhUsbReadingStop = false;
//	bool g_bReadUsbOk = true;
//	do {
//		if (!g_DTACD4Usb) break;
//
//		g_nReadUsbResult = g_DTACD4Usb->readNewPt(sMsg);
//		switch (g_nReadUsbResult) {
//		case 1:
//			//has data processes it;
//			::AfxBeginThread(phUsb_process_newPt_updateView, NULL);
//			break;
//		case 0:
//			//no process;
//			break;
//		case -1:
//			/*
//			if(IDYES == ::AfxMessageBox(_T("Reading error! Would you like to stop?"), MB_YESNO)){
//				g_bReadUsbOk = false;
//			}
//			*/
//			break;
//		default:
//			g_nReadUsbResult = -2;
//		}
//		//TRACE(_T("Digit reading :%d \n"), r);
//	} while ((!g_bPhUsbReadingStop) && g_bReadUsbOk);
//
//	g_nReadUsbResult = -2;//no reading;
//	g_bPhUsbReadingStop = true;
//	if (!::SetEvent(g_hPhUsbReading)) {
//		::AfxMessageBox(_T("Set port reading handle error!"));
//		return false;
//	}
//	return g_bReadUsbOk;
//}
CString initPhUsbName(_T("DigitDataPhXj.ini"));

IMPLEMENT_DYNAMIC(CDlgAcqPolhemusStd, CDialogEx)

CDlgAcqPolhemusStd::CDlgAcqPolhemusStd(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_ACQUIRE_POLHEMUS_STD, pParent)
	, m_updtCbk(NULL)
	, m_sFilePath(_T(""))
	//, m_pDlgDigitDataManagerFiducial(NULL)
	//, m_pDlgDigitDataManagerSensor(NULL)
	//, m_pDlgDigitDataManagerShape(NULL)
	//, m_pDlgDigitDataManagerTrack(NULL)
	//, m_pPhFastrak(NULL)
	, m_pDigitTrackFace(NULL)
	, m_sAcqWndTitle(_T("AcqStd"))
	, m_nDataInputMode(PHFSTRK_STYLUS_SEND)
	, m_bAutoSetInputMode(true)
	, m_nDataSendDurationMs(180)
	, m_pPhFastrak(NULL)

{


	this->m_pDigitDataxj = NULL;
	this->m_nFlash = 0;
	this->m_nRunTime = 0;
	::AfxInitRichEdit();

	m_nTextSize = 0;
	m_nTextLimit = 0x5000;//?
	m_uTimeEventID = 0;
}

CDlgAcqPolhemusStd::~CDlgAcqPolhemusStd()
{
}

void CDlgAcqPolhemusStd::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_OPEN_CONNECT, m_btnOpenConnect);
	DDX_Control(pDX, IDC_BTN_CLOSE_CONNECT, m_btnCloseConnect);
	DDX_Control(pDX, IDC_BTN_START_DIGITIZE, m_btnStartDigit);
	DDX_Control(pDX, IDC_BTN_FIDUCIALPT, m_btnFiducial);
	DDX_Control(pDX, IDC_BTN_SENSOR, m_btnSensor);
	DDX_Control(pDX, IDC_BTN_HEADSHAPE, m_btnShape);
	DDX_Control(pDX, IDC_BTN_TRACK_NAVIGATE, m_btnTrackNavigate);
	DDX_Control(pDX, IDC_BTN_REST, m_btnRest);
	DDX_Control(pDX, IDC_BTN_STOP, m_btnStop);
	DDX_Control(pDX, IDC_BTN_EXIT, m_btnExit);

	DDX_Control(pDX, IDC_CMB_DATA_INPUT_MODE, m_cmbDataInputMode);

	//DDX_Control(pDX, IDC_BTN_SERIALPORT_SET, m_btnSettings);
	DDX_Control(pDX, IDC_STATIC_READING_FLAG, m_staticReadFlag);
	DDX_Control(pDX, IDC_EDIT_MSG_OUTPUT, m_editMsgOutput);
	DDX_Check(pDX, IDC_CK_AUTOSET_INPUT_MODE, m_bAutoSetInputMode);
	DDX_Text(pDX, IDC_EDIT_CAPINPUT_DURATION, m_nDataSendDurationMs);
	DDV_MinMaxInt(pDX, m_nDataSendDurationMs, 1, 300);
}


BEGIN_MESSAGE_MAP(CDlgAcqPolhemusStd, CDialogEx)
	//ON_BN_CLICKED(IDC_BTN_SERIALPORT_SET, OnBtnPolhemusSet)
 	ON_BN_CLICKED(IDC_BTN_OPEN_CONNECT, OnBnClickedBtnOpenConnect)
 	ON_BN_CLICKED(IDC_BTN_CLOSE_CONNECT, OnBnClickedBtnCloseConnect)

	ON_BN_CLICKED(IDC_BTN_START_DIGITIZE, OnBtnStartDigitize)
	ON_BN_CLICKED(IDC_BTN_FIDUCIALPT, OnBtnDigitFiducialPts)
	ON_BN_CLICKED(IDC_BTN_SENSOR, OnBtnDigitSensor)
 	ON_BN_CLICKED(IDC_BTN_HEADSHAPE, OnBtnDigitShapePts)
 	ON_BN_CLICKED(IDC_BTN_TRACK_NAVIGATE, OnBtnDigitTrackNavigate)

	ON_CBN_SELCHANGE(IDC_CMB_DATA_INPUT_MODE, &CDlgAcqPolhemusStd::OnCbnSelchangeCmbDataInputMode)

	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_EXIT, OnBtnExit)

	ON_BN_CLICKED(IDC_BTN_ACQ_RAW_INPUT, OnBnClickedBtnAcqFiducialInput)
	ON_BN_CLICKED(IDC_BTN_ACQ_SAVE_CONFIGINFO, OnBnClickedBtnAcqSaveConfiginfo)
	ON_BN_CLICKED(IDC_BTN_ACQ_OPEN_CONFIGINFO, OnBnClickedBtnAcqOpenConfiginfo)
	ON_BN_CLICKED(IDC_BTN_ACQ_SAVEAS_CONFIGINFO, OnBnClickedBtnAcqSaveasConfiginfo)
	ON_BN_CLICKED(IDC_BTN_ACQ_SENSOR_DATA_MANAGER, OnBnClickedBtnAcqSensorDataManager)
	ON_BN_CLICKED(IDC_BTN_ACQ_SHAPE_DATA_MANAGER, OnBnClickedBtnAcqShapeDataManager)
	ON_BN_CLICKED(IDC_BTN_STOP, OnBtnDigitPortReadingStop)
	ON_BN_CLICKED(IDC_BTN_REST, OnBnClickedBtnRest)
	//ON_BN_CLICKED(IDC_BTN_DIGITRACKER_SETTING, OnBnClickedBtnDigitrackerSetting)
	ON_BN_CLICKED(IDC_BTN_CLEAN, &CDlgAcqPolhemusStd::OnBnClickedBtnClean)
	ON_WM_SIZE()

	ON_BN_CLICKED(IDC_BTN_READ_ONE, &CDlgAcqPolhemusStd::OnBnClickedBtnReadOne)
	ON_BN_CLICKED(IDC_BTN_READ_LAST, &CDlgAcqPolhemusStd::OnBnClickedBtnReadLast)
	ON_BN_CLICKED(IDC_BTN_ACQ_TRACK_DATA_MANAGER, &CDlgAcqPolhemusStd::OnBnClickedBtnAcqTrackDataManager)
	ON_EN_CHANGE(IDC_EDIT_CAPINPUT_DURATION, &CDlgAcqPolhemusStd::OnEnChangeEditCapinputDuration)
END_MESSAGE_MAP()



/////////////////////////////////////////////////////////////////////////////
// CDlgAcqPolhemusStd message handlers
int CDlgAcqPolhemusStd::acqSetSave()
{
	TCHAR* pWP = new TCHAR[MAX_PATH];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\%s"), pWP, initPhUsbName);
	CFile myFile;
	CFileException fileException;


	if (myFile.Open(s, CFile::modeCreate | CFile::modeWrite, &fileException)) {
		CArchive ar(&myFile, CArchive::store);
		this->m_nRunTime++;
		ar << this->m_nRunTime;
		this->serializeConfigInfo(ar);
		ar.Flush();
		ar.Close();
		myFile.Close();
	}
	//		TRACE( "Can't creat and write file %s, error = %u\n"),s, fileException.m_cause );
	delete[]pWP;

	//init CArchive;
	TRACE(_T("Run time:%d \n"), this->m_nRunTime);
	return true;


}

int CDlgAcqPolhemusStd::acqSetOpen()
{
	//find window system program location;

	//
	TCHAR* pWP = new TCHAR[MAX_PATH];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\%s"), pWP, initPhUsbName);
	CFile myFile;
	CFileException fileException;
	TRY{
		if (myFile.Open(s, CFile::modeRead, &fileException)) {
			//TRACE( "Can't open file %s, error = %u\n"),s, fileException.m_cause );
			//return false;
			CArchive ar(&myFile,CArchive::load);
			ar >> this->m_nRunTime;//this->m_nRunTime++;//count;
			this->serializeConfigInfo(ar);
			ar.Close();
			myFile.Close();
		}
	}CATCH(CFileException, e) {

	}END_CATCH;
	//init CArchive;
	delete[]pWP;
	if (this->m_nRunTime > 1000) {
		::AfxMessageBox(_T("please update the software ! \n brainx@live.com"));
	}

	return true;

}

int CDlgAcqPolhemusStd::enableAllButtons(bool bEnable)
{
	if (NULL == m_pPhFastrak) {
		this->m_btnFiducial.EnableWindow(false);
		this->m_btnSensor.EnableWindow(false);
		this->m_btnShape.EnableWindow(false);
		this->m_btnTrackNavigate.EnableWindow(false);
		this->m_btnRest.EnableWindow(false);
		this->m_btnStop.EnableWindow(false);
		this->m_btnStartDigit.EnableWindow(false);
		this->m_btnOpenConnect.EnableWindow(true);
	} else if (!m_pPhFastrak->m_bCnxReady) {
		this->m_btnFiducial.EnableWindow(false);
		this->m_btnSensor.EnableWindow(false);
		this->m_btnShape.EnableWindow(false);
		this->m_btnTrackNavigate.EnableWindow(false);
		this->m_btnRest.EnableWindow(false);
		this->m_btnStop.EnableWindow(false);
		this->m_btnStartDigit.EnableWindow(true);
		this->m_btnOpenConnect.EnableWindow(true);
	} else if (m_pPhFastrak->m_bCnxReady) {
		this->m_btnFiducial.EnableWindow(true);
		this->m_btnSensor.EnableWindow(true);
		this->m_btnShape.EnableWindow(true);
		this->m_btnTrackNavigate.EnableWindow(true);
		this->m_btnRest.EnableWindow(true);
		this->m_btnStop.EnableWindow(true);
		this->m_btnStartDigit.EnableWindow(true);
	}

	//if (m_pDigitDataxj->m_nDigitStage <= DIGIT_STAGE_PRE) {
	//} else if(m_pDigitDataxj->m_nDigitStage > DIGIT_STAGE_OPENPH){
	//	this->m_btnOpenConnect.EnableWindow(false);
	//	this->m_btnStartDigit.EnableWindow(false);
	//	this->m_btnStop.EnableWindow(true);
	//}

	if( (this->m_pPhFastrak) && (m_pDigitDataxj)) {
		this->m_sAcqWndTitle.Format(_T("AcqStd:Pen:%d Cnt:%d Tim:%d Fc:%s"),
			m_pPhFastrak->m_bStyPno, m_pPhFastrak->m_bCont,m_pPhFastrak->m_bCapture,
			this->m_pPhFastrak->m_csFCount);
	} else {
		this->m_sAcqWndTitle = _T("AcqStd");
	}
	this->SetWindowText(this->m_sAcqWndTitle);
	this->UpdateData(false);
	return true;

	/*
	this->m_btnExit.EnableWindow(bEnable);
	if(!this->m_pDigitDataxj) return false;
	this->m_btnSettings.EnableWindow(false);
	this->m_btnOpenPort.EnableWindow(bEnable);
	int nStage = m_pDigitDataxj->m_nDigitStage;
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


CUsbComPhFastRakxj* CDlgAcqPolhemusStd::checkInitPh(int bInit)
{

	if (bInit) {
		if (!m_pPhFastrak) {
			m_pPhFastrak = new CUsbComPhFastRakxj();
			if (!m_pPhFastrak) {
				AfxMessageBox(_T("Initialize Polhemus connection failed "));
				return NULL;
			}
		}
	}

	return m_pPhFastrak;
}


int CDlgAcqPolhemusStd::cleanPhUsbComFastrak()
{
	if (m_pPhFastrak) {
		m_pPhFastrak->Disconnect();
		delete m_pPhFastrak;
		m_pPhFastrak = NULL;
	}

	return true;
}


int CDlgAcqPolhemusStd::_00drawBtn(CButton& btn, COLORREF colorBk, COLORREF colorTxt, CString txt)
{

	CRect r;
	CDC* pDC;
	COLORREF oc;
	pDC = btn.GetDC();
	btn.GetClientRect(&r);
	r.DeflateRect(2, 2);
	if (m_nFlash == 2) {
		pDC->FillSolidRect(r, colorBk);
		oc = pDC->SetTextColor(colorTxt);
	} else {
		pDC->FillSolidRect(r, colorTxt);
		oc = pDC->SetTextColor(colorBk);
	}
	pDC->DrawText(txt, r, DT_CENTER | DT_VCENTER);
	pDC->SetTextColor(oc);
	btn.ReleaseDC(pDC);

	return true;
}

int CDlgAcqPolhemusStd::hightWorkingButton()
{
	if (!this->m_pDigitDataxj) return false;
	if (!this->IsWindowVisible()) return false;

	if (!m_pPhFastrak) {
		m_nReadResult = -1;
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;
	}else if (m_pPhFastrak) {
		if (!m_pPhFastrak) {
			m_nReadResult = -1;
			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;
		} else  if (!m_pPhFastrak->m_bCnxReady) {
			m_nReadResult = -1;
			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;
		} else {
			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;
		}

 	}
	//the flag;20050808
	switch (m_nReadResult) {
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
	if (this->m_nFlash >= 3) {
		this->Invalidate(false);
		this->m_nFlash = 0;
	} else {
		this->m_nFlash++;
	}

	int nStage = m_pDigitDataxj->m_nDigitStage;
	switch (nStage) {
	case DIGIT_STAGE_PRE:
		this->_00drawBtn(m_btnOpenConnect, 0x0000FFFF, 0x0000FF00, _T("Open"));
		break;
	case DIGIT_STAGE_OPENPH:
		this->_00drawBtn(m_btnStartDigit, 0x0000FFFF, 0x0000FF00, _T("Start"));
		break;
	case DIGIT_STAGE_FIDUCIAL_BEGIN:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x0000FF00, _T("Fiducial"));
		break;
	case DIGIT_STAGE_LEFT:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x000000FF, _T("Left"));
		break;
	case DIGIT_STAGE_RIGHT:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x000000FF, _T("Right"));
		break;
		//this->m_digitStage = _T("Right"));
	case  DIGIT_STAGE_FRONT:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x000000FF, _T("Front"));
		break;
	case DIGIT_STAGE_TOP:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x000000FF, _T("Top"));
		break;
	case DIGIT_STAGE_BACK:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x000000FF, _T("Back"));
		break;
	case DIGIT_STAGE_BOTTOM:
		this->_00drawBtn(m_btnFiducial, 0x0000FFFF, 0x000000FF, _T("Bottom"));
		break;
		//user can click sensor, shape and trace;
	case DIGIT_STAGE_FIDUCIALDONE:
		this->_00drawBtn(m_btnSensor, 0x0000FFFF, 0x0000FF00, _T("Sensor"));
		this->_00drawBtn(m_btnShape, 0x0000FFFF, 0x0000FF00, _T("Shape"));
		this->_00drawBtn(m_btnTrackNavigate, 0x0000FFFF, 0x0000FF00, _T("TrackNavigate"));
		break;
		//specific task;
	case DIGIT_STAGE_SENSOR:
		this->_00drawBtn(m_btnSensor, 0x0000FFFF, 0x000000FF, _T("Sensor"));
		break;
	case DIGIT_STAGE_SHAPE:
		this->_00drawBtn(m_btnShape, 0x0000FFFF, 0x000000FF, _T("Shape"));
		break;
	case DIGIT_STAGE_TRACK:
		this->_00drawBtn(m_btnTrackNavigate, 0x0000FFFF, 0x000000FF, _T("TrackNavigate"));
		break;
	case DIGIT_STAGE_REST:
		//flash the rest button;
		this->_00drawBtn(this->m_btnRest, 0x0000FFFF, 0x0000FF00, _T("Rest"));
		break;
	default:
		break;
	}
	//this->UpdateData(false);
	//restore color;

	return true;
}


BOOL CDlgAcqPolhemusStd::OnInitDialog()
{
	CDialog::OnInitDialog();
	this->m_staticReadFlag.set3Colors(0, RGB(0, 255, 0), RGB(0, 200, 0), RGB(0, 128, 0));
	this->m_staticReadFlag.set3Colors(1, RGB(0, 0, 255), RGB(0, 0, 200), RGB(0, 0, 128));
	this->m_staticReadFlag.set3Colors(2, RGB(255, 0, 0), RGB(200, 0, 0), RGB(128, 0, 0));

	m_cmbDataInputMode.ResetContent();
	m_cmbDataInputMode.InsertString(PHFSTRK_CLICK_READ, _T("Click-Read"));
	m_cmbDataInputMode.InsertString(PHFSTRK_STYLUS_SEND, _T("Stylus Send"));
	m_cmbDataInputMode.InsertString(PHFSTRK_CONTINU_SEND, _T("Continue Send"));
	m_cmbDataInputMode.InsertString(PHFSTRK_CAPTIME_SEND, _T("Cap-Time Send"));
	m_cmbDataInputMode.SetCurSel(m_nDataInputMode);



	this->acqSetOpen();//restore previous information;


	//g_pDlgPhUsb = this;
	//if (this->m_pDigitDataxj) {
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;
	//	g_pDigDat9Fusb = this->m_pDigitDataxj;
	//}



	UpdateData(false);

	return TRUE;

}

int CDlgAcqPolhemusStd::timerSetEvent() {
	KillTimer(m_uTimeEventID);
 	m_uTimeEventID = SetTimer(PA_TIME, PA_TIME, NULL);

	return true;
}
int CDlgAcqPolhemusStd::timerKillEvent() {
	KillTimer(m_uTimeEventID);
 
	return true;
}
void CDlgAcqPolhemusStd::OnTimer(UINT_PTR nIDEvent)
{
	if ((nIDEvent == PA_TIME) && (m_pDigitDataxj)) {
		if (this->IsWindowVisible()) {
			this->hightWorkingButton();
			//this->enableAllButtons(true);
		}
		return;
	} else if( PH_USBCOM_TIMEID_EVENT == nIDEvent) {
		if (m_pPhFastrak) {
			if (m_pPhFastrak->m_uIDTimer == nIDEvent) {
				m_pPhFastrak->StopCapture();
			}
		}
		return;
	} 
 	if (m_pPhFastrak) {
		if (m_pPhFastrak->m_uIDTimer == nIDEvent) {
			m_pPhFastrak->StopCapture();
		}
		return;
	}

	CDialog::OnTimer(nIDEvent);
}

void CDlgAcqPolhemusStd::OnBnClickedBtnCloseConnect()
{
	//	if (this->m_pPhFastrak) { }
	if (!_07CloseDisconnect()) {
		CString s(_T("Close and disconnect failed"));
		addMsg2output(s);
	}

}
//
//void CDlgAcqPolhemusStd::OnBtnPolhemusSet()
//{
//	if (this->m_pPhFastrak) {
//		this->m_pPhFastrak->_03SerialPortSetting();
//	}
//}

void CDlgAcqPolhemusStd::OnBtnStartDigitize()
{
	if (!_01OpenConnect()) {
		AfxMessageBox(_T("Please open and connect Polhemus first!"));
		return;
	};
	ASSERT(this->m_pPhFastrak);
	ASSERT(this->m_pPhFastrak->m_bCnxReady);

	ASSERT(this->m_pDigitTrackFace);
	this->m_pDigitDataxj = this->m_pDigitTrackFace->getCurrentDataset(-1, true);
	ASSERT(this->m_pDigitDataxj);
	m_pDigitTrackFace->setAllDigitDataSetOffLine();
	m_pDigitTrackFace->updateDigiTrackRecordManager();
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;//for display;

	m_pPhFastrak->setRecordDataset(m_pDigitDataxj);
	m_pPhFastrak->m_bStopParseAddrecord = false;  
  	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	switch (m_nDataInputMode) {//waiting for message to receive data;
	case  PHFSTRK_CLICK_READ:
 		_05setClickReadData();	 //no window callback
 		break;
	case PHFSTRK_STYLUS_SEND:
 		_02setStylusSendData();
 		break;
	case PHFSTRK_CONTINU_SEND:
		_03setContinueSendData();
 
		break;
	case PHFSTRK_CAPTIME_SEND:
		_04setTimedSendData();
 		break;
	default:
		;
	}
   
	this->enableAllButtons(true);
}

void CDlgAcqPolhemusStd::OnBtnDigitPortReadingStop()
{
	//close the ports
	if (this->m_pPhFastrak) {
		_06setReadLastData();
		this->m_pPhFastrak->stopAll();
		m_pPhFastrak->m_bStopParseAddrecord = true;

 		this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_POST;
		CDigitTrackFacexj* pDTF = (CDigitTrackFacexj*)this->m_pDigitTrackFace;
		ASSERT(pDTF);
		pDTF->setAllDigitDataSetOffLine();
		m_pPhFastrak->setRecordDataset(NULL);
		pDTF->updateDigiTrackRecordManager();
	}
	this->enableAllButtons(true);
	//added 2005 07 02;



}


void CDlgAcqPolhemusStd::OnBtnDigitFiducialPts()
{
	//check condition
	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	if (m_bAutoSetInputMode) {
		m_nDataInputMode = PHFSTRK_STYLUS_SEND;
	} else {
		if (PHFSTRK_STYLUS_SEND != m_nDataInputMode) {
			if (IDYES == AfxMessageBox(_T("Use Stylus to digitize fiducial points?"), MB_YESNO)) {
				m_nDataInputMode = PHFSTRK_STYLUS_SEND;
			}
		}
	}
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_LEFT;
	setUpdateInputDataMode(DIGIT_STAGE_LEFT);
	this->m_pPhFastrak->xCheckFiducialData4NewDigit();


	//this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_LEFT;

	//switch (m_nDataInputMode) {//waiting for message to receive data;
	//case  PHFSTRK_CLICK_READ:
	//	this->m_pPhFastrak->_05setClickReadData();	 //no window callback
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_STYLUS_SEND:
	//	this->m_pPhFastrak->_02setStylusSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_CONTINU_SEND:
	//	this->m_pPhFastrak->_03setContinueSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//case PHFSTRK_CAPTIME_SEND:
	//	this->m_pPhFastrak->_04setTimedSendData(this, &m_editMsgOutput, m_nDataSendDurationMs);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//default:
	//	;
	//}
}



void CDlgAcqPolhemusStd::OnBtnDigitSensor()
{
	//check condition
	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	
	//this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	if (m_pDigitDataxj->m_nFiducialPt < 5) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points are less than 5! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}
	if (this->m_pDigitDataxj->m_nDigitStage < DIGIT_STAGE_FIDUCIALDONE) {
		if (IDNO == ::AfxMessageBox(_T("Skp digitizing Fiducial points! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}

	if (m_bAutoSetInputMode) {
		m_nDataInputMode = PHFSTRK_STYLUS_SEND;
	} else {
		if (PHFSTRK_STYLUS_SEND != m_nDataInputMode) {
			if (IDYES == AfxMessageBox(_T("Use Stylus to digitize sensor position and orientation?"), MB_YESNO)) {
				m_nDataInputMode = PHFSTRK_STYLUS_SEND;
			}
		}
	}
	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SENSOR;	 //double-action to ensure
	setUpdateInputDataMode(DIGIT_STAGE_SENSOR);
	if (!this->m_pPhFastrak->xCheckSensorData4NewDigit()) return;

	//this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	////check data;
	//this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SENSOR;

	//switch (m_nDataInputMode) {//waiting for message to receive data;
	//case  PHFSTRK_CLICK_READ:
	//	this->m_pPhFastrak->_05setClickReadData();	 //no window callback
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_STYLUS_SEND:
	//	this->m_pPhFastrak->_02setStylusSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_CONTINU_SEND:
	//	this->m_pPhFastrak->_03setContinueSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//case PHFSTRK_CAPTIME_SEND:
	//	this->m_pPhFastrak->_04setTimedSendData(this, &m_editMsgOutput, m_nDataSendDurationMs);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//default:
	//	;
	//}
}

void CDlgAcqPolhemusStd::OnBtnDigitShapePts()
{
	//check condition
	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	if (m_pDigitDataxj->m_nFiducialPt < 5) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points are less than 5! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}

	if (this->m_pDigitDataxj->m_nDigitStage < DIGIT_STAGE_FIDUCIALDONE) {
		if (IDNO == ::AfxMessageBox(_T("Skip digitizing Fiducial points! Continue to digitize shape?"), MB_YESNO)) {
			return;
		}
	}

  	if (m_bAutoSetInputMode) {
		m_nDataInputMode = PHFSTRK_CONTINU_SEND;
	} else {
		if (PHFSTRK_CONTINU_SEND != m_nDataInputMode) {
			if (IDYES == AfxMessageBox(_T("Use continuous tracking to digitize head shape?"), MB_YESNO)) {
				m_nDataInputMode = PHFSTRK_CONTINU_SEND;
			}
		}
	}
	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;//simple change;
	setUpdateInputDataMode(DIGIT_STAGE_SHAPE);
	if (!m_pPhFastrak->xCheckShapeData4NewDigit()) return;

	//switch (m_nDataInputMode) {//waiting for message to receive data;
	//case  PHFSTRK_CLICK_READ:
	//	this->m_pPhFastrak->_05setClickReadData();	 //no window callback
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_STYLUS_SEND:
	//	this->m_pPhFastrak->_02setStylusSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_CONTINU_SEND:
	//	this->m_pPhFastrak->_03setContinueSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//case PHFSTRK_CAPTIME_SEND:
	//	this->m_pPhFastrak->_04setTimedSendData(this, &m_editMsgOutput, m_nDataSendDurationMs);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//default:
	//	;
	//}
}



void CDlgAcqPolhemusStd::OnBtnDigitTrackNavigate()
{
	//check condition
	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}

	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	if (m_pDigitDataxj->m_nFiducialPt < 5) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points are less than 5! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}

	if (this->m_pDigitDataxj->m_nDigitStage < DIGIT_STAGE_FIDUCIALDONE) {
		if (IDNO == ::AfxMessageBox(_T("Fiducial points have not defined! Continue to digitize sensors?"), MB_YESNO)) {
			return;
		}
	}

	if (m_bAutoSetInputMode) {
		m_nDataInputMode = PHFSTRK_CONTINU_SEND;
	} else {
		if (PHFSTRK_CONTINU_SEND != m_nDataInputMode) {
			if (IDYES == AfxMessageBox(_T("Use continuous tracking to digitize head shape?"), MB_YESNO)) {
				m_nDataInputMode = PHFSTRK_CONTINU_SEND;
			}
		}
	}
	
	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK;
	setUpdateInputDataMode(DIGIT_STAGE_TRACK);
	if (!m_pPhFastrak->xCheckTrackData4NewDigit()) return;


	//switch (m_nDataInputMode) {//waiting for message to receive data;
	//case  PHFSTRK_CLICK_READ:
	//	this->m_pPhFastrak->_05setClickReadData();	 //no window callback
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_STYLUS_SEND:
	//	this->m_pPhFastrak->_02setStylusSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();
	//	break;
	//case PHFSTRK_CONTINU_SEND:
	//	this->m_pPhFastrak->_03setContinueSendData(this, &m_editMsgOutput);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//case PHFSTRK_CAPTIME_SEND:
	//	this->m_pPhFastrak->_04setTimedSendData(this, &m_editMsgOutput, m_nDataSendDurationMs);
	//	this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//	this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	//	break;
	//default:
	//	;
	//}
}

void CDlgAcqPolhemusStd::OnBtnExit()
{

	this->timerSetEvent();
	if (this->m_pPhFastrak) {
		if (m_pPhFastrak->m_bCnxReady) {
			if (IDYES == AfxMessageBox(_T("Close the connection?"), MB_YESNO)) {
				if (!_07CloseDisconnect()) {
					CString s(_T("Close and disconnect failed"));
					TRACE(s);//	addMsg2output(s);
				}
			}
		}
	}
	this->acqSetSave();
	CDialog::OnOK();
}

void CDlgAcqPolhemusStd::PostNcDestroy()
{

	//this->KillTimer(PA_TIME);

	//if (this->m_pDlgDigitDataManagerSensor) {
	//	delete this->m_pDlgDigitDataManagerSensor;
	//	this->m_pDlgDigitDataManagerSensor = NULL;
	//}
	//if (this->m_pDlgDigitDataManagerTrack) {
	//	delete this->m_pDlgDigitDataManagerTrack;
	//	this->m_pDlgDigitDataManagerTrack = NULL;
	//}

	CDialog::PostNcDestroy();
}

void CDlgAcqPolhemusStd::OnBnClickedBtnAcqFiducialInput()
{
	if (m_pDigitDataxj) {
		m_pDigitDataxj->showDlgDataManagerFdc();
	}
	////CDlgDigitDataManager dm;
	//if (!this->m_pDlgDigitDataManagerFiducial) {
	//	this->m_pDlgDigitDataManagerFiducial = new CDlgDigitDataManager();
	//	this->m_pDlgDigitDataManagerFiducial->m_sWindowText = _T("Digital Fiducial Manager");
	//	this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_sListPtName = _T("Fiducial");
	//	this->m_pDlgDigitDataManagerFiducial->Create(IDD_DIGITDATA_POINTS_MANAGER);
	//	this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	//}
	//this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_pDlgDigitDataManager = m_pDlgDigitDataManagerFiducial;
	//this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitDataxj->m_nFiducialPt;//m_nSensorPt;
	//this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitDataxj->m_fiducialPts[0];//m_sensorPts[0];
	//this->m_pDlgDigitDataManagerFiducial->m_listDigitDataxj.upDateAllDigitPts();
	//this->m_pDlgDigitDataManagerFiducial->ShowWindow(SW_SHOW);

	/*
	if(this->m_pDigitDataxj){
		this->m_pDigitDataxj->showFiducialDataInfo();
		this->m_pDigitDataxj->showDigitData();
	}
	*/
}

void CDlgAcqPolhemusStd::OnBnClickedBtnAcqSaveConfiginfo()
{
	if (this->m_sFilePath.IsEmpty()) {
		this->OnBnClickedBtnAcqSaveasConfiginfo();
	} else {
		CFile file;
		CFileException fe;
		TRY{
			CFile f(m_sFilePath, CFile::modeCreate | CFile::modeWrite);
			CArchive ar(&f, CArchive::store);
			this->serializeConfigInfo(ar);
			ar.Flush();
			ar.Close();
			f.Close();
		}CATCH(CFileException, e) {
			::AfxMessageBox(_T("File could not be opened "));
			return;
		}
		END_CATCH
	}
}
void CDlgAcqPolhemusStd::OnBnClickedBtnAcqSaveasConfiginfo()
{

	TCHAR szFilter[] = _T("Guide Files(*.gci)|*.gci|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return; //Save as has been cancelled;

	CString path = FileDlg.GetPathName();

	CString tmp = path;
	tmp.MakeLower();
	if (-1 == tmp.Find(_T(".gci"))) {
		path += _T(".gci");//add extension;
	}

	CFile file;
	CFileException fe;
	TRY{
		CFile f(path, CFile::modeCreate | CFile::modeWrite);
		CArchive ar(&f, CArchive::store);
		this->serializeConfigInfo(ar);
		ar.Flush();
		ar.Close();
		f.Close();
	}CATCH(CFileException, e) {
		::AfxMessageBox(_T("File could not be opened "));
		return;
	}
	END_CATCH


}

void CDlgAcqPolhemusStd::OnBnClickedBtnAcqOpenConfiginfo()
{
	TCHAR szFilter[] = _T("Guide Files(*.gci)|*.gci|All Files(*.*)|*.*||");
	static int nIndex = 1;

	CFileDialog FileDlg(TRUE, NULL, NULL, OFN_ALLOWMULTISELECT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return;

	CString path = FileDlg.GetPathName();

	CFile file;
	CFileException fe;
	TRY{
		CFile f(path, CFile::modeRead);
		CArchive ar(&f, CArchive::load);
		this->serializeConfigInfo(ar);
		ar.Close();
		f.Close();
	}CATCH(CFileException, e) {
		::AfxMessageBox(_T("File could not be opened "));
		return;
	}
	END_CATCH



}


int CDlgAcqPolhemusStd::serializeConfigInfo(CArchive& ar)
{
	CString magic = _T("GUIDCONFIGDATA");
	DWORD version = 20060609;
	if (ar.IsStoring()) {
		ar << magic;
		ar << version;
		this->serialize20060606(ar);
	} else {
		ar >> magic;
		if (0 != magic.Compare(_T("GUIDCONFIGDATA"))) {
			::AfxMessageBox(_T("Wrong file format!"));
			return false;
		}
		ar >> version;
		switch (version) {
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

int CDlgAcqPolhemusStd::serialize20060606(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << this->m_sFilePath;
		if (this->m_pDigitDataxj) {
			bHasData = true;
			ar << bHasData;
			this->m_pDigitDataxj->_00serializeTransformParm(ar);
		} else {
			bHasData = false;
			ar << bHasData;
		}
	} else {
		ar >> this->m_sFilePath;
		ar >> bHasData;
		if ((bHasData) && (this->m_pDigitDataxj)) {
			this->m_pDigitDataxj->_00serializeTransformParm(ar);
		}
	}
	return true;
}

void CDlgAcqPolhemusStd::OnBnClickedBtnAcqSensorDataManager()
{
	if (m_pDigitDataxj) {
		m_pDigitDataxj->showDlgDataManagerSns();
	}
	////CDlgDigitDataManager dm;
	//if (!this->m_pDlgDigitDataManagerSensor) {
	//	this->m_pDlgDigitDataManagerSensor = new CDlgDigitDataManager();
	//	this->m_pDlgDigitDataManagerSensor->m_sWindowText = _T("Digital Sensor Manager");
	//	this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_sListPtName = _T("Sensor");
	//	this->m_pDlgDigitDataManagerSensor->Create(IDD_DIGITDATA_POINTS_MANAGER);
	//	this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	//}
	//this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_pDlgDigitDataManager = m_pDlgDigitDataManagerSensor;
	//this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitDataxj->m_nSensorPt;
	//this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitDataxj->m_sensorPts[0];
	//this->m_pDlgDigitDataManagerSensor->m_listDigitDataxj.upDateAllDigitPts();
	//this->m_pDlgDigitDataManagerSensor->ShowWindow(SW_SHOW);

}

void CDlgAcqPolhemusStd::OnBnClickedBtnAcqShapeDataManager()
{
	if (m_pDigitDataxj) {
		m_pDigitDataxj->showDlgDataManagerShp();
	}
	////CDlgDigitDataManager dm;
	//if (!this->m_pDlgDigitDataManagerShape) {
	//	this->m_pDlgDigitDataManagerShape = new CDlgDigitDataManager();
	//	this->m_pDlgDigitDataManagerShape->m_sWindowText = _T("Digital Shape Manager");
	//	this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.m_sListPtName = _T("Shape");
	//	this->m_pDlgDigitDataManagerShape->Create(IDD_DIGITDATA_POINTS_MANAGER);
	//	this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	//}

	//this->m_pDlgDigitDataManagerShape->SetIcon(::AfxGetApp()->LoadIcon(IDI_ICON_SENSOR_SHOW), true);
	//this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitDataxj->m_nShapePt;
	//this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitDataxj->m_shapePts[0];
	//this->m_pDlgDigitDataManagerShape->m_listDigitDataxj.upDateAllDigitPts();
	//this->m_pDlgDigitDataManagerShape->ShowWindow(SW_SHOW);
}

void CDlgAcqPolhemusStd::OnBnClickedBtnRest()
{
	if (this->m_pDigitDataxj) {
		this->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;
	}
	if (m_pPhFastrak) {
		m_pPhFastrak->stopAll();
	}
}

//void CDlgAcqPolhemusStd::OnBnClickedBtnDigitrackerSetting()
//{
//	//if (this->m_pPhFastrak) {
//	//	this->m_pPhFastrak->setupDigitracker();
//	//}
//}

void CDlgAcqPolhemusStd::OnBnClickedBtnOpenConnect()
{
	if (!_01OpenConnect()) {
		AfxMessageBox(_T("Initialize port failed!"));
	}
}


int CDlgAcqPolhemusStd::getSnsPosition(double* pdXyzOrn6)
{
	if (!pdXyzOrn6) return false;
	if (this->m_pDigitDataxj->m_nSensorPt < 0) {
		AfxMessageBox(_T("No digitized sensor!"));
		return false;
	};
	if (!m_pDigitDataxj->m_pDlgManagerSensor) return false;
	CDlgDigitDataManager* pDlgDm = (CDlgDigitDataManager*)m_pDigitDataxj->m_pDlgManagerSensor;
	if (!pDlgDm) return false;

	int nSelect = pDlgDm->m_listDigitDataxj.m_nSelectPt;
	if (nSelect >= m_pDigitDataxj->m_nSensorPt) nSelect = m_pDigitDataxj->m_nSensorPt - 1;
	if (nSelect < 0) nSelect = 0;

	pdXyzOrn6[0] = this->m_pDigitDataxj->m_sensorPts[nSelect].m_ptA.m_fLX;
	pdXyzOrn6[1] = this->m_pDigitDataxj->m_sensorPts[nSelect].m_ptA.m_fLY;
	pdXyzOrn6[2] = this->m_pDigitDataxj->m_sensorPts[nSelect].m_ptA.m_fLZ;

	pdXyzOrn6[3] = this->m_pDigitDataxj->m_sensorPts[nSelect].m_ptA.m_fRX;
	pdXyzOrn6[4] = this->m_pDigitDataxj->m_sensorPts[nSelect].m_ptA.m_fRY;
	pdXyzOrn6[5] = this->m_pDigitDataxj->m_sensorPts[nSelect].m_ptA.m_fRZ;

	return true;
}


void CDlgAcqPolhemusStd::OnCbnSelchangeCmbDataInputMode()
{
	int indx = m_cmbDataInputMode.GetCurSel();
	int nTotal = m_cmbDataInputMode.GetCount();
	if ((indx >= 0) && (indx < nTotal)) {
		m_nDataInputMode = indx;
		//m_pPhFastrak->m = indx;
	}

}


int CDlgAcqPolhemusStd::addMsg2output(CString& csMsg)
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


void CDlgAcqPolhemusStd::OnBnClickedBtnClean()
{
	m_editMsgOutput.SetWindowTextW(_T(""));
}


void CDlgAcqPolhemusStd::OnSize(UINT nType, int cx, int cy)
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


BOOL CDlgAcqPolhemusStd::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	switch (message) {
	case WM_PI_RAWDATA_READY: //following are Polhemus message
	{
		CString     msg;
		msg.Format(_T("WM_PI_RAWDATA_READY \r\n"));
		addMsg2output(msg);
		if (!m_pPhFastrak) return true;
		m_pPhFastrak->onRawDataReady(wParam, lParam);
 
		return true;
	}
	break;
	case WM_PI_DATA_STARTED:
	{
		CString     msg;
		msg.Format(_T("WM_PI_DATA_STARTED \r\n"));
		addMsg2output(msg);
 		if (!m_pPhFastrak) return true;
		m_pPhFastrak->onDataStarted(wParam, lParam);

		return true;
	}
	break;
	case WM_PI_DATA_STOPPED:
	{
		CString     msg;
		msg.Format(_T("WM_PI_DATA_STOPPED \r\n"));
		addMsg2output(msg);
 		if (!m_pPhFastrak) return true;
		m_pPhFastrak->onDataStopped(wParam, lParam);
		return true;
	}
	break;
	case WM_PI_RAWDATA_ERROR:
	{
		CString     msg;
		msg.Format(_T("WM_PI_RAWDATA_ERROR \r\n"));
		addMsg2output(msg);
 		if (!m_pPhFastrak) return true;
		m_pPhFastrak->onDataError(wParam, lParam);
		return true;
	}
	break;
	case WM_PI_RAWDATA_WARNING:
	{
		CString     msg;
		msg.Format(_T("WM_PI_RAWDATA_WARNING \r\n"));
		addMsg2output(msg);
 		if (!m_pPhFastrak) return true;
		m_pPhFastrak->onDataWarning(wParam, lParam);
	}
	break;
	case WM_TRACK_NATIVEDATA_READY:
	{
		CString     msg;
		msg.Format(_T("WM_TRACK_NATIVEDATA_READY \r\n"));
		addMsg2output(msg);
		return true;
	}
	break;
	case WM_PI_DATA_INFO:
	{
		CString     msg;
		msg.Format(_T("WM_TRACK_NATIVEDATA_READY \r\n"));
		addMsg2output(msg);
		return true;
	}
	break;
	case WM_TRACK_STYLUSPOX_SEND:  //for old version, should not happen!
	{
		//ASSERT(false);
		CString s(_T("SendData(?, should not happen!!!):\n"));
		addMsg2output(s);

		//if (m_pPhFastrak) {
		//	int nCr = m_pPhFastrak->sendNewPt((CLxyzRxyz*)wParam, (CPhRxxFloatSet*)lParam);
		//	if (1 == nCr) {
		//		int r = m_pPhFastrak->processNewPt();
		//		if (r == 1) {//has data;
		//			if (m_updtCbk) {
		//				m_updtCbk(m_pPhFastrak->m_fPoNew[0], m_pPhFastrak->m_fPoNew[1], m_pPhFastrak->m_fPoNew[2]);
		//				//TRACE(_T("IGT Trak Callbak \n"));
		//			}
		//		}
		//	}

		//}
		return true;
	}
	break;
	case WM_TRACK_UPDATE_INFOCTL:
	{
		CString     msg;
		msg.Format(_T("WM_TRACK_UPDATE_INFOCTL \r\n"));
		addMsg2output(msg);

		if (m_pPhFastrak) {
			m_pPhFastrak->addMsgCbGui();
		}
		UpdateData(false);
	}
	break;
	default:
		;
 	}



	return CDialog::OnWndMsg(message, wParam, lParam, pResult);
}


void CDlgAcqPolhemusStd::OnBnClickedBtnReadOne()
{
	m_nDataInputMode = PHFSTRK_CLICK_READ; //waiting for message to receive data;
	m_cmbDataInputMode.SetCurSel(m_nDataInputMode);
	this->UpdateData(false);

	if (!_01OpenConnect()) {
		AfxMessageBox(_T("Initialize port failed!"));
	}
	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}

	_05setClickReadData();	 //no window callback
 	m_pPhFastrak->readOnePnoBuf();
}

void CDlgAcqPolhemusStd::OnBnClickedBtnReadLast()
{
	m_nDataInputMode = PHFSTRK_CLICK_READ; //waiting for message to receive data;
	m_cmbDataInputMode.SetCurSel(m_nDataInputMode);

	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return;
	}
  	m_pPhFastrak->readOnePnoBuf();
}


int CDlgAcqPolhemusStd::setUpdateInputDataMode(int nStage)
{
	if (nStage < DIGIT_STAGE_PRE)  nStage = DIGIT_STAGE_PRE;
	if(nStage > DIGIT_STAGE_POST)  nStage = DIGIT_STAGE_POST;
	//check condition
	if ((!this->m_pDigitDataxj) || (!m_pPhFastrak)) {
		AfxMessageBox(_T("Please initialize device first!"));
		return false;
	}
		this->m_pDigitDataxj->m_nDigitStage = nStage;
		this->m_pPhFastrak->xCheckFiducialData4NewDigit();

	switch (m_nDataInputMode) {//waiting for message to receive data;
	case PHFSTRK_STYLUS_SEND:
		_02setStylusSendData();
 		break;
	case PHFSTRK_CONTINU_SEND:
		_03setContinueSendData();
 
		break;
	case PHFSTRK_CAPTIME_SEND:
		_04setTimedSendData();
 		break;
	case  PHFSTRK_CLICK_READ:
		_05setClickReadData();	 //no window callback
		break;
	default:
		;
	}
	m_cmbDataInputMode.SetCurSel(m_nDataInputMode);

	return true;
}


int CDlgAcqPolhemusStd::_01OpenConnect()
{
	if (!checkInitPh(true)) return false;

	ASSERT(m_pPhFastrak);
	if (this->m_pPhFastrak) {
		m_pPhFastrak->Connect();
		if (m_pPhFastrak->m_bCnxReady) {
			m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;//for display;
			m_pPhFastrak->m_pDigitDataxj = m_pDigitDataxj;
			return true;
		}
	}

	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	return false;
}

int CDlgAcqPolhemusStd::_02setStylusSendData()
{
	if (!checkInitPh(true)) return false;

	ASSERT(m_pPhFastrak);
  
	m_pPhFastrak->m_pDlgParent = this;
	m_pPhFastrak->m_pEdtOutput = &m_editMsgOutput;

	m_pPhFastrak->StopCapture();
	m_pPhFastrak->StopCont();
	m_pPhFastrak->stopSockExport();

	m_pPhFastrak->StartStyPno();

	return m_pPhFastrak->m_bCnxReady;
}

int CDlgAcqPolhemusStd::_05setClickReadData()
{
	if (!checkInitPh(true)) return false;
	ASSERT(m_pPhFastrak);
	//ASSERT(m_pPhFastrak->m_bCnxReady);
	m_pPhFastrak->StopCapture();
	m_pPhFastrak->StopCont();
	m_pPhFastrak->stopSockExport();
	m_pPhFastrak->StopStyPno();

	return m_pPhFastrak->m_bCnxReady;
}

int CDlgAcqPolhemusStd::_06setReadLastData()
{
	if (!checkInitPh(true)) return false;
	ASSERT(m_pPhFastrak);
	//ASSERT(m_pPhFastrak->m_bCnxReady);
	m_pPhFastrak->StopCapture();
	m_pPhFastrak->StopCont();
	m_pPhFastrak->stopSockExport();
	m_pPhFastrak->StopStyPno();

	return m_pPhFastrak->m_bCnxReady;
}

int CDlgAcqPolhemusStd::_03setContinueSendData()
{
	if (!checkInitPh(true)) return false;

	ASSERT(m_pPhFastrak);
	//ASSERT(m_pPhFastrak->m_bCnxReady);
	m_pPhFastrak->m_pDlgParent = this;
	m_pPhFastrak->m_pEdtOutput = &m_editMsgOutput;
 
	m_pPhFastrak->stopSockExport();
	m_pPhFastrak->StopStyPno();
	m_pPhFastrak->StopCapture();

	m_pPhFastrak->StartCont();

	return m_pPhFastrak->m_bCnxReady;
}

int CDlgAcqPolhemusStd::_04setTimedSendData()
{
	if (!checkInitPh(true)) return false;

	ASSERT(m_pPhFastrak);
	//ASSERT(m_pPhFastrak->m_bCnxReady);

	m_pPhFastrak->m_pDlgParent = this;
	m_pPhFastrak->m_pEdtOutput = &m_editMsgOutput;

	m_pPhFastrak->stopSockExport();
	m_pPhFastrak->StopStyPno();
	m_pPhFastrak->StopCont();

	m_pPhFastrak->StartCapture(m_nDataSendDurationMs);


	return true;
}

int CDlgAcqPolhemusStd::_07CloseDisconnect()
{
	if (this->m_pPhFastrak) {
		this->m_pPhFastrak->Disconnect();
 	}

	return true;
}

int CDlgAcqPolhemusStd::_08ResetOpenConnect()
{

	if (this->m_pPhFastrak) {
		this->m_pPhFastrak->resetTracker();
		m_pPhFastrak->Connect();
		if (m_pPhFastrak->m_bCnxReady) {
			if (this->m_pDigitDataxj) {
				m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;//for display;
			}
		}
	} else {
		if (checkInitPh(true)) {
			m_pPhFastrak->Connect();
			if (m_pPhFastrak->m_bCnxReady) {
				if (this->m_pDigitDataxj) {
					m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;//for display;
				}
			}
		}
	}
	if (this->m_pDigitDataxj) {
		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
	}
	return true;
}

//
//int CDlgAcqPolhemusStd::_03SerialPortSetting()
//{
// 
//	//if (this->m_pPhFastrak) {
//	//	//this->m_pPhFastrak->showDlgPhCntPro();
//	//} else {
//	//	if (this->m_pDigitDataxj) {
//	//	}
//	//	ASSERT(false);
//	//	::AfxMessageBox(_T("Polhemus controlling dill is NULL"));
//	//	return false;
//	//}
//
//	//if (this->m_pDigitDataxj) {
//	//	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_OPENPH;//for display;
//	//}
//
//	return true;
//}
//int CDlgAcqPolhemusStd::_04serialPortStopReading()
//{
//	if (this->m_pPhFastrak) {
//		this->m_pPhFastrak->Disconnect();
//	}
//
// 	return true;
//}


int CDlgAcqPolhemusStd::isReadyForRead(void)
{

	if (!this->m_pPhFastrak) return false;
	if (!m_pPhFastrak->m_bCnxReady) return false;

	//the following is for data sending;
	if (m_pPhFastrak->m_bCapture) return false;
	if (m_pPhFastrak->m_bCont) return false;
	if (m_pPhFastrak->m_bStyPno) return false;
	if (m_pPhFastrak->m_bSockExport)   return false;

	return false;
}

int CDlgAcqPolhemusStd::isReady4digit(void)
{

	if (!this->m_pPhFastrak) return false;
	if (!m_pPhFastrak->m_bCnxReady) return false;
	if (!m_pPhFastrak->m_bStyPno) return false;

	//the following is for data sending;
	if (m_pPhFastrak->m_bCapture) return false;
	if (m_pPhFastrak->m_bCont) return false;
	if (m_pPhFastrak->m_bSockExport)   return false;


	if (this->m_pDigitDataxj) {
		if (!m_pDigitDataxj->m_nFiducialPt < 5) return false;
	}
	return true;
}

//int CDlgAcqPolhemusStd::_09serialPortStartReading(int bStylusDrive)
//{
//
//		if (this->m_pPhFastrak) {
//			if (bStylusDrive) {
//				if (!m_pPhFastrak->set4StylusSend(m_pDlgAcqParent))return false;
//			} else {
//				if (!m_pPhFastrak->set4ClickRead())return false;
//			}
//		}
//
//		if (this->m_pDigitDataxj) {
//		m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_PRE;//for display;
//	}
//	return true;
//}


void CDlgAcqPolhemusStd::OnBnClickedBtnAcqTrackDataManager()
{
	if (m_pDigitDataxj) {
		m_pDigitDataxj->showDlgDataManagerTrk();
	}
	//if (!this->m_pDlgDigitDataManagerTrack) {
	//	this->m_pDlgDigitDataManagerTrack = new CDlgDigitDataManager();
	//	this->m_pDlgDigitDataManagerTrack->m_sWindowText = _T("Digital Track Manager");
	//	this->m_pDlgDigitDataManagerTrack->m_listDigitDataxj.m_sListPtName = _T("Track");
	//	this->m_pDlgDigitDataManagerTrack->Create(IDD_DIGITDATA_POINTS_MANAGER);
	//	this->m_pDlgDigitDataManagerTrack->m_listDigitDataxj.initListIcons(IDI_ICON_SENSOR_SHOW, IDI_ICON_SENSOR_HIDE);
	//}

	//this->m_pDlgDigitDataManagerTrack->SetIcon(::AfxGetApp()->LoadIcon(IDI_ICON_SENSOR_SHOW), true);
	//this->m_pDlgDigitDataManagerTrack->m_listDigitDataxj.m_pnTotalPts = &this->m_pDigitDataxj->m_nTrackPoints;
	//this->m_pDlgDigitDataManagerTrack->m_listDigitDataxj.m_pDigitPtxj = &this->m_pDigitDataxj->m_trackPts[0];
	//this->m_pDlgDigitDataManagerTrack->m_listDigitDataxj.upDateAllDigitPts();
	//this->m_pDlgDigitDataManagerTrack->ShowWindow(SW_SHOW);
}


void CDlgAcqPolhemusStd::OnEnChangeEditCapinputDuration()
{
	UpdateData();
}
