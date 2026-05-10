// DlgAcqChnlManager.cpp : implementation file
//

#include "stdafx.h"
#include "DlgAcqChnlManager.h"
#include "afxdialogex.h"
#include "..\PhDigitalDataDll\DigitTrackFacexj.h"

IMPLEMENT_DYNAMIC(CDlgHdwrChnlGeomManager, CDialogEx)

CDlgHdwrChnlGeomManager::CDlgHdwrChnlGeomManager(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgHdwrChnlGeomManager::IDD, pParent)
	, m_pViewer(NULL)
	, m_bAcgeomEanble(true)
	, m_bAcgeomBad(FALSE)
	, m_bAcgeomShow(true)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_TRIAL);

}

CDlgHdwrChnlGeomManager::~CDlgHdwrChnlGeomManager()
{
}

void CDlgHdwrChnlGeomManager::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_CHANNELS, m_listMedSensors);
	DDX_Check(pDX, IDC_CHECK_ENABLE, m_bAcgeomEanble);
	DDX_Check(pDX, IDC_CHECK_BAD, m_bAcgeomBad);
	DDX_Check(pDX, IDC_CHECK_SHOW, m_bAcgeomShow);
}


BEGIN_MESSAGE_MAP(CDlgHdwrChnlGeomManager, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDlgHdwrChnlGeomManager::OnBnClickedOk)
	ON_COMMAND(ID_EDIT_ADDMEGSENS, &CDlgHdwrChnlGeomManager::OnEditAddmegsens)
	ON_COMMAND(ID_EDIT_ADDEEGELECTRODE, &CDlgHdwrChnlGeomManager::OnEditAddeegelectrode)
	ON_COMMAND(ID_EDIT_ADDTRIGGER, &CDlgHdwrChnlGeomManager::OnEditAddtrigger)
	ON_COMMAND(ID_VIEW_REFRESH, &CDlgHdwrChnlGeomManager::OnViewRefresh)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_CHANNELS, &CDlgHdwrChnlGeomManager::OnLvnItemchangedListChannels)
	ON_BN_CLICKED(IDC_BTN_APPLY, &CDlgHdwrChnlGeomManager::OnBnClickedBtnApply)
	ON_BN_CLICKED(IDC_CHECK_ENABLE, &CDlgHdwrChnlGeomManager::OnBnClickedCheckEnable)
	ON_BN_CLICKED(IDC_CHECK_BAD, &CDlgHdwrChnlGeomManager::OnBnClickedCheckBad)
	ON_BN_CLICKED(IDC_CHECK_SHOW, &CDlgHdwrChnlGeomManager::OnBnClickedCheckShow)
	ON_COMMAND(ID_EDIT_EDIT, &CDlgHdwrChnlGeomManager::OnEditEdit)
	ON_COMMAND(ID_EDIT_DELETE, &CDlgHdwrChnlGeomManager::OnEditDelete)
	ON_WM_SIZE()
	ON_COMMAND(ID_HARDWARE_MEGMODE, &CDlgHdwrChnlGeomManager::OnHardwareMegmode)
	ON_COMMAND(ID_HARDWARE_EEGMODULE19S2G4E1T, &CDlgHdwrChnlGeomManager::OnHardwareEegmodule19s2g4e1t)
	ON_COMMAND(ID_FILE_OPENHARDWARECHANNELS, &CDlgHdwrChnlGeomManager::OnFileOpenhardwarechannels)
	ON_COMMAND(ID_FILE_SAVECHANNELS, &CDlgHdwrChnlGeomManager::OnFileSavechannels)
	ON_BN_CLICKED(IDC_BTN_GET_POSITION_SNS_DIGITIZER, &CDlgHdwrChnlGeomManager::OnBnClickedBtnGetPositionSnsDigitizer)
END_MESSAGE_MAP()


// CDlgHdwrChnlGeomManager message handlers


BOOL CDlgHdwrChnlGeomManager::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	//column;
	m_listMedSensors.initListSensorsIcon();
	m_listMedSensors.initListColumn();
	m_listMedSensors.SetExtendedStyle(m_listMedSensors.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EDITLABELS);

	data2dlg();
 	//m_listMedSensors.updateListSensor();

	return TRUE;

}


int CDlgHdwrChnlGeomManager::data2dlg()
{
 
	if (m_listMedSensors.m_pHdwrInfo) {
		CAcqChnlGeomxj* pAcG = m_listMedSensors.m_pHdwrInfo->getChnlGeom(-1);
		if (pAcG) {
			m_bAcgeomEanble  = pAcG->bEnable;
			m_bAcgeomBad = pAcG->bBad;
			m_bAcgeomShow = pAcG->bShow;
		}
	}
	m_listMedSensors.updateListSensor();

	UpdateData(false);

	return true;
}


