// DlgAcqEegManager.cpp : implementation file
//

#include "stdafx.h"
#include "DlgAcqEegManager.h"
#include "afxdialogex.h"
#include "DlgAcqElectrodeSetup.h"

IMPLEMENT_DYNAMIC(CDlgAcqEegManager, CDialogEx)

CDlgAcqEegManager::CDlgAcqEegManager(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgAcqEegManager::IDD, pParent)
	, m_sName(_T("Electrode"))
	, m_dPosX(0)
	, m_dPosY(0)
	, m_dPosZ(0)
	, m_dImpedance(0)
	, m_bShowEegOnly(true)
	, m_bEegSnsor(FALSE)
	, m_pDlgEegElectrodeSetup(NULL)
	, m_bVisible(FALSE)
	, m_bIeeg(FALSE)
	, m_bSeeg(FALSE)
	, m_bDynamicUpdateSetupDlg(true)
{
	this->m_pMegData = NULL;
	this->m_pView = NULL;

}

CDlgAcqEegManager::~CDlgAcqEegManager()
{
	if (m_pDlgEegElectrodeSetup) {
		delete m_pDlgEegElectrodeSetup;
		m_pDlgEegElectrodeSetup = NULL;
	}
}

void CDlgAcqEegManager::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_MED_SENSORS, m_listEegElectrode);
	DDX_Text(pDX, IDC_EDIT_NAME, m_sName);
	DDX_Text(pDX, IDC_EDIT_POSX, m_dPosX);
	DDX_Text(pDX, IDC_EDIT_POSY, m_dPosY);
	DDX_Text(pDX, IDC_EDIT_POSZ, m_dPosZ);
	DDX_Text(pDX, IDC_EDIT_EEG_IMPEDANCE, m_dImpedance);
	DDX_Check(pDX, IDC_CHECK_SHOW_EEG, m_bShowEegOnly);
	DDX_Check(pDX, IDC_CHECK_SHOW_EEG_SENSOR, m_bEegSnsor);
	DDX_Check(pDX, IDC_CHECK_SHOW_EEG_VISIBLE, m_bVisible);
	DDX_Check(pDX, IDC_CHECK_SHOW_IEEG, m_bIeeg);
	DDX_Check(pDX, IDC_CHECK_SHOW_SEEG, m_bSeeg);
}


BEGIN_MESSAGE_MAP(CDlgAcqEegManager, CDialogEx)
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_EEG_PMT_APPLY, &CDlgAcqEegManager::OnBnClickedBtnEegPmtApply)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_MED_SENSORS, &CDlgAcqEegManager::OnLvnItemchangedListMedSensors)
	ON_BN_CLICKED(IDC_BTN_EEG_PMT_GETSTD, &CDlgAcqEegManager::OnBnClickedBtnEegPmtGetstd)
	ON_BN_CLICKED(IDC_BTN_EEG_PMT_UPDATE, &CDlgAcqEegManager::OnBnClickedBtnEegPmtUpdate)
	ON_BN_CLICKED(IDC_CHECK_SHOW_EEG, &CDlgAcqEegManager::OnBnClickedCheckShowEeg)
	ON_BN_CLICKED(IDC_CHECK_SHOW_EEG_SENSOR, &CDlgAcqEegManager::OnBnClickedCheckShowEegSensor)
	ON_BN_CLICKED(IDC_CHECK_SHOW_EEG_VISIBLE, &CDlgAcqEegManager::OnBnClickedCheckShowEegVisible)
	ON_BN_CLICKED(IDC_CHECK_SHOW_IEEG, &CDlgAcqEegManager::OnBnClickedCheckShowIeeg)
	ON_BN_CLICKED(IDC_CHECK_SHOW_SEEG, &CDlgAcqEegManager::OnBnClickedCheckShowSeeg)
	ON_COMMAND(IDM_MED_SENSOR_EDIT, &CDlgAcqEegManager::OnMedSensorEdit)
	ON_COMMAND(ID_EDIT_DYNAMICUPDATESETUPDIALOG, &CDlgAcqEegManager::OnEditDynamicupdatesetupdialog)
	ON_COMMAND(ID_FILE_SAVEELECTRODEFILE, &CDlgAcqEegManager::OnFileSaveelectrodefile)
	ON_COMMAND(ID_FILE_OPENELECTRODEFILE, &CDlgAcqEegManager::OnFileOpenelectrodefile)
	ON_COMMAND(ID_FILE_OPENELECTRODEFILETOALLTRIALS, &CDlgAcqEegManager::OnFileOpenelectrodefiletoalltrials)
	ON_COMMAND(ID_FILE_IMPORT_ELECTRODE_FILE, &CDlgAcqEegManager::OnFileImportElectrodeFile)
	ON_COMMAND(ID_EDIT_REMOVESPACEINCHANNELNAME, &CDlgAcqEegManager::OnEditRemovespaceinchannelname)

