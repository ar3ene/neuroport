// DlgAcqElectrodeSetup.cpp : implementation file
//

#include "stdafx.h"
#include "DlgAcqElectrodeSetup.h"
#include "afxdialogex.h"
#include "ListAcqElectrodexj.h"


// CDlgAcqElectrodeSetup dialog

IMPLEMENT_DYNAMIC(CDlgAcqElectrodeSetup, CDialogEx)

CDlgAcqElectrodeSetup::CDlgAcqElectrodeSetup(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgAcqElectrodeSetup::IDD, pParent)
	, m_sEegChnlName(_T(""))
	, m_dElectrodePosX(0)
	, m_dElectrodePosY(0)
	, m_dElectrodePosZ(0)
	, m_dElectrodeOrnX(0)
	, m_dElectrodeOrnY(0)
	, m_dElectrodeOrnZ(0)
	, m_pElectrode(NULL)
	, m_nEegType(0)
	, m_bCnnelVisible(FALSE)
	, m_nChnlIDcurrent(0)
	, m_nChnlIDnew(0)
	, m_bEditChnlOrder4AllTrials(TRUE)
	, m_nSeegProbeID(-1)
	, m_nSeegContactID(-1)
{
	m_pListEegElct = NULL;
	m_pMDTrial = NULL;
	m_pMegData = NULL;
	m_pViewer = NULL;

}

CDlgAcqElectrodeSetup::~CDlgAcqElectrodeSetup()
{
}

void CDlgAcqElectrodeSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_ELECTROD_TYPE_SELECT, m_cmbEegChnlType);
	DDX_Text(pDX, IDC_EDIT_ELECTRODE_NAME, m_sEegChnlName);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNX, m_dElectrodePosX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNY, m_dElectrodePosY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNZ, m_dElectrodePosZ);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRX, m_dElectrodeOrnX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRY, m_dElectrodeOrnY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRZ, m_dElectrodeOrnZ);
	DDX_Check(pDX, IDC_CHECK_CHNL_VISIBLE, m_bCnnelVisible);
	DDX_Text(pDX, IDC_EDIT_CHNL_ID_OLD, m_nChnlIDcurrent);
	DDX_Text(pDX, IDC_EDIT_CHNL_ID_NEW, m_nChnlIDnew);
	DDX_Check(pDX, IDC_CHECK_CHNL_ORDER_ALL_TRIALS, m_bEditChnlOrder4AllTrials);
	DDX_Text(pDX, IDC_EDIT_SEEG_PROBE_ID, m_nSeegProbeID);
	DDX_Text(pDX, IDC_EDIT_SEEG_CONTACT, m_nSeegContactID);

}


BEGIN_MESSAGE_MAP(CDlgAcqElectrodeSetup, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDlgAcqElectrodeSetup::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_ELECTROD_TYPE_SELECT, &CDlgAcqElectrodeSetup::OnCbnSelchangeComboElectrodTypeSelect)
	ON_BN_CLICKED(IDC_BTN_GET_MSI_IEEG, &CDlgAcqElectrodeSetup::OnBnClickedBtnGetMsiIeeg)
	ON_BN_CLICKED(IDC_BTN_APPLY_TO_DATA, &CDlgAcqElectrodeSetup::OnBnClickedBtnApplyToData)
	ON_BN_CLICKED(IDC_BTN_UPDATE, &CDlgAcqElectrodeSetup::OnBnClickedBtnUpdate)
	ON_BN_CLICKED(IDC_BTN_EXCHANGE_ID, &CDlgAcqElectrodeSetup::OnBnClickedBtnExchangeId)
	ON_BN_CLICKED(IDC_BTN_SET_NEW_ID, &CDlgAcqElectrodeSetup::OnBnClickedBtnSetNewId)
	ON_BN_CLICKED(IDC_BTN_GET_SEEG_PROBE_SELECT_CONTACT, &CDlgAcqElectrodeSetup::OnBnClickedBtnGetSeegProbeSelectContact)

END_MESSAGE_MAP()


// CDlgAcqElectrodeSetup message handlers

void CDlgAcqElectrodeSetup::OnBnClickedOk()
{
	this->UpdateData();

	this->_dlg2data();

	if (m_pListEegElct) {
		CListAcqElectrodexj* pLe = (CListAcqElectrodexj*)m_pListEegElct;
		if (pLe) {
			pLe->updateListElectrode();
		}
	}

	CDialog::OnOK();
}


