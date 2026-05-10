#include "stdafx.h"
#include "AcqDraw08Show.h"


CAcqDraw08Show::CAcqDraw08Show()
{
}


CAcqDraw08Show::~CAcqDraw08Show()
{
}

int CAcqDraw08Show::drawTimeDmn(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData)
{
	//check and synchronize the data;
	ASSERT(pDC);
	ASSERT(!r.IsRectEmpty());

	this->m_pMegData = pMegData;
	this->m_pMDTrial = pMDTrial; ASSERT(m_pMDTrial);


	this->m_rShowRect = r;//added for draw latency;
	pDC->FillSolidRect(r, this->m_cBackGround);

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				//this->drawOverlayTimeLineX(pDC,rt,pMegData);
				if ((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)) {
					this->drawGridLines(pDC, rt);
				}

				if (this->m_bShowMarkLine) {
					this->drawMarksLine(pDC, rt);
				}

				this->drawOverlay(pDC, rt);
				this->drawSelectLineTime(pDC, rt);

				if (this->m_bShowTrialInfo) {
					this->drawTrlInfo(pDC, r);
				}

				if (this->m_bShowScaleNote) {
					this->drawScaleNote(pDC, r);
				}
			}
			//return true;
			break;
		case SHOW_MODE_COLUMN:
			{
				if (!this->_calculateColumnBlockH(pDC, r)) return false;
				r.left = 0;
				CRect rt = r;
				this->_drawColumnChannelBaseLine(pDC, r);
				this->_drawColumnChannelName(pDC, r);
				this->_drawColumnDataValues(pDC, r);
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					ASSERT(rt.Width() == m_nColumnBlockW);
					this->drawGridLines(pDC, rt);
					this->drawMarksLine(pDC, rt);
				}
				if (this->m_fTimeScaleX < 0.5) {
					this->drawColumnTimeXDraw2RecordXY(pDC, r);
				} else {
					this->drawColumnTimeDraw2Record(pDC, r);//
				}
				rt = r;
				for (int i = 0; i < this->m_nDrawColumnNo; i++) {
					rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
					rt.right = rt.left + this->m_nColumnBlockW;
					ASSERT(rt.Width() == m_nColumnBlockW);
					//	this->drawGridLinesXTime(pDC,rt,pMegData);
					this->drawSelectLineTime(pDC, rt);
				}

				if (this->m_bShowScaleNote) {
					this->drawScaleNote(pDC, r);
				}
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//half X;
				int nc = this->m_nDrawColumnNo + 1;
				CRect ro = r;
				ro.right = r.right / nc;
				CRect rc = r;
				rc.left = r.right / nc;
				this->drawGridLines(pDC, ro);
				this->drawOverlay(pDC, ro);
				this->drawSelectLineTime(pDC, ro);
				{
					if (!this->_calculateColumnBlockH(pDC, rc)) return false;
					this->_drawColumnChannelBaseLine(pDC, rc);
					this->_drawColumnChannelName(pDC, rc);
					this->_drawColumnDataValues(pDC, rc);
					this->drawColumnTimeDraw2Record(pDC, rc);//
					CRect rt = rc;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = rc.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawSelectLineTime(pDC, rt);
					}
					/**/
				}
				//this->drawColumn(pDC,rc,pMegData);
			}
			//return true;
			break;
		default:
			ASSERT(false);
			//	this->drawOverlay(pDC,r,pMegData);

	}
	return true;
	/*
	//this->drawGridLinesXTime(pDC,r,pMegData);
	
		//this->updateMEGData();
	//return this->drawTimeDmn_Physc(pDC, r, m_pMegData);

	//this->m_pMegData = pMegData;


	
	*/
}

