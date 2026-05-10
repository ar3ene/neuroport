// StaticWorkingFlag.cpp : implementation file
//

#include "stdafx.h"
#include "StaticWorkingFlag.h"


// CStaticWorkingFlag

IMPLEMENT_DYNAMIC(CStaticWorkingFlag, CStatic)

CStaticWorkingFlag::CStaticWorkingFlag()
: m_nColorType(0)
, m_flagOrientation(FLAG_AUTO_SELECT)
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

CStaticWorkingFlag::~CStaticWorkingFlag()
{
}


BEGIN_MESSAGE_MAP(CStaticWorkingFlag, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CStaticWorkingFlag message handlers




void CStaticWorkingFlag::OnPaint()
{
	CPaintDC dc(this);
	CRect r;
	this->GetClientRect(&r);
	switch (m_flagOrientation){
	case FLAG_WIDX_HORIZONTAL:
		drawWx(dc, r);
		break;
	case FLAG_WIDX_VERTICAL:
		drawHy(dc, r);
		break;
	default: //case FLAG_AUTO_SELECT:
		if (r.Width() > r.Height()){
			drawWx(dc, r);
		}
		else{
			drawHy(dc, r);
		}
	}
 
}


int CStaticWorkingFlag::set3Colors(int i, COLORREF c1, COLORREF c2, COLORREF c3)
{
	switch (i){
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

int CStaticWorkingFlag::drawFlagWx(CDC& dc, CRect& r, COLORREF* pCA)
{

	CRect r1;
	r1.left = 0;
	r1.top = 0;
	r1.right = r.right / 3;
	r1.bottom = r.bottom;
	if (this->m_nColorStage >= WORKING_FLAG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r1, pCA[this->m_nColorStage]);
	this->m_nColorStage++;


	CRect r2;
	r2.left = r1.right;
	r2.top = 0;
	r2.right = r.right * 2 / 3;
	r2.bottom = r.bottom;
	if (this->m_nColorStage >= WORKING_FLAG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r2, pCA[this->m_nColorStage]);
	this->m_nColorStage++;

	CRect r3;
	r3.left = r2.right;
	r3.top = 0;
	r3.right = r.right;
	r3.bottom = r.bottom;
	if (this->m_nColorStage >= WORKING_FLAG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r3, pCA[this->m_nColorStage]);
	//this->m_nColorStage++;

	return true;
}

int CStaticWorkingFlag::drawFlagHy(CDC& dc, CRect& r, COLORREF* pCA)
{

	CRect r1;
	r1.left = 0;
	r1.top = 0;
	r1.right = r.right;
	r1.bottom = r.bottom / 3;
	if (this->m_nColorStage >= WORKING_FLAG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r1, pCA[this->m_nColorStage]);
	this->m_nColorStage++;


	CRect r2;
	r2.left = 0;
	r2.top = r1.bottom;
	r2.right = r.right;
	r2.bottom = r.bottom * 2 / 3;
	if (this->m_nColorStage >= WORKING_FLAG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r2, pCA[this->m_nColorStage]);
	this->m_nColorStage++;

	CRect r3;
	r3.left = 0;
	r3.top = r2.bottom;
	r3.right = r.right;
	r3.bottom = r.bottom;
	if (this->m_nColorStage >= WORKING_FLAG_COLOR){
		this->m_nColorStage = 0;
	}
	dc.FillSolidRect(&r3, pCA[this->m_nColorStage]);
	//this->m_nColorStage++;

	return true;
}


int CStaticWorkingFlag::drawWx(CDC& dc, CRect& r)
{
	switch (this->m_nColorType){
	case 0:
		this->drawFlagWx(dc, r, this->m_colorA);
		break;
	case 1:
		this->drawFlagWx(dc, r, this->m_colorB);
		break;
	default:
		this->drawFlagWx(dc, r, this->m_colorC);
		break;
	}

	return true;
}

int CStaticWorkingFlag::drawHy(CDC& dc, CRect& r)
{
	switch (this->m_nColorType){
	case 0:
		this->drawFlagHy(dc, r, this->m_colorA);
		break;
	case 1:
		this->drawFlagHy(dc, r, this->m_colorB);
		break;
	default:
		this->drawFlagHy(dc, r, this->m_colorC);
		break;
	}

	return true;
}
