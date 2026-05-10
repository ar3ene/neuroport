
// MeAcqDlg.cpp : implementation file
//

#include "pch.h"
#include "framework.h"
#include "MeAcq.h"
#include "CDlgMeAcqxj.h" 
#include "afxdialogex.h"
#include "CDlgAboutAcq.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CDlgMeAcqxj::CDlgMeAcqxj(CWnd* pParent /*=nullptr*/)
	: CDlgMeAcq09File(pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDlgMeAcqxj::DoDataExchange(CDataExchange* pDX)
{
	CDlgMeAcq09File::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CDlgMeAcqxj, CDlgMeAcq09File)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_SETUP_ACQ, &CDlgMeAcqxj::OnBnClickedBtnSetupAcq)
	ON_BN_CLICKED(IDC_BTN_MEDATA_ACQ_MONIT, &CDlgMeAcqxj::OnClickedBtnMedataAcqMonit)
	ON_BN_CLICKED(IDC_BTN_MEDATA_ACQ_START, &CDlgMeAcqxj::OnBnClickedBtnMedataAcqRecord)
	ON_BN_CLICKED(IDC_BTN_MEDATA_ACQ_STOP, &CDlgMeAcqxj::OnClickedBtnMedataAcqStop)
	ON_WM_TIMER()
	ON_WM_INITMENU()
	ON_WM_DESTROY()
	ON_WM_CLOSE()

END_MESSAGE_MAP()


// CDlgMeAcqxj message handlers

BOOL CDlgMeAcqxj::OnInitDialog()
{
	CDlgMeAcq09File::OnInitDialog();
	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	ShowWindow(SW_MAXIMIZE);

	m_staticFlag.m_pnAcqStage = &m_staticAcqView.m_nAcqStage;
	m_staticFlag.setTimer();

	CAcqDriver::s_pDlgManager = this;//	g_pDlgManager = this;
	CAcqDriver::s_pViewManager = &m_staticAcqView;

	m_staticAcqView.manageAcqInitInfo(false);
	m_staticAcqView.checkinitMegDataParam();
	m_staticAcqView.checkInitDraw();

	m_staticAcqView.m_nAcqStage = ACT_STATE_Ready;
	_data2dlg();
	updateCombox4show();
	UpdateData(false);

	//autoDetectHdwr();//m_staticAcqView.
	return TRUE;  // return TRUE  unless you set the focus to a control

	// Add "About..." menu item to system menu.

	//// IDM_ABOUTBOX must be in the system command range.
	//ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	//ASSERT(IDM_ABOUTBOX < 0xF000);

	//CMenu* pSysMenu = GetSystemMenu(FALSE);
	//if (pSysMenu != nullptr)
	//{
	//	BOOL bNameValid;
	//	CString strAboutMenu;
	//	bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
	//	ASSERT(bNameValid);
	//	if (!strAboutMenu.IsEmpty())
	//	{
	//		pSysMenu->AppendMenu(MF_SEPARATOR);
	//		pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
	//	}
	//}

}

void CDlgMeAcqxj::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CDlgAboutAcq dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDlgMeAcqxj::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDlgMeAcq09File::OnPaint();
	}
}

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDlgMeAcqxj::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CDlgMeAcqxj::OnDestroy()
{

	m_staticAcqView.manageAcqInitInfo(true);

	CDlgMeAcq09File::OnDestroy();
	//delete this;
}