int CDlgAcqElectrodeSetup::_data2dlg()
{
	CEEGelectrodexj* pElectrode = NULL;
	CMeAcgChannelxj* pC = NULL;

	if (!this->m_pMegData) return false;
	this->m_pMDTrial = this->m_pMegData->m_pTrialAcq;// etCurrentTrialPt();
	if (!this->m_pMDTrial) return false;

	pC = m_pMDTrial->getChannel();
	if (!pC) return false;
	m_pElectrode = pElectrode = pC->getEegElectrode(false);

	if (pElectrode) {

		this->m_dElectrodePosX = pElectrode->m_dPos4[0];
		this->m_dElectrodePosY = pElectrode->m_dPos4[1];
		this->m_dElectrodePosZ = pElectrode->m_dPos4[2];

		this->m_dElectrodeOrnX = pElectrode->m_dOrn4[0];
		this->m_dElectrodeOrnY = pElectrode->m_dOrn4[1];
		this->m_dElectrodeOrnZ = pElectrode->m_dOrn4[2];

		this->m_nSeegContactID = pElectrode->m_nConnectID;
		this->m_nSeegProbeID = pElectrode->m_nSeegProbeID;


		if ((m_pMegData) && (m_pMDTrial)) {
			int nChnlID = m_pMDTrial->getCurntChnlIndx();
			m_bCnnelVisible = m_pMegData->isShowChnl4Alltrials(nChnlID);
		}

		if (pC) {
			this->m_sEegChnlName = pElectrode->m_sGivenName = pC->m_sNameShow;
			this->m_nEegType = pC->chnlType2eegType(pC->m_nChannelType);
			m_cmbEegChnlType.SetCurSel(m_nEegType);// -CHNL_TYPE_EEG_REF);
		}


	} else {
		this->m_sEegChnlName = pC->m_sNameShow;

		this->m_dElectrodePosX = 0;
		this->m_dElectrodePosY = 0;
		this->m_dElectrodePosZ = 0;

		this->m_dElectrodeOrnX = 0;
		this->m_dElectrodeOrnY = 0;
		this->m_dElectrodeOrnZ = 0;

		this->m_nSeegContactID = -1;
		this->m_nSeegProbeID = -1;


		if ((m_pMegData) && (m_pMDTrial)) {
			int nChnlID = m_pMDTrial->getCurntChnlIndx();
			m_bCnnelVisible = m_pMegData->isShowChnl4Alltrials(nChnlID);
		}

		if (pC) {
			this->m_sEegChnlName = pElectrode->m_sGivenName = pC->m_sNameShow;
			this->m_nEegType = pC->chnlType2eegType(pC->m_nChannelType);
			m_cmbEegChnlType.SetCurSel(m_nEegType);
		}
	}

	//Edit channel order;
	m_nChnlIDnew = m_nChnlIDcurrent = m_pMDTrial->m_nCurntChannel;


	this->UpdateData(false);

	return true;
	//if (!m_pElectrode){
	//	if (!this->m_pMegData) return false;
	//	this->m_pMDTrial = this->m_pMegData->getCurrentTrialPt();
	//	if (!this->m_pMDTrial) return false;

	//	pC = m_pMDTrial->getChannel();
	//	if (!pC) return false;
	//	m_pElectrode = pElectrode = pC->getEegElectrode(false);

	//}
	//else{
	//	pElectrode = m_pElectrode;
	//}

}