END_MESSAGE_MAP()


// CDlgAcqEegManager message handlers


void CDlgAcqEegManager::OnBnClickedBtnEegPmtApply()
{
	dlg2data();

	this->m_listEegElectrode.updateListElectrode();

}


BOOL CDlgAcqEegManager::OnInitDialog()
{
	CDialog::OnInitDialog();
	this->SetIcon(::AfxGetApp()->LoadIconW(IDI_ICON_SENSOR16), true);

	//initialization icon;
	this->m_listEegElectrode.initListElectrodeIcon();
	this->m_listEegElectrode.m_pDlgEegManager = this;

	this->UpdateData(false);

	return TRUE;

}


void CDlgAcqEegManager::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);

	if (this->m_listEegElectrode.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listEegElectrode.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listEegElectrode.SetWindowPlacement(&wp);
		this->m_listEegElectrode.Invalidate(false);
	}

}


int CDlgAcqEegManager::data2dlg()
{
	if (this->m_pMegData) {
		this->m_listEegElectrode.m_pMegData = this->m_pMegData;
		this->m_listEegElectrode.updateListElectrode();
		this->m_listEegElectrode.Invalidate(false);

		if (this->m_listEegElectrode.m_pMDTrial) {
			CMeAcgChannelxj* pC = m_listEegElectrode.m_pMDTrial->getChannel(m_listEegElectrode.m_nSelectElectrodeChnlID);
			if (pC) {
				m_sName = pC->m_sNameShow;
				CEEGelectrodexj* pElectrode = pC->getEegElectrode(false);
				if (pElectrode) {
					pElectrode->m_sGivenName = m_sName;
					pElectrode->getElectrodePositionD(m_dPosX, m_dPosY, m_dPosZ);
					m_dImpedance = pElectrode->m_dEEGImpedance;
				}
			}
		}
		m_bShowEegOnly = m_listEegElectrode.m_bShowEEGonly;
		m_bEegSnsor = m_listEegElectrode.m_bEegSnsor;
		m_bVisible = m_listEegElectrode.m_bVisible;
		m_bIeeg = m_listEegElectrode.m_bIeeg;
		m_bSeeg = m_listEegElectrode.m_bSeeg;
	}
	this->UpdateData(false);

	return true;
}


int CDlgAcqEegManager::dlg2data()
{
	this->UpdateData();
	if (this->m_pMegData) {
		if (this->m_listEegElectrode.m_pMDTrial) {
			CMeAcgChannelxj* pC = m_listEegElectrode.m_pMDTrial->getChannel(m_listEegElectrode.m_nSelectElectrodeChnlID);
			if (pC) {
				CEEGelectrodexj* pElectrode = pC->getEegElectrode(false);
				if (pElectrode) {
					pElectrode->m_sGivenName = pC->m_sNameShow = m_sName;
					pElectrode->m_dPos4[0] = m_dPosX;
					pElectrode->m_dPos4[1] = m_dPosY;
					pElectrode->m_dPos4[2] = m_dPosZ;
					pElectrode->m_dEEGImpedance = m_dImpedance;
				}
			}
		}
		m_listEegElectrode.m_bShowEEGonly = m_bShowEegOnly;
		m_listEegElectrode.m_bEegSnsor = m_bEegSnsor;
		m_listEegElectrode.m_bVisible = m_bVisible;
		m_listEegElectrode.m_bIeeg = m_bIeeg;
		m_listEegElectrode.m_bSeeg = m_bSeeg;

		this->UpdateData(false);
	}

	return true;
}