int CAcqDraw08Show::acqDrawTimeBegn2Record(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData)
{
	//check and synchronize the data;
	ASSERT(pDC);
	ASSERT(!r.IsRectEmpty());

	this->m_pMegData = pMegData;
	this->m_pMDTrial = pMDTrial; ASSERT(m_pMDTrial);

	this->m_rShowRect = r;//added for draw latency;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				if (m_bFirstDrawAll) {
					pDC->FillSolidRect(r, this->m_cBackGround);


					if ((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)) {
						this->drawGridLines(pDC, rt);
					}

					if (this->m_bShowMarkLine) {
						this->drawMarksLine(pDC, rt);
					}


					if (this->m_bShowTrialInfo) {
						this->drawTrlInfo(pDC, r);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}
				}

				this->drawOverlay(pDC, rt);
				this->drawSelectLineTime(pDC, rt);
			}
			//return true;
			break;
		case SHOW_MODE_COLUMN:
			{
				if (!this->_calculateColumnBlockH(pDC, r)) return false;
				r.left = 0;
				CRect rt = r;
				if (m_bFirstDrawAll) {
					pDC->FillSolidRect(r, this->m_cBackGround);

					this->_drawColumnChannelBaseLine(pDC, r);
					this->_drawColumnChannelName(pDC, r);
					this->_drawColumnDataValues(pDC, r);
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawMarksLine(pDC, rt);
					}

					rt = r;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						//	this->drawGridLinesXTime(pDC,rt,pMegData);
						this->drawSelectLineTime(pDC, rt);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}

					m_bFirstDrawAll = false;
				}
				this->drawColumnTimeBegn2Record(pDC, r);//
  			//	if (this->m_fTimeScaleX < 0.5) {
				//	this->drawColumnTimeX(pDC, r);
				//} else {
				//	this->drawColumnTimeDraw2Record(pDC, r);//
				//}
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//half X;
				int nc = this->m_nDrawColumnNo + 1;
				CRect ro = r;
				ro.right = r.right / nc;
				CRect rc = r;
				rc.left = r.right / nc;
				this->drawGridLines(pDC, ro);
				this->drawOverlay(pDC, ro);
				this->drawSelectLineTime(pDC, ro);
				{
					if (!this->_calculateColumnBlockH(pDC, rc)) return false;
					this->_drawColumnChannelBaseLine(pDC, rc);
					this->_drawColumnChannelName(pDC, rc);
					this->_drawColumnDataValues(pDC, rc);
					this->drawColumnTimeDraw2Record(pDC, rc);//
					CRect rt = rc;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = rc.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawSelectLineTime(pDC, rt);
					}
					/**/
				}
				//this->drawColumn(pDC,rc,pMegData);
			}
			//return true;
			break;
		default:
			ASSERT(false);
			//	this->drawOverlay(pDC,r,pMegData);

	}
	return true;
	/*
	//this->drawGridLinesXTime(pDC,r,pMegData);
	
		//this->updateMEGData();
	//return this->drawTimeDmn_Physc(pDC, r, m_pMegData);

	//this->m_pMegData = pMegData;


	
	*/
}

int CAcqDraw08Show::acqDrawTimeDraw2Record(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData)
{
	//check and synchronize the data;
	ASSERT(pDC);
	ASSERT(!r.IsRectEmpty());

	this->m_pMegData = pMegData;
	this->m_pMDTrial = pMDTrial; ASSERT(m_pMDTrial);

	this->m_rShowRect = r;//added for draw latency;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				if (m_bFirstDrawAll) {
					pDC->FillSolidRect(r, this->m_cBackGround);


					if ((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)) {
						this->drawGridLines(pDC, rt);
					}

					if (this->m_bShowMarkLine) {
						this->drawMarksLine(pDC, rt);
					}


					if (this->m_bShowTrialInfo) {
						this->drawTrlInfo(pDC, r);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}
				}

				this->drawOverlay(pDC, rt);
				this->drawSelectLineTime(pDC, rt);
			}
			//return true;
			break;
		case SHOW_MODE_COLUMN:
			{
				r.left = 0;
				CRect rt = r;
				if (m_bFirstDrawAll) {
					if (!this->_calculateColumnBlockH(pDC, r)) return false;
					setChannelNameOffSet(pDC, r);

					pDC->FillSolidRect(r, this->m_cBackGround);
					this->_drawColumnChannelBaseLine(pDC, r);
					this->_drawColumnChannelName(pDC, r);
					this->_drawColumnDataValues(pDC, r);
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawMarksLine(pDC, rt);
					}

					rt = r;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						//	this->drawGridLinesXTime(pDC,rt,pMegData);
						this->drawSelectLineTime(pDC, rt);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}

					m_bFirstDrawAll = false;
				}
				this->drawColumnTimeDraw2Record(pDC, r);//

				//	if (this->m_fTimeScaleX < 0.5) {
				//	this->drawColumnTimeX(pDC, r);
				//} else {
				//	this->drawColumnTimeDraw2Record(pDC, r);//
				//}
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//half X;
				int nc = this->m_nDrawColumnNo + 1;
				CRect ro = r;
				ro.right = r.right / nc;
				CRect rc = r;
				rc.left = r.right / nc;
				this->drawGridLines(pDC, ro);
				this->drawOverlay(pDC, ro);
				this->drawSelectLineTime(pDC, ro);
				{
					if (!this->_calculateColumnBlockH(pDC, rc)) return false;
					this->_drawColumnChannelBaseLine(pDC, rc);
					this->_drawColumnChannelName(pDC, rc);
					this->_drawColumnDataValues(pDC, rc);
					this->drawColumnTimeDraw2Record(pDC, rc);//
					CRect rt = rc;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = rc.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawSelectLineTime(pDC, rt);
					}
					/**/
				}
				//this->drawColumn(pDC,rc,pMegData);
			}
			//return true;
			break;
		default:
			ASSERT(false);
			//	this->drawOverlay(pDC,r,pMegData);

	}
	return true;
	/*
	//this->drawGridLinesXTime(pDC,r,pMegData);
	
		//this->updateMEGData();
	//return this->drawTimeDmn_Physc(pDC, r, m_pMegData);

	//this->m_pMegData = pMegData;


	
	*/
}