int CDlgAcqElectrodeSetup::_dlg2data()
{
	this->UpdateData();

	CEEGelectrodexj* pElectrode = NULL;
	CMeAcgChannelxj* pC = NULL;
	if (!this->m_pMegData) return false;
	this->m_pMDTrial = this->m_pMegData->m_pTrialAcq;// getCurrentTrialPt();
	if (!this->m_pMDTrial) return false;

	pC = m_pMDTrial->getChannel();
	if (!pC) return false;
	m_pElectrode = pElectrode = pC->getEegElectrode(false);

	if (!m_pElectrode) {
		if ((m_nEegType >= ELECTROD_TYPE_EEG_REF) && (m_nEegType < ELECTROD_EEG_OVER_RANGE_FLAG)) {
			if (NULL == pC->m_Geom.pEetd) {
				if (IDYES == AfxMessageBox(_T("Would you like to create electrode for this channel?"), MB_YESNO)) {
					pC->m_Geom.pEetd = new CEEGelectrodexj();
					if (!pC->m_Geom.pEetd) {
						::AfxMessageBox(_T("Is there enough memory to create electrode?!"));
						return false;
					}
					pC->m_nChannelType = pC->eegType2ChnlType(m_nEegType);
					pC->m_sNameShow = m_sEegChnlName;
				} else {
					return false;
				}
			}
		}

		m_pElectrode = pElectrode = pC->getEegElectrode(false);

	} else {
		pElectrode = m_pElectrode;
	}

	if (!pElectrode) return false;

	pElectrode->m_sGivenName = pC->m_sNameShow = this->m_sEegChnlName;

	pElectrode->m_dPos4[0] = this->m_dElectrodePosX;
	pElectrode->m_dPos4[1] = this->m_dElectrodePosY;
	pElectrode->m_dPos4[2] = this->m_dElectrodePosZ;

	pElectrode->m_dOrn4[0] = this->m_dElectrodeOrnX;
	pElectrode->m_dOrn4[1] = this->m_dElectrodeOrnY;
	pElectrode->m_dOrn4[2] = this->m_dElectrodeOrnZ;

	pElectrode->m_nConnectID = this->m_nSeegContactID;
	pElectrode->m_nSeegProbeID = this->m_nSeegProbeID;


	if ((m_pMegData) && (m_pMDTrial)) {
		int nChnlID = m_pMDTrial->getCurntChnlIndx();
		m_pMegData->setShowChnl4Alltrials(nChnlID, m_bCnnelVisible);
	}
	if (pC) {
		pC->m_nChannelType = pC->eegType2ChnlType(m_nEegType);
	}

	this->UpdateData(false);

	return true;
}


void CDlgAcqElectrodeSetup::OnCbnSelchangeComboElectrodTypeSelect()
{

	int nIndx = this->m_cmbEegChnlType.GetCurSel();
	int nCount = this->m_cmbEegChnlType.GetCount();
	if ((nIndx != CB_ERR) && (nCount >= 1)) {
		this->m_nEegType = nIndx;

		//if (!this->m_pMegData) return;
		//this->m_pMDTrial = this->m_pMegData->getCurrentTrialPt();
		//if (!this->m_pMDTrial) return;

		//CMeAcgChannelxj* pC = m_pMDTrial->getChannel();
		//if (!pC) return;
		//switch (nIndx){
		//	case ELECTROD_TYPE_EEG_REF:
		//		pC->m_nChannelType = CHNL_TYPE_EEG_REF;	 // EEG unipolar sensors that are not on the scalp 
		//		break;

		//	case ELECTROD_TYPE_EEG_GRND:      // EEG ground channel;
		//		pC->m_nChannelType = CHNL_TYPE_EEG_GRND;	 // EEG unipolar sensors that are not on the scalp 

		//		break;
		//	case ELECTROD_TYPE_EEG_SNSR:        // EEG unipolar sensors that are on the scalp 
		//		pC->m_nChannelType = CHNL_TYPE_EEG_SNSR;	 // EEG unipolar sensors that are not on the scalp 

		//		break;
		//	case ELECTROD_TYPE_EEG_BIPOLAR:   // recorded EEG bipolar sensor (such as EMG, etc)  that will not be on the scalp
		//		pC->m_nChannelType = CHNL_TYPE_EEG_BIPOLAR;	 // EEG unipolar sensors that are not on the scalp 

		//		break;
		//	case ELECTROD_TYPE_EOG_CH:
		//		pC->m_nChannelType = CHNL_TYPE_EOG_CH;	 // EEG unipolar sensors that are not on the scalp 

		//		break; // Digital  channels
		//	case ELECTROD_TYPE_EMG_CH:
		//		pC->m_nChannelType = CHNL_TYPE_EMG_CH;	 // EEG unipolar sensors that are not on the scalp 

		//		break;// Digital  channels
		//	case ELECTROD_TYPE_ECG_CH:
		//		pC->m_nChannelType = CHNL_TYPE_ECG_CH;	 // EEG unipolar sensors that are not on the scalp 

		//		break;// Digital  channels
		//	case ELECTROD_TYPE_IEEG_CH:
		//		pC->m_nChannelType = CHNL_TYPE_EEG_INTRACRANIAL;	 // EEG unipolar sensors that are not on the scalp 
		//		break;// Digital  channels
		//	case ELECTROD_TYPE_SEEG_CH:
		//		pC->m_nChannelType = CHNL_TYPE_EEG_INTRACRANIAL;	 // EEG unipolar sensors that are not on the scalp 

		//		break;// Digital  channels
		//	case ELECTROD_EEG_OVER_RANGE_FLAG:
		//		pC->m_nChannelType = CHNL_TYPE_EEG_OVER_RANGE_FLAG;	 // EEG unipolar sensors that are not on the scalp 
		//		break;
		//	default:// EEG ADC Over range flags
		//		pC->m_nChannelType = CHNL_TYPE_EEG_OVER_RANGE_FLAG;	 // EEG unipolar sensors that are not on the scalp 
		//		;
		//}
		////pC->m_nChannelType = nIndx + CHNL_TYPE_EEG_REF;
	}

}


