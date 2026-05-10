// DlgAcqMagsensorSetup.cpp : implementation file
//

#include "stdafx.h"
#include "DlgAcqMagsensorSetup.h"
#include "afxdialogex.h"


// CDlgAcqMagsensorSetup dialog

IMPLEMENT_DYNAMIC(CDlgAcqMagsensorSetup, CDialogEx)

CDlgAcqMagsensorSetup::CDlgAcqMagsensorSetup(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgAcqMagsensorSetup::IDD, pParent)
	, m_pViewer(NULL)
	, m_pMEGData9File(NULL)
	, m_pMDTrial(NULL)
	, m_pMeAcgChnl(NULL)
	, m_nOriginRunNum(0)
	, m_sRawName(_T(""))
	, m_sShowName(_T(""))
	, m_dProperGain(0)
	, m_dqGain(0)
	, m_dIOGain(0)
	, m_dIoOffSet(0)
	, m_nTotalCoils(0)
	, m_nGradOrderNo(0)
	, m_nStimPolarity(0)
	, m_dEEGImpedance(0)
	, m_nCoilTurns(0)
	, m_dCoilArea(0)
	, m_fCoilPositionX(0)
	, m_fCoilPositionY(0)
	, m_fCoilPositionZ(0)
	, m_fCoilDirectionX(0)
	, m_fCoilDirectionY(0)
	, m_fCoilDirectionZ(0)
	, m_nHDCoilturns(0)
	, m_fHDCoilArea(0)
	, m_fHDCoilPositionX(0)
	, m_fHDCoilPositionY(0)
	, m_fHDCoilPositionZ(0)
	, m_fHDCoilDirectionX(0)
	, m_fHDCoilDirectionY(0)
	, m_fHDCoilDirectionZ(0)
	, m_nCurrentCoil(0)
	, m_sSensorType(_T(""))
	, m_sSnsrCoilType(_T(""))
{

}

CDlgAcqMagsensorSetup::~CDlgAcqMagsensorSetup()
{
}

void CDlgAcqMagsensorSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_COMBO_COIL_SELECT, m_cbCoilArray);
	DDX_Text(pDX, IDC_EDIT_SENSOR_RUN_NUMBER, m_nOriginRunNum);
	DDX_Text(pDX, IDC_EDIT_NAME_RAW, m_sRawName);
	DDX_Text(pDX, IDC_EDIT_NAME_SHOW, m_sShowName);
	DDX_Text(pDX, IDC_EDIT_GAIN_PROPER, m_dProperGain);
	DDX_Text(pDX, IDC_EDIT_GAIN_Q, m_dqGain);
	DDX_Text(pDX, IDC_EDIT_GAIN_IO, m_dIOGain);
	DDX_Text(pDX, IDC_EDIT_IO_OFFSET, m_dIoOffSet);
	DDX_Text(pDX, IDC_EDIT_TOTAL_COILS, m_nTotalCoils);
	DDX_Text(pDX, IDC_EDIT_GRAD_NUMBER, m_nGradOrderNo);
	DDX_Text(pDX, IDC_EDIT_STIM_POLARITY, m_nStimPolarity);
	DDX_Text(pDX, IDC_EDIT_EEG_IMPEDANCE, m_dEEGImpedance);
	DDX_Text(pDX, IDC_EDIT_COIL_TOTAL_TURN, m_nCoilTurns);
	DDX_Text(pDX, IDC_EDIT_COIL_AREA, m_dCoilArea);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNX, m_fCoilPositionX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNY, m_fCoilPositionY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_PSNZ, m_fCoilPositionZ);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRX, m_fCoilDirectionX);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRY, m_fCoilDirectionY);
	DDX_Text(pDX, IDC_EDIT_SENSOR_DIRZ, m_fCoilDirectionZ);
	DDX_Text(pDX, IDC_EDIT_HD_COIL_TURN, m_nHDCoilturns);
	DDX_Text(pDX, IDC_EDIT_HD_COIL_AREA, m_fHDCoilArea);
	DDX_Text(pDX, IDC_EDIT_HD_SENSOR_PSNX, m_fHDCoilPositionX);
	DDX_Text(pDX, IDC_EDIT_HD_SENSOR_PSNY, m_fHDCoilPositionY);
	DDX_Text(pDX, IDC_EDIT_HD_SENSOR_PSNZ, m_fHDCoilPositionZ);
	DDX_Text(pDX, IDC_EDIT_HD_SENSOR_DIRX, m_fHDCoilDirectionX);
	DDX_Text(pDX, IDC_EDIT_HD_SENSOR_DIRY, m_fHDCoilDirectionY);
	DDX_Text(pDX, IDC_EDIT_HD_SENSOR_DIRZ, m_fHDCoilDirectionZ);
	DDX_Text(pDX, IDC_EDIT_SENSOR_TYPE, m_sSensorType);
	DDX_Text(pDX, IDC_EDIT_COIL_TYPE, m_sSnsrCoilType);
}


