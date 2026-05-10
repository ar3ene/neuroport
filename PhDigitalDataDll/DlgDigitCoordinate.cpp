// DlgDigitCoordinate.cpp : implementation file
//

#include "stdafx.h"
#include "..\PhDigitalDataDll\resourcePhDigitalDataDll.h"
#include "DlgDigitCoordinate.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitCoordinate dialog


CDlgDigitCoordinate::CDlgDigitCoordinate(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitCoordinate::IDD, pParent)
	, m_bAlignCenterRaw(FALSE)
	, m_bAlignCenterReslts(FALSE)
	, m_bRotateResults(FALSE)
{
	//{{AFX_DATA_INIT(CDlgDigitCoordinate)
	m_dDIDLocatX = 0.0;
	m_dDIDLocatY = 0.0;
	m_dDIDLocatZ = 0.0;
	m_alignCenterRawX = 0.0;
	m_alignCenterRawY = 0.0;
	m_alignCenterRawZ = 0.0;
	m_dDidAlignRatio = 0.0;
	m_dDIDRotateX = 0.0;
	m_dDIDRotateY = 0.0;
	m_dDIDRotateZ = 0.0;
	//}}AFX_DATA_INIT

	this->m_updtViewersCbk = NULL;
	this->m_pStatic3D = NULL;
	this->m_pDigitData9File = NULL;
	this->m_updtViewersCbk = NULL;
}


void CDlgDigitCoordinate::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgDigitCoordinate)
	DDX_Text(pDX, IDC_DIDC_LOCAT_X, m_dDIDLocatX);
	DDX_Text(pDX, IDC_DIDC_LOCAT_Y, m_dDIDLocatY);
	DDX_Text(pDX, IDC_DIDC_LOCAT_Z, m_dDIDLocatZ);
	DDX_Text(pDX, IDC_DIDC_ORIENT_X, m_alignCenterRawX);
	DDX_Text(pDX, IDC_DIDC_ORIENT_Y, m_alignCenterRawY);
	DDX_Text(pDX, IDC_DIDC_ORIENT_Z, m_alignCenterRawZ);
	DDX_Text(pDX, IDC_DIDC_ALIGN_RATIO, m_dDidAlignRatio);
	DDX_Text(pDX, IDC_DIDC_ROTATEX, m_dDIDRotateX);
	DDX_Text(pDX, IDC_DIDC_ROTATEY, m_dDIDRotateY);
	DDX_Text(pDX, IDC_DIDC_ROTATEZ, m_dDIDRotateZ);
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CK_ALIGN_CENTER_RAW, m_bAlignCenterRaw);
	DDX_Check(pDX, IDC_CK_MOVE_DIGIT_CENTER, m_bAlignCenterReslts);
	DDX_Check(pDX, IDC_CK_ROTATE_DIGIT_ORIENTATION, m_bRotateResults);
}


BEGIN_MESSAGE_MAP(CDlgDigitCoordinate, CDialog)
	//{{AFX_MSG_MAP(CDlgDigitCoordinate)
	ON_BN_CLICKED(IDC_DIDDC_APPLY, OnDiddcApply)
	ON_BN_CLICKED(IDC_BTN_FITVIEWRANGE2, OnBtnFitviewrange2)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_HEAD_CENTER, OnBnClickedBtnHeadCenter)
	ON_BN_CLICKED(IDC_BTN_DIGIT_ALIGN_CENTER_RESET, OnBnClickedBtnHeadCenterReset)
	ON_WM_SETFOCUS()
	ON_BN_CLICKED(IDC_DIDDC_UPDATE, OnBnClickedDiddcUpdate)
	ON_BN_CLICKED(IDC_BTN_DIGIT_ALIGN_CENTER_RAW_RESET, OnBnClickedBtnDigitAlignCenterRaw)
	ON_BN_CLICKED(IDC_BTN_DIGIT_ROTATE_RESET, OnBnClickedBtnDigitRotateReset)
	ON_BN_CLICKED(IDC_CK_ALIGN_CENTER_RAW, OnBnClickedCkAlignCenterRaw)
	ON_BN_CLICKED(IDC_CK_MOVE_DIGIT_CENTER, OnBnClickedCkAlignCenter)
	ON_BN_CLICKED(IDC_CK_ROTATE_DIGIT_ORIENTATION, OnBnClickedCkRotate)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitCoordinate message handlers

