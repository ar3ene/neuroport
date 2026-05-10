// CDlgMeAcq.cpp : implementation file
//

#include "pch.h"
#include "MeAcq.h"
#include "CDlgMeAcq.h"
#include "afxdialogex.h"
#include "CDlgAboutAcq.h"

CWinThread* g_pWnThAutoFindHdwr = NULL;
CDlgMeAcq* g_DlgAcqManager = NULL;

UINT autoSearchConnectHdwr(LPVOID pParam)
{
	//
	CStaticMeAcqView* pSmav = (CStaticMeAcqView*)pParam;
	ASSERT(pSmav);
	pSmav->m_nAcqStage = ACT_STATE_FIND_HDWAR;
	CAcqDriverxj::setSearchHdwr2Bkgrnd(true);

	if (g_DlgAcqManager) {
		g_DlgAcqManager->BeginWaitCursor();
		g_DlgAcqManager->SetWindowText(_T("Connecting hardware...."));
		g_DlgAcqManager->acqManageGui(true);
	}

	if (!pSmav->checkInitConfigHdwrUser()) {
		goto endSearch;
	}
	if (!pSmav->checkSelectHdwrSupport()) {
		goto endSearch;
	}
	if (!pSmav->checkinitMegDataParam()) {
		goto endSearch;
	}
	if (!pSmav->checkInitDraw()) {
		goto endSearch;
	}
	if (!pSmav->checkInitAcqface()) {
		goto endSearch;
	}
	if (!pSmav->findConnectHdwr()) {
		goto endSearch;
	}
	if (!pSmav->checkInitAcgSns()) {
		goto endSearch;
	}
	if (!pSmav->checkInitDataTmp4Acq(false)) {
		goto endSearch;
	}

	if (g_DlgAcqManager) {
		g_DlgAcqManager->EndWaitCursor();
		g_DlgAcqManager->SetWindowText(_T("Finding hardware successful!"));
		g_DlgAcqManager->acqManageGui(false);
	}
	pSmav->m_nAcqStage = ACT_STATE_FOUNDHDWAR_OK;
	CAcqDriverxj::setSearchHdwr2Bkgrnd(false);

	AfxEndThread(0);
	return 0;
endSearch:;
	if (g_DlgAcqManager) {
		g_DlgAcqManager->EndWaitCursor();
		g_DlgAcqManager->SetWindowText(_T("Finding hardware failed! Please select and try again!!"));
		g_DlgAcqManager->acqManageGui(false);
	}

	pSmav->m_nAcqStage = ACT_STATE_FOUNDHDWAR_ER;
	CAcqDriverxj::setSearchHdwr2Bkgrnd(false);

	AfxEndThread(0);
	return 1;
}

IMPLEMENT_DYNAMIC(CDlgMeAcq, CDialogEx)

CDlgMeAcq::CDlgMeAcq(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MEACQX, pParent)
	, m_sPath2ExeFile(_T(""))
	, m_sMeHardwarePath(_T(""))
	, m_sDlgAcqTitalInfo(DLGTITLE_HARDWARE_INFO)
	, m_nShowChnlType(SHOW_CHNL_TYPE_CUSTOM)
	, m_dAmpScaleYmeg(1.0)
	, m_dTimeScaleX(1.0)
	, m_dAmpScaleYeeg(1.0)
	, m_pAcqTimeDhms(NULL)
	, m_uAcqTime(0)
	, m_nActTimeIntvl(60)
	//, m_bFirstFilter(true)
	, m_uAcqRepeat4Manage(0)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
	m_staticAcqView.m_pDlgParent = this;
	g_DlgAcqManager = this;

}

CDlgMeAcq::~CDlgMeAcq()
{
	_cleanAcqTime();

}

