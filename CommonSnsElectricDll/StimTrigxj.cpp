#include "stdafx.h"
#include "StimTrigxj.h"
#include "DlgTrigMarkSet.h"

CStimTrigxj::CStimTrigxj()
{
}


CStimTrigxj::~CStimTrigxj()
{
}


int CStimTrigxj::setupTrig()
{
	CDlgTrigMarkSet msopm;
	//msopm.m_pStimTrig = this;
	msopm.m_listTrig.m_pStimTrig = this;
	if (IDOK == msopm.DoModal()) {

		return true;
	}
	return false;
}


CStimTrigxj& CStimTrigxj::operator=(const CStimTrigxj& trig)
{
	cleanTrigMk(true, true);

	m_nGeomType = trig.m_nGeomType;

	m_sName = trig.m_sName;
	m_sInfo = trig.m_sInfo;
	m_nStimChnlType = m_nStimChnlType;
	m_nStimpolarity = m_nStimpolarity;

	if (trig.m_pAcqTrigMark) {
		(*m_pAcqTrigMark) = (*trig.m_pAcqTrigMark);
	}

	int  nChnlTotal = trig.m_pAryAcqTrgMk.GetSize();
	for (int c = 0; c < nChnlTotal; c++) {
		ACQ_TRIG_MARK* pChnlGoem = (ACQ_TRIG_MARK*)trig.m_pAryAcqTrgMk.GetAt(c);
		if (!pChnlGoem) continue;
		m_pAryAcqTrgMk.Add(pChnlGoem);

	}
	m_nCurrent = trig.m_nCurrent;

	return *this;




}
