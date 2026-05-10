#include "stdafx.h"
#include "AcqDraw08ShowOptimize.h"


CAcqDraw08ShowOptimize::CAcqDraw08ShowOptimize()
{
}


CAcqDraw08ShowOptimize::~CAcqDraw08ShowOptimize()
{
}

int CAcqDraw08ShowOptimize::drawTimeDmnMain(CDC *pDcMain, CRect r, CMeAcqDataxj* pAryMeds)
{
	//check and synchronize the data;
	this->m_pMegData = pAryMeds;
	this->updateMEGData();

	this->m_rShowRect = r;//added for draw latency;
	pDcMain->FillSolidRect(r, this->m_cBackGround);

	return this->drawTimeDmn_PhyscMain(pDcMain, r, m_pMegData);
}

int CAcqDraw08ShowOptimize::drawTimeDmnSelect(CDC *pDcSelect, CRect r, CMeAcqDataxj* pAryMeds)
{
	//check and synchronize the data;
	this->m_pMegData = pAryMeds;
	this->updateMEGData();

	ASSERT(this->m_rShowRect.EqualRect(r));// = r;//added for draw latency;

	return this->drawTimeDmn_PhyscSelect(pDcSelect, r, m_pMegData);
}

int CAcqDraw08ShowOptimize::drawTimeDmn_PhyscMain(CDC *pDcMain, CRect r, CMeAcqDataxj* pAryMeds)
{
	this->m_pMegData = pAryMeds;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				rt.right -= this->m_nEndOffX; if (rt.right > r.right) rt.right = r.right;

				if ((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)) {
					this->drawGridLines(pDcMain, rt);
				}

				this->drawOverlayMain(pDcMain, rt);//this->drawOverlay(pDcMain,rt);

				if (this->m_bShowTrialInfo) {
					this->drawTrlInfo(pDcMain, r);
				}

				if (this->m_bShowScaleNote) {
					this->drawScaleNote(pDcMain, r);
				}

				m_rDrawRect = rt;
				//if(this->m_bShowMarkLine){
				//	this->drawMarksLine(pDC,rt);
				//}
				//this->drawSelectLineTime(pDC,rt);

			}
			break;
		case SHOW_MODE_COLUMN:
			{
				if (!this->_calculateColumnBlockH(pDcMain, r)) return false;
				r.left = 0;
				CRect rt = r;
				this->_drawColumnChannelBaseLine(pDcMain, r);
				this->_drawColumnChannelName(pDcMain, r);
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					ASSERT(rt.Width() == m_nColumnBlockW);
					this->drawGridLines(pDcMain, rt);
					//this->drawMarksLine(pDcMain,rt);
				}
				if (this->m_fTimeScaleX < 0.5) {
					this->drawColumnTimeXMain(pDcMain, r);
				} else {
					this->drawColumnTimeMain(pDcMain, r);//
				}

				if (this->m_bShowScaleNote) {
					this->drawScaleNote(pDcMain, r);
				}
				m_rDrawRect = rt;
				m_rDrawRect.left = 0;
				m_rDrawRect.right = m_nColumnBlockW;

				//if(this->m_fTimeScaleX < 0.5){
				//	this->drawColumnTimeX(pDcMain,r);
				//}else{
				//	this->drawColumnTimeDraw2Record(pDcMain,r);//
				//}
				//this->_drawColumnDataValues(pDC,r);
				//rt = r;
				//for(int i=0; i < this->m_nDrawColumnNo;i++){
				//	rt.left = r.left +i*(m_nColumnOffSetX+m_nEndOffX+m_nColumnBlockW)+this->m_nColumnOffSetX;
				//	rt.right = rt.left + this->m_nColumnBlockW;
				//	ASSERT(rt.Width() == m_nColumnBlockW);
				//	this->drawSelectLineTime(pDC,rt);
				//}
				/**/
				//	this->drawGridLinesXTime(pDC,rt,pMegData);
				//this->drawGridLinesXTime(pDC,r,pMegData);//
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			//{
			//	//half X;
			//	int nc = this->m_nDrawColumnNo + 1;
			//	CRect ro = r;
			//	ro.right = r.right/nc;
			//	CRect rc = r;
			//	rc.left = r.right/nc;
			//	this->drawGridLines(pDC,ro);
			//	this->drawOverlay(pDC,ro);
			//	this->drawSelectLineTime(pDC,ro);
			//	{
			//		this->_calculateColumnBlockH(pDC,rc);
			//		this->_drawColumnChannelBaseLine(pDC,rc);
			//		this->_drawColumnChannelName(pDC,rc);
			//		this->_drawColumnDataValues(pDC,rc);
			//		this->drawColumnTimeDraw2Record(pDC,rc);//
			//		CRect rt = rc;
			//		for(int i=0; i < this->m_nDrawColumnNo;i++){
			//			rt.left = rc.left+ i*(m_nColumnOffSetX+m_nEndOffX+m_nColumnBlockW)+this->m_nColumnOffSetX ;
			//			rt.right = rt.left + this->m_nColumnBlockW;
			//			ASSERT(rt.Width() == m_nColumnBlockW);
			//			this->drawGridLines(pDC,rt);
			//			this->drawSelectLineTime(pDC,rt);
			//		}
			//		/**/
			//	}
			//	//this->drawColumn(pDC,rc,pMegData);
			//}
			//return true;
			break;
		default:
			ASSERT(false);
			return true;
	}

	return true;
}