void CDlgAcqEegManager::OnLvnItemchangedListMedSensors(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	int nCrnt = -1;
	if (this->m_listEegElectrode.m_pMDTrial) {
		nCrnt = this->m_listEegElectrode.m_pMDTrial->setCurntChannel2EegListID(pNMLV->iItem);
		if ((this->m_pMegData) && (-1 != nCrnt)) {
			this->m_listEegElectrode.m_nSelectElectrodeChnlID = nCrnt;
			this->m_listEegElectrode.m_pMegData = this->m_pMegData;
			if (this->m_listEegElectrode.m_pMDTrial) {
				CMeAcgChannelxj* pC = m_listEegElectrode.m_pMDTrial->getChannel();
				if (pC) {
					CEEGelectrodexj* pElectrode = pC->getEegElectrode(false);
					if (pElectrode) {
						m_sName = pElectrode->m_sGivenName = pC->m_sNameShow;
						pElectrode->getElectrodePositionD(m_dPosX, m_dPosY, m_dPosZ);
						m_dImpedance = pElectrode->m_dEEGImpedance;

						if ((m_pDlgEegElectrodeSetup) && (m_bDynamicUpdateSetupDlg)) {
							if (m_pDlgEegElectrodeSetup->IsWindowVisible()) {
								OnMedSensorEdit();
							}
						}

					}
				}
			}
			this->UpdateData(false);
		}
	}
	*pResult = 0;

	/*
	if(this->m_pView){
	this->m_pView->Invalidate(true);
	}
	*/
	//if ((this->m_cbfSensorSetting) && (-1 != nCrnt)){
	//	this->m_cbfSensorSetting(nCrnt, -1);
	//}
	//*pResult = 0;
}


void CDlgAcqEegManager::OnBnClickedBtnEegPmtGetstd()
{
	if (!this->m_pMegData) return;
	int nChannel, nCurntT;
	__int64 nSample;
	CMeAcqTrialxj *pMDTrial;
	nCurntT = this->m_pMegData->getCurntTrialCSD(&nChannel, &nSample, &pMDTrial);
	if ((nSample <= 0) || (nChannel <= 0) || (NULL == pMDTrial) || (nCurntT < 0)) {
		CString s;
		s.Format(_T("Data error: sample%I64d channel:%d!"), nSample, nChannel);
		::AfxMessageBox(s);
	}
	ASSERT(pMDTrial);
	CMeAcgChannelxj **ppChnl = pMDTrial->m_ppMDChannelxj;
	if (!ppChnl) return;


	for (int i = 0; i < nChannel; i++) {
		if (!ppChnl[i])	return;
		if (!ppChnl[i]->isEEGChannel()) continue;
		CEEGelectrodexj* pElectrode = ppChnl[i]->getEegElectrode(false);
		if (!pElectrode) return;
		pElectrode->m_sGivenName = ppChnl[i]->m_sNameShow;

		if (-1 == pElectrode->findPosMe()) {
			//if (-1 == pElectrode->findPos81()){
			CString s;
			s.Format(_T("Cannot find standard position for %s "), pElectrode->m_sGivenName);
			AfxMessageBox(s);
			//}
		} else {
			ppChnl[i]->setChannelType(pElectrode->m_nElectrodeType);
		}
	}

	this->m_listEegElectrode.updateListElectrode();


}


