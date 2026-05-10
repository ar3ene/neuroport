#pragma once
#include "CoordinateProcess08MyBrainAreaLabel.h"
class   AFX_EXT_CLASS  CCoordinateProcess09File : public CCoordinateProcess08MyBrainAreaLabel {
public:
	CCoordinateProcess09File();
	~CCoordinateProcess09File();
public:
	int openBrainAreaLabelMe();
	int openBrainAreaLabelTal();
	int openBrainAreaLabelMni();

	int saveBrainAreaLabelMe();
	int saveBrainAreaLabelTal();
	int saveBrainAreaLabelMni();
};
//
//
//
//protected:
//	int serializeBAL(CArchive& ar, CPtrArray& ptA, __int64& nSelect);
//
//private:
//	int serializeBAL20190912(CArchive& ar, CPtrArray& ptA, __int64& nSelect);
//public:
//
//int CCoordinateProcess09File::serializeBAL(CArchive& ar, CPtrArray& ptA, __int64& nSelect)
//{
//	DWORD version = 20190912;
//	CString MW = _T("BRAINAREALABELS");
//	BOOL b = true;
//	if (ar.IsStoring()) {
//		ar << MW;
//		ar << version;
//		if (serializeBAL20190912(ar, ptA, nSelect)) return true;
//
//	} else {
//		CString s;
//		ar >> s;
//		if (0 != s.Compare(MW)) {
//			::AfxMessageBox(_T("Brain Area label File format error"));
//			return false;
//		}
//		ar >> version;
//		switch (version) {
//			case 20190912:
//				if (this->serializeBAL20190912(ar, ptA, nSelect)) return true;
//				break;
//			default:
//				::AfxMessageBox(_T("Brain Area label File format error"));
//				return false;
//		}
//	}
//
//	::AfxMessageBox(_T("Brain Area label File format error"));
//	return false;
//}
//
//
//int CCoordinateProcess09File::serializeBAL20190912(CArchive& ar, CPtrArray& ptA, __int64& nSelect)
//{
//	BOOL bHasData;
//	if (ar.IsStoring()) {
//		ar << nSelect;
//		__int64 nSz = ptA.GetSize();
//		ar << nSz;
//		for (__int64 i = 0; i < nSz; i++) {
//			ME_BRAIN_POINT_LABEL* pBal = (ME_BRAIN_POINT_LABEL*)ptA.GetAt(i);
//			if (pBal) {
//				bHasData = true;
//				ar << bHasData;
//
//				ar << pBal->nIndex;
//				ar << pBal->nBrainArea;
//				for (int k = 0; k < 4; k++) {
//					ar << pBal->dPoint[k];
//					ar << pBal->nPoint[k];
//				}
//				ar << pBal->sName;
//			} else {
//				bHasData = false;
//				ar << bHasData;
//			}
//		}
//
//	} else {
//
//		//clean old;
//		cleanPtrBal(ptA);
//
//		//read new;
//		ar >> nSelect;
//		__int64 nSz = 0;
//		ar >> nSz;
//		for (__int64 i = 0; i < nSz; i++) {
//			ar >> bHasData;
//			if (!bHasData) continue;
//
//			ME_BRAIN_POINT_LABEL* pBal = new ME_BRAIN_POINT_LABEL();
//			if (!pBal) return false;
//
//			ar >> pBal->nIndex;
//			ar >> pBal->nBrainArea;
//			for (int k = 0; k < 4; k++) {
//				ar >> pBal->dPoint[k];
//				ar >> pBal->nPoint[k];
//			}
//			ar >> pBal->sName;
//
//			ptA.Add(pBal);
//		}
//
//	}
//
//	return true;
//}
