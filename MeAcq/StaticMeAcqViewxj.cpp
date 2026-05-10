// StaticMeAcqViewxj.cpp : implementation file
//

#include "pch.h"  
#include "MeAcq.h"
#include "StaticMeAcqViewxj.h"


// CStaticMeAcqViewxj

IMPLEMENT_DYNAMIC(CStaticMeAcqViewxj, CStaticMeAcqView02Process)

CStaticMeAcqViewxj::CStaticMeAcqViewxj()
{

}

CStaticMeAcqViewxj::~CStaticMeAcqViewxj()
{
}


BEGIN_MESSAGE_MAP(CStaticMeAcqViewxj, CStaticMeAcqView02Process)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CStaticMeAcqViewxj message handlers




void CStaticMeAcqViewxj::OnPaint()
{
	CPaintDC dc(this); 

	if (!m_pAcqDraw) {
		if (!checkInitDraw()) return;
	}
	CRect r;
	this->GetClientRect(&r);

	switch (m_nAcqStage) {
		case   ACT_STATE_NONE:
			dc.FillSolidRect(r, RGB(100, 100, 100));
			dc.TextOut(2, 2, _T("No data! Please setup and start recording first!"));
			return;
			break;
		case ACT_STATE_Ready:
			dc.FillSolidRect(r, RGB(200, 200, 200));
			dc.TextOut(2, 2, _T("Ready to find hardware !"));
			return;
			break;
		case   ACT_STATE_FIND_HDWAR:
			dc.FillSolidRect(r, RGB(200, 100, 100));
			dc.TextOut(2, 2, _T("Finding hardware !"));
			return;
			break;
		case  ACT_STATE_FOUNDHDWAR_OK:
 			dc.FillSolidRect(r, RGB(100, 200, 100));
			dc.TextOut(2, 2, _T("Found hardware Ok!"));
  			return;
			break;
		case  ACT_STATE_FOUNDHDWAR_ER:
  			dc.FillSolidRect(r, RGB(250, 100, 100));
			dc.TextOut(2, 2, _T("Found hardware Error?!"));
  			return;
			break;
		case  ACT_STATE_MONIT:
		case  ACT_STATE_RECORD:
			if (!this->updateAcqData()) {
				dc.TextOut(2, 2, _T("No data! Please setup and start recording first!"));
				return;
			}

			if (this->m_pMegData->m_bUsingDataTmp) {
				dc.TextOut(2, 2, _T("Data processing in progress!!"));
				return;
			}

			//draw it 
			this->onDrawPrepareMemo(&dc, r);

			if (this->m_pDcMemo) {
				dc.BitBlt(0, 0, r.Width(), r.Height(), m_pDcMemo, 0, 0, SRCCOPY);
			}
			return;
			break;
		case  ACT_STATE_MONIT_STOP:
 			dc.FillSolidRect(r, RGB(250, 250, 250));
			dc.TextOut(2, 2, _T("Monitoring Stopped!"));
			return;
			break;
		case  ACT_STATE_RECORD_FINISH_OK:
			dc.FillSolidRect(r, RGB(200, 250, 250));
			dc.TextOut(2, 2, _T("Recording completed !"));
			return;
			break;
		case  ACT_STATE_RECORD_FINISH_ER:
			dc.FillSolidRect(r, RGB(250, 100, 100));
			dc.TextOut(2, 2, _T("Recording finished with error?!"));
			return;
			break;
		case  ACT_STATE_RECORD_STOP:
			dc.FillSolidRect(r, RGB(250, 250, 250));
			dc.TextOut(2, 2, _T("Recording stopped"));
			return;
			break;
		default:
  			dc.FillSolidRect(r, RGB(50, 50, 50));
			dc.TextOut(2, 2, _T("Unknow status????"));
	}

	return;
}


int CStaticMeAcqViewxj::onDrawPrepareMemo(CDC* pDC, CRect r)
{
	ASSERT(pDC);
	ASSERT(this->m_pAcqDraw);
	//
	if ((!this->m_pBitmapMemo) || (!this->m_pDcMemo)) {
		this->_cleanMemoDraw();
		this->m_pBitmapMemo = new CBitmap();
		ASSERT(this->m_pBitmapMemo);
		this->m_pBitmapMemo->CreateCompatibleBitmap(pDC, r.Width(), r.Height());

		this->m_pDcMemo = new CDC();
		ASSERT(this->m_pDcMemo);
		this->m_pDcMemo->CreateCompatibleDC(pDC);
		this->m_pDcMemo->SelectObject(m_pBitmapMemo);
	}


	m_pAcqDraw->acqDrawTime(m_pDcMemo, r, m_pTrialAcq, m_pMegData);


	return true;
}


BOOL CStaticMeAcqViewxj::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{

	return CStaticMeAcqView02Process::OnWndMsg(message, wParam, lParam, pResult);
}


int CStaticMeAcqViewxj::_redraw4MainDataChange()
{
	this->Invalidate(false);

	return true;
}