BOOL CDlgAcqElectrodeSetup::OnInitDialog()
{
	CDialog::OnInitDialog();

	this->m_cmbEegChnlType.ResetContent();
	this->m_cmbEegChnlType.AddString(_T("Reference"));
	this->m_cmbEegChnlType.AddString(_T("Ground"));
	this->m_cmbEegChnlType.AddString(_T("EEG"));
	this->m_cmbEegChnlType.AddString(_T("Bipolar"));
	this->m_cmbEegChnlType.AddString(_T("EOG"));
	this->m_cmbEegChnlType.AddString(_T("EMG"));
	this->m_cmbEegChnlType.AddString(_T("ECG"));
	this->m_cmbEegChnlType.AddString(_T("iEEG"));
	this->m_cmbEegChnlType.AddString(_T("SEEG"));
	this->m_cmbEegChnlType.AddString(_T("Others"));

	this->m_cmbEegChnlType.SetCurSel(ELECTROD_TYPE_EEG_SNSR);

	this->_data2dlg();

	return TRUE;
}


void CDlgAcqElectrodeSetup::OnBnClickedBtnGetMsiIeeg()
{
	this->UpdateData();
	CMeAcqDataxj::getMsiSelect3DPts2Me(m_dElectrodePosX,m_dElectrodePosY,m_dElectrodePosZ);
	//m_dElectrodePosX = CMeAcqDataxj::m_dMsiSelectX;
	//m_dElectrodePosY = CMeAcqDataxj::m_dMsiSelectY;
	//m_dElectrodePosZ = CMeAcqDataxj::m_dMsiSelectZ;

	this->UpdateData(false);
}


void CDlgAcqElectrodeSetup::OnBnClickedBtnApplyToData()
{
	_dlg2data();
	if (m_pListEegElct) {
		CListAcqElectrodexj* pLe = (CListAcqElectrodexj*)m_pListEegElct;
		if (pLe) {
			pLe->updateListElectrode();
		}
	}
}


void CDlgAcqElectrodeSetup::OnBnClickedBtnUpdate()
{
	this->_data2dlg();

}


void CDlgAcqElectrodeSetup::OnBnClickedBtnExchangeId()
{
	this->UpdateData();
	if (m_pMegData) {
		m_pMegData->changeChannelOrderID(m_nChnlIDcurrent, m_nChnlIDnew, ACQCHNL_RE_ORDER_EXCHANGE, m_bEditChnlOrder4AllTrials);
		if (m_pListEegElct) {
			CListAcqElectrodexj* pLe = (CListAcqElectrodexj*)m_pListEegElct;
			if (pLe) {
				pLe->updateListElectrode();
			}
		}
	}
	_data2dlg();
}


void CDlgAcqElectrodeSetup::OnBnClickedBtnSetNewId()
{
	this->UpdateData();
	if (m_pMegData) {
		m_pMegData->changeChannelOrderID(m_nChnlIDcurrent, m_nChnlIDnew, ACQCHNL_RE_ORDER_SET_POS, m_bEditChnlOrder4AllTrials);
		if (m_pListEegElct) {
			CListAcqElectrodexj* pLe = (CListAcqElectrodexj*)m_pListEegElct;
			if (pLe) {
				pLe->updateListElectrode();
			}
		}
	}
	_data2dlg();
}


void CDlgAcqElectrodeSetup::OnBnClickedBtnGetSeegProbeSelectContact()
{
	this->UpdateData();

	CMeAcqDataxj::getSeegProbContact2Me(m_dElectrodePosX,m_dElectrodePosY,m_dElectrodePosZ);//

	this->UpdateData(false);

	//m_dElectrodePosX = CMeAcqDataxj::m_dSelectSeegProbeContactX;
	//m_dElectrodePosY = CMeAcqDataxj::m_dSelectSeegProbeContactY;
	//m_dElectrodePosZ = CMeAcqDataxj::m_dSelectSeegProbeContactZ;
	//if (m_pElectrode) {
	//	m_pElectrode->m_nSeegProbeID = m_nSeegProbeID = CMeAcqDataxj::m_nSelectSeegProbeID;
	//	m_pElectrode->m_nConnectID = m_nSeegContactID = CMeAcqDataxj::m_nSelectSeegProbeContactID;
	//}


}