void CDlgMeAcq::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CANVAS_ACQ_VIEW, m_staticAcqView);

	DDX_Control(pDX, IDC_CMB_MEG_SHOW_TYPE, m_cmbShowType);
	DDX_Control(pDX, IDC_CMB_MEG_SHOW_SUBTYPE, m_cmbShowTypeSub);
	DDX_Control(pDX, IDC_CMB_SHOW_CHNL_TYPE, m_cmbShowChnlType);
	DDX_Text(pDX, IDC_EDIT_AMPSCALEY_MEG, m_dAmpScaleYmeg);
	DDX_Text(pDX, IDC_EDIT_AMPSCALEY_EEG, m_dAmpScaleYeeg);
	DDX_Text(pDX, IDC_EDIT_TIMESCALEX, m_dTimeScaleX);
	DDX_Control(pDX, IDC_SPIN_AMPSCALEY_MEG, m_spinAmpSclMeg);
	DDX_Control(pDX, IDC_SPIN_AMPSCALEY_EEG, m_spinAmpSclEeg);
	DDX_Control(pDX, IDC_SPIN_TIMESCALEX, m_spinTimeSclX);

	DDX_Control(pDX, IDC_BTN_MEDATA_ACQ_MONIT, m_btnAcqMonit);
	DDX_Control(pDX, IDC_BTN_MEDATA_ACQ_START, m_btnAcqRecord);

	DDX_Control(pDX, IDC_STATIC_ACQ_FLAG, m_staticFlag);

}


BEGIN_MESSAGE_MAP(CDlgMeAcq, CDialogEx)
	ON_COMMAND(ID_HELP_ABOUT, &CDlgMeAcq::OnHelpAbout)
	ON_COMMAND(ID_TOOL_KILLALLTIMERS, &CDlgMeAcq::OnToolKillalltimers)

	ON_CBN_SELCHANGE(IDC_CMB_MEG_SHOW_SUBTYPE, &CDlgMeAcq::OnCbnSelchangeCmbMegShowSubtype)
END_MESSAGE_MAP()




int CDlgMeAcq::checkInit()
{
	return true;
	//if (!m_pDlgSetupAcq) return false;


	//if (m_pDlgSetupAcq->m_nChannel < ACQ_CHANL) m_pDlgSetupAcq->m_nChannel = ACQ_CHANL;

	//this->cleanData();
	//m_pDataCxs = new double[m_nSample*m_nChannel];
	//if (!m_pDataCxs) {
	//	AfxMessageBox(_T("Initialize buffer failed?!"));
	//	return false;
	//}
	//ZeroMemory(m_pDataCxs, m_nSample*m_nChannel*sizeof(double));

}


int CDlgMeAcq::cleanData()
{
	//if (m_pDataCxs) {
	//	delete[]m_pDataCxs;
	//	m_pDataCxs = NULL;
	//}
	//m_nTrial = 0;
	//m_nChannel = 0;
	//m_nSample = 0;

	return true;
}

int CDlgMeAcq::autoDetectHdwr()
{
	g_pWnThAutoFindHdwr = AfxBeginThread(&autoSearchConnectHdwr, &m_staticAcqView);


	return true;
}

int CDlgMeAcq::getAppPath()
{
	TCHAR path[MAX_PATH];
	int bytes = GetModuleFileName(NULL, path, MAX_PATH);
	if (bytes == 0) {
		return -1;
	} else {
		m_sPath2ExeFile = CString(path);
		return bytes;
	}
	return 0;
}

int CDlgMeAcq::getCurrentDirect()
{
	const unsigned long maxDir = 260;
	TCHAR currentDir[maxDir];
	GetCurrentDirectory(maxDir, currentDir);
	m_sCurrentDir = CString(currentDir);

	return true;
}

int CDlgMeAcq::getHardWareInfo()
{
	m_sMeHardwarePath = AfxGetApp()->GetProfileString(ME_HARDWARE_SECTION, ME_HARDWARE_PATH);


	return true;
}

int CDlgMeAcq::GetModuleBaseDir(CString& sModuleDir)
{
	TCHAR szPath[MAX_PATH * 2];
	// create unique section name for dialog from current instance and dialog resource ID
	// recover full path of current resource handle (will match the dll being executed)
	if (GetModuleFileName(AfxGetResourceHandle(), szPath, _countof(szPath)) > 0) {
		PathRemoveFileSpec(szPath);
		sModuleDir = CString(szPath);
		// strip the path part
		//PathStripPath(szPath);
		// and the extension, leaving us with only the dll filename
		//PathRemoveExtension(szPath);
		// save as our module name
		//moduleName = szPath;
		return TRUE;
	}
	return FALSE;
}

