// StaticAcqFlag.cpp : implementation file
//

#include "pch.h"  
#include "MeAcq.h"
#include "StaticAcqFlag.h"


// CStaticAcqFlag

IMPLEMENT_DYNAMIC(CStaticAcqFlag, CStatic)

CStaticAcqFlag::CStaticAcqFlag()
: m_pnAcqStage(NULL)
, m_nAcqFlagTime(0)
, m_nFlushIntvl(ACT_TIME_ACQFLAG)
{
	this->m_colorNone[0] = RGB(0, 0, 0); //black to gray
	this->m_colorNone[1] = RGB(50, 50, 50);
	this->m_colorNone[2] = RGB(125, 125, 125);

	this->m_colorReady[0] = RGB(50,0,0);  //weak green, red and gray;
	this->m_colorReady[1] = RGB(0,50,50);
	this->m_colorReady[2] = RGB(125,125,125);

	this->m_colorFindHdwr[0] = RGB(255, 0, 0); //red, green, blue;
	this->m_colorFindHdwr[1] = RGB(0, 255, 0);
	this->m_colorFindHdwr[2] = RGB(0, 0, 255);

	this->m_colorFoundHdwrOk[0] = RGB(0, 125, 0); //green;
	this->m_colorFoundHdwrOk[1] = RGB(0, 200, 0); 
	this->m_colorFoundHdwrOk[2] = RGB(50, 255, 50);

	this->m_colorFoundHdwrEr[0] = RGB(125, 0, 0); //green;
	this->m_colorFoundHdwrEr[1] = RGB(255, 125, 0);
	this->m_colorFoundHdwrEr[2] = RGB(255, 191, 0);//amber rgb(255,191,0)

	this->m_colorMonit[0] = RGB(0, 0, 125); //blue;
	this->m_colorMonit[1] = RGB(0, 0, 255);
	this->m_colorMonit[2] = RGB(125, 125, 255);

	this->m_colorRecord[0] = RGB(0, 125, 125); //green+blue;
	this->m_colorRecord[1] = RGB(0, 255, 255);
	this->m_colorRecord[2] = RGB(125, 255, 255);

	this->m_colorFinishOk[0] = RGB(255, 100, 0); //green+red;
	this->m_colorFinishOk[1] = RGB(255, 191, 0);
	this->m_colorFinishOk[2] = RGB(255, 255, 125);//amber rgb(255,191,0)

	this->m_colorFinishEr[0] = RGB(125, 0, 125); //blue+red;
	this->m_colorFinishEr[1] = RGB(255, 0, 125);
	this->m_colorFinishEr[2] = RGB(255, 125, 255);

	this->m_colorStop[0] = RGB(255, 50, 50); //blue+red;
	this->m_colorStop[1] = RGB(255, 125, 125);
	this->m_colorStop[2] = RGB(255, 200, 200);



	this->m_nFlashTime = 0;
}

CStaticAcqFlag::~CStaticAcqFlag()
{
	//KillTimer(m_nAcqFlagTime);
}


BEGIN_MESSAGE_MAP(CStaticAcqFlag, CStatic)
	ON_WM_PAINT()
	ON_WM_TIMER()
END_MESSAGE_MAP()

// CStaticAcqFlag message handlers

void CStaticAcqFlag::OnPaint()
{
	ASSERT(m_pnAcqStage);

	CPaintDC dc(this); // device context for painting

	CRect r;
	this->GetClientRect(&r);
	switch (*m_pnAcqStage) {
		case ACT_STATE_NONE:
			this->drawFlagHy(dc, r, this->m_colorNone);
			break;
		case ACT_STATE_Ready:
			this->drawFlagHy(dc, r, this->m_colorReady);
			break;
		case ACT_STATE_FIND_HDWAR:
			this->drawFlagHy(dc, r, this->m_colorFindHdwr);
			break;
		case ACT_STATE_FOUNDHDWAR_ER:
			this->drawFlagHy(dc, r, this->m_colorFoundHdwrEr);
			break;
		case ACT_STATE_FOUNDHDWAR_OK:
			this->drawFlagHy(dc, r, this->m_colorFoundHdwrOk);
			break;
		case ACT_STATE_MONIT:
			this->drawFlagHy(dc, r, this->m_colorMonit);
			break;
		case ACT_STATE_RECORD:
			this->drawFlagHy(dc, r, this->m_colorRecord);
			break;
		case ACT_STATE_RECORD_FINISH_ER:
			this->drawFlagHy(dc, r, this->m_colorFinishEr);
			break;
		case ACT_STATE_RECORD_FINISH_OK:
			this->drawFlagHy(dc, r, this->m_colorFinishOk);
			break;
		case ACT_STATE_MONIT_STOP:
		case ACT_STATE_RECORD_STOP:
			this->drawFlagHy(dc, r, this->m_colorStop);
			break;
		default:
			this->drawFlagHy(dc, r, this->m_colorNone);
			break;
	}


}

