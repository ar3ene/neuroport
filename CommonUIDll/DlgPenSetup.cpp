// DlgPenSetup.cpp : implementation file
//

#include "stdafx.h"
#include "resourceCommonUIDll.h"
 #include "DlgPenSetup.h"
 
//#include "resource.h"

#define  PS_SOLID_0      _T("Solid")
#define  PS_DASH_1       _T("Dash")
#define  PS_DOT_2        _T("Dot")
#define  PS_DASHDOT_3    _T("Dashdot")
#define  PS_DASHDOTDOT_4 _T("Dashdotdot")


CDlgPenSetup::CDlgPenSetup(CWnd* pParent /*=NULL*/)
	: CDialog(IDD_PEN_SETUP, pParent)
	//: CDialog(CDlgPenSetup::IDD, pParent)
{

	//this->m_pMegData = NULL;
	//this->m_pMegDrawxj = NULL;
	this->m_pView = NULL;
	this->m_color = RGB(0,0,0);
	this->m_nPenStyle = PS_SOLID;
	this->m_nPenWidth = 1;

	this->m_pPenSet = NULL;
}


void CDlgPenSetup::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
 	DDX_Control(pDX, IDC_CB__PW_DRAWLINE, m_cbPenWidth);
	DDX_Control(pDX, IDC_CB__PS_DRAWLINE, m_cbPenStyle);
	DDX_Control(pDX, IDC_BTN_COLOR, m_btnSetColor);
}


BEGIN_MESSAGE_MAP(CDlgPenSetup, CDialog)
 	ON_BN_CLICKED(IDC_BTN_COLOR, OnBtnColor)
	ON_BN_CLICKED(IDC_BTN_UPDATE, OnBtnUpdate)
	ON_CBN_SELCHANGE(IDC_CB__PS_DRAWLINE, OnSelchangeCbPsDrawline)
	ON_CBN_SELCHANGE(IDC_CB__PW_DRAWLINE, OnSelchangeCbPwDrawline)
 	ON_WM_DRAWITEM()
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgPenSetup message handlers

BOOL CDlgPenSetup::OnInitDialog() 
{
	CDialog::OnInitDialog();


	this->initPenStyle();
	this->initPenWidth();

	if(m_pPenSet){
		LOGPEN lpen;
		this->m_pPenSet->GetLogPen(&lpen);
		this->m_btnSetColor.m_color = this->m_color = lpen.lopnColor;
	}else{
		this->m_btnSetColor.m_color = this->m_color;
	}

	return TRUE;  
}

int CDlgPenSetup::initPenStyle()
{
	/*
#define  PS_SOLID_0 "Solid"
#define  PS_DASH_1 "Dash"
#define  PS_DOT_2 "Dot"
#define  PS_DASHDOT_3 "Dashdot"
#define  PS_DASHDOTDOT_4 "Dashdotdot"
	*/
	this->m_cbPenStyle.InsertString(0, PS_SOLID_0);	 // PS_SOLID
	this->m_cbPenStyle.InsertString(1,PS_DASH_1);
	this->m_cbPenStyle.InsertString(2,PS_DOT_2);
	this->m_cbPenStyle.InsertString(3,PS_DASHDOT_3);
	this->m_cbPenStyle.InsertString(4,PS_DASHDOTDOT_4);

	if(m_pPenSet){
		LOGPEN lpen;
		this->m_pPenSet->GetLogPen(&lpen);
		this->m_cbPenStyle.SetCurSel(lpen.lopnStyle);
	}else{
		this->m_cbPenStyle.SetCurSel(PS_SOLID);
	}
	return true;
}

int CDlgPenSetup::initPenWidth()
{
	for(int i=1; i < 10; i++){
		CString s;
		s.Format(_T("%d"), i);
		this->m_cbPenWidth.InsertString(0-1,s);//(s);
	}
 	if(m_pPenSet){
		LOGPEN lpen;
		this->m_pPenSet->GetLogPen(&lpen);
		this->m_cbPenWidth.SetCurSel(lpen.lopnWidth.x-1);
	}else{
		this->m_cbPenWidth.SetCurSel(0);
	}
 	return true;
}

int CDlgPenSetup::updatePenStyle()
{
	/*
#define  PS_SOLID_0 "Solid"
#define  PS_DASH_1 "Dash"
#define  PS_DOT_2 "Dot"
#define  PS_DASHDOT_3 "Dashdot"
#define  PS_DASHDOTDOT_4 "Dashdotdot"
	*/

	int si = this->m_cbPenStyle.GetCurSel();
	switch(si){
	case 0:
		this->m_nPenStyle = PS_SOLID;
		break;
	case 1:
		this->m_nPenStyle = PS_DASH;
		break;
	case 2:
		this->m_nPenStyle = PS_DOT;
		break;
	case 3:
		this->m_nPenStyle = PS_DASHDOT;
		break;
	case 4:
		this->m_nPenStyle = PS_DASHDOTDOT;
		break;
	}

	return true;
}

