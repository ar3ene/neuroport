#include "stdafx.h"
#include "MtgUnit4IndividualRefxj.h"


CMtgUnit4IndividualRefxj::CMtgUnit4IndividualRefxj()
{
}


CMtgUnit4IndividualRefxj::~CMtgUnit4IndividualRefxj()
{
}


CMtgUnit4IndividualRefxj& CMtgUnit4IndividualRefxj::operator=(const CMtgUnit4IndividualRefxj& mu)
{
	this->cleanInput2ChnlAry();


	m_nInput1ChnlID = mu.m_nInput1ChnlID;
	m_sInput1ChnlName = mu.m_sInput1ChnlName;

	m_sInput2ChnlAryName = mu.m_sInput2ChnlAryName;
	__int64 n = m_paInput2ChnlAryOperator.GetSize();
	for (__int64 i = 0; i < n; i++){
		CMtgChnlOperatorxj* mo = (CMtgChnlOperatorxj*)m_paInput2ChnlAryOperator.GetAt(i);
		if (mo){
			CMtgChnlOperatorxj* pNewMo = new CMtgChnlOperatorxj();
			if (pNewMo){
				(*pNewMo) = (*mo);
				m_paInput2ChnlAryOperator.Add(pNewMo);
			}
		}
	}
	
	m_dDivid = mu.m_dDivid;

	m_nListID = mu.m_nListID;

	return *this;
	 
}


int CMtgUnit4IndividualRefxj::serialize(CArchive& ar)
{
	DWORD   version = 20160704;
	CString magcod = _T("MONTAGEINDIVIDUALREF");

	if (ar.IsStoring()){
		ar << magcod;
		ar << version;
		if (this->serialize20160704(ar)){
			ar.Flush();
			return true;
		}
		else{
			return false;
		}
	}
	else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)){
			::AfxMessageBox(_T("The opened file is not trial data or corrupted!"));
			return false;
		}

		ar >> version;
		switch (version){
		case  20160704:
			if (!this->serialize20160704(ar)) return false;
			break;
		default:
			return false;
		}

		return true;
	}
}


int CMtgUnit4IndividualRefxj::serialize20160704(CArchive& ar)
{
	BOOL bHasItem = false;
	if (ar.IsStoring()){
		//inut 1, active channel;
		ar << m_nInput1ChnlID;
		ar << m_sInput1ChnlName;

		 

		//input 2, references;
		ar << m_sInput2ChnlAryName;

		__int64 r = m_paInput2ChnlAryOperator.GetSize();
		ar << r;
		for (__int64 k = 0; k < r; k++){
			CMtgChnlOperatorxj* pO = (CMtgChnlOperatorxj*)m_paInput2ChnlAryOperator.GetAt(k);
			if (pO){
				bHasItem = true;
				ar << bHasItem;
				ar << pO->m_dOperator;
				ar << pO->m_nChnlID;
				ar << pO->m_sName;
			}
			else{
				bHasItem = false;
				ar << bHasItem;
			}
		}

		ar << m_dDivid;
		ar << m_nListID;
 	}
	else{
		this->cleanInput2ChnlAry();

 		//inut 1, active channel;
		ar >> m_nInput1ChnlID;
		ar >> m_sInput1ChnlName;

 		//input 2, references;
		ar >> m_sInput2ChnlAryName;

		__int64 r = 0;
		ar >> r;
		for (__int64 k = 0; k < r; k++){
			ar >> bHasItem;
			if (bHasItem){
				CMtgChnlOperatorxj* pO = new CMtgChnlOperatorxj(); if (!pO) return false;
				ar >> pO->m_dOperator;
				ar >> pO->m_nChnlID;
				ar >> pO->m_sName;
				m_paInput2ChnlAryOperator.Add(pO);
			}
		}

		ar >> m_dDivid;
		ar >> m_nListID;
	}


	return true;
}