int CDlgMeAcq::firstInit()
{
	return 0;
}

int CDlgMeAcq::updateCombox4show()
{
	if (!m_staticAcqView.m_pAcqDraw)  return false;

	m_cmbShowType.ResetContent();
	m_cmbShowType.InsertString(0, DT1_OVL);
	m_cmbShowType.InsertString(1, DT2_CLN);
	UINT uMode = m_staticAcqView.m_pAcqDraw->m_uDisplayMode;
	switch (uMode) {
	case SHOW_MODE_OVERLAY:
		m_cmbShowType.SetCurSel(0);
		break;
	case SHOW_MODE_COLUMN:
		m_cmbShowType.SetCurSel(1);
		break;
	default:
		m_cmbShowType.SetCurSel(1);
	}

	m_cmbShowTypeSub.ResetContent();
	switch (uMode) {
	case SHOW_MODE_OVERLAY:
	{
		m_cmbShowTypeSub.InsertString(0, _T("All"));
		m_cmbShowTypeSub.InsertString(1, _T("Two Sides"));
		m_cmbShowTypeSub.InsertString(2, _T("Four Regions"));
		int n = m_staticAcqView.m_pAcqDraw->getOverlayType();
		if (n < 0) n = 0;
		if (n > 2) n = 2;
		m_cmbShowTypeSub.SetCurSel(n);
	}
	break;
	default://column;
		for (int i = 0; i < SM_COLUMN_NUM_MAX; i++) {
			CString s;
			if (i == 0) {
				s.Format(_T("%d Column"), i + 1);
			} else {
				s.Format(_T("%d Columns"), i + 1);
			}
			m_cmbShowTypeSub.AddString(s);//(i,s);
		}
		int n = m_staticAcqView.m_pAcqDraw->getDisplayColumn();
		m_cmbShowTypeSub.SetCurSel(n - 1);//the comb is 0-based index;
	}

	//
	m_cmbShowChnlType.ResetContent();
	m_cmbShowChnlType.AddString(_T("Custom"));
	m_cmbShowChnlType.AddString(_T("MEG"));
	m_cmbShowChnlType.AddString(_T("EEG"));
	m_cmbShowChnlType.AddString(_T("Trigger"));
	m_cmbShowChnlType.SetCurSel(m_nShowChnlType);

	//
	//amplitude (y) scale;
	if (m_staticAcqView.m_pMegData) {
		m_dAmpScaleYmeg = m_staticAcqView.m_pMegData->m_fShowZoomMegSnsr;
		m_dAmpScaleYeeg = m_staticAcqView.m_pMegData->m_fShowZoomEegSnsr;
	}

	if (m_staticAcqView.m_pAcqDraw) {
		m_dTimeScaleX = m_staticAcqView.m_pAcqDraw->m_fTimeScaleX;
	}

	return true;
}

int CDlgMeAcq::_cleanAcqTime()
{
	if (m_pAcqTimeDhms) {
		delete m_pAcqTimeDhms;
		m_pAcqTimeDhms = NULL;
	}
	return true;
}

CString CDlgMeAcq::getDlgTitleBasic()
{
	if (m_staticAcqView.m_pFaceMeAcqxj) {
		CAcqDriverxj* pDriver = m_staticAcqView.m_pFaceMeAcqxj->getDeviceDriver();
		if (pDriver) {
			m_sDlgAcqTitalInfo = pDriver->m_sHdwrPortDevice;
			m_sDlgAcqTitalInfo.Replace(_T("\\\\.\\"), _T(" "));//in case
		} else {
			m_sDlgAcqTitalInfo = DLGTITLE_HARDWARE_INFO;
		}
	}
	return m_sDlgAcqTitalInfo;
}

int CDlgMeAcq::addInfo2DlgTitle(CString sInfo)
{
	CString sBasic = getDlgTitleBasic();
	CString title;
	title.Format(_T("%s || %s"), sBasic, sInfo);
	SetWindowText(title);

	return true;
}