int CDlgPenSetup::updatePenWidth()
{
	/*
	char buf[128];
	this->m_cbPenWidth.GetWindowText(buf, sizeof(buf));
	int wide = 1;
	::sscanf(buf,"%d"),&wide);
	if((wide < 1) ||(wide > 40)) return false;
	this->m_nPenWidth = wide;
	TRACE(_T("Pen width:%d\n"), wide);
	*/
	int si = this->m_cbPenWidth.GetCurSel();
	this->m_nPenWidth = si+1;


	return true;
}

void CDlgPenSetup::OnBtnColor() 
{
	static COLORREF acrCustClr[16]; // array of custom colors 
	//	static DWORD rgbCurrent;        // initial color selection

	CHOOSECOLOR cc;                 // common dialog box structure 
	// Initialize CHOOSECOLOR 
	ZeroMemory(&cc, sizeof(CHOOSECOLOR));
	cc.lStructSize = sizeof(CHOOSECOLOR);
	cc.hwndOwner = this->GetSafeHwnd();
	cc.lpCustColors = (LPDWORD) acrCustClr;
	if(m_pPenSet){
		LOGPEN lpen;
		this->m_pPenSet->GetLogPen(&lpen);
		cc.rgbResult = lpen.lopnColor;
	}else{
		cc.rgbResult = this->m_color;
	}
	cc.Flags = CC_FULLOPEN | CC_RGBINIT;
 
	if (::ChooseColor(&cc)==TRUE) {
		this->m_color = cc.rgbResult; 
		this->m_btnSetColor.m_color = this->m_color;
		this->m_btnSetColor.Invalidate();

		this->updatePenStyle();
		this->updatePenWidth();
		this->getNewPen();
		if(this->m_pView){
			this->m_pView->Invalidate();
		}
		/*this->Invalidate();
		CRect r;
		this->m_btnSetColor.GetClientRect(r);
		CDC *pDC = this->m_btnSetColor.GetDC();
		pDC->FillSolidRect(r,this->m_color);
		this->m_btnSetColor.ReleaseDC(pDC);
		*/
	}
	
}

void CDlgPenSetup::OnBtnUpdate() 
{
	this->UpdateData();
	//TRACE(_T("select:%s \n"), s);
	this->updatePenStyle();
	this->updatePenWidth();
	this->getNewPen();

	//if (m_pMegData){
	//	m_pMegData->m_bDataModify4Redraw = true;
	//}
	if(this->m_pView){
		this->m_pView->Invalidate();
	}

	CDialog::OnOK();	
}

void CDlgPenSetup::OnOK() 
{
	this->UpdateData();
	//TRACE(_T("select:%s \n"), s);
	this->updatePenStyle();
	this->updatePenWidth();
	this->getNewPen();

	
	CDialog::OnOK();
}

int CDlgPenSetup::getNewPen()
{
	//if(this->m_pMegDrawxj){
	//	this->m_pMegDrawxj->m_penWvFmGood.DeleteObject();
	//	this->m_pMegDrawxj->m_penWvFmGood.CreatePen(m_nPenStyle,m_nPenWidth,m_color);
	//}
  	if(m_pPenSet){
		this->m_pPenSet->DeleteObject();
		this->m_pPenSet->CreatePen(m_nPenStyle,m_nPenWidth,m_color);
 	} 
	return true;
}

void CDlgPenSetup::OnSelchangeCbPsDrawline() 
{
	this->UpdateData();
	//TRACE(_T("select:%s \n"), s);
	this->updatePenStyle();
	this->updatePenWidth();
	this->getNewPen();
	if(this->m_pView){
		this->m_pView->Invalidate();
	}

}

void CDlgPenSetup::OnSelchangeCbPwDrawline() 
{
	this->UpdateData();
	//TRACE(_T("select:%s \n"), s);
	this->updatePenStyle();
	this->updatePenWidth();
	this->getNewPen();
	if(this->m_pView){
		this->m_pView->Invalidate();
	}
	
}

void CDlgPenSetup::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	if(nIDCtl == IDC_BTN_COLOR){
		return;
	}

	CDialog::OnDrawItem(nIDCtl, lpDrawItemStruct);
}