void CDlgHdwrChnlGeomManager::OnBnClickedOk()
{
	CDialogEx::OnOK();
}


void CDlgHdwrChnlGeomManager::OnEditAddmegsens()
{
	if (!m_listMedSensors.m_pHdwrInfo) {
		AfxMessageBox(_T("No hardware for adding sensors!?"));
		return;
	}

	CAcqChnlGeomxj* pNewChnl = new CAcqChnlGeomxj();
	if (!pNewChnl) return;
	pNewChnl->nGeoType = GEOM_MEG_SNSR;

	CMEGSensorxj* pMegSns = new  CMEGSensorxj();
	if (!pMegSns) return;

	if (pMegSns->setupSensorOpm()) {
		pNewChnl->geom.pMsns = pMegSns;
		m_listMedSensors.m_pHdwrInfo->m_chnlGeomAry.Add(pNewChnl);// m_pChnlGeom.Add(pNewChnl);
		m_listMedSensors.updateListSensor();
		return;
	} else {
		delete pMegSns;
		delete pNewChnl;
	}

	//CDlgAcqMagsensorSetup ms;
	//if (IDOK == ms.DoModal()) {

	//}
}


void CDlgHdwrChnlGeomManager::OnEditAddeegelectrode()
{
	if (!m_listMedSensors.m_pHdwrInfo) {
		AfxMessageBox(_T("No hardware for adding sensors!?"));
		return;
	}

	CAcqChnlGeomxj* pNewChnl = new CAcqChnlGeomxj();
	if (!pNewChnl) return;
	pNewChnl->nGeoType = GEOM_EEG_ELTD;

	CEEGelectrodexj* pEegSns = new  CEEGelectrodexj();
	if (!pEegSns) return;

	if (pEegSns->setupElectrode()) {
		pNewChnl->geom.pEetd = pEegSns;
		m_listMedSensors.m_pHdwrInfo->m_chnlGeomAry.Add(pNewChnl);// m_pChnlGeom.Add(pNewChnl);
		m_listMedSensors.updateListSensor();
		return;
	} else {
		delete pEegSns;
		delete pNewChnl;
	}
}


void CDlgHdwrChnlGeomManager::OnEditAddtrigger()
{
	if (!m_listMedSensors.m_pHdwrInfo) {
		AfxMessageBox(_T("No hardware for adding sensors!?"));
		return;
	}

	CAcqChnlGeomxj* pNewChnl = new CAcqChnlGeomxj();
	if (!pNewChnl) return;
	pNewChnl->nGeoType = GEOM_STIM_TRIG;

	CStimTrigxj* pTrig = new  CStimTrigxj();
	if (!pTrig) return;

	if (pTrig->setupTrig()) {
		pNewChnl->geom.pStimTrig = pTrig;
		m_listMedSensors.m_pHdwrInfo->m_chnlGeomAry.Add(pNewChnl);// m_pChnlGeom.Add(pNewChnl);
		m_listMedSensors.updateListSensor();
		return;
	} else {
		delete pTrig;
		delete pNewChnl;
	}
}


void CDlgHdwrChnlGeomManager::OnViewRefresh()
{
	m_listMedSensors.updateListSensor();
}


void CDlgHdwrChnlGeomManager::OnLvnItemchangedListChannels(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	UpdateData();
	int nCrnt = -1;
	if (m_listMedSensors.m_pHdwrInfo) {
		CAcqChnlGeomxj* pChnlGoem = m_listMedSensors.m_pHdwrInfo->getSelectChnlGeom(pNMLV->iItem);
		if (pChnlGoem) {
			m_bAcgeomEanble = pChnlGoem->bEnable;
			m_bAcgeomBad = pChnlGoem->bBad;
			m_bAcgeomShow = pChnlGoem->bShow;
	 
			this->UpdateData(false);
		}
	}

	*pResult = 0;
}


void CDlgHdwrChnlGeomManager::OnBnClickedBtnApply()
{
	CWaitCursor wc;
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		CAcqChnlGeomxj* pAcG = m_listMedSensors.m_pHdwrInfo->getChnlGeom(-1);
		if (pAcG) {
			pAcG->bEnable = m_bAcgeomEanble;
			pAcG->bBad = m_bAcgeomBad;
			pAcG->bShow = m_bAcgeomShow;
			m_listMedSensors.updateListSensor();
		}
	}
	 
}


void CDlgHdwrChnlGeomManager::OnBnClickedCheckEnable()
{
	OnBnClickedBtnApply();
}


void CDlgHdwrChnlGeomManager::OnBnClickedCheckBad()
{
	OnBnClickedBtnApply();
}