int CDlgMeAcq::_data2dlg()
{
	if (m_staticAcqView.m_pMegData) {
		m_dAmpScaleYmeg = m_staticAcqView.m_pMegData->m_fShowZoomMegSnsr;
		m_dAmpScaleYeeg = m_staticAcqView.m_pMegData->m_fShowZoomEegSnsr;
	}
	if (m_staticAcqView.m_pAcqDraw) {
		m_dTimeScaleX = m_staticAcqView.m_pAcqDraw->m_fTimeScaleX;
	}


	UpdateData(false);

	return true;
}

int CDlgMeAcq::_dlg2data()
{
	UpdateData();
	if (m_staticAcqView.m_pMegData) {
		m_staticAcqView.m_pMegData->m_fShowZoomMegSnsr = m_dAmpScaleYmeg;
		m_staticAcqView.m_pMegData->m_fShowZoomEegSnsr = m_dAmpScaleYeeg;

	}

	if (m_staticAcqView.m_pAcqDraw) {
		m_staticAcqView.m_pAcqDraw->m_fTimeScaleX = m_dTimeScaleX;
		m_staticAcqView._redraw4MainDataChange();
	}

	return true;
}

int CDlgMeAcq::acqManageGui(BOOL nLock)
{
	if (nLock) {
		//start timer to check progress;
		m_btnAcqMonit.EnableWindow(false);
		m_btnAcqRecord.EnableWindow(false);

		//menu;
		CMenu* dlgMenu = GetMenu();
		CMenu* pHdwrMenu = dlgMenu->GetSubMenu(0);
		pHdwrMenu->EnableMenuItem(ID_VIRTUALSYSTEM_OPM21CMEGSYSTEM, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
		pHdwrMenu->EnableMenuItem(ID_VIRTUALSYSTEM_WIRELESS21CEEGSYSTEM, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
		pHdwrMenu->EnableMenuItem(ID_OPENBCI_CYTON, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);
		pHdwrMenu->EnableMenuItem(ID_OPENBCI_DAISY, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);

	} else {
		m_btnAcqMonit.EnableWindow(true);
		m_btnAcqRecord.EnableWindow(true);

		//menu;
		CMenu* dlgMenu = GetMenu();
		CMenu* pHdwrMenu = dlgMenu->GetSubMenu(0);
		pHdwrMenu->EnableMenuItem(ID_VIRTUALSYSTEM_OPM21CMEGSYSTEM, MF_BYCOMMAND | MF_ENABLED);
		pHdwrMenu->EnableMenuItem(ID_VIRTUALSYSTEM_WIRELESS21CEEGSYSTEM, MF_BYCOMMAND | MF_ENABLED);
		pHdwrMenu->EnableMenuItem(ID_OPENBCI_CYTON, MF_BYCOMMAND | MF_ENABLED);
		pHdwrMenu->EnableMenuItem(ID_OPENBCI_DAISY, MF_BYCOMMAND | MF_ENABLED);

	}

	return true;
}

int CDlgMeAcq::openConfigFile()
{
	TCHAR strPathName[_MAX_PATH];
	::GetModuleFileName(NULL, strPathName, _MAX_PATH);

	// The following code will allow you to get the path.
	CString newPath(strPathName), sDir, sConfigFile;
	int fpos = newPath.ReverseFind('\\');

	if (fpos != -1) {
		sDir = newPath.Left(fpos + 1);
		sConfigFile = sDir + _T("AcqInit\\MexConfig.init");
	}

	return false;
}

int CDlgMeAcq::reset4acq()
{
	m_uAcqRepeat4Manage = 0;
	return true;
}

void CDlgMeAcq::OnHelpAbout()
{
	CDlgAboutAcq aboutDlg;
	aboutDlg.DoModal();
}

void CDlgMeAcq::OnToolKillalltimers()
{
	KillTimer(m_uAcqTime);
	KillTimer(ACT_TIME_MONIT);
	KillTimer(ACT_TIME_RECORD);
}


void CDlgMeAcq::OnCbnSelchangeCmbMegShowSubtype()
{
	// TODO: Add your control notification handler code here
}