void CDlgMeAcqxj::OnBnClickedBtnMedataAcqRecord()
{
	//check configuration file and hardware;
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}

	if (!m_staticAcqView.m_pHdwrConfigUser) {
		AfxMessageBox(_T("Please select Menu->Devices first!?"));
		return;
	}
	if ((ACQ_DRIVER_INVALIDE >= m_staticAcqView.m_pHdwrConfigUser->m_nDriverType)
		|| (ACQ_DRIVER_NOT_IMPLEMENT <= m_staticAcqView.m_pHdwrConfigUser->m_nDriverType)) {
		AfxMessageBox(_T("Please select Menu->Devices first!?!?"));
		return;
	}

	if (ACT_STATE_FOUNDHDWAR_OK > m_staticAcqView.m_nAcqStage) {
		AfxMessageBox(_T("Please select Menu->Devices to find and verify hardware first!?"));
		return;
	}

	//stop all activity if there are any;
	m_staticAcqView.stopAcq();
	Sleep(ACQ_STOP_SLEEP_TIME);

	//check;
	if (ACT_STATE_FIND_HDWAR == m_staticAcqView.m_nAcqStage) {
		if (IDYES == AfxMessageBox(_T("Stop searching hardware (device)?!"), MB_YESNO)) {
			return;
		}
	}
	if ((ACT_STATE_MONIT == m_staticAcqView.m_nAcqStage)
		|| (ACT_STATE_RECORD == m_staticAcqView.m_nAcqStage)) {
		if (IDYES == AfxMessageBox(_T("Stop acquisition?!"), MB_YESNO)) {
			//KillTimer(m_uAcqTime);
		} else {
			return;
		}
	}
	ASSERT(m_staticAcqView.m_pMegData);

	//alway setup a new monitor and record trials;

	if (!m_staticAcqView.checkInitAcgSns()) {
		AfxMessageBox(_T("Creating sensor geometry error!?"));
		return;
	}
	if (!m_staticAcqView.checkInitDataTmp4Acq(true)) {
		AfxMessageBox(_T("Allocating MEG/EEG data error!?"));
		return;
	}

	ASSERT(m_staticAcqView.m_pTrialAcq);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalChannel() >= 1);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalSample() >= 1);
	m_staticAcqView.m_pTrialAcq->reset4Acq();

	m_staticAcqView.checkInitDraw(); ASSERT(m_staticAcqView.m_pAcqDraw);
	m_staticAcqView.m_pAcqDraw->m_bFirstDrawAll = true;
	m_staticAcqView.m_pAcqDraw->acqReady4draw();

	OnCbnSelchangeCmbMegShowType();
	OnCbnSelchangeCmbMegShowSubtype();
	_cleanAcqTime();

	if (!m_staticAcqView.startAcqRecord()) {
		AfxMessageBox(_T("Start Acq Recording failed!"));
		return;
	}


	m_staticAcqView.Invalidate(true);
	KillTimer(m_uAcqTime);
	m_uAcqTime = this->SetTimer(ACT_TIME_RECORD, m_nActTimeIntvl, NULL);
	m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD;

	////setup record trials;
	//if (!m_staticAcqView.checkInitDataTmp4Acq(true)) {
	//	AfxMessageBox(_T("Allocating MEG/EEG data error!?"));
	//	return;
	//}
	//CMeAcqTrialxj* pTrl  = m_staticAcqView.m_pMegData->getTrialRecord();
	//ASSERT(pTrl);
	//ASSERT(pTrl->getTotalChannel() == m_staticAcqView.m_pTrialAcq->getTotalChannel());
	//ASSERT(pTrl->getTotalSample() == m_staticAcqView.m_pTrialAcq->getTotalSample());

}

void CDlgMeAcqxj::OnClickedBtnMedataAcqMonit()
{
	//check configuration file and hardware;
	if (!m_staticAcqView.m_pFaceMeAcqxj) {
		AfxMessageBox(_T("Please initialize Acquisition face first!?"));
		return;
	}

	if (!m_staticAcqView.m_pHdwrConfigUser) {
		AfxMessageBox(_T("Please select Menu->Devices first!?"));
		return;
	}
	if ((ACQ_DRIVER_INVALIDE >= m_staticAcqView.m_pHdwrConfigUser->m_nDriverType)
		|| (ACQ_DRIVER_NOT_IMPLEMENT <= m_staticAcqView.m_pHdwrConfigUser->m_nDriverType)) {
		AfxMessageBox(_T("Please select Menu->Devices first!?!?"));
		return;
	}

	if (ACT_STATE_FOUNDHDWAR_OK > m_staticAcqView.m_nAcqStage) {
		AfxMessageBox(_T("Please select Menu->Devices to find and verify hardware first!?"));
		return;
	}

	//ongoing
	if (ACT_STATE_FIND_HDWAR == m_staticAcqView.m_nAcqStage) {
		if (IDYES == AfxMessageBox(_T("Stop searching hardware (device)?!"), MB_YESNO)) {
			return;
		}
	}
	if ((ACT_STATE_MONIT == m_staticAcqView.m_nAcqStage)
		|| (ACT_STATE_RECORD == m_staticAcqView.m_nAcqStage)) {
		if (IDYES == AfxMessageBox(_T("Stop acquisition?!"), MB_YESNO)) {
			KillTimer(m_uAcqTime);
		} else {
			return;
		}
	}
	ASSERT(m_staticAcqView.m_pMegData);

	//alway check and setup a new monitor trial;
	if (!m_staticAcqView.checkInitAcgSns()) {
		AfxMessageBox(_T("Creating sensor geometry error!?"));
		return;
	}
	if (!m_staticAcqView.checkInitDataTmp4Acq(false)) {
		AfxMessageBox(_T("Allocating MEG/EEG data error!?"));
		return;
	}

	ASSERT(m_staticAcqView.m_pTrialAcq);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalChannel() >= 1);
	ASSERT(m_staticAcqView.m_pTrialAcq->getTotalSample() >= 1);
	m_staticAcqView.m_pTrialAcq->reset4Acq();

	m_staticAcqView.checkInitDraw(); ASSERT(m_staticAcqView.m_pAcqDraw);
	m_staticAcqView.m_pAcqDraw->m_bFirstDrawAll = true;
	m_staticAcqView.m_pAcqDraw->acqReady4draw();

	OnCbnSelchangeCmbMegShowType();
	OnCbnSelchangeCmbMegShowSubtype();
	_cleanAcqTime();


	if (!m_staticAcqView.startAcqMonit()) {
		AfxMessageBox(_T("Start data acquisiton failed!"));
		return;
	}

	acqManageGui(true);
	KillTimer(m_uAcqTime);
	m_uAcqTime = this->SetTimer(ACT_TIME_MONIT, m_nActTimeIntvl, NULL);
	m_staticAcqView.m_nAcqStage = ACT_STATE_MONIT;


	//g_pDlgManager = this;
	//g_pViewManager = &m_staticAcqView;
	//m_bFirstFilter = true;

}