BEGIN_MESSAGE_MAP(CDlgAcqMagsensorSetup, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_COIL_SELECT, OnCbnSelchangeComboCoilSelect)
	ON_BN_CLICKED(IDOK, &CDlgAcqMagsensorSetup::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_HD_SENSOR_PSNX, &CDlgAcqMagsensorSetup::OnEnChangeEditHdSensorPsnx)

END_MESSAGE_MAP()


// CDlgAcqMagsensorSetup message handlers

int CDlgAcqMagsensorSetup::updateChnl()
{
	if (this->m_pMEGData9File) {

		this->m_pMDTrial = this->m_pMEGData9File->m_pTrialAcq;// getCurrentTrialPt();

	}
	if (this->m_pMDTrial) {
		m_pMeAcgChnl = m_pMDTrial->getChannel();
	}

	if (m_pMeAcgChnl) return true;

	return false;
}

int CDlgAcqMagsensorSetup::_data2dlg()
{
	if (!updateChnl()) return false;
	this->m_sShowName = m_pMeAcgChnl->m_sNameShow;

	CMEGSensorxj* pSns = m_pMeAcgChnl->getMEGSensorxj();
	if (pSns) {

		this->m_sSnsrCoilType = pSns->getSensorCoilTypeName();
		this->m_sSensorType = pSns->getSensorTypeName();
		this->m_nTotalCoils = pSns->getTotalCoils();   //m_nTotalCoils;
		this->m_sRawName = pSns->m_sNameRaw;

		pSns->getSnsPos(-1, m_nCurrentCoil, m_fCoilPositionX, m_fCoilPositionY, m_fCoilPositionZ);
		pSns->getSnsOrn(-1, m_nCurrentCoil, m_fCoilDirectionX, m_fCoilDirectionY, m_fCoilDirectionZ);

	}
	this->UpdateData(false);
	return true;

			//			this->m_nCoilType = pSns->m_nSnsrCoilType;
			//			this->m_nSnsrTypeIndex = pSns->m_nSnsrCoilType; 	

			//this->m_dEEGImpedance = pSns->m_fEEGImpedance;
			//this->m_dIOGain = pSns->m_dIoGain;
			//this->m_dIoOffSet = pSns->m_dIoOffset;
			//this->m_dProperGain = pSns->m_dProperGain;
			//this->m_dqGain = pSns->m_dqGain;
			//this->m_nGradOrderNo = pSns->m_nGradOrderNo;
			//this->m_nOriginRunNum = pSns->m_nOriginRunNum;
			//this->m_nStimPolarity = pSns->m_nStimpolarity;

			//coil
			//for coil;
			//this->m_nCurrentCoil= pSns->m_nCurrentCoils;
			//this->m_nCoilTurns = pSns->m_megCoilWork[m_nCurrentCoil].m_nNumTurns; 
			//this->m_dCoilArea= pSns->m_megCoilWork[m_nCurrentCoil].m_dArea ;
			//	
		//this->m_fCoilPositionX = m_megCoilWork[m_nCurrentCoil].m_dPositionA4[0];
		//this->m_fCoilPositionY = pSns->m_megCoilWork[m_nCurrentCoil].m_dPositionA4[1];
		//this->m_fCoilPositionZ = pSns->m_megCoilWork[m_nCurrentCoil].m_dPositionA4[2];
		//this->m_fCoilDirectionX = pSns->m_megCoilWork[m_nCurrentCoil].m_dOrientA4[0]; 
		//this->m_fCoilDirectionY = pSns->m_megCoilWork[m_nCurrentCoil].m_dOrientA4[1];
		//this->m_fCoilDirectionZ = pSns->m_megCoilWork[m_nCurrentCoil].m_dOrientA4[2];
		//
		//this->m_fHDCoilPositionX = pSns->m_megCoilHead[m_nCurrentCoil].m_dPositionA4[0];
		//this->m_fHDCoilPositionY =pSns->m_megCoilHead[m_nCurrentCoil].m_dPositionA4[1]; 
		//this->m_fHDCoilPositionZ = pSns->m_megCoilHead[m_nCurrentCoil].m_dPositionA4[2];
		//this->m_fHDCoilDirectionX = pSns->m_megCoilHead[m_nCurrentCoil].m_dOrientA4[0];
		//this->m_fHDCoilDirectionY = pSns->m_megCoilHead[m_nCurrentCoil].m_dOrientA4[1];
		//this->m_fHDCoilDirectionZ = pSns->m_megCoilHead[m_nCurrentCoil].m_dOrientA4[2];

}