int CDlgDigitCoordinate::data2dlg()
{
	if(this->m_pDigitData9File){////
		this->m_dDidAlignRatio = this->m_pDigitData9File->m_dAlignRatio;
		this->m_dDIDLocatX = this->m_pDigitData9File->m_alignCenter.m_fLX;
		this->m_dDIDLocatY = this->m_pDigitData9File->m_alignCenter.m_fLY;
		this->m_dDIDLocatZ = this->m_pDigitData9File->m_alignCenter.m_fLZ;
		//convert radians to degrees;
		double r = 57.29577951;//(180/3.14159265358979);
		this->m_dDIDRotateX = this->m_pDigitData9File->m_rotateURdn.m_fLX*r;
		this->m_dDIDRotateY = this->m_pDigitData9File->m_rotateURdn.m_fLY*r;
		this->m_dDIDRotateZ = this->m_pDigitData9File->m_rotateURdn.m_fLZ*r;
		//convert the orientation as the raw center;
		this->m_alignCenterRawX = this->m_pDigitData9File->m_alignCenterRaw.m_fLX;
		this->m_alignCenterRawY = this->m_pDigitData9File->m_alignCenterRaw.m_fLY;
		this->m_alignCenterRawZ = this->m_pDigitData9File->m_alignCenterRaw.m_fLZ;

		this->m_bAlignCenterRaw = this->m_pDigitData9File->m_bAlignCenterRaw;
		this->m_bAlignCenterReslts = this->m_pDigitData9File->m_bAlignCenterResults;
		this->m_bRotateResults = this->m_pDigitData9File->m_bRotateResults;

		this->UpdateData(false);
	}
	return true;
}
int CDlgDigitCoordinate::dlg2data(void)
{
	if(this->m_pDigitData9File){
		this->UpdateData();
		this->m_pDigitData9File->m_dAlignRatio = this->m_dDidAlignRatio; 
		this->m_pDigitData9File->m_alignCenter.m_fLX = this->m_dDIDLocatX;
		this->m_pDigitData9File->m_alignCenter.m_fLY = this->m_dDIDLocatY; 
		this->m_pDigitData9File->m_alignCenter.m_fLZ = this->m_dDIDLocatZ;
		//convert radians to degrees;
		while(m_dDIDRotateX > 360){
			m_dDIDRotateX-= 360;
		}
		while(m_dDIDRotateY > 360){
			m_dDIDRotateY-= 360;
		}
		while(m_dDIDRotateZ > 360){
			m_dDIDRotateZ-= 360;
		}
		//degree to radian;
		double r  = 0.017453293;// (3.14159265358979/180.0)
		this->m_pDigitData9File->m_rotateURdn.m_fLX = this->m_dDIDRotateX*r; 
		this->m_pDigitData9File->m_rotateURdn.m_fLY = this->m_dDIDRotateY*r; 
		this->m_pDigitData9File->m_rotateURdn.m_fLZ = this->m_dDIDRotateZ*r;

		//convert the orientation as the raw center;
		this->m_pDigitData9File->m_alignCenterRaw.m_fLX =this->m_alignCenterRawX; 
		this->m_pDigitData9File->m_alignCenterRaw.m_fLY =this->m_alignCenterRawY; 
		this->m_pDigitData9File->m_alignCenterRaw.m_fLZ =this->m_alignCenterRawZ;


		this->m_pDigitData9File->m_bAlignCenterRaw =this->m_bAlignCenterRaw; 
		this->m_pDigitData9File->m_bAlignCenterResults = this->m_bAlignCenterReslts;
		this->m_pDigitData9File->m_bRotateResults = this->m_bRotateResults;

		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		return true;
	}
	return false;
}

