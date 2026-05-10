#include "stdafx.h"
#include "BrainRegion09File.h"


CBrainRegion09File::CBrainRegion09File()
{
}


CBrainRegion09File::~CBrainRegion09File()
{
}

int CBrainRegion09File::openBrainPointLabel()
{
	CWaitCursor wc;
	static TCHAR szFilter[] = _T("Brain Area Label(*.bpl)|*.bpl|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return false;
	CString sPath = FileDlg.GetPathName();

	CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	if (!file.Open(sPath, CFile::modeRead)) {
		return false;
	}
	CArchive ar(&file, CArchive::load);

	this->serializeBpt(ar);

	file.Close();

	return true;
}

int CBrainRegion09File::saveBrainPointLabel()
{
	//open a save file;
	static TCHAR szFilter[] = _T("Brain Area Label(*.bpl)|*.bpl|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CString m_sVIName = _T("BrainAreaLabel.bpl");
	CFileDialog FileDlg(FALSE, NULL, m_sVIName, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return false;
	//check path, in case not file extension;
	CString path = FileDlg.GetPathName();
	if (-1 == path.Find(_T(".bpl"))) {
		path += _T(".bpl");
	}
	CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
		return false;
	}
	CArchive ar(&file, CArchive::store);

	if (!this->serializeBpt(ar)) return false;

	ar.Flush();
	file.Flush();
	file.Close();

	return true;
}
 
int CBrainRegion09File::serializeBpt(CArchive& ar)
{
	//DWORD version = 20190912;
	DWORD version = 20190917;
	CString MW = _T("BrainPointLabel");
	BOOL b = true;
	if (ar.IsStoring()) {
		ar << MW;
		ar << version;
		if (serializeBpt20190917(ar)) return true;
 		//if (serializeBpt20190912(ar)) return true;

	} else {
		CString s;
		ar >> s;
		if (0 != s.Compare(MW)) {
			::AfxMessageBox(_T("Brain Area label File format error"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20190917:
				if (this->serializeBpt20190917(ar)) return true;
				break;
			case 20190912:
				if (this->serializeBpt20190912(ar)) return true;
				break;
			default:
				::AfxMessageBox(_T("Brain Area label File format error"));
				return false;
		}
	}

	::AfxMessageBox(_T("Brain Area label File format error"));
	return false;
}

int CBrainRegion09File::serializeBpt20190912(CArchive& ar)
{
	BOOL bHasData;
	if (ar.IsStoring()) {
		ar << m_nPtSelect;
		__int64 nSz = m_paBrnPtLb.GetSize();
		ar << nSz;
		for (__int64 i = 0; i < nSz; i++) {
			ME_BRAIN_POINT_LABEL* pBal = (ME_BRAIN_POINT_LABEL*)m_paBrnPtLb.GetAt(i);
			if (pBal) {
				bHasData = true;
				ar << bHasData;

				ar << pBal->nIndex;
				ar << pBal->nBrainArea;
				for (int k = 0; k < 4; k++) {
					ar << pBal->dPoint[k];
					ar << pBal->nPoint[k];
				}
				ar << pBal->sName;
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}

	} else {

		//clean old;
		cleanAll();//cleanPtrBal(ptA);

		//read new;
		ar >> m_nPtSelect;
		__int64 nSz = 0;
		ar >> nSz;
		for (__int64 i = 0; i < nSz; i++) {
			ar >> bHasData;
			if (!bHasData) continue;

			ME_BRAIN_POINT_LABEL* pBal = new ME_BRAIN_POINT_LABEL();
			if (!pBal) return false;

			ar >> pBal->nIndex;
			ar >> pBal->nBrainArea;
			for (int k = 0; k < 4; k++) {
				ar >> pBal->dPoint[k];
				ar >> pBal->nPoint[k];
			}
			ar >> pBal->sName;

			m_paBrnPtLb.Add(pBal);
		}

	}

	return true;
}

int CBrainRegion09File::serializeBpt20190917(CArchive& ar)
{
	BOOL bHasData;
	if (ar.IsStoring()) {
		ar << m_nPtSelect;
		__int64 nSz = m_paBrnPtLb.GetSize();
		ar << nSz;
		for (__int64 i = 0; i < nSz; i++) {
			ME_BRAIN_POINT_LABEL* pBal = (ME_BRAIN_POINT_LABEL*)m_paBrnPtLb.GetAt(i);
			if (pBal) {
				bHasData = true;
				ar << bHasData;

				ar << pBal->nIndex;
				ar << pBal->nBrainRegion;
				ar << pBal->nBrainArea;
				for (int k = 0; k < 4; k++) {
					ar << pBal->dPoint[k];
					ar << pBal->nPoint[k];
				}
				ar << pBal->sName;
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}

	} else {

		//clean old;
		cleanAll();//cleanPtrBal(ptA);

		//read new;
		ar >> m_nPtSelect;
		__int64 nSz = 0;
		ar >> nSz;
		for (__int64 i = 0; i < nSz; i++) {
			ar >> bHasData;
			if (!bHasData) continue;

			ME_BRAIN_POINT_LABEL* pBal = new ME_BRAIN_POINT_LABEL();
			if (!pBal) return false;

			ar >> pBal->nIndex;
			ar >> pBal->nBrainRegion;
			ar >> pBal->nBrainArea;
			for (int k = 0; k < 4; k++) {
				ar >> pBal->dPoint[k];
				ar >> pBal->nPoint[k];
			}
			ar >> pBal->sName;

			m_paBrnPtLb.Add(pBal);
		}

	}

	return true;
}
