#include "stdafx.h"
#include "StmTrgAcqAryxj.h"
#include "DlgTrigMarkSet.h"

CStmTrgAcqAryxj::CStmTrgAcqAryxj()
{
}


CStmTrgAcqAryxj::~CStmTrgAcqAryxj()
{
}


int CStmTrgAcqAryxj::setupTrig()
{
	CDlgTrigMarkSet msopm;
	//msopm.m_pStimTrig = this;
	msopm.m_listTrig.m_pStimTrig = this;
	if (IDOK == msopm.DoModal()) {

		return true;
	}
	return false;
}


CStmTrgAcqAryxj& CStmTrgAcqAryxj::operator=(const CStmTrgAcqAryxj& trig)
{
	m_nGeomType = trig.m_nGeomType;

	m_sName = trig.m_sName;
	m_sInfo = trig.m_sInfo;
	m_nCurrent = trig.m_nCurrent;

	cleanTrigMk();
	int  nChnlTotal = trig.m_pAryAcqTrgMk.GetSize();
	for (int c = 0; c < nChnlTotal; c++) {
		ACQ_TRIG_MARK* pChnlGoem = (ACQ_TRIG_MARK*)trig.m_pAryAcqTrgMk.GetAt(c);
		if (!pChnlGoem) continue;
		m_pAryAcqTrgMk.Add(pChnlGoem);

	}
	m_nCurrent = trig.m_nCurrent;

	return *this;
}