void CDlgMeAcqxj::OnClickedBtnMedataAcqStop()
{

	if (!m_staticAcqView.stopAcq()) {
		AfxMessageBox(_T("Start data acquisiton failed!"));
	}

	if (ACT_STATE_MONIT == m_staticAcqView.m_nAcqStage) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_MONIT_STOP;
	} else if (ACT_STATE_RECORD == m_staticAcqView.m_nAcqStage) {
		m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD_STOP;
	}

	m_staticAcqView.Invalidate(true);

}


void CDlgMeAcqxj::OnSize(UINT nType, int cx, int cy)
{
	CDlgMeAcq09File::OnSize(nType, cx, cy);

	if (m_staticAcqView.m_hWnd) {

		WINDOWPLACEMENT wp;
		m_staticAcqView.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		m_staticAcqView.SetWindowPlacement(&wp);

		//
		this->m_staticAcqView._cleanMemoDraw();
		CRect r;
		this->m_staticAcqView.GetClientRect(r);
		CDC* pDC = this->m_staticAcqView.GetDC();
		if ((pDC) && (!r.IsRectEmpty())) {
			if (this->m_staticAcqView.m_pAcqDraw) {
				this->m_staticAcqView.m_pAcqDraw->autoFitView(r, m_staticAcqView.m_pMegData, false, true);//only base Y;
				this->m_staticAcqView.m_pAcqDraw->setChannelNameOffSet(pDC, r);
				this->m_staticAcqView.m_pAcqDraw->setDataValueLength(pDC, r);
				m_staticAcqView.m_pAcqDraw->acqResetDrawPts(0, true, r);
			}
			this->m_staticAcqView.ReleaseDC(pDC);
		}
		if (m_staticAcqView.m_pAcqDraw) {
			m_staticAcqView.m_pAcqDraw->m_bFirstDrawAll = true;
		}

		this->m_staticAcqView.Invalidate(true);
	}
}


void CDlgMeAcqxj::OnBnClickedBtnSetupAcq()
{
	if (m_staticAcqView.setupAcq()) {
		ASSERT(m_staticAcqView.m_pMegData);// m_staticAcqView.checkInitMegDataset();
		ASSERT(m_staticAcqView.m_pTrialAcq);// m_staticAcqView.checkInitMegDataset();
		ASSERT(m_staticAcqView.m_pTrialAcq->getTotalChannel() >= 1);
		ASSERT(m_staticAcqView.m_pTrialAcq->getTotalSample() >= 1);
		OnCbnSelchangeCmbMegShowType();
		OnCbnSelchangeCmbMegShowSubtype();
		m_staticAcqView.Invalidate(true);
	} else {
		AfxMessageBox(_T("Setup Acquisition parameter failed !?"));
	}

}