void CDlgAcqEegManager::OnBnClickedBtnEegPmtUpdate()
{
	this->data2dlg();
}


void CDlgAcqEegManager::OnMedSensorEdit()
{

	CDlgAcqElectrodeSetup *pSs = NULL;
	if (!this->m_pDlgEegElectrodeSetup) {
		pSs = new CDlgAcqElectrodeSetup();
		ASSERT(pSs);
		pSs->Create(IDD_EEG_ELECTRODE_SETUP);
		this->m_pDlgEegElectrodeSetup = pSs;
	} else {
		pSs = (CDlgAcqElectrodeSetup *)this->m_pDlgEegElectrodeSetup;
		ASSERT(pSs);
	}
	pSs->m_pListEegElct = &m_listEegElectrode;
	pSs->m_pMegData = this->m_pMegData;;
	pSs->m_pMDTrial = this->m_pMegData->getTrialRecord();
	pSs->ShowWindow(SW_SHOW);
	pSs->_data2dlg();
	pSs->SetForegroundWindow();



	//CDlgEegElectrodeSetup dlgSS;
	//dlgSS.m_pMEGData9File = this->m_pMegData;
	//dlgSS.m_pMDTrial = this->m_pMegData->getTrialRecord();
	//if (IDOK == dlgSS.DoModal()){
	//	this->m_listEegElectrode.updateListElectrode();
	//}
}


void CDlgAcqEegManager::OnBnClickedCheckShowEeg()
{
	this->UpdateData();
	m_listEegElectrode.m_bShowEEGonly = m_bShowEegOnly;
	this->m_listEegElectrode.updateListElectrode();
	this->UpdateData(false);
}


void CDlgAcqEegManager::OnBnClickedCheckShowEegSensor()
{
	this->dlg2data();

	m_listEegElectrode.updateListElectrode();
}


void CDlgAcqEegManager::OnBnClickedCheckShowEegVisible()
{
	this->UpdateData();
	this->dlg2data();
	this->m_listEegElectrode.updateListElectrode();
	this->UpdateData(false);
}


void CDlgAcqEegManager::OnBnClickedCheckShowIeeg()
{
	this->UpdateData();
	this->dlg2data();
	this->m_listEegElectrode.updateListElectrode();
	this->UpdateData(false);
}


void CDlgAcqEegManager::OnBnClickedCheckShowSeeg()
{
	this->UpdateData();
	this->dlg2data();
	this->m_listEegElectrode.updateListElectrode();
	this->UpdateData(false);
}


void CDlgAcqEegManager::OnEditDynamicupdatesetupdialog()
{
	m_bDynamicUpdateSetupDlg = !m_bDynamicUpdateSetupDlg;

}


void CDlgAcqEegManager::OnFileSaveelectrodefile()
{
	if (this->m_pMegData) {
		m_pMegData->saveElectrodesInfo();
	}

}


void CDlgAcqEegManager::OnFileOpenelectrodefile()
{
	if (this->m_pMegData) {
		m_pMegData->openElectrodeInfo(false);
	}
}


void CDlgAcqEegManager::OnFileOpenelectrodefiletoalltrials()
{
	if (this->m_pMegData) {
		m_pMegData->openElectrodeInfo(true);
	}
}


void CDlgAcqEegManager::OnFileImportElectrodeFile()
{
	// TODO: Add your command handler code here
}


void CDlgAcqEegManager::OnEditRemovespaceinchannelname()
{

	if (this->m_pMegData) {
		this->UpdateData();
		this->dlg2data();

		if (IDYES == AfxMessageBox(_T("Working on all Trials?"), MB_YESNO)) {
			m_pMegData->removeSpaceInChannelName(true);
		} else {
			m_pMegData->removeSpaceInChannelName(false);
		}

		this->m_listEegElectrode.updateListElectrode();
		this->UpdateData(false);

	}

}
