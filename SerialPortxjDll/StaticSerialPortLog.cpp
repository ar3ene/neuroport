// StaticSerialPortLog.cpp : implementation file
//

#include "stdafx.h"
#include "stdafx.h"
#include "StaticSerialPortLog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CStaticSerialPortLog

CStaticSerialPortLog::CStaticSerialPortLog()
: m_nColorType(0)
{
	this->m_colorA[0] = 0x000000FF;
	this->m_colorA[1] = 0x0000FF00;
	this->m_colorA[2] = 0x00FF0000;

	this->m_colorB[0] = 0x00FF0000;
	this->m_colorB[1] = 0x0000FF00;
	this->m_colorB[2] = 0x000000FF;

	this->m_colorB[0] = 0x00FF0000;
	this->m_colorB[2] = 0x000000FF;
	this->m_colorB[1] = 0x0000FF00;
	this->m_nColorStage = 0;
}

CStaticSerialPortLog::~CStaticSerialPortLog()
{
}


BEGIN_MESSAGE_MAP(CStaticSerialPortLog, CStatic)
	//{{AFX_MSG_MAP(CStaticSerialPortLog)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CStaticSerialPortLog message handlers

void CStaticSerialPortLog::OnPaint() 
{
	CPaintDC dc(this); // device context for painting

	CRect r;
	this->GetClientRect(&r);
	switch(this->m_nColorType){
		case 0:
			this->drawFlag(dc,r,this->m_colorA);
			break;
		case 1:
			this->drawFlag(dc,r,this->m_colorB);
			break;
		default:
			this->drawFlag(dc,r,this->m_colorC);
			break;
	}

	/*
	//int h = r.Height();

	CRect r1;
	r1.left=0;
	r1.top =0;
	r1.right = r.right;
	r1.bottom = r.bottom/3;
	if(this->m_nColorStage >= SPLOG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r1,this->m_colorA[this->m_nColorStage]);
	this->m_nColorStage++;


	CRect r2;
	r2.left=0;
	r2.top =r1.bottom;
	r2.right = r.right;
	r2.bottom = r.bottom*2/3;
	if(this->m_nColorStage >= SPLOG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r2,this->m_colorA[this->m_nColorStage]);
	this->m_nColorStage++;

	CRect r3;
	r3.left=0;
	r3.top =r2.bottom;
	r3.right = r.right;
	r3.bottom = r.bottom;
	if(this->m_nColorStage >= SPLOG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r3,this->m_colorA[this->m_nColorStage]);
	//this->m_nColorStage++;
	*/
}

int CStaticSerialPortLog::set3Colors(int i, COLORREF c1 , COLORREF c2 , COLORREF c3)
{
	switch(i){
		case 0:
			this->m_colorA[0] = c1;
			this->m_colorA[1] = c2;
			this->m_colorA[2] = c3;
			break;
		case 1:
			this->m_colorB[0] = c1;
			this->m_colorB[1] = c2;
			this->m_colorB[2] = c3;
			break;
		case 2:
			this->m_colorC[0] = c1;
			this->m_colorC[1] = c2;
			this->m_colorC[2] = c3;
			break;
	}
	return 0;
}

int CStaticSerialPortLog::drawFlag(CDC& dc, CRect& r, COLORREF* pCA)
{

	CRect r1;
	r1.left=0;
	r1.top =0;
	r1.right = r.right/3;
	r1.bottom = r.bottom;
	if(this->m_nColorStage >= SPLOG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r1,pCA[this->m_nColorStage]);
	this->m_nColorStage++;


	CRect r2;
	r2.left=r1.right;
	r2.top =0;
	r2.right = r.right*2/3;
	r2.bottom = r.bottom;
	if(this->m_nColorStage >= SPLOG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r2,pCA[this->m_nColorStage]);
	this->m_nColorStage++;

	CRect r3;
	r3.left=r2.right;
	r3.top =0;
	r3.right = r.right;
	r3.bottom = r.bottom;
	if(this->m_nColorStage >= SPLOG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r3,pCA[this->m_nColorStage]);
	//this->m_nColorStage++;

	return true;
}