int CAcqDraw08Show::acqDrawTimeDraw2RecordXY(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData)
{
	//check and synchronize the data;
	ASSERT(pDC);
	ASSERT(!r.IsRectEmpty());

	this->m_pMegData = pMegData;
	this->m_pMDTrial = pMDTrial; ASSERT(m_pMDTrial);

	this->m_rShowRect = r;//added for draw latency;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				rt.left += this->m_nColumnOffSetX;
				if (m_bFirstDrawAll) {
					pDC->FillSolidRect(r, this->m_cBackGround);


					if ((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)) {
						this->drawGridLines(pDC, rt);
					}

					if (this->m_bShowMarkLine) {
						this->drawMarksLine(pDC, rt);
					}


					if (this->m_bShowTrialInfo) {
						this->drawTrlInfo(pDC, r);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}
				}

				this->drawOverlay(pDC, rt);
				this->drawSelectLineTime(pDC, rt);
			}
			//return true;
			break;
		case SHOW_MODE_COLUMN:
			{
				r.left = 0;
				CRect rt = r;
				if (m_bFirstDrawAll) {
					if (!this->_calculateColumnBlockH(pDC, r)) return false;
					setChannelNameOffSet(pDC, r);

					pDC->FillSolidRect(r, this->m_cBackGround);
					this->_drawColumnChannelBaseLine(pDC, r);
					this->_drawColumnChannelName(pDC, r);
					this->_drawColumnDataValues(pDC, r);
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawMarksLine(pDC, rt);
					}

					rt = r;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						//	this->drawGridLinesXTime(pDC,rt,pMegData);
						this->drawSelectLineTime(pDC, rt);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}

					m_bFirstDrawAll = false;
				}

				if ((this->m_fTimeScaleX < 0.5) && (m_bDrawFast4DenseSample)) {
					drawColumnTimeXDraw2RecordXY(pDC, r);
				} else {
					drawColumnTimeDraw2RecordXY(pDC, r);//
				}
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//half X;
				int nc = this->m_nDrawColumnNo + 1;
				CRect ro = r;
				ro.right = r.right / nc;
				CRect rc = r;
				rc.left = r.right / nc;
				this->drawGridLines(pDC, ro);
				this->drawOverlay(pDC, ro);
				this->drawSelectLineTime(pDC, ro);
				{
					if (!this->_calculateColumnBlockH(pDC, rc)) return false;
					this->_drawColumnChannelBaseLine(pDC, rc);
					this->_drawColumnChannelName(pDC, rc);
					this->_drawColumnDataValues(pDC, rc);
					this->drawColumnTimeDraw2Record(pDC, rc);//
					CRect rt = rc;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = rc.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawSelectLineTime(pDC, rt);
					}
					/**/
				}
				//this->drawColumn(pDC,rc,pMegData);
			}
			//return true;
			break;
		default:
			ASSERT(false);
			//	this->drawOverlay(pDC,r,pMegData);

	}
	return true;
	/*
	//this->drawGridLinesXTime(pDC,r,pMegData);
	
		//this->updateMEGData();
	//return this->drawTimeDmn_Physc(pDC, r, m_pMegData);

	//this->m_pMegData = pMegData;


	
	*/
}

