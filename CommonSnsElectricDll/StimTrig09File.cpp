#include "stdafx.h"
#include "StimTrig09File.h"


CStimTrig09File::CStimTrig09File()
{
}


CStimTrig09File::~CStimTrig09File()
{
}

int CStimTrig09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20090701;
	DWORD   version = 200200210;
	CString magcod = _T("STIMTRIG");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (this->serializexj20200210(ar)) return true;
		//if (this->serializexj20090701(ar)) return true;
 
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not miscellanea sensor file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 200200210:
				return serializexj20200210(ar);
				break;
			case 20090701:
				return this->serializexj20090701(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong stim file format!!?"));
				return false;
		}

	}
	return false;
}

int CStimTrig09File::serializexj20090701(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_sName;
		ar << this->m_sInfo;
	} else {
		ar >> this->m_sName;
		ar >> this->m_sInfo;
	}
	return true;
}


int CStimTrig09File::serializexj20200210(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_nGeomType;


		ar << this->m_sName;
		ar << this->m_sInfo;
		ar << m_nStimpolarity;
		ar << m_nStimChnlType;

		if (m_pAcqTrigMark) {
			bHasData = true;
			ar << bHasData;

			ar << m_pAcqTrigMark->nVersion;
			ar << m_pAcqTrigMark->sName;
			ar << m_pAcqTrigMark->nSrcType;
			ar << m_pAcqTrigMark->uPattern;
			ar << m_pAcqTrigMark->uMask;
			ar << m_pAcqTrigMark->uOffset;
			ar << m_pAcqTrigMark->bSynchronize;
			ar << m_pAcqTrigMark->bAverage;
			ar << m_pAcqTrigMark->sAvrgName;
			ar << m_pAcqTrigMark->nDataPt2TrigB;
			ar << m_pAcqTrigMark->nDataPt2TrigE;
		} else {
			bHasData = false;
			ar << bHasData;
		}

		int nTotal = m_pAryAcqTrgMk.GetSize();
		ar << m_nCurrent;
		ar << nTotal;
		for (int i = 0; i < nTotal; i++) {
			ACQ_TRIG_MARK* pChnlGoem = (ACQ_TRIG_MARK*)m_pAryAcqTrgMk.GetAt(i);
			if (pChnlGoem) {
				bHasData = true;
				ar << bHasData;

				ar << pChnlGoem->nVersion;
				ar << pChnlGoem->sName;
				ar << pChnlGoem->nSrcType;
				ar << pChnlGoem->uPattern;
				ar << pChnlGoem->uMask;
				ar << pChnlGoem->uOffset;
				ar << pChnlGoem->bSynchronize;
				ar << pChnlGoem->bAverage;
				ar << pChnlGoem->sAvrgName;
				ar << pChnlGoem->nDataPt2TrigB;
				ar << pChnlGoem->nDataPt2TrigE;
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}


	} else {
		ar >> m_nGeomType;

		ar >> this->m_sName;
		ar >> this->m_sInfo;
		ar >> m_nStimpolarity;
		ar >> m_nStimChnlType;


		ar >> bHasData;
		if (bHasData) {
			ACQ_TRIG_MARK* m_pAcqTrigMark = new ACQ_TRIG_MARK();
			if (m_pAcqTrigMark) {
				ar >> m_pAcqTrigMark->nVersion;
				ar >> m_pAcqTrigMark->sName;
				ar >> m_pAcqTrigMark->nSrcType;
				ar >> m_pAcqTrigMark->uPattern;
				ar >> m_pAcqTrigMark->uMask;
				ar >> m_pAcqTrigMark->uOffset;
				ar >> m_pAcqTrigMark->bSynchronize;
				ar >> m_pAcqTrigMark->bAverage;
				ar >> m_pAcqTrigMark->sAvrgName;
				ar >> m_pAcqTrigMark->nDataPt2TrigB;
				ar >> m_pAcqTrigMark->nDataPt2TrigE;

			}
		}

		int nTotal = m_pAryAcqTrgMk.GetSize();
		ar >> m_nCurrent;
		ar >> nTotal;
		for (int i = 0; i < nTotal; i++) {
			ar >> bHasData;
			if (bHasData) {
				ACQ_TRIG_MARK* pChnlGoem = new ACQ_TRIG_MARK();
				if (pChnlGoem) {
					ar >> pChnlGoem->nVersion;
					ar >> pChnlGoem->sName;
					ar >> pChnlGoem->nSrcType;
					ar >> pChnlGoem->uPattern;
					ar >> pChnlGoem->uMask;
					ar >> pChnlGoem->uOffset;
					ar >> pChnlGoem->bSynchronize;
					ar >> pChnlGoem->bAverage;
					ar >> pChnlGoem->sAvrgName;
					ar >> pChnlGoem->nDataPt2TrigB;
					ar >> pChnlGoem->nDataPt2TrigE;

					m_pAryAcqTrgMk.Add(pChnlGoem);
				}
			}
		}

	}
	return true;
}