int CDlgAcqMagsensorSetup::_dlg2data()
{
	this->UpdateData();
	if (!updateChnl()) return false;
	m_pMeAcgChnl->m_sNameShow = this->m_sShowName;

	CMEGSensorxj* pSns = m_pMeAcgChnl->getMEGSensorxj();
	if (pSns) {


		pSns->m_sNameRaw = this->m_sRawName;

		//for coil;
		pSns->setSnsPos(-1, m_nCurrentCoil, m_fCoilPositionX, m_fCoilPositionY, m_fCoilPositionZ);
		pSns->setSnsOrn(-1, m_nCurrentCoil, m_fCoilDirectionX, m_fCoilDirectionY, m_fCoilDirectionZ);

	}
	this->UpdateData(false);

	return true;

}

BOOL CDlgAcqMagsensorSetup::OnInitDialog()
{
	CDialog::OnInitDialog();
	//setup coil combo
	for (int i = 0; i < MAX_GRAD4SNS; i++) {
		CString s;
		s.Format(_T("Coil %d"), i + 1);
		this->m_cbCoilArray.AddString(s);
	}
	this->m_cbCoilArray.SetCurSel(0);
	this->_data2dlg();
	return TRUE;
	/*
	#define CHNL_TYPE_MEG_SNSR 1
	#define CHNL_TYPE_MEG_REF 2
	#define CHNL_TYPE_STIM	  3
	#define CHNL_TYPE_TIME    4
	#define CHNL_TYPE_BAD     5
	#define CHNL_TYPE_OTHER   6

	this->m_cbChannlType.InsertString(0,"Measure");
	this->m_cbChannlType.InsertString(1,"Reference");
	this->m_cbChannlType.InsertString(2,"Triggering");
	this->m_cbChannlType.InsertString(3,"Timing");
	this->m_cbChannlType.InsertString(4,"Others");
	//this->m_cbChannlType.InsertString(4,"Bad");
	if(this->m_pMDTrial){
	int i = this->m_pMDTrial->getChannType(i);
	switch(i){
	case CHNL_TYPE_MEG_SNSR:
	this->m_cbChannlType.SetCurSel(0);
	break;
	case CHNL_TYPE_MEG_REF:
	this->m_cbChannlType.SetCurSel(1);
	break;
	case CHNL_TYPE_STIM:
	this->m_cbChannlType.SetCurSel(2);
	break;
	case CHNL_TYPE_TIME:
	this->m_cbChannlType.SetCurSel(3);
	break;

	case CHNL_TYPE_BAD_MEG_SNSR:
	case CHNL_TYPE_BAD_EEG_SNSR:
	this->m_cbChannlType.SetCurSel(4);
	break;
	case CHNL_TYPE_OTHER:
	this->m_cbChannlType.SetCurSel(5);
	break;
	default:
	this->m_cbChannlType.SetCurSel(5);
	break;
	}
	}
	*/

}

void CDlgAcqMagsensorSetup::OnOK()
{

	this->_dlg2data();

	CDialog::OnOK();
}

void CDlgAcqMagsensorSetup::OnSelchangeCbChannelType()
{
	this->UpdateData();
	//int i = this->m_cbChannlType.GetCurSel();
	/*
	int i = this->m_cbChannlType.GetCurSel();
	switch(i){
	case 0:
	this->m_pMDTrial->setChannelType(CHNL_TYPE_MEG_SNSR,this->m_bShow,-1);
	break;
	case 1:
	this->m_pMDTrial->setChannelType(CHNL_TYPE_MEG_REF,this->m_bShow,-1);
	break;
	case 2:
	this->m_pMDTrial->setChannelType(CHNL_TYPE_STIM,this->m_bShow,-1);
	break;
	case 3:
	this->m_pMDTrial->setChannelType(CHNL_TYPE_TIME,this->m_bShow,-1);
	break;
	case 4:
	this->m_pMDTrial->setChannelType(CHNL_TYPE_OTHER,this->m_bShow,-1);
	break;

	case 4:
	this->m_pMDTrial->setChannelType(CHNL_TYPE_BAD,this->m_bShow,-1);
	break;
	}
	*/
}

void CDlgAcqMagsensorSetup::OnCbnSelchangeComboCoilSelect()
{
	this->m_nCurrentCoil = this->m_cbCoilArray.GetCurSel();
	this->_data2dlg();

}


void CDlgAcqMagsensorSetup::OnBnClickedOk()
{
	this->_dlg2data();
	CDialog::OnOK();
}


void CDlgAcqMagsensorSetup::OnEnChangeEditHdSensorPsnx()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
}

