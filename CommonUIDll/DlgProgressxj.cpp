// DlgProgressxj.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "DlgProgressxj.h"
//
//#ifdef _DEBUG
//#define new DEBUG_NEW
//#undef THIS_FILE
//static char THIS_FILE[] = __FILE__;
//#endif
//
///////////////////////////////////////////////////////////////////////////////
//// CDlgProgressxj dialog
//

CDlgProgressxj::CDlgProgressxj(CWnd* pParent /*=NULL*/)
	: CDialog(CDlgProgressxj::IDD, pParent)
	//, m_pnCancel(NULL)
	, m_nPositLow(0)
	, m_nPositHigh(0)
	, m_nPositCrnt(0)
{
	//{{AFX_DATA_INIT(CDlgProgressxj)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CDlgProgressxj::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDlgProgressxj)
	DDX_Control(pDX, IDC_PROGRESS_SIGN, m_ctlProgressSign);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CDlgProgressxj, CDialog)
	//{{AFX_MSG_MAP(CDlgProgressxj)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
//	ON_BN_CLICKED(IDC_BTN_CANCEL, OnBnClickedBtnCancel)
	//ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDlgProgressxj message handlers

int CDlgProgressxj::setRange(int low, int high)
{
	this->m_nPositLow = low;
	this->m_nPositHigh = high;
	//this->m_ctlProgressSign.SetRange32(low, high);
	return true;
}

int CDlgProgressxj::setPosition(int pos)
{
	this->m_nPositCrnt = pos;
	///this->m_ctlProgressSign.SetPos(pos);
	return true;//
}


BOOL CDlgProgressxj::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	switch(message){
	case WMU_PROGRESSXJ_RNG:
		this->m_ctlProgressSign.SetRange32(this->m_nPositLow,this->m_nPositHigh);
 		return true;
		break;
	case WMU_PROGRESSXJ_CRNT:
		this->m_ctlProgressSign.SetPos(this->m_nPositCrnt);
 		return true;
		break;
	}

	return CDialog::OnWndMsg(message, wParam, lParam, pResult);
}