BOOL CDlgMeAcqxj::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	switch (message) {
	case WMU_MEACQ_INIT:
	{
		m_staticAcqView.m_nAcqStage = ACT_STATE_Ready;
		return true;
	}
	break;
	case WMU_MEACQ_FIND_HDWR:
		SetWindowText(getDlgTitleBasic() + " sucessful! ||...");
		m_staticAcqView.m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
		break;

	case  	WMU_MEACQ_START:
		acqManageGui(true);
		break;
	case  WMU_MEACQ_MONIT_BEGIN:
		//provide information
		if (!m_pAcqTimeDhms) {
			m_pAcqTimeDhms = new CAcqTimeDhms();
			if (!m_pAcqTimeDhms) {
				addInfo2DlgTitle(_T("Acq Data-draw error?!"));
				return true;
			}
		}
		m_pAcqTimeDhms->cStart();
		addInfo2DlgTitle(m_pAcqTimeDhms->cMonitTime());// CString s = m_sDlgAcqTitalInfo + ;SetWindowText(s);
		break;
	case WMU_MEACQ_MONIT_NEWDATA: //new data;
	{
		m_staticAcqView.m_nAcqStage = ACT_STATE_MONIT;
		return true;
	}
	case WMU_MEACQ_MONIT_END:
	{
		KillTimer(ACT_TIME_MONIT);
		KillTimer(m_uAcqTime);

		addInfo2DlgTitle(m_pAcqTimeDhms->cMonitTime() + _T(" Monit Stop"));//s = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->cMonitTime() + _T(" Monit Stop");SetWindowText(s);

		m_staticAcqView.m_nAcqStage = ACT_STATE_MONIT_STOP;
		return true;
	}
	break;
	case WMU_MEACQ_RECORD_BEGIN:
		m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD;
		return true;
		break;
	case WMU_MEACQ_RECORD_NEWDATA:
	{

		m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD;
		return true;
		//	//provide information
		//CMeAcqDataxj* pDataset = m_staticAcqView.m_pMegData;
		//		ASSERT(pDataset);
		//CString s;
		//if (pDataset->m_nTotalTrial > 1) {
		//	s.Format(_T("Recording Trials: %d->%d"), pDataset->m_nTotalTrial, pDataset->m_nCurntTrial);
		//	} else {
		//	CMeAcqTrialxj* pTrl = pDataset->getTrialRecordOpened(-1);
		//	ASSERT(pTrl);
		//	s.Format(_T("Recording Trial Sample:%I64d->%I64d"), pTrl->getTotalSample(), pTrl->m_nRecordPt);
		//}
		//addInfo2DlgTitle(s); 
	}
	break;

	case WMU_MEACQ_RECORD_END:
	{
		KillTimer(m_uAcqTime);
		KillTimer(ACT_TIME_RECORD);
		addInfo2DlgTitle(_T(" Record Completed*"));//s = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->cMonitTime() + _T(" Monit Stop");SetWindowText(s);

		m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD_FINISH_OK;
		return true;
	}
	break;
	case  WMU_MEACQ_STOP:
		acqManageGui(false);
		break;
	case WMU_IMPEDANCE_MEA_START:
	{
		m_pChnl4Impdnc = (CMeAcgChannelxj*)wParam;
		CDialog* pDlgDevice = (CDialog*)lParam;
		assert(m_pChnl4Impdnc);
		if (m_pChnl4Impdnc) {
			m_staticAcqView.m_faceAcqShow.showDlgImpedanceTopograph(m_staticAcqView.m_pMegData, m_staticAcqView.m_pTrialAcq, pDlgDevice, &m_staticAcqView);
		}
		m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD;
	}
	break;
	case WMU_IMPEDANCE_MEA_STOP:
	{
		if (m_pChnl4Impdnc) {
			//m_staticAcqView.m_eegImpedance.impedanceC(m_pChnl4Impdnc);
			m_pChnl4Impdnc = NULL; //remove from references;

		}
		m_staticAcqView.m_nAcqStage = ACT_STATE_RECORD_STOP;
	}
	break;
	default:
		;

	}
	return CDlgMeAcq09File::OnWndMsg(message, wParam, lParam, pResult);

	//CString s(_T("End"));
	//switch (m_staticAcqView.m_nAcqStage) {
	//	case ACT_STATE_RECORD:
	//		addInfo2DlgTitle(m_pAcqTimeDhms->cMonitTime() + _T(" Record Stop"));//s = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->cMonitTime() + _T(" Monit Stop");SetWindowText(s);
	//		break;
	//	default:
	//		;
	//}
	//CMeAcqTrialxj* pMTC = (CMeAcqTrialxj*)wParam;
	//__int64 nAcqPt = (__int64)lParam;
	//CMeAcqDataxj* pMegData = m_staticAcqView.m_pMegData;
	//CAcqDrawxj* pAcqDraw = m_staticAcqView.m_pAcqDraw;
	//if ((!pMegData) || (!pAcqDraw) || (!pMTC) || (nAcqPt < 0)) {
	//	CString s = m_sDlgAcqTitalInfo + _T("Acq Data-draw error?!");
	//	SetWindowText(s);
	//	return true;
	//} else {
	//	double dSr = pMegData->getSampleRate();//to avoid problem in re-sampling;
	//	double dPreTrgMs = pMegData->getPreTrigMsc();
	//	__int64 nSmp = pMegData->getTotalSample();

	//	__int64 nDrwSmpMax = (nAcqPt - pAcqDraw->m_nDrwBgnSmpXTime); //anticipated last points;
	//	if (nDrwSmpMax >= pAcqDraw->m_nDrwAbl2ViewSiz) {
	//		pAcqDraw->m_nDrwBgnSmpXTime = nAcqPt;
	//	}

	//	//provide information
	//	CString ss;
	//	ss.Format(_T(":Recording:: %I64d->%I64d"), nAcqPt, nSmp);
	//	addInfo2DlgTitle(ss);//CString s = m_sDlgAcqTitalInfo + ss;SetWindowText(s);
	//	
	//		pMegData->m_bDataModify4Redraw = true;
	//	this->m_staticAcqView.Invalidate(false);


	//}

	/*
	CMeAcqDataxj* pMegData = m_staticAcqView.m_pMegData;
	CAcqDrawxj* pAcqDraw = m_staticAcqView.m_pAcqDraw;
	if ((!pMegData) || (!pAcqDraw)  || (nAcqPt < 0)) {
	CString s = m_sDlgAcqTitalInfo + _T("Acq Data-draw error?!");
	SetWindowText(s);
	return true;
	} else {
	double dSr = pMegData->getSampleRate();//to avoid problem in re-sampling;
	double dPreTrgMs = pMegData->getPreTrigMsc();
	__int64 nSmp = pMegData->getTotalSample();

	__int64 nDrwSmpMax = (nAcqPt - pAcqDraw->m_nDrwBgnSmpXTime); //anticipated last points;
	if (nDrwSmpMax >= pAcqDraw->m_nDrwAbl2ViewSiz) {
	pAcqDraw->m_nDrwBgnSmpXTime = nAcqPt;
	}

	//provide information
	CString ss;
	if (m_pAcqTimeDhms) {
	ss = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->monitTime();
	} else {
	m_pAcqTimeDhms = new CAcqTimeDhms();
	m_pAcqTimeDhms->start();
	ss = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->monitTime();
	}

	CString s = m_sDlgAcqTitalInfo + ss;
	SetWindowText(s);

	pMegData->m_bDataModify4Redraw = true;
	//this->m_staticAcqView.Invalidate(false);

	return true;

	tm *b=NULL, *c=NULL;
	b = (tm *)wParam;
	c = (tm*)lParam;
	if ((b) && (c)) {
	ss.Format(_T("Monit time: %d:%d:%d:%d"),
	c->tm_mday - c->tm_mday, c->tm_hour - b->tm_hour, c->tm_min - b->tm_min, c->tm_sec - b->tm_sec);
	} else {
	ss = _T("Post time error?!");
	}



	}

	*/

}


