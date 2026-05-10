#include "stdafx.h"
#include "AcqDraw01Background.h"


CAcqDraw01Background::CAcqDraw01Background()
{
}


CAcqDraw01Background::~CAcqDraw01Background()
{
}


int CAcqDraw01Background::drawbackground(CDC *pDC, CRect r)
{
	if (!this->m_bDrawBaseLine) return false;

	CPen *pOldPen;

	pOldPen = pDC->SelectObject(&this->m_penBsln);
	pDC->MoveTo(this->m_nColumnOffSetX, r.top);
	pDC->LineTo(this->m_nColumnOffSetX, r.bottom);
	pDC->MoveTo(this->m_nColumnOffSetX, this->m_nBaseLineY);
	pDC->LineTo(r.right, this->m_nBaseLineY);

	pDC->SelectObject(&pOldPen);
	return true;
}

int CAcqDraw01Background::drawOverlayTimeLineX(CDC *pDC, CRect r)
{

	//prepare the x bar;
	this->m_rOverlayTimeBarX.top = r.bottom - 30;
	this->m_rOverlayTimeBarX.left = r.left;// + this->m_nColumnOffSetX;
	this->m_rOverlayTimeBarX.right = r.right;
	this->m_rOverlayTimeBarX.bottom = r.bottom;

	pDC->FillSolidRect(&m_rOverlayTimeBarX, 0x00000000);//fill background;

	CPen* pOldPen = pDC->SelectObject(&this->m_penXYbar);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);// this->m_pFontText);//
	COLORREF textColorOld = pDC->SetTextColor(0x00FFFFFF);

	//draw x;
	__int64 nXblock = this->m_rOverlayTimeBarX.Width() / 10;
	__int64 nXblockMini = nXblock / 5;

	__int64 x0 = r.left;// + this->m_nColumnOffSetX;
	__int64 x, xm;
	for (__int64 i = 0; i <10; i++) {
		x = x0 + i*nXblock;
		if (x > r.right) break;//never goes beyond the rectangle;
		pDC->MoveTo(x, m_rOverlayTimeBarX.top);
		pDC->LineTo(x, m_rOverlayTimeBarX.top + 8);
		for (__int64 ii = 0; ii < 5; ii++) {
			xm = x + ii*nXblockMini;
			if (xm > r.right) break;
			pDC->MoveTo(xm, m_rOverlayTimeBarX.top);
			pDC->LineTo(xm, m_rOverlayTimeBarX.top + 4);
		}


		CString sF;
		double time = 0;
		//according to the draw data points get the time;
		if (m_pMegData) {
			__int64 dp = this->m_nDrwBgnSmpXTime + (double(i*nXblock) / this->m_fTimeScaleX);//padding the draw begin points;
			time = m_pMegData->getLatency4ptSecond(dp);
		}
		if (time < 1) {//smaller than 1 second;
			time *= 1000;//millisecond;
			sF.Format(_T("%0.1fms"), time);
		} else {
			sF.Format(_T("%0.1fs"), (time));//1000
		}

		pDC->TextOut(x, this->m_rOverlayTimeBarX.top + 10, sF);


		//TRACE(_T("dLF %e  dFblock:%e  \n"), dLF, dFblock);
	}

	pDC->SelectObject(pFontOld);
	pDC->SetTextColor(textColorOld);
	pDC->SelectObject(pOldPen);
	return true;
}

