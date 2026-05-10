#include "stdafx.h"
#include "MarkerManager09File.h"

CMarkerManager09File::CMarkerManager09File(void)
{
}

CMarkerManager09File::~CMarkerManager09File(void)
{
}

int CMarkerManager09File::serializeMLM(CArchive& ar)
{
	//DWORD   version = 20060616;
	DWORD version = 20170702;
	CString magicword = _T("MEGLISTMKS");
	if (ar.IsStoring()){
		ar << magicword;
		ar << version;
		if (this->serialize20170702(ar)) return true;
		//this->serialize20060616(ar);
		//ar.Flush();
	}else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magicword)){
			::AfxMessageBox(_T("It is not Mark/class/trigger file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version){
			case 20170702:
				if(this->serialize20170702(ar)) return true;
				break;
			case 20060616:
				if(this->serialize20060616(ar)) return true;
				break;
			default:
				::AfxMessageBox(_T("Wrong Mark/class/trigger  file format!!?"));
				return false;
		}
	}

	::AfxMessageBox(_T("Wrong Mark/class/trigger  file format!!?"));
	return false;
}

int CMarkerManager09File::serialize20060616(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_nCurntMarkxj;
		int nTotal = this->m_paTrigMarkxj.GetSize();
		ar << nTotal;
		BOOL bHasData = true;
		for(int i = 0; i < nTotal; i++){
			CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
			if(pMM){
				bHasData = true;
				ar << bHasData;
				pMM->serializexj(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
	}else{
		this->cleanMarks();

		ar >> this->m_nCurntMarkxj;
		int nTotal = 0; 
		ar >> nTotal;
		BOOL bHasData = false;
		for(int i = 0; i < nTotal; i++){
			ar >> bHasData;
			if(bHasData){
				CMarkerDataxj* pMM = new CMarkerDataxj();
				if(!pMM) return false;
				pMM->serializexj(ar);
				m_paTrigMarkxj.Add(pMM);
			}
		}
	}

	return true;
}


int CMarkerManager09File::serialize20140516(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_sName;
		ar << this->m_trgScnParam.nScanType;
		ar << this->m_trgScnParam.nTrigPulseType;
		ar << this->m_trgScnParam.dThreshold;
		ar << this->m_trgScnParam.sNameBasic;

		ar << this->m_nCurntMarkxj;
		int nTotal = this->m_paTrigMarkxj.GetSize();
		ar << nTotal;
		BOOL bHasData = true;
		for(int i = 0; i < nTotal; i++){
			CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
			if(pMM){
				bHasData = true;
				ar << bHasData;
				pMM->serializexj(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
	}else{
		this->cleanMarks();

		ar >> this->m_sName;
		ar >> this->m_trgScnParam.nScanType;
		ar >> this->m_trgScnParam.nTrigPulseType;
		ar >> this->m_trgScnParam.dThreshold;
		ar >> this->m_trgScnParam.sNameBasic;

		ar >> this->m_nCurntMarkxj;
		int nTotal = 0; 
		ar >> nTotal;
		BOOL bHasData = false;
		for(int i = 0; i < nTotal; i++){
			ar >> bHasData;
			if(bHasData){
				CMarkerDataxj* pMM = new CMarkerDataxj();
				if(!pMM) return false;
				pMM->serializexj(ar);
				m_paTrigMarkxj.Add(pMM);
			}
		}
	}

	return true;
}


int CMarkerManager09File::serialize20170702(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_sName;
		ar << this->m_trgScnParam.nScanType;
		ar << this->m_trgScnParam.nTrigPulseType;
		ar << this->m_trgScnParam.dThreshold;
		ar << this->m_trgScnParam.sNameBasic;

		ar << this->m_nCurntMarkxj;
		int nTotal = this->m_paTrigMarkxj.GetSize();
		ar << nTotal;
		BOOL bHasData = true;
		for (int i = 0; i < nTotal; i++){
			CMarkerDataxj* pMM = (CMarkerDataxj*)this->m_paTrigMarkxj.GetAt(i);
			if (pMM){
				bHasData = true;
				ar << bHasData;
				pMM->serializexj(ar);
			} else{
				bHasData = false;
				ar << bHasData;
			}
		}

		ar << m_dAiPmThreshold;
		ar << m_nAiPmType;

	} else{
		this->cleanMarks();

		ar >> this->m_sName;
		ar >> this->m_trgScnParam.nScanType;
		ar >> this->m_trgScnParam.nTrigPulseType;
		ar >> this->m_trgScnParam.dThreshold;
		ar >> this->m_trgScnParam.sNameBasic;

		ar >> this->m_nCurntMarkxj;
		int nTotal = 0;
		ar >> nTotal;
		BOOL bHasData = false;
		for (int i = 0; i < nTotal; i++){
			ar >> bHasData;
			if (bHasData){
				CMarkerDataxj* pMM = new CMarkerDataxj();
				if (!pMM) return false;
				pMM->serializexj(ar);
				m_paTrigMarkxj.Add(pMM);
			}
		}


		ar >> m_dAiPmThreshold;
		ar >> m_nAiPmType;
	}

	return true;
}
