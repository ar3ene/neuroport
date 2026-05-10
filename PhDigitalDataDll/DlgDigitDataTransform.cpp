// DlgDigitDataTransform.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgDigitDataTransform.h"
//#include "../PhDigitalDataDll/Resource.h" //jing

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitDataTransform dialog


CDlgDigitDataTransform::CDlgDigitDataTransform(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitDataTransform::IDD, pParent)
	, m_bX2Y(FALSE)
	, m_bX2Z(FALSE)
	, m_bY2Z(FALSE)
	, m_bReverseX(FALSE)
	, m_bReverseY(FALSE)
	, m_bReverseZ(FALSE)
{
	//{{AFX_DATA_INIT(CDlgDigitDataTransform)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	this->m_pDigitData9File = NULL;
	this->m_updtViewersCbk = NULL;
}


void CDlgDigitDataTransform::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgDigitDataTransform)
	// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
	DDX_Check(pDX, IDC_CK_X2Y, m_bX2Y);
	DDX_Check(pDX, IDC_CK_X2Z, m_bX2Z);
	DDX_Check(pDX, IDC_CK_Y2Z, m_bY2Z);
	DDX_Check(pDX, IDC_CK_REVERSEX, m_bReverseX);
	DDX_Check(pDX, IDC_CK_REVERSEY, m_bReverseY);
	DDX_Check(pDX, IDC_CK_REVERSEZ, m_bReverseZ);
}


BEGIN_MESSAGE_MAP(CDlgDigitDataTransform, CDialog)
	//{{AFX_MSG_MAP(CDlgDigitDataTransform)
	ON_BN_CLICKED(IDC_BTN_REVERSEX, OnBtnReversex)
	ON_BN_CLICKED(IDC_BTN_REVERSEY, OnBtnReversey)
	ON_BN_CLICKED(IDC_BTN_REVERSEZ, OnBtnReversez)
	ON_BN_CLICKED(IDC_BTN_FLIPX2Y, OnBtnFlipx2y)
	ON_BN_CLICKED(IDC_BTN_FLIPX2Z, OnBtnFlipx2z)
	ON_BN_CLICKED(IDC_BTN_FLIPY2Z, OnBtnFlipy2z)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_TRANSFORM_APPLY, OnBnClickedTransformApply)
	ON_BN_CLICKED(IDC_TRANSFORM_OK, OnBnClickedTransformOk)
	ON_BN_CLICKED(IDC_ESTIMATE_FIDUCIAL_PTS, OnBnClickedEstimateFiducialPts)
	ON_BN_CLICKED(IDC_CK_REVERSEX, OnBnClickedCkReversex)
	ON_BN_CLICKED(IDC_CK_REVERSEY, OnBnClickedCkReversey)
	ON_BN_CLICKED(IDC_CK_REVERSEZ, OnBnClickedCkReversez)
	ON_BN_CLICKED(IDC_CK_X2Y, OnBnClickedCkX2y)
	ON_BN_CLICKED(IDC_CK_X2Z, OnBnClickedCkX2z)
	ON_BN_CLICKED(IDC_CK_Y2Z, OnBnClickedCkY2z)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitDataTransform message handlers

int CDlgDigitDataTransform::data2dlg(void)
{
	if(this->m_pDigitData9File){
		this->m_bReverseX = this->m_pDigitData9File->m_bReverseX;
		this->m_bReverseY = this->m_pDigitData9File->m_bReverseY;
		this->m_bReverseZ = this->m_pDigitData9File->m_bReverseZ;
		this->m_bX2Y = this->m_pDigitData9File->m_bX2Y;
		this->m_bX2Z = this->m_pDigitData9File->m_bX2Z;
		this->m_bY2Z = this->m_pDigitData9File->m_bY2Z;
		this->UpdateData(false);
	}
	return true;
}

int CDlgDigitDataTransform::dlg2data(void)
{
	if(this->m_pDigitData9File){
		this->UpdateData();
		this->m_pDigitData9File->m_bReverseX=this->m_bReverseX; 
		this->m_pDigitData9File->m_bReverseY=this->m_bReverseY; 
		this->m_pDigitData9File->m_bReverseZ=this->m_bReverseZ; 
		this->m_pDigitData9File->m_bX2Y=this->m_bX2Y; 
		this->m_pDigitData9File->m_bX2Z=this->m_bX2Z; 
		this->m_pDigitData9File->m_bY2Z=this->m_bY2Z;
	}
	return true;
}

void CDlgDigitDataTransform::OnBtnReversex() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->reverseXall();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBtnReversey() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->reverseYall();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBtnReversez() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->reverseZall();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBtnFlipx2y() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->flipX2Yall();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBtnFlipx2z() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->flipX2Zall();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBtnFlipy2z() 
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->flipY2Zall();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBnClickedTransformApply()
{
	if(this->m_pDigitData9File){
		this->dlg2data();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();
	}
}

void CDlgDigitDataTransform::OnBnClickedTransformOk()
{
	OnBnClickedTransformApply();
	CDialog::OnOK();
}

void CDlgDigitDataTransform::OnBnClickedEstimateFiducialPts()
{
	if(this->m_pDigitData9File){
		this->m_pDigitData9File->updateRawFiduialData2AlignCenterRaw();
		this->m_pDigitData9File->processAllRawData2FiducialCnt();
		this->_updateViewers();
		this->data2dlg();

	}
}

int CDlgDigitDataTransform::_updateViewers(void)
{
	if(this->m_updtViewersCbk){
		return this->m_updtViewersCbk(false);
	}
	return false;
}

void CDlgDigitDataTransform::OnBnClickedCkReversex()
{
	this->dlg2data();
	if(this->m_pDigitData9File){
		m_pDigitData9File->processAllRawData2FiducialCnt();
	}
	this->_updateViewers();
	this->data2dlg();

}

void CDlgDigitDataTransform::OnBnClickedCkReversey()
{
	this->dlg2data();
	if(this->m_pDigitData9File){
		m_pDigitData9File->processAllRawData2FiducialCnt();
	}
	this->_updateViewers();
		this->data2dlg();
}

void CDlgDigitDataTransform::OnBnClickedCkReversez()
{
	this->dlg2data();
	if(this->m_pDigitData9File){
		m_pDigitData9File->processAllRawData2FiducialCnt();
	}
	this->_updateViewers();
	this->data2dlg();
}

void CDlgDigitDataTransform::OnBnClickedCkX2y()
{
	this->dlg2data();
	if(this->m_pDigitData9File){
		m_pDigitData9File->processAllRawData2FiducialCnt();
	}
	this->_updateViewers();
	this->data2dlg();
}

void CDlgDigitDataTransform::OnBnClickedCkX2z()
{
	this->dlg2data();
	if(this->m_pDigitData9File){
		m_pDigitData9File->processAllRawData2FiducialCnt();
	}
	this->_updateViewers();
	this->data2dlg();
}

void CDlgDigitDataTransform::OnBnClickedCkY2z()
{
	this->dlg2data();
	if(this->m_pDigitData9File){
		m_pDigitData9File->processAllRawData2FiducialCnt();
	}
	this->_updateViewers();
	this->data2dlg();
}
