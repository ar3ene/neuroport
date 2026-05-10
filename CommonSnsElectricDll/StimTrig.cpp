#include "stdafx.h"
#include "StimTrig.h"


CStimTrig::CStimTrig()
	:m_sName(_T("Trig"))
	, m_sInfo(_T("AcqTrig"))
	, m_nStimpolarity(0)
	, m_nCurrent(-1)
	, m_pAcqTrigMark(NULL)
{
	m_nGeomType = GEOM_STIM_TRIG;
	m_nStimChnlType = CHNL_TYPE_STIM_DIGITAL;
}


CStimTrig::~CStimTrig()
{
	cleanTrigMk(true, true);

}


int CStimTrig::cleanTrigMk(int nTrgTrl, int nTrgAcq)
{
	if (nTrgTrl) {
		if (m_pAcqTrigMark) {
			delete m_pAcqTrigMark;
			m_pAcqTrigMark = NULL;
		}
	}

	if (nTrgAcq) {
		int  nChnlTotal = m_pAryAcqTrgMk.GetSize();
		for (int c = 0; c < nChnlTotal; c++) {
			ACQ_TRIG_MARK* pChnlGoem = (ACQ_TRIG_MARK*)m_pAryAcqTrgMk.GetAt(c);
			if (pChnlGoem) {
				delete pChnlGoem;
				pChnlGoem = NULL;
			}

		}
		m_pAryAcqTrgMk.RemoveAll();
		m_nCurrent = -1;
	}
 
	return true;

}

ACQ_TRIG_MARK* CStimTrig::getSelectStim(int nListId)
{
	int  nChnlTotal = m_pAryAcqTrgMk.GetSize();
	for (int c = 0; c < nChnlTotal; c++) {
		ACQ_TRIG_MARK* pChnlGoem = (ACQ_TRIG_MARK*)m_pAryAcqTrgMk.GetAt(c);
		if (!pChnlGoem) continue;
		if (nListId == pChnlGoem->nListId) {
			m_nCurrent = c;
			return pChnlGoem;
		}

	}
	return NULL;
}


ACQ_TRIG_MARK* CStimTrig::getAcqStim(int nId)
{
	if (-1 == nId) {
		nId = m_nCurrent;
	}
	int  nChnlTotal = m_pAryAcqTrgMk.GetSize(); if (nChnlTotal <= 0) return NULL;
	if (nId < 0) nId = 0;
	if (nId > nChnlTotal) nId = nChnlTotal - 1;

	ACQ_TRIG_MARK* pChnlGoem = (ACQ_TRIG_MARK*)m_pAryAcqTrgMk.GetAt(nId);

	return pChnlGoem;
}


int CStimTrig::deleteTrig(int nId)
{
	if (-1 == nId) {
		nId = m_nCurrent;
	}
	int  nChnlTotal = m_pAryAcqTrgMk.GetSize(); if (nChnlTotal <= 0) return 0;
	if (nId < 0) nId = 0;
	if (nId > nChnlTotal) nId = nChnlTotal - 1;
	m_pAryAcqTrgMk.RemoveAt(nId);

	return m_pAryAcqTrgMk.GetSize();
}
