// DlgDigitData2DVeiwer.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgDigitData2DVeiwer.h"
#include "../PhDigitalDataDll/resourcePhDigitalDataDll.h" //jing

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitData2DVeiwer dialog


CDlgDigitData2DVeiwer::CDlgDigitData2DVeiwer(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgDigitData2DVeiwer::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDlgDigitData2DVeiwer)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	this->m_pDigit9File = NULL;
	this->m_nButtonH = 30;
	this->m_bContrainProportion = true;
	this->m_nDigitStage = DIGIT_STAGE_PRE;
}


void CDlgDigitData2DVeiwer::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgDigitData2DVeiwer)
	DDX_Control(pDX, IDC_CK_CONSTRAIN_PROPORTION, m_ckConstrainProportion);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgDigitData2DVeiwer, CDialog)
	//{{AFX_MSG_MAP(CDlgDigitData2DVeiwer)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_CK_CONSTRAIN_PROPORTION, OnCkConstrainProportion)
	ON_COMMAND(IDR_MDD2D_OPTION_CONSTPROP, OnMdd2dOptionConstprop)
	ON_UPDATE_COMMAND_UI(IDR_MDD2D_OPTION_CONSTPROP, OnUpdateMdd2dOptionConstprop)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgDigitData2DVeiwer message handlers

BOOL CDlgDigitData2DVeiwer::OnInitDialog() 
{
	CDialog::OnInitDialog();

	if(this->m_bContrainProportion){
		this->m_ckConstrainProportion.SetCheck(false);
	}
	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

void CDlgDigitData2DVeiwer::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	CRect r;
	this->GetClientRect(&r);

	r.top += this->m_nButtonH;
	dc.FillSolidRect(r,0x00FF0000);

	if(!this->m_pDigit9File) return;
	this->m_nDigitStage = this->m_pDigit9File->m_nDigitStage;

	switch(this->m_nDigitStage){
	case DIGIT_STAGE_PRE:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Ready"), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_OPENPH:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Polhemus is connected"), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_LEFT:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Define fiducial point: LEFT "), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_RIGHT:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Define fiducial point: RIGHT"), r,DT_CENTER|DT_VCENTER);
		break;
	case  DIGIT_STAGE_FRONT:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Define fiducial point:NASION"), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_TOP:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Define fiducial point: NLRITB[4]"), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_BACK:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Define fiducial point: INION"), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_BOTTOM:
		dc.SetTextColor(0x000000FF);
		dc.DrawText(_T("Define fiducial point: NOSE"), r,DT_CENTER|DT_VCENTER);
		break;
	case DIGIT_STAGE_FIDUCIALDONE:
	default:
		this->draw3Rect(&dc);
		this->m_pDigit9File->draw2DView(&dc,this->Rxy,this->Rxz,this->Ryz);
		break;
	}
	
	// Do not call CDialog::OnPaint() for painting messages
}

void CDlgDigitData2DVeiwer::OnSize(UINT nType, int cx, int cy) 
{
	CDialog::OnSize(nType, cx, cy);

	
	int W = cx/4;//fit 3Rect and interval;
	int H = cy-this->m_nButtonH;//cy/2-this->m_nButtonH
	if(this->m_bContrainProportion){
		if(H > W) H = W;
		else W = H;//keep constant;
	}
	int Y = (cy - H)/2;
	this->Rxy = CRect(W/4, Y, W+W/4, H+Y);
	this->Rxz = CRect((W+2*(W/4)),Y, W+(W+2*(W/4)), H+Y);
	this->Ryz = CRect((2*W+3*(W/4)),Y, W+(2*W+3*(W/4)), H+Y);

	this->Invalidate();
}

int CDlgDigitData2DVeiwer::draw3Rect(CDC *pDC)
{


	pDC->SetTextColor(0x00FF00FF);
	//draw text;
	this->Rxy.InflateRect(8, 8);
	pDC->TextOut(Rxy.CenterPoint().x - 16, Rxy.CenterPoint().y + Rxy.Height()/2 + 10, _T("X - Y"));

	this->Rxz.InflateRect(8, 8);
	pDC->TextOut(Rxz.CenterPoint().x - 16, Rxz.CenterPoint().y + Rxz.Height()/2 + 10, _T("X - Z"));

	this->Ryz.InflateRect(8, 8);
	pDC->TextOut(Ryz.CenterPoint().x - 16, Ryz.CenterPoint().y + Ryz.Height()/2 + 10, _T("Y - Z"));

	//fill rectangle;
	pDC->FillSolidRect(&Rxy, 0x0000F0F0);
	this->Rxy.DeflateRect(4, 4);
	pDC->FillSolidRect(&Rxy, 0x00000000);
	this->Rxy.DeflateRect(4, 4);

	pDC->FillSolidRect(&Rxz, 0x0000F0F0);
	this->Rxz.DeflateRect(4, 4);
	pDC->FillSolidRect(&Rxz, 0x00000000);
	this->Rxz.DeflateRect(4, 4);

	pDC->FillSolidRect(&Ryz, 0x0000F0F0);
	this->Ryz.DeflateRect(4, 4);
	pDC->FillSolidRect(&Ryz, 0x00000000);
	this->Ryz.DeflateRect(4, 4);
		return true;

}

void CDlgDigitData2DVeiwer::OnCkConstrainProportion() 
{
	if(this->m_ckConstrainProportion.GetCheck()){
		this->m_bContrainProportion = true;
	}else{
		this->m_bContrainProportion = false;
	}

	int Y = Rxy.top;
	int W = Rxy.Width();
	int H = Rxy.Height();
	if(this->m_bContrainProportion){
		if(H > W) H = W;
		else W = H;//keep constant;
	}
	this->Rxy = CRect(W/4, Y, W+W/4, H+Y);
	this->Rxz = CRect((W+2*(W/4)),Y, W+(W+2*(W/4)), H+Y);
	this->Ryz = CRect((2*W+3*(W/4)),Y, W+(2*W+3*(W/4)), H+Y);

	this->Invalidate();
}

void CDlgDigitData2DVeiwer::OnMdd2dOptionConstprop() 
{

	if(!this->m_bContrainProportion){
		this->m_bContrainProportion = true;
	}else{
		this->m_bContrainProportion = false;
	}

	int Y = Rxy.top;
	int W = Rxy.Width();
	int H = Rxy.Height();
	if(this->m_bContrainProportion){
		if(H > W) H = W;
		else W = H;//keep constant;
	}
	this->Rxy = CRect(W/4, Y, W+W/4, H+Y);
	this->Rxz = CRect((W+2*(W/4)),Y, W+(W+2*(W/4)), H+Y);
	this->Ryz = CRect((2*W+3*(W/4)),Y, W+(2*W+3*(W/4)), H+Y);

	this->Invalidate();
}

void CDlgDigitData2DVeiwer::OnUpdateMdd2dOptionConstprop(CCmdUI* pCmdUI) 
{
	if(this->m_bContrainProportion){
		pCmdUI->SetCheck(true);
	}else{
		pCmdUI->SetCheck(false);
	}
	
}
