// ButtonColor.cpp : implementation file
//

#include "stdafx.h"
//#include "	\ add additional includes here"
#include "ButtonColor.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CButtonColor

CButtonColor::CButtonColor()
{
	this->m_color = RGB(255,0,0);
}

CButtonColor::~CButtonColor()
{
}


BEGIN_MESSAGE_MAP(CButtonColor, CButton)
	//{{AFX_MSG_MAP(CButtonColor)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CButtonColor message handlers

void CButtonColor::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	
	CRect r;
	this->GetClientRect(&r);
	dc.FillSolidRect(r,this->m_color);
	
	// Do not call CButton::OnPaint() for painting messages
}
