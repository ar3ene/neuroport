// DlgAcqMEGManager.cpp : implementation file
//

#include "stdafx.h"
#include "DlgAcqMEGManager.h"
#include "afxdialogex.h"


// CDlgAcqMEGManager dialog

IMPLEMENT_DYNAMIC(CDlgAcqMEGManager, CDialogEx)

CDlgAcqMEGManager::CDlgAcqMEGManager(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgAcqMEGManager::IDD, pParent)
	, m_bShowMEGSnsor(FALSE)
{
	m_fFilter = 1.0f;
	m_fGain = 1.0f;
	m_fImpedance = 1.0f;
	m_sName = _T("Non");
	m_fPosX = 1.0f;
	m_fPosY = 1.0f;
	m_fPosZ = 1.0f;
	m_bGoodChannel = TRUE;
	m_bShow = TRUE;
	m_bShowMeasuredSensors = TRUE;

	this->m_listMedSensors.m_pBShowGood = &this->m_bGoodChannel;
	this->m_listMedSensors.m_pBShowMEGSnsr = &this->m_bShowMEGSnsor;
	this->m_listMedSensors.m_pBShowShowedInWaveform = &this->m_bShow;
	this->m_pMegData = NULL;
	this->m_pView = NULL;
//	m_cbfSensorSetting = NULL;

}

CDlgAcqMEGManager::~CDlgAcqMEGManager()
{
}

void CDlgAcqMEGManager::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_MED_SENSORS, m_listMedSensors);
	DDX_Text(pDX, IDC_EDIT_FILTER, m_fFilter);
	DDX_Text(pDX, IDC_EDIT_GAIN, m_fGain);
	DDX_Text(pDX, IDC_EDIT_EEG_IMPEDANCE, m_fImpedance);
	DDX_Text(pDX, IDC_EDIT_NAME, m_sName);
	DDX_Text(pDX, IDC_EDIT_POSX, m_fPosX);
	DDX_Text(pDX, IDC_EDIT_POSY, m_fPosY);
	DDX_Text(pDX, IDC_EDIT_POSZ, m_fPosZ);
	DDX_Check(pDX, IDC_STATE_GOOD, m_bGoodChannel);
	DDX_Check(pDX, IDC_STATE_SHOW, m_bShow);
	DDX_Check(pDX, IDC_STATE_MEASURECHANNEL_ONLY, m_bShowMeasuredSensors);
	DDX_Check(pDX, IDC_STATE_SHOW_MEG_SENSOR_ONLY, m_bShowMEGSnsor);


}


BEGIN_MESSAGE_MAP(CDlgAcqMEGManager, CDialogEx)
	ON_WM_SIZE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_MED_SENSORS, OnItemchangedListMedSensors)
	ON_BN_CLICKED(IDC_STATE_GOOD, OnStateGood)
	ON_BN_CLICKED(IDC_STATE_SHOW, OnStateShow)
	ON_BN_CLICKED(IDC_STATE_MEASURECHANNEL_ONLY, OnStateMeasurechannelOnly)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_EDIT_ME_SENSOR_GOOD, OnEditMeSensorGood)
	ON_COMMAND(ID_EDIT_ME_SENSOR_SHOW, OnEditMeSensorShow)
	ON_BN_CLICKED(IDC_STATE_SHOW_MEG_SENSOR_ONLY, OnBnClickedStateShowMegSensorOnly)
	ON_BN_CLICKED(IDC_BTN_SENSOR_PMT_APPLY, &CDlgAcqMEGManager::OnBnClickedBtnSensorPmtApply)

END_MESSAGE_MAP()


// CDlgAcqMEGManager message handlers