int CAcqDraw08ShowOptimize::drawTimeDmn_PhyscSelect(CDC *pDcSelect, CRect r, CMeAcqDataxj* pAryMeds)
{
	this->m_pMegData = pAryMeds;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				rt.right -= this->m_nEndOffX; if (rt.right > r.right) rt.right = r.right;

				//if((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)){
				//	this->drawGridLines(pDC,rt);
				//}

				//this->drawOverlay(pDC,rt);

				//if(this->m_bShowTrialInfo){
				//	this->drawTrlInfo(pDC,r);
				//}

				//if(this->m_bShowScaleNote){
				//	this->drawScaleNote(pDcSelect,r);
				//}

				if (this->m_bShowMarkLine) {
					this->drawMarksLine(pDcSelect, rt);
				}

				this->drawSelectLineTime(pDcSelect, rt);

				this->drawOverlaySlct(pDcSelect, rt);
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				if (!this->_calculateColumnBlockH(pDcSelect, r)) return false;
				r.left = 0;
				CRect rt = r;
				//this->_drawColumnChannelBaseLine(pDC,r);
				//for(int i=0; i < this->m_nDrawColumnNo;i++){
				//	rt.left = r.left +i*(m_nColumnOffSetX+m_nEndOffX+m_nColumnBlockW)+this->m_nColumnOffSetX;
				//	rt.right = rt.left + this->m_nColumnBlockW;
				//	ASSERT(rt.Width() == m_nColumnBlockW);
				//	this->drawGridLines(pDC,rt);
				//	this->drawMarksLine(pDC,rt);
				//}
				if (this->m_fTimeScaleX < 0.5) {
					this->drawColumnTimeXSlct(pDcSelect, r);
				} else {
					this->drawColumnTimeSlct(pDcSelect, r);//
				}

				this->_drawColumnChannelNameSlct(pDcSelect, r);
				this->_drawColumnDataValuesSlct(pDcSelect, r);
				rt = r;
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					ASSERT(rt.Width() == m_nColumnBlockW);
					this->drawMarksLine(pDcSelect, rt);
					this->drawSelectLineTime(pDcSelect, rt);
				}

				if (this->m_bShowScaleNote) {
					this->drawScaleNote(pDcSelect, r);
				}

				m_rDrawRect = rt;
				m_rDrawRect.left = 0;
				m_rDrawRect.right = m_nColumnBlockW;

			}
			break;
		case SHOW_MODE_OVLY_CLN:
			//{
			//	//half X;
			//	int nc = this->m_nDrawColumnNo + 1;
			//	CRect ro = r;
			//	ro.right = r.right/nc;
			//	CRect rc = r;
			//	rc.left = r.right/nc;
			//	this->drawGridLines(pDC,ro);
			//	this->drawOverlay(pDC,ro);
			//	this->drawSelectLineTime(pDC,ro);
			//	{
			//		this->_calculateColumnBlockH(pDC,rc);
			//		this->_drawColumnChannelBaseLine(pDC,rc);
			//		this->_drawColumnChannelName(pDC,rc);
			//		this->_drawColumnDataValues(pDC,rc);
			//		this->drawColumnTimeDraw2Record(pDC,rc);//
			//		CRect rt = rc;
			//		for(int i=0; i < this->m_nDrawColumnNo;i++){
			//			rt.left = rc.left+ i*(m_nColumnOffSetX+m_nEndOffX+m_nColumnBlockW)+this->m_nColumnOffSetX ;
			//			rt.right = rt.left + this->m_nColumnBlockW;
			//			ASSERT(rt.Width() == m_nColumnBlockW);
			//			this->drawGridLines(pDC,rt);
			//			this->drawSelectLineTime(pDC,rt);
			//		}
			//		/**/
			//	}
			//	//this->drawColumn(pDC,rc,pMegData);
			//}
			//return true;
			break;
		default:
			ASSERT(false);
			return false;
	}

	return true;
}