int CAcqDraw01Background::drawGridLines(CDC *pDC, CRect r)
{
	if (this->m_bDrawTimeDmnScaleBarX) {
		this->drawGridLinesXTim(pDC, r);
	}
	if (this->m_bDrawTimeDmnScaleBarY) {
		this->drawGridLinesYAmp(pDC, r);
	}

	return true;
	////draw information;
	//if(!this->m_bDrawTimeDmnScaleBar) return false;

	//COLORREF oldColor = pDC->SetTextColor(m_cText);
	//COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	//CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);
	//CFont *pFontOld = pDC->SelectObject(this->m_pFontText);//


	//__int64 nBlock = 0;
	//for(__int64 nX=r.left; nX < r.right; ){//i += m_nGridLineSmall){
	//	if(nBlock < this->m_nGridLineLarge){
	//		pDC->SelectObject(m_penGridLineSmall);
	//		pDC->MoveTo(nX,r.top);
	//		pDC->LineTo(nX,r.bottom);
	//		pDC->SelectStockObject(BLACK_PEN);
	//		nX += m_nGridLineSmall;
	//		nBlock += m_nGridLineSmall;
	//	}else {
	//		pDC->SelectObject(m_penGridLineLarge);
	//		pDC->MoveTo(nX,r.top);
	//		pDC->LineTo(nX,r.bottom);
	//		pDC->SelectStockObject(BLACK_PEN);
	//		nBlock =0;
	//		nX += m_nGridLineSmall;
	//	}
	//	//	TRACE(_T("sb:%d \n"), nX);
	//}

	//pDC->SetTextColor(oldColor);
	//pDC->SetBkColor(oldBg);
	//pDC->SelectObject(pOldPen);
	//pDC->SelectObject(pFontOld);

}

int CAcqDraw01Background::drawGridLinesXTim(CDC *pDC, CRect r)
{
	//draw information;
	if (!this->m_bDrawTimeDmnScaleBarX) return false;

	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//


	__int64 nBlock = 0;
	for (__int64 nX = r.left; nX < r.right;) {//i += m_nGridLineSmall){
		if (nBlock < this->m_nGridLineLarge) {
			pDC->SelectObject(m_penGridLineSmall);
			pDC->MoveTo(nX, r.top);
			pDC->LineTo(nX, r.bottom);
			pDC->SelectStockObject(BLACK_PEN);
			nX += m_nGridLineSmall;
			nBlock += m_nGridLineSmall;
		} else {
			pDC->SelectObject(m_penGridLineLarge);
			pDC->MoveTo(nX, r.top);
			pDC->LineTo(nX, r.bottom);
			pDC->SelectStockObject(BLACK_PEN);
			nBlock = 0;
			nX += m_nGridLineSmall;
		}
		//	TRACE(_T("sb:%d \n"), nX);
	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pFontOld);

}

int CAcqDraw01Background::drawGridLinesYAmp(CDC *pDC, CRect r)
{
	//draw information;
	if (!this->m_bDrawTimeDmnScaleBarY) return false;

	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CPen *pOldPen = pDC->SelectObject(&this->m_penXYbar);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//


	__int64 nBlock = 0;
	for (__int64 nY = r.top; nY < r.bottom;) {//i += m_nGridLineSmall){
		if (nBlock < this->m_nGridLineLarge) {
			pDC->SelectObject(m_penGridLineSmall);
			pDC->MoveTo(r.left, nY);
			pDC->LineTo(r.right, nY);
			pDC->SelectStockObject(BLACK_PEN);
			nY += m_nGridLineSmall;
			nBlock += m_nGridLineSmall;
		} else {
			pDC->SelectObject(m_penGridLineLarge);
			pDC->MoveTo(r.left, nY);
			pDC->LineTo(r.right, nY);
			pDC->SelectStockObject(BLACK_PEN);
			nBlock = 0;
			nY += m_nGridLineSmall;
		}
		//	TRACE(_T("sb:%d \n"), nX);
	}

	pDC->SetTextColor(oldColor);
	pDC->SetBkColor(oldBg);
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pFontOld);

}