BOOL CDlgAcqMEGManager::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->SetIcon(::AfxGetApp()->LoadIconW(IDI_ICON_SENSOR16), true);

	//initialization icon;
	this->m_listMedSensors.initListSensorsIcon();

	this->UpdateData(false);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgAcqMEGManager::OnSize(UINT nType, int cx, int cy)
{
	CDialog::OnSize(nType, cx, cy);
	if (this->m_listMedSensors.m_hWnd) {
		WINDOWPLACEMENT wp;
		this->m_listMedSensors.GetWindowPlacement(&wp);
		wp.rcNormalPosition.right = cx - 10;
		wp.rcNormalPosition.bottom = cy - 10;
		this->m_listMedSensors.SetWindowPlacement(&wp);
		this->m_listMedSensors.Invalidate(false);
	}
}

int CDlgAcqMEGManager::data2dlg()
{
	if (this->m_pMegData) {
		this->m_listMedSensors.m_pMegData = this->m_pMegData;
		this->m_listMedSensors.m_bShowMeasuredSensors = this->m_bShowMeasuredSensors;
		this->m_listMedSensors.updateListSensor();
		this->m_listMedSensors.Invalidate(false);
		if (this->m_listMedSensors.m_pMDTrial) {
			int nCrntCnl = m_listMedSensors.m_pMDTrial->getCurntChnlIndx();
			CMeAcgChannelxj* pC = m_listMedSensors.m_pMDTrial->getChannel();
			if (pC) {
				m_fFilter = 1.0f;
				m_fGain = 1.0f;
				m_fImpedance = 1.0f;
				m_bGoodChannel = m_pMegData->isGoodChnl4Alltrials(nCrntCnl);//pC->m_bGoodChannel;
				m_bShow = m_pMegData->isShowChnl4Alltrials(nCrntCnl);       //pC->m_bShow;
				m_sName = pC->m_sNameShow;//m_sNameShow;
				CMEGSensorxj* pSns = pC->getMEGSensorxj();
				if (pSns) {
					pSns->getSnsPos(-1, 0, m_fPosX, m_fPosY, m_fPosZ);// getm_megCoilWork[0].getCoilPositionF(m_fPosX, m_fPosY, m_fPosZ);
				}
			}
		}
		this->UpdateData(false);
	}
	return true;
}

int CDlgAcqMEGManager::dlg2data()
{
	if (this->m_pMegData) {
		this->UpdateData();
		if (this->m_listMedSensors.m_pMDTrial) {
			int nCrntChnl = m_listMedSensors.m_pMDTrial->getCurntChnlIndx();
			CMeAcgChannelxj* pC = m_listMedSensors.m_pMDTrial->getChannel();
			if (pC) {
				m_fFilter = 1.0f;
				m_fGain = 1.0f;
				m_fImpedance = 1.0f;
				m_pMegData->setGoodChnl4Alltrials(nCrntChnl, m_bGoodChannel);//pC->m_bGoodChannel = m_bGoodChannel;
				m_pMegData->setShowChnl4Alltrials(nCrntChnl, m_bShow); //pC->m_bShow = m_bShow;
				pC->m_sNameShow = m_sName;
				CMEGSensorxj* pSns = pC->getMEGSensorxj();
				if (pSns) {
					pSns->setSnsPos(-1, 0, m_fPosX, m_fPosY, m_fPosZ);// m_megCoilWork[0].setCoilPosition(m_fPosX, m_fPosY, m_fPosZ);
				}
			}
			this->m_listMedSensors.m_bShowMeasuredSensors = this->m_bShowMeasuredSensors;
			this->m_listMedSensors.updateListSensor();
			this->m_listMedSensors.Invalidate(false);
		}
	}

	return true;
}