void CDlgMeAcqxj::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
	case ACT_TIME_MONIT:
	{
		//if (g_pDlgManager) TRACE("dlg manager ok \n");

		CMeAcqTrialxj* pTrialAcq = m_staticAcqView.m_pTrialAcq;
		CMeAcqDataxj* pMegData = m_staticAcqView.m_pMegData;
		CAcqDrawxj* pAcqDraw = m_staticAcqView.m_pAcqDraw;
		//CFaceAcqDataPrcsxj* pFap = &m_staticAcqView.m_faceAcqDataPrcs; ASSERT(pFap);

		if ((!pMegData) || (!pTrialAcq) || (!pAcqDraw)) { // || (nAcqPt < 0))

			addInfo2DlgTitle(_T("Acq Data-draw error?!"));// CString s = m_sDlgAcqTitalInfo + _T("Acq Data-draw error?!");SetWindowText(s);
			return;
		} else {
			//check process;
			//since multi-thread, keep the data pointer and then process
			const __int64 nSz = pTrialAcq->getTotalSample();
			const __int64 nInput = pTrialAcq->m_nAcqInputPt;
			const __int64 nPrcs = pTrialAcq->m_nAcqPrcsPt;	 //move one step + 1
			const __int64 nDraw = pTrialAcq->m_nAcqDrawPt;
			if (nPrcs >= nInput) { //turn around?
				if (pTrialAcq->m_uAcqRepeat <= 0) return;   //no turn-around, no data;
				if (pTrialAcq->m_uAcqRepeat <= m_uAcqRepeat4Manage) return; // no turn around;
			}

			//pFap->filterOffsetTrlMonit(pTrialAcq, nSz, NULL, nPrcs, nInput);

			//set input to recordings for drawing;
			pTrialAcq->m_nAcqPrcsPt = nInput;


			//check and draw;
			__int64 nNewDrawX = nPrcs - nDraw;  //(pTrialAcq->m_nAcqPrcsPt - pTrialAcq->m_nAcqDrawPt)*pAcqDraw->m_fTimeScaleX;
			if (_abs64(nNewDrawX) >= 3) {
				//TRACE(_T("Monit:%I64d -> Record:%I64d Draw:%I64d \n"), pTrialAcq->m_uAcqRepeat, pTrialAcq->m_nAcqPrcsPt, pTrialAcq->m_nAcqDrawPt);
				this->m_staticAcqView.Invalidate(false);
			} else {
				//TRACE(_T("Time Rpt:%I64d, Draw:%I64d -> Record:%I64d X:%I64d \n"), pTrialAcq->m_uAcqRepeat,  pTrialAcq->m_nAcqDrawPt,pTrialAcq->m_nAcqPrcsPt, nNewDrawX);
			}
			if (pTrialAcq->m_uAcqRepeat >= ACQ_REPEAT_MAX) {
				m_staticAcqView.stopAcq();
				AfxMessageBox(_T("Reach the maximum of data acquisiton repeatition!!!"));
			} else {
				m_uAcqRepeat4Manage = pTrialAcq->m_uAcqRepeat;
			}

			if (m_pAcqTimeDhms) {
				addInfo2DlgTitle(m_pAcqTimeDhms->cMonitTime());// CString s = m_sDlgAcqTitalInfo + ;SetWindowText(s);
			}
			return;

		}
	}
	break;
	case ACT_TIME_RECORD:
	{

		//check;
		CMeAcqTrialxj* pTrialAcq = m_staticAcqView.m_pTrialAcq;
		CMeAcqDataxj* pMegData = m_staticAcqView.m_pMegData;
		CAcqDrawxj* pAcqDraw = m_staticAcqView.m_pAcqDraw;
		//CFaceAcqDataPrcsxj* pFap = &m_staticAcqView.m_faceAcqDataPrcs; ASSERT(pFap);

		if ((!pMegData) || (!pTrialAcq) || (!pAcqDraw)) { // || (nAcqPt < 0))

			addInfo2DlgTitle(_T("Recording error : Trial or drawer == NULL ?!"));// CString s = m_sDlgAcqTitalInfo + _T("Acq Data-draw error?!");SetWindowText(s);
			return;
		} else {
			//since multi-thread, keep the data pointer and then process
			const __int64 nSz = pTrialAcq->getTotalSample();
			const __int64 nInput = pTrialAcq->m_nAcqInputPt;
			const __int64 nPrcs = pTrialAcq->m_nAcqPrcsPt;	 //move one step  + 1
			const __int64 nDraw = pTrialAcq->m_nAcqDrawPt;
			//m_staticAcqView.scanTrig();
			if (nPrcs >= nInput) { //turn around?
				if ((pTrialAcq->m_uAcqRepeat <= 0) || //return;   //no turn-around, no data;
					(pTrialAcq->m_uAcqRepeat <= m_uAcqRepeat4Manage)) {
					//TRACE("No new acq data ...\n ");
					return; // no turn around;
				}
			}

			//1.record and save data;
			int r = pMegData->checkSetMonit2Record(pTrialAcq, nSz, nPrcs, nInput);

			//2.  process;
			//pFap->filterOffsetTrlMonit(pTrialAcq, nSz, NULL, nPrcs, nInput);

			//set input to recordings for drawing;
			pTrialAcq->m_nAcqPrcsPt = nInput;

			//check and draw;
			__int64 nNewDrawX = nPrcs - nDraw;  //(pTrialAcq->m_nAcqPrcsPt - pTrialAcq->m_nAcqDrawPt)*pAcqDraw->m_fTimeScaleX;
			if (_abs64(nNewDrawX) >= 3) {
				//TRACE(_T("Monit:%I64d -> Record:%I64d Draw:%I64d \n"), pTrialAcq->m_uAcqRepeat, pTrialAcq->m_nAcqPrcsPt, pTrialAcq->m_nAcqDrawPt);
				this->m_staticAcqView.Invalidate(false);
			} else {
				//TRACE(_T("Time Rpt:%I64d, Draw:%I64d -> Record:%I64d X:%I64d \n"), pTrialAcq->m_uAcqRepeat,  pTrialAcq->m_nAcqDrawPt,pTrialAcq->m_nAcqPrcsPt, nNewDrawX);
			}

			if (pTrialAcq->m_uAcqRepeat >= ACQ_REPEAT_MAX) {
				m_staticAcqView.stopAcq();
				AfxMessageBox(_T("Reach the maximum of data acquisiton repeatition!!!"));
			} else {
				m_uAcqRepeat4Manage = pTrialAcq->m_uAcqRepeat;
			}
			CString s;
			if (pMegData->m_nTotalTrial > 1) {
				s.Format(_T("Recording Trials: %d->%d"), pMegData->m_nTotalTrial, pMegData->m_nCurntTrial);
			} else {
				CMeAcqTrialxj* pTrl = pMegData->getTrialRecordOpened(-1);
				if (pTrl) {
					s.Format(_T("Recording Trial Sample:%I64d->%I64d"), pTrl->getTotalSample(), pTrl->m_nRecordPt);
				} else {
					s.Format(_T("No Trial Opened!"));
				}
			}
			addInfo2DlgTitle(s);

			//check if recording is done;
			if (r >= ADSTAGE_COMPETE) {
				m_staticAcqView.stopAcq();
				Sleep(200);
				m_staticAcqView.storeAcq();
				this->PostMessageW(WMU_MEACQ_RECORD_END, NULL, NULL);
				m_staticAcqView.Invalidate();
			}

			return;
		}
	}
	break;

	}

	CDlgMeAcq09File::OnTimer(nIDEvent);

	/*

	double dSr = pMegData->getSampleRate();//to avoid problem in re-sampling;
	double dPreTrgMs = pMegData->getPreTrigMsc();
	__int64 nSmp = pMegData->getTotalSample();

	__int64 nDrwSmpMax = (nAcqPt - pAcqDraw->m_nDrwBgnSmpXTime); //anticipated last points;
	if (nDrwSmpMax >= pAcqDraw->m_nDrwAbl2ViewSiz) {
	pAcqDraw->m_nDrwBgnSmpXTime = nAcqPt;
	}


	pMegData->m_bDataModify4Redraw = true;
	__int64 m_nAcqPrcsPt; //data acqusition points ( should > 0, < maximum)
	__int64 m_nAcqDrawPt; //data acqusition points ( should > 0, < maximum)
	__int64 m_uAcqRepeat;



	//provide information
	CString ss;
	if (m_pAcqTimeDhms) {
	ss = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->monitTime();
	} else {
	m_pAcqTimeDhms = new CAcqTimeDhms();
	m_pAcqTimeDhms->start();
	ss = m_sDlgAcqTitalInfo + m_pAcqTimeDhms->monitTime();
	}

	CString s = m_sDlgAcqTitalInfo + ss;
	SetWindowText(s);

	*/

	/*
	//if (nPrcs >= nInput) { //turn around?
	//	//finish first round;
	//	if (pFap->filterOffsetTrl(pTrialAcq, nSz, NULL, nPrcs, nSz - 1, m_bFirstFilter)) {
	//		m_bFirstFilter = false;
	//	}
	//	//second round;
	//	if (pFap->filterOffsetTrl(pTrialAcq, nSz, NULL, 0, nInput, m_bFirstFilter)) {
	//		m_bFirstFilter = false;
	//	}
	//	TRACE("Recording turn around :%I64d -> %I64d ?! \n", nPrcs, nInput);
	//} else {
	//	//m_staticAcqView.scanTrig();


	//	if (pFap->filterOffsetTrl(pTrialAcq, nSz, NULL, nPrcs, nInput, m_bFirstFilter)) {
	//		m_bFirstFilter = false;
	//	}
	//	//pFap->montageTrl(pTrialAcq, pTrialAcq->m_nAcqPrcsPt, pTrialAcq->m_nAcqInputPt, false);
	//}

	*/
}


