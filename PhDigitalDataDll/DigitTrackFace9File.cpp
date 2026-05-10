#include "stdafx.h"
#include "digittrackface9file.h"

CDigitTrackFace9File::CDigitTrackFace9File(void)
{
}

CDigitTrackFace9File::~CDigitTrackFace9File(void)
{
}

int CDigitTrackFace9File::importPolhemusTerminalLogFile(void)
{
	CDigitDataxj* pDD = this->getCurrentDataset(-1,true);
	if(pDD){
		return pDD->importPolhemusTerminalLogFile();
	}
	return false;
}

int CDigitTrackFace9File::import4DMSIHeadshapeFile(CString sPath)
{
	CDigitDataxj* pDD = this->getCurrentDataset(-1,true);
	if(pDD){
		return pDD->import4DMSIHeadshapeFile(sPath);
	}
	return false;
}

int CDigitTrackFace9File::saveAsDHSxj(bool bAll)
{
	if(bAll){

	}else{
	CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
	if(pDD){
		return pDD->saveAsDHSxj();
	}
	}
	return false;
}

int CDigitTrackFace9File::addDHSxj(void)
{
	CDigitDataxj* pDD = this->getCurrentDataset(-1,true);
	if(pDD){
		return pDD->addDHSxj();
	}
	return false;
}

int CDigitTrackFace9File::serializeDigitTrackFaceObsolete20050627(CArchive& ar)
{
	CDigitDataxj* pDD = this->getCurrentDataset(-1,true);
	if(pDD){
		return pDD->serializePhStrSet(ar);
	}
	return false;
}

int CDigitTrackFace9File::serializeDigitTrackFace(CArchive& ar)
{
	CString sMW = _T("DIGITTRACKFACEDATA");
	DWORD version = 20060627;
	if (ar.IsStoring()){
		ar << sMW;
		ar << version;
		this->serializeDigitTrackFace20050627(ar);ar.Flush();
	}else{
		ar >> sMW;
		if(0 != sMW.Compare(_T("DIGITTRACKFACEDATA"))){
			::AfxMessageBox(_T("CDigitTrackFace9File:Wrong file format!"));
			return false;
		}
		ar >> version;
		switch(version){
			case 20060627:
				this->serializeDigitTrackFace20050627(ar);
				break;
			default:
			::AfxMessageBox(_T("CDigitTrackFace9File:Wrong file format!"));
			return false;
				
		}
	}
	return true;
}

int CDigitTrackFace9File::serializeDigitTrackFace20050627(CArchive& ar)
{
	BOOL bHasData = false;
	if(ar.IsStoring()){
		int n = this->m_ptrADigitDataxj.GetSize();
		ar << n;
		ar << this->m_nCurntDataset;
		ar << this->m_bGenerallShow;
		for(int i=0; i < n; i++){
			CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(i);
			if(pDD){
				bHasData = true;
				ar << bHasData;
				pDD->serializePhStrSet(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
	}else{
		this->cleanAllData();
		int n;
		ar >> n;
		ar >> this->m_nCurntDataset;
		ar >> this->m_bGenerallShow;
		for(int i=0; i < n; i++){
			ar >> bHasData;
			if(bHasData){
				CDigitDataxj* pDD = new CDigitDataxj();
				if(!pDD){
					::AfxMessageBox(_T("Not enough memory!"));
					goto errorReturn;
				}
				if(!pDD->serializePhStrSet(ar)) goto errorReturn;
				this->m_ptrADigitDataxj.Add(pDD);
			}
		}
		//check current item;
		n = this->m_ptrADigitDataxj.GetSize();
		if(this->m_nCurntDataset >= n); this->m_nCurntDataset = n-1;

	}
	return true;
errorReturn:
	this->cleanAllData();
	return false;
}