void CDlgAcqMEGManager::OnItemchangedListMedSensors(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
	int nCrnt = -1;
	if (this->m_listMedSensors.m_pMDTrial) {
		nCrnt = this->m_listMedSensors.m_pMDTrial->setCurntChannel2MegListID(pNMListView->iItem);
		//this->data2dlg();
		if (this->m_pMegData) {
			this->m_listMedSensors.m_pMegData = this->m_pMegData;
			if (this->m_listMedSensors.m_pMDTrial) {
				int nCrntChnl = m_listMedSensors.m_pMDTrial->getCurntChnlIndx();
				CMeAcgChannelxj* pC = m_listMedSensors.m_pMDTrial->getChannel();
				if (pC) {
					m_fFilter = 1.0f;
					m_fGain = 1.0f;
					m_fImpedance = 1.0f;
					m_sName = pC->m_sNameShow;
					CMEGSensorxj* pSns = pC->getMEGSensorxj();
					if (pSns) {
						pSns->getSnsPos(-1, 0, m_fPosX, m_fPosY, m_fPosZ);// m_megCoilWork[0].getCoilPositionF(m_fPosX,m_fPosY,m_fPosZ);
					}
					m_bGoodChannel = this->m_pMegData->isGoodChnl4Alltrials(nCrntChnl);//pC->m_bGoodChannel;
					m_bShow = this->m_pMegData->isShowChnl4Alltrials(nCrntChnl);//= pC->m_bShow;
				}
			}
			this->UpdateData(false);
		}
		//this->m_listMedSensors.updateListSensor();
		//this->m_listMedSensors.Invalidate(false);
	}
	*pResult = 0;
	/*
	if(this->m_pView){
	this->m_pView->Invalidate(true);
	}
	
	if ((this->m_cbfSensorSetting) && (-1 != nCrnt)) {
		this->m_cbfSensorSetting(nCrnt, -1);
	}
	*/
}

void CDlgAcqMEGManager::OnStateGood()
{
	this->dlg2data();
}

void CDlgAcqMEGManager::OnStateShow()
{
	this->dlg2data();
}



void CDlgAcqMEGManager::OnContextMenu(CWnd* /*pWnd*/, CPoint point/**/)
{
	//Show popup menu;
	CMenu menu;
	VERIFY(menu.LoadMenu(IDR_MENU_MED_SENSOR));
	CMenu* pPopup = menu.GetSubMenu(1);//must call this;//The number is popup menu index;
	ASSERT(pPopup != NULL);
	if (this->m_bGoodChannel) {
		pPopup->CheckMenuItem(ID_EDIT_ME_SENSOR_GOOD, MF_CHECKED);
	} else {
		pPopup->CheckMenuItem(ID_EDIT_ME_SENSOR_GOOD, MF_UNCHECKED);
	}
	if (this->m_bShow) {
		pPopup->CheckMenuItem(ID_EDIT_ME_SENSOR_SHOW, MF_CHECKED);
	} else {
		pPopup->CheckMenuItem(ID_EDIT_ME_SENSOR_SHOW, MF_UNCHECKED);
	}

	pPopup->TrackPopupMenu(TPM_LEFTALIGN, point.x, point.y, this);
	pPopup->DestroyMenu();


}
void CDlgAcqMEGManager::OnStateMeasurechannelOnly()
{
	this->UpdateData();

	this->m_listMedSensors.m_bShowMeasuredSensors = m_bShowMeasuredSensors;
	this->m_listMedSensors.updateListSensor();

}

void CDlgAcqMEGManager::OnEditMeSensorGood()
{
	this->UpdateData();
	this->m_listMedSensors.updateListSensor();
	/* this->m_bGoodChannel = !this->m_bGoodChannel;
	this->dlg2data();
	*/
}

void CDlgAcqMEGManager::OnEditMeSensorShow()
{
	this->UpdateData();
	this->m_listMedSensors.updateListSensor();
	/*
	//this->m_bShow = !this->m_bShow;
	this->UpdateData();
	this->dlg2data();
	*/
}

void CDlgAcqMEGManager::OnBnClickedStateShowMegSensorOnly()
{
	this->UpdateData();
	this->m_listMedSensors.updateListSensor();

	//this->m_bShowMEGSnsor
}


void CDlgAcqMEGManager::OnBnClickedBtnSensorPmtApply()
{
	this->dlg2data();
}