void CDlgHdwrChnlGeomManager::OnBnClickedCheckShow()
{
	OnBnClickedBtnApply();
}


void CDlgHdwrChnlGeomManager::OnEditEdit()
{
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		CAcqChnlGeomxj* pAcg= m_listMedSensors.m_pHdwrInfo->getChnlGeom(-1);
		if (pAcg) {
			pAcg->geomSetup();
			m_listMedSensors.updateListSensor();
		}
	}
}


void CDlgHdwrChnlGeomManager::OnEditDelete()
{
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		m_listMedSensors.m_pHdwrInfo->deleteChnlGeom(-1);
		m_listMedSensors.updateListSensor();
	}
}


void CDlgHdwrChnlGeomManager::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	if (this->m_listMedSensors.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listMedSensors.GetWindowPlacement(&wp);
 		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listMedSensors.SetWindowPlacement(&wp);
		this->m_listMedSensors.Invalidate(false);
	}

	/*
		, wpp
		this->GetWindowPlacement(&wpp);
		int nWx = wpp.rcNormalPosition.right - wp.rcNormalPosition.right;
		int nHy = wpp.rcNormalPosition.bottom - wp.rcNormalPosition.bottom;

		wp.rcNormalPosition.right = cx - nWx;// 10;
		wp.rcNormalPosition.bottom = cy - nHy;// 10;
	
	*/
}


void CDlgHdwrChnlGeomManager::OnHardwareMegmode()
{
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		m_listMedSensors.m_pHdwrInfo->makeAcgSns(HDWR_VIRT_MEG19S2R);
		data2dlg();
	}
}


void CDlgHdwrChnlGeomManager::OnHardwareEegmodule19s2g4e1t()
{
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		m_listMedSensors.m_pHdwrInfo->makeAcgSns(HDWR_VIRT_EEG19C2R);
		data2dlg();
	}
}


void CDlgHdwrChnlGeomManager::OnFileOpenhardwarechannels()
{
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		m_listMedSensors.m_pHdwrInfo->openChnlDataStd();
		m_listMedSensors.updateListSensor();
		data2dlg();
	}
}


void CDlgHdwrChnlGeomManager::OnFileSavechannels()
{
	this->UpdateData();
	if (m_listMedSensors.m_pHdwrInfo) {
		m_listMedSensors.m_pHdwrInfo->saveChnlDataStd();
		m_listMedSensors.updateListSensor();
		data2dlg();
	}
}


void CDlgHdwrChnlGeomManager::OnBnClickedBtnGetPositionSnsDigitizer()
{
		this->UpdateData();
	if (!m_listMedSensors.m_pDigitTrackFace) return;
	CDigitTrackFacexj* pDtf = (CDigitTrackFacexj*)m_listMedSensors.m_pDigitTrackFace;
	if (!pDtf) return ;
	double dLxyzOxyz[6] = { 0 };
	if (pDtf->getSnsPosition(dLxyzOxyz)) {
		//set position and orientation to the current sensors;
		if (m_listMedSensors.m_pHdwrInfo) {
			CAcqChnlGeomxj* pAcG = m_listMedSensors.m_pHdwrInfo->getChnlGeom(-1);
			if (pAcG) {
				pAcG->setPosOrn(dLxyzOxyz);
				m_listMedSensors.updateListSensor();

			}
		}

		return ;
	}
	//switch (pAcG->nGeoType) {
	//	case GEOM_MEG_SNSR:
	//		if (pAcG->geom.pMsns) {
	//			pAcG->geom.pMsns->setSnsPos(-1, 0, dLxyzOxyz[0], dLxyzOxyz[1], dLxyzOxyz[2]);
	//			pAcG->geom.pMsns->setSnsOrn(-1, 0, dLxyzOxyz[3], dLxyzOxyz[4], dLxyzOxyz[5]);
	//			}
	//		break;
	//	case GEOM_EEG_ELTD:
	//		if (pAcG->geom.pEetd) {
	//			pAcG->geom.pEetd->m_dPos4[0] = dLxyzOxyz[0];
	//			pAcG->geom.pEetd->m_dPos4[1] = dLxyzOxyz[1];
	//			pAcG->geom.pEetd->m_dPos4[2] = dLxyzOxyz[2];
	//			pAcG->geom.pEetd->m_dOrn4[0] = dLxyzOxyz[3];
	//			pAcG->geom.pEetd->m_dOrn4[1] = dLxyzOxyz[4];
	//			pAcG->geom.pEetd->m_dOrn4[2] = dLxyzOxyz[5];
	//		}
	//		break;
	//	default:
	//		AfxMessageBox(_T("Not MEG/MCG or EEG/MCG sensor"));
	//	}
}
