#include "stdafx.h"
#include "MtgUnit4CommonRefxj.h"


CMtgUnit4CommonRefxj::CMtgUnit4CommonRefxj()
	: m_bMtgWorkBackup(true)
{
}


CMtgUnit4CommonRefxj::~CMtgUnit4CommonRefxj()
{
	this->cleanMontageCrInfo();
}


int CMtgUnit4CommonRefxj::cleanMontageCrInfo()
{
	int n1 = m_paInput1ChnlIdName.GetSize();
	for (int j = 0; j < n1; j++){
		CMtgChnlIdNamexj* pCin = (CMtgChnlIdNamexj*)m_paInput1ChnlIdName.GetAt(j);
		if (pCin){
			delete pCin;
		}
	}
	m_paInput1ChnlIdName.RemoveAll();


	int n = m_paInput2ChnlAryOperator.GetSize();
	for (int i = 0; i < n; i++){
		CMtgChnlOperatorxj* pM = (CMtgChnlOperatorxj*)m_paInput2ChnlAryOperator.GetAt(i);
		if (pM){
			delete pM;
		}
	}

	m_paInput2ChnlAryOperator.RemoveAll();


	m_dDivid = 1.0;

	return n;
}


int CMtgUnit4CommonRefxj::serialize(CArchive& ar)
{
	DWORD   version = 20160704;
	CString magcod = _T("MONTAGECOMMONREF");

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


int CMtgUnit4CommonRefxj::serialize20160704(CArchive& ar)
{
	BOOL bHasItem = false;
	if (ar.IsStoring()){
		
		//input 1 channel name;
		__int64 n = this->m_paInput1ChnlIdName.GetSize();
		ar << n;
		for (__int64 i = 0; i < n; i++){
			CMtgChnlIdNamexj* pIdName = (CMtgChnlIdNamexj*)this->m_paInput1ChnlIdName.GetAt(i);
			if (pIdName){
				bHasItem = true;
				ar << bHasItem;
				ar << pIdName->m_nChnlID;
				ar << pIdName->m_sChnlName;
			}
			else{
				bHasItem = false;
				ar << bHasItem;
			}
		}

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
		ar << m_bMtgWorkBackup;

	}
	else{
		this->cleanMontageCrInfo();

		//input 1 channel name;
		__int64 n = 0;
		ar >> n;
		for (__int64 i = 0; i < n; i++){
			ar >> bHasItem;
			if (bHasItem){
				CMtgChnlIdNamexj* pIdName = new CMtgChnlIdNamexj(); if (!pIdName) return false;
				ar >> pIdName->m_nChnlID;
				ar >> pIdName->m_sChnlName;
				m_paInput1ChnlIdName.Add(pIdName);
			}
 		}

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
		ar >> m_bMtgWorkBackup;

	}


	return true;
}