int CAcqDraw01Background::drawSelectLineTime(CDC *pDC, CRect r)
{
	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	CPen *pOldPen = pDC->SelectObject(&this->m_penBsln);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//
	COLORREF textColorOld = pDC->SetTextColor(this->m_cText);
	__int64 sb = 0, se = 0, st = 0;
	this->m_pMegData->getSelect(sb, se);
	st = (se - sb); if (st < 1) st = 1;

	__int64 b = (sb - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;
	__int64 e = (se - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;

	if (b >= e) {//one line;
		//	if(e <= r.left){
		if (e <= 0) {
			//pMDTrial->m_nSelectPtB = this->m_nDrwBgnSmpXTime + 1;
			//pMDTrial->m_nSelectPtE = this->m_nDrwBgnSmpXTime + 1;
			this->m_nSelectB = r.left;//+1;
			this->m_nSelectE = r.left;//+1;
		} else if (e >= r.Width()) {
			//pMDTrial->m_nSelectPtB = this->m_nDrwBgnSmpXTime + r.Width()/this->m_fTimeScaleX-1;
			//pMDTrial->m_nSelectPtE = this->m_nDrwBgnSmpXTime + r.Width()/this->m_fTimeScaleX-1;
			this->m_nSelectB = r.right;//-1;
			this->m_nSelectE = r.right;//-1;
		} else {
			this->m_nSelectB = r.left + e;
			this->m_nSelectE = r.left + e;
		}
		pDC->MoveTo(this->m_nSelectB, r.top);
		pDC->LineTo(this->m_nSelectE, r.bottom);
		//draw latency ;
		double time = m_pMegData->getLatency4ptSecond(se);
		CString sF;
		if (time < 1) {//smaller than 1 second;
			time *= 1000;//millisecond;
			sF.Format(_T("%0.1fms(%I64d)"), time, se);
		} else {
			sF.Format(_T("%0.1fs(%I64d)"), time, se);//1000
		}
		CSize size;
		::GetTextExtentPoint32(pDC->m_hDC, sF, sF.GetLength(), &size);
		int x = m_nSelectB - size.cx / 2;
		int y = 0;//size.cy;
		pDC->TextOut(x, y, sF);

	} else {
		if (b < 0) b = 0;// r.left;
		if (e < 0) e = 0;
		if (b >= r.Width()) b = r.Width() - 1;
		if (e >= r.Width()) e = r.Width() - 1;//	r.right;//
		this->m_nSelectB = r.left + b;
		this->m_nSelectE = r.left + e;

		//draw latency range ;
		//int nP1 = (m_nSelectB-this->m_nColumnOffSetX)/this->m_fTimeScaleX;
		//int nP2 = (m_nSelectE-this->m_nColumnOffSetX)/this->m_fTimeScaleX;
		double t1 = m_pMegData->getLatency4ptSecond(sb);
		double t2 = m_pMegData->getLatency4ptSecond(se);
		double time = t2 - t1;
		//sampling rate:
		double sr = m_pMegData->getSampleRate();
		double sf = (sr / st); //frequency of the selected windows;	   (sr / st)*sr; 

		CString sF;
		if (time < 1) {//smaller than 1 second;
			t1 *= 1000;//millisecond;
			t2 *= 1000;//millisecond;
			time = t2 - t1;//millisecond;
			if (sf > 1.0) {
				sF.Format(_T("%0.1f->%0.1f=%0.1fms (%I64d->%I64d=%I64d) %0.1fHz"), t1, t2, time, sb, se, st, sf);
			} else {
				sF.Format(_T("%0.1f->%0.1f=%0.1fms (%I64d->%I64d=%I64d) %0.3fHz"), t1, t2, time, sb, se, st, sf);
			}
		} else {
			if (sf > 1.0) {
				sF.Format(_T("%0.1f->%0.1f=%0.1fs(%I64d->%I64d=%I64d) %0.1fHz"), t1, t2, time, sb, se, st, sf);
			} else {
				sF.Format(_T("%0.1f->%0.1f=%0.1fs(%I64d->%I64d=%I64d) %0.3fHz"), t1, t2, time, sb, se, st, sf);
			}
			//sF.Format(_T("%0.1fs"),(time));//1000
		}

		CSize size;
		::GetTextExtentPoint32(pDC->m_hDC, sF, sF.GetLength(), &size);
		int x = m_nSelectB + ((m_nSelectE - m_nSelectB) - size.cx) / 2.0;
		int y = 0;//size.cy;
		pDC->TextOut(x, y, sF);

		CRect rv(m_nSelectB, r.top, m_nSelectE, r.bottom);
		pDC->InvertRect(rv);
	}
	pDC->SetTextColor(textColorOld);
	pDC->SelectObject(pFontOld);
	pDC->SelectObject(pOldPen);

	return true;
}

int CAcqDraw01Background::drawMarksLine(CDC *pDC, CRect r)
{
	if (!this->m_bShowMarkLine) return false;

	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;
	int nTrlID4Show = m_pMegData->m_nCurntTrial; //classification;

	CMarkerManagerxj* pMkList = m_pMegData->getShowMarkLineManager(-1);//this->m_pMDTrial->getMegMarkerListxj();
	if (!pMkList) return false;

	//find total mark list, mark list, add a markxj;
	int tmxj = pMkList->getTotalMarkxj();
	if (tmxj <= 0) return false;

	//draw information;/range to show;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);//

	UINT b = this->m_nDrwBgnSmpXTime;
	UINT e = this->m_nDrwBgnSmpXTime + r.Width() / this->m_fTimeScaleX;
	SIZE size;

	switch (this->m_pMegData->m_nShowMarkLineType) {
		case MK_LINE_TYPE_TRIG:
		case MK_LINE_TYPE_USERMK:
		case MK_LINE_TYPE_CLASIFY:
			for (int i = 0; i < tmxj; i++) {
				CMarkerDataxj *pMegMks = pMkList->getMarker(i, false);
				if (!pMegMks) break;
				int tmk = pMegMks->getTotalTrgMrkPts();
				if (tmk <= 0) continue;
				CPen p(PS_SOLID, 1, pMegMks->m_color);
				CPen *pOldPen = pDC->SelectObject(&p);
				//::GetTextExtentPoint32(pDC->m_hDC,pMegMks->m_sName,pMegMks->m_sName.GetLength(), &size);
				for (int ii = 0; ii < tmk; ii++) {
					MarkTrigClass* pTM = (MarkTrigClass*)pMegMks->getMarkPt(ii);
					if (!pTM) continue;
					if ((pTM->uIndexBC <= b) || (pTM->uIndexBC >= e)) continue;//should nont draw, out of range;
					if (pTM->nTrial != nTrlID4Show) continue;

					int dx = r.left + (pTM->uIndexBC - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;

					pDC->MoveTo(dx, r.top);
					pDC->LineTo(dx, r.bottom);
					//draw the maker name;
					CString s;
					s.Format(_T("%s %d"), pMegMks->m_sName, pTM->uIndexBC);
					::GetTextExtentPoint32(pDC->m_hDC, s, s.GetLength(), &size);
					pDC->TextOut(dx - size.cx / 2, size.cy / 2, s);

				}
				pDC->SelectObject(pOldPen);
			}


			break;
		case MK_LINE_TYPE_SGMENT:
		case MK_LINE_TYPE_THRESHOLD:
		case MK_LINE_TYPE_PATTERNTM:
		case MK_LINE_TYPE_SELECT4MOVE:
			for (int i = 0; i < tmxj; i++) {
				CMarkerDataxj *pMegMks = pMkList->getMarker(i, false);
				if (!pMegMks) break;
				int tmk = pMegMks->getTotalTrgMrkPts();
				if (tmk <= 0) continue;
				CPen p(PS_SOLID, 1, pMegMks->m_color);
				CPen *pOldPen = pDC->SelectObject(&p);
				__int64 nMiddle = 0;

				for (int ii = 0; ii < tmk; ii++) {
					MarkTrigClass* pTM = (MarkTrigClass*)pMegMks->getMarkPt(ii);
					if (!pTM) continue;
					nMiddle = (pTM->uIndexBC + pTM->uIndexE) / 2;
					if ((nMiddle <= b) || (nMiddle >= e)) continue;//should nont draw, out of range;

					int dx = r.left + (nMiddle - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;

					pDC->MoveTo(dx, r.top);
					pDC->LineTo(dx, r.bottom);
					//draw the maker name;
					CString s;
					s.Format(_T("%s %d"), pMegMks->m_sName, nMiddle);
					::GetTextExtentPoint32(pDC->m_hDC, s, s.GetLength(), &size);
					pDC->TextOut(dx - size.cx / 2, size.cy / 2, s);

					//reverse selection area;

					if ((m_pMegData->m_bMkLineInvertHighligh) && (_abs64(pTM->uIndexE - pTM->uIndexBC) > 1)) {
						int nMarkB = r.left + (pTM->uIndexBC - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;
						int nMarkE = r.left + (pTM->uIndexE - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;
						CRect rv(nMarkB, r.top, nMarkE, r.bottom);
						pDC->InvertRect(rv);
					}

				}
				pDC->SelectObject(pOldPen);
			}

			break;
		case MK_LINE_TYPE_AIMARKER:
			for (int i = 0; i < tmxj; i++) {
				CMarkerDataxj *pMegMks = pMkList->getMarker(i, false);
				if (!pMegMks) break;
				double dRthresholdAb = pMegMks->m_dRthresholdAb;


				int tmk = pMegMks->getTotalTrgMrkPts();
				if (tmk <= 0) continue;
				CPen p(PS_SOLID, 1, pMegMks->m_color);
				CPen *pOldPen = pDC->SelectObject(&p);
				__int64 nMiddle = 0;

				for (int ii = 0; ii < tmk; ii++) {
					MarkTrigClass* pTM = (MarkTrigClass*)pMegMks->getMarkPt(ii);
					if (!pTM) continue;
					if (fabs(pTM->dR) < dRthresholdAb) continue;

					nMiddle = (pTM->uIndexBC + pTM->uIndexE) / 2;
					if ((nMiddle <= b) || (nMiddle >= e)) continue;//should nont draw, out of range;

					int dx = r.left + (nMiddle - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;

					pDC->MoveTo(dx, r.top);
					pDC->LineTo(dx, r.bottom);
					//draw the maker name;
					CString s;
					s.Format(_T("%s %d"), pMegMks->m_sName, nMiddle);
					::GetTextExtentPoint32(pDC->m_hDC, s, s.GetLength(), &size);
					pDC->TextOut(dx - size.cx / 2, size.cy / 2, s);

					if ((m_pMegData->m_bMkLineInvertHighligh) && (_abs64(pTM->uIndexE - pTM->uIndexBC) > 1)) {
						int nMarkB = r.left + (pTM->uIndexBC - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;
						int nMarkE = r.left + (pTM->uIndexE - this->m_nDrwBgnSmpXTime)*this->m_fTimeScaleX;
						CRect rv(nMarkB, r.top, nMarkE, r.bottom);
						pDC->InvertRect(rv);
					}

				}
				pDC->SelectObject(pOldPen);
			}
			break;
		default:
			::AfxMessageBox(_T("Wrong Mark Line type!?"));
	}


	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;
}

int CAcqDraw01Background::drawTrlInfo(CDC* pDC, CRect r)
{
	if (!this->m_bShowTrialInfo) return false;

	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	//draw information;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	COLORREF oldBg = pDC->SetBkColor(m_cTextBk);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText);

	CString s, name, st, rs, sum;
	if (this->m_pMDTrial->isGoodTrial()) {
		s = _T("Good Trial ");
	} else {
		pDC->SetTextColor(RGB(255, 0, 0));
		s = _T("Bad Trial ");
	}
	name = _T("Name:") + this->m_pMDTrial->m_sTrialName;

	CMarkerManagerxj* pSgement = m_pMegData->getSegmentManager();//this->m_pMDTrial->getMegMarkerListxj();
	if (pSgement) {
		st.Format(_T("   Segment:%d"), pSgement->getTotalMarkxj());
	} else {
		st = _T("  Segment:?");
	}

	CMEGRecordInfoxj* pRi = m_pMegData->getMEGRecordInfoxj();
	if (pRi) {
		rs.Format(_T("  Resample:%I64d"), pRi->m_nResampleFactor);
	} else {
		rs = _T("  Resample: ?");
	}

	sum = s + name + st + rs;

	CSize size;
	::GetTextExtentPoint32(pDC->m_hDC, sum, sum.GetLength(), &size);
	pDC->TextOut(1, r.Height() - size.cy, sum);
	//pDC->TextOut(1 ,size.cy/2,sum);

	pDC->SetBkColor(oldBg);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;
}


int CAcqDraw01Background::drawScaleNote(CDC* pDC, CRect r)
{

	if (NULL == pDC) return false;
	if (!this->updateMEGData()) return false;

	double dSampleRate = this->m_pMegData->getSampleRate();
	if (dSampleRate <= 0.0) return false;
	double dAmpScaleY = this->m_pMegData->m_fShowZoomMegSnsr;//getShowZoomChnlMonit(-1);//use current channel;
	if (dAmpScaleY <= 0.0) return false;

	//only draw one trial, the current one//;
	COLORREF oldColor = pDC->SetTextColor(m_cText);
	CFont *pFontOld = pDC->SelectObject(&m_fontTxt);//this->m_pFontText); 
	CPen *pOldPen = pDC->SelectObject(&m_penScaleNote);


	//1. draw scale-bar X;
	double dSz = ((m_nScalNoteX / this->m_fTimeScaleX) / dSampleRate);//second
	CString sF;
	if (dSz < 1.0) {
		sF.Format(_T("%0.3f ms"), dSz * 1000);
	} else {
		sF.Format(_T("%0.3f s"), dSz);
	}

	//int xb = r.left + m_nColumnOffSetX*2;
	CSize sizeS, size1;
	::GetTextExtentPoint32(pDC->m_hDC, _T("A"), 1, &size1);
	::GetTextExtentPoint32(pDC->m_hDC, sF, sF.GetLength() + 1, &sizeS);

	int xb = r.right - this->m_nScalNoteX - sizeS.cx;
	int xe = xb + this->m_nScalNoteX;
	int y = r.Height() - size1.cy * 2;
	pDC->MoveTo(xb, y);
	pDC->LineTo(xe, y);
	//pDC->TextOut(xe,y,sF);	//show time-domain scale;
	pDC->TextOut(xe + size1.cx, y - size1.cy / 2.0, sF);	//show time-domain scale;

	//2. draw scale-bar Y, different channel type is different;
	double dSy = (m_nScaleNoteY / dAmpScaleY);//second
	CString sY = _T("fT");
	CMeAcgChannelxj* pChl = m_pMDTrial->getChannel();
	if (pChl) {
		if (pChl->isMEGChannel()) {
			if (dSy > 1000) {
				sY.Format(_T("%0.3f pT"), dSy / 1000);
			} else {
				sY.Format(_T("%0.3f fT"), dSy);
			}
		} else if (pChl->isEEGChannel()) {
			if (dSy > 1000) {
				sY.Format(_T("%0.3f mV"), dSy / 1000);
			} else {
				sY.Format(_T("%0.3f uV"), dSy);
			}
		} else {
			if (dSy > 1000) {
				sY.Format(_T("%0.3f kU"), dSy / 1000);
			} else {
				sY.Format(_T("%0.3f u"), dSy);
			}
		}
	}



	//::GetTextExtentPoint32(pDC->m_hDC,sY,sY.GetLength() + 1, &sizeS);
	int x = xb;
	int yb = y;
	int ye = y - m_nScaleNoteY;
	pDC->MoveTo(x, yb);
	pDC->LineTo(x, ye);
	pDC->TextOut(x + size1.cx, ye - size1.cy, sY);	//show time-domain scale;


	pDC->SelectObject(pOldPen);
	pDC->SetTextColor(oldColor);
	pDC->SelectObject(pFontOld);

	return true;

}