int CAcqDraw08Show::acqDrawTime(CDC *pDC, CRect r, CMeAcqTrialxj*  pMDTrial, CMeAcqDataxj* pMegData)
{
	//check and synchronize the data;
	ASSERT(pDC);
	ASSERT(!r.IsRectEmpty());

	this->m_pMegData = pMegData;
	this->m_pMDTrial = pMDTrial; ASSERT(m_pMDTrial);

	this->m_rShowRect = r;//added for draw latency;

	switch (this->m_uDisplayMode) {
		case SHOW_MODE_OVERLAY:
			{
				CRect rt = r;
				//rt.left += this->m_nColumnOffSetX;
				if (m_bFirstDrawAll) {
					pDC->FillSolidRect(r, this->m_cBackGround);


					if ((this->m_bDrawTimeDmnScaleBarX) || (this->m_bDrawTimeDmnScaleBarY)) {
						this->drawGridLines(pDC, rt);
					}

					if (this->m_bShowMarkLine) {
						this->drawMarksLine(pDC, rt);
					}


					if (this->m_bShowTrialInfo) {
						this->drawTrlInfo(pDC, r);
					}

					if (this->m_bShowScaleNote) {
						this->drawScaleNote(pDC, r);
					}


					this->drawOverlay(pDC, rt);//m_bFirstDrawAll affect this function 

					m_bFirstDrawAll = false;
				} else {

					this->drawOverlay(pDC, rt);
				}

				//this->drawSelectLineTime(pDC, rt);
			}
			break;
		case SHOW_MODE_COLUMN:
			{
				r.left = 0;
				CRect rt = r;
				if (m_bFirstDrawAll) {
					if (!this->_calculateColumnBlockH(pDC, r)) return false;
					setChannelNameOffSet(pDC, r);

					pDC->FillSolidRect(r, this->m_cBackGround);
					this->_drawColumnChannelBaseLine(pDC, r);
					this->_drawColumnChannelName(pDC, r);
					this->_drawColumnDataValues(pDC, r);
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + this->m_nColumnOffSetX + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) ;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawMarksLine(pDC, rt);
					}

					rt = r;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = r.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawSelectLineTime(pDC, rt);
					}



					m_bFirstDrawAll = false;
				}

				switch (m_nAcqDrawMode) {
					case ACQDRAW_MODE_SMOOTH:
						drawColumnTimeBegn2Record(pDC, r);
						break;
					case ACQDRAW_MODE_STANDARD:
						 drawColumnTimeDraw2Record(pDC, r);
						break;
					default:
						if ((this->m_fTimeScaleX < 0.5) && (m_bDrawFast4DenseSample)) {
							drawColumnTimeXDraw2RecordXY(pDC, r);
						} else {
							drawColumnTimeDraw2RecordXY(pDC, r);//
						}
 				}

				if (this->m_bShowScaleNote) {
					this->drawScaleNote(pDC, r);
				}
			}
			break;//return true;
		case SHOW_MODE_OVLY_CLN:
			{
				//half X;
				int nc = this->m_nDrawColumnNo + 1;
				CRect ro = r;
				ro.right = r.right / nc;
				CRect rc = r;
				rc.left = r.right / nc;
				this->drawGridLines(pDC, ro);
				this->drawOverlay(pDC, ro);
				this->drawSelectLineTime(pDC, ro);
				{
					if (!this->_calculateColumnBlockH(pDC, rc)) return false;
					this->_drawColumnChannelBaseLine(pDC, rc);
					this->_drawColumnChannelName(pDC, rc);
					this->_drawColumnDataValues(pDC, rc);
					this->drawColumnTimeDraw2Record(pDC, rc);//
					CRect rt = rc;
					for (int i = 0; i < this->m_nDrawColumnNo; i++) {
						rt.left = rc.left + i*(m_nColumnOffSetX + m_nEndOffX + m_nColumnBlockW) + this->m_nColumnOffSetX;
						rt.right = rt.left + this->m_nColumnBlockW;
						ASSERT(rt.Width() == m_nColumnBlockW);
						this->drawGridLines(pDC, rt);
						this->drawSelectLineTime(pDC, rt);
					}
					/**/
				}
				//this->drawColumn(pDC,rc,pMegData);
			}
			//return true;
			break;
		default:
			ASSERT(false);
			//	this->drawOverlay(pDC,r,pMegData);

	}
	return true;
	
}
 