void CDlgDigitCoordinate::OnDiddcApply() 
{
	if(this->m_pDigitData9File){
		this->dlg2data();
		this->_updateDataViewers();
		this->data2dlg();
	}
}

void CDlgDigitCoordinate::OnBtnFitviewrange2() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->autoFitData4Rnd();//m_cfAutoFitData4Rnd(NULL, FALSE);//autoFitDigitalDataIn3DScence(NULL, FALSE);
		this->_updateDataViewers();
		this->data2dlg();
	}
}

void CDlgDigitCoordinate::OnBnClickedOk()
{
	if(this->m_pDigitData9File){
		if(m_pDigitData9File->m_nFiducialPt < 5){
			::AfxMessageBox(_T("Please define at least 6 points first!"));
		}else{
			this->dlg2data();
		}
	}
	OnOK();
}

void CDlgDigitCoordinate::OnBnClickedBtnHeadCenter()
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->updateFiducialData2alignCenter();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateDataViewers();
		this->data2dlg();
	}
}

void CDlgDigitCoordinate::OnBnClickedBtnHeadCenterReset()
{
	if(this->m_pDigitData9File){
		this->m_dDIDLocatX=this->m_pDigitData9File->m_alignCenter.m_fLX = 0;
		this->m_dDIDLocatY=this->m_pDigitData9File->m_alignCenter.m_fLY= 0;
		this->m_dDIDLocatZ=this->m_pDigitData9File->m_alignCenter.m_fLZ= 0;
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateDataViewers();
		this->UpdateData(false);
	}
}

void CDlgDigitCoordinate::OnBnClickedBtnDigitAlignCenterRaw()
{
	this->m_alignCenterRawX = this->m_pDigitData9File->m_alignCenterRaw.m_fLX=0;
	this->m_alignCenterRawY = this->m_pDigitData9File->m_alignCenterRaw.m_fLY=0;
	this->m_alignCenterRawZ = this->m_pDigitData9File->m_alignCenterRaw.m_fLZ=0;
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateDataViewers();
	this->UpdateData(false);
}

void CDlgDigitCoordinate::OnBnClickedBtnDigitRotateReset()
{
	this->m_pDigitData9File->m_rotateURdn.m_fLX = this->m_dDIDRotateX=0; 
	this->m_pDigitData9File->m_rotateURdn.m_fLY = this->m_dDIDRotateY=0; 
	this->m_pDigitData9File->m_rotateURdn.m_fLZ = this->m_dDIDRotateZ=0;
	this->m_pDigitData9File->processAllRawData2FiducialCnt();
	this->_updateDataViewers();
	this->UpdateData(false);
}

void CDlgDigitCoordinate::OnSetFocus(CWnd* pOldWnd)
{
	CDialog::OnSetFocus(pOldWnd);
	this->data2dlg();

}
void CDlgDigitCoordinate::OnBnClickedDiddcUpdate()
{
	this->data2dlg();
}

int CDlgDigitCoordinate::_updateDataViewers(void)
{
	if(m_updtViewersCbk){
		return this->m_updtViewersCbk(false);
	}
	return false;
}


void CDlgDigitCoordinate::OnBnClickedCkAlignCenterRaw()
{
	this->dlg2data();
	this->_updateDataViewers();
	this->data2dlg();

}

void CDlgDigitCoordinate::OnBnClickedCkAlignCenter()
{
	this->dlg2data();
	this->_updateDataViewers();
	this->data2dlg();
}

void CDlgDigitCoordinate::OnBnClickedCkRotate()
{
	this->dlg2data();
	this->_updateDataViewers();
	this->data2dlg();
}