int CStaticAcqFlag::set3Colors(int i, COLORREF c1, COLORREF c2, COLORREF c3)
{
	switch (i) {
		case 0:
			this->m_colorNone[0] = c1;
			this->m_colorNone[1] = c2;
			this->m_colorNone[2] = c3;
			break;
		case 1:
			this->m_colorReady[0] = c1;
			this->m_colorReady[1] = c2;
			this->m_colorReady[2] = c3;
			break;
		case 2:
			this->m_colorFindHdwr[0] = c1;
			this->m_colorFindHdwr[1] = c2;
			this->m_colorFindHdwr[2] = c3;
			break;
	}

	return true;
}

int CStaticAcqFlag::drawFlagWx(CDC& dc, CRect& r, COLORREF* pCA)
{

	CRect r1;
	r1.left = 0;
	r1.top = 0;
	r1.right = r.right / 3;
	r1.bottom = r.bottom;
	if (this->m_nFlashTime >= STAGE_COLOR_NUM) {
		this->m_nFlashTime = 0;
	}
	dc.FillSolidRect(&r1, pCA[this->m_nFlashTime]);
	this->m_nFlashTime++;


	CRect r2;
	r2.left = r1.right;
	r2.top = 0;
	r2.right = r.right * 2 / 3;
	r2.bottom = r.bottom;
	if (this->m_nFlashTime >= STAGE_COLOR_NUM) {
		this->m_nFlashTime = 0;
	}
	dc.FillSolidRect(&r2, pCA[this->m_nFlashTime]);
	this->m_nFlashTime++;

	CRect r3;
	r3.left = r2.right;
	r3.top = 0;
	r3.right = r.right;
	r3.bottom = r.bottom;
	if (this->m_nFlashTime >= STAGE_COLOR_NUM) {
		this->m_nFlashTime = 0;
	}
	dc.FillSolidRect(&r3, pCA[this->m_nFlashTime]);
	//this->m_nFlashTime++;

	return true;
}

int CStaticAcqFlag::drawFlagHy(CDC& dc, CRect& r, COLORREF* pCA)
{
 
	//int h = r.Height();

	CRect r1;
	r1.left=0;
	r1.top =0;
	r1.right = r.right;
	r1.bottom = r.bottom/3;
	if(this->m_nFlashTime >= STAGE_COLOR_NUM){
	this->m_nFlashTime = 0;
	}
	dc.FillSolidRect(&r1,  pCA[this->m_nFlashTime]);
	this->m_nFlashTime++;


	CRect r2;
	r2.left=0;
	r2.top =r1.bottom;
	r2.right = r.right;
	r2.bottom = r.bottom*2/3;
	if(this->m_nFlashTime >= STAGE_COLOR_NUM){
	this->m_nFlashTime = 0;
	}
	dc.FillSolidRect(&r2, pCA[this->m_nFlashTime]);
	this->m_nFlashTime++;

	CRect r3;
	r3.left=0;
	r3.top =r2.bottom;
	r3.right = r.right;
	r3.bottom = r.bottom;
	if(this->m_nFlashTime >= STAGE_COLOR_NUM){
	this->m_nFlashTime = 0;
	}
	dc.FillSolidRect(&r3, pCA[this->m_nFlashTime]);
	//this->m_nFlashTime++;

	return true;
}




void CStaticAcqFlag::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
		case ACT_TIME_ACQFLAG:
			if (this->IsWindowVisible()) {
				this->Invalidate(false);
			}
			return;
			break;
	}

	CStatic::OnTimer(nIDEvent);
}


int CStaticAcqFlag::setTimer()
{
	if ((m_hWnd) && (IsWindowVisible())) {
		this->m_nAcqFlagTime = this->SetTimer(ACT_TIME_ACQFLAG, m_nFlushIntvl, NULL);
	}

	return true;
}