void CDlgMeAcqxj::OnInitMenu(CMenu* pMenu)
{
	CDlgMeAcq09File::OnInitMenu(pMenu);

	if (!pMenu) return;

	//view menu;
	if (m_staticAcqView.m_pHdwrConfigUser) {
		pMenu->CheckMenuItem(ID_VIRTUALSYSTEM_OPM21CMEGSYSTEM, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
		pMenu->CheckMenuItem(ID_VIRTUALSYSTEM_WIRELESS21CEEGSYSTEM, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
		pMenu->CheckMenuItem(ID_OPENBCI_CYTON, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
		pMenu->CheckMenuItem(ID_OPENBCI_DAISY, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
		pMenu->CheckMenuItem(ID_OPENBCI_CYTON8WEEGSYSTEM, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
		pMenu->CheckMenuItem(ID_OPENBCI_DAISY16WEEGSYSTEM, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);
		pMenu->CheckMenuItem(ID_QUSPIN_QZFMSENSORARRAY, MF_UNCHECKED | MF_ENABLED | MF_BYCOMMAND);

		switch (m_staticAcqView.m_pHdwrConfigUser->m_nDeviceType) {
		case HDWR_VIRT_MEG19S2R:
			pMenu->CheckMenuItem(ID_VIRTUALSYSTEM_OPM21CMEGSYSTEM, MF_CHECKED | MF_BYCOMMAND);
			break;
		case HDWR_VIRT_EEG19C2R:
			pMenu->CheckMenuItem(ID_VIRTUALSYSTEM_WIRELESS21CEEGSYSTEM, MF_CHECKED | MF_BYCOMMAND);
			break;
		case HDWR_COM_OPENBCI_CYTON:
			pMenu->CheckMenuItem(ID_OPENBCI_CYTON, MF_CHECKED | MF_BYCOMMAND);
			break;
		case HDWR_COM_OPENBCI_DAISY:
			pMenu->CheckMenuItem(ID_OPENBCI_DAISY, MF_CHECKED | MF_BYCOMMAND);
			break;
		case HDWR_WIFI_OPENBCI_CYTON:
			pMenu->CheckMenuItem(ID_OPENBCI_CYTON8WEEGSYSTEM, MF_CHECKED | MF_BYCOMMAND);
			break;
		case HDWR_WIFI_OPENBCI_DAISY:
			pMenu->CheckMenuItem(ID_OPENBCI_DAISY16WEEGSYSTEM, MF_CHECKED | MF_BYCOMMAND);
			break;
		case HDWR_COM_QUSPIN_MAGSNS:
			pMenu->CheckMenuItem(ID_QUSPIN_QZFMSENSORARRAY, MF_CHECKED | MF_BYCOMMAND);
			break;
		default:
			;

		}
	}


	//if (m_staticAcqView.m_pFaceserialPort) {
	//	CMenu* pMc = pMenu->GetSubMenu(1);
	//	if (pMc) {
	//		int i, nCou = pMenu->GetMenuItemCount();
	//		UINT uID;
	//		CString ss;
	//		for (i = 0; i < nCou; i++) {
	//			uID = pMc->GetMenuItemID(i);
	//			if (uID == 0) // separator
	//			{
	//				TRACE(_T("----------------------\n"));
	//				continue;
	//			}
	//			pMenu->GetMenuString(i, ss, MF_BYPOSITION);
	//			if (uID == (UINT)-1) {
	//				TRACE(_T("Popup '%s' "), ss);
	//				ss += _T("-Modified");
	// 
	//				pMenu->ModifyMenu(i, MF_BYPOSITION | MF_CHANGE, 0, ss);
	//				TRACE(_T("modified to '%s' "), ss);
	//			} else {
	//				TRACE(_T("Item  '%s', ID=%d "), ss, uID);
 //				}

}



void CDlgMeAcqxj::OnClose()
{
	// TODO: Add your message handler code here and/or call default

	CDlgMeAcq09File::OnClose();
}

