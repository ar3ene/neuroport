#include "stdafx.h"
#include "MeAcqData09File01E.h"


CMeAcqData09File01E::CMeAcqData09File01E()
{
}


CMeAcqData09File01E::~CMeAcqData09File01E()
{
}


int CMeAcqData09File01E::saveElectrodesInfo()
{
	//open a save file;
	static TCHAR szFilter[] = _T("Electrode File(*.epos)|*.epos|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return false;
	//check path, in case not file extension;
	CString path = FileDlg.GetPathName();
	if (-1 == path.Find(_T(".epos"))) {
		path += _T(".epos");
	}
	CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
		return false;
	}
	CArchive ar(&file, CArchive::store);

	this->serializeElectrodeInfo(ar, false);

	ar.Flush();
	file.Flush();
	file.Close();

	return true;

}

int CMeAcqData09File01E::openElectrodeInfo(bool bOpen2AllTrial)
{

	CWaitCursor wc;
	static TCHAR szFilter[] = _T("Electrode File(*.epos)|*.epos|All Files(*.*)|*.*||");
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

	this->serializeElectrodeInfo(ar, bOpen2AllTrial);

	//ar.Close();
	file.Close();

	return true;
}


int CMeAcqData09File01E::openSeegInfo(int bOpen2AllTrial)
{

	CWaitCursor wc;
	static TCHAR szFilter[] = _T("SEEG File(*.seeg)|*.seeg|All Files(*.*)|*.*||");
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

	this->serializeSeegInfo(ar, bOpen2AllTrial);

	//ar.Close();
	file.Close();

	return true;


}


int CMeAcqData09File01E::saveSeegInfo()
{

	//open a save file;
	static TCHAR szFilter[] = _T("SEEG File(*.seeg)|*.seeg|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return false;
	//check path, in case not file extension;
	CString path = FileDlg.GetPathName();
	if (-1 == path.Find(_T(".seeg"))) {
		path += _T(".seeg");
	}
	CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
		return false;
	}
	CArchive ar(&file, CArchive::store);

	this->serializeSeegInfo(ar, false);

	ar.Flush();
	file.Flush();
	file.Close();

	return true;

}


int CMeAcqData09File01E::serializeSeegInfo(CArchive& ar, int bOpen2AllTrials)
{

	DWORD   version = 20171006;
	CString magcod = _T("SEEGINFO");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (this->serializeSeegInfo20171006(ar, bOpen2AllTrials)) {
			return true;
		} else {
			return false;
		}
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not electrode information file or corrupted!"));
			return false;
		}
		ar >> version;

		switch (version) {
			case 20171006:
				return this->serializeSeegInfo20171006(ar, bOpen2AllTrials);
				break;
			default:
				::AfxMessageBox(_T("Wrong SEEG information file format!!?"));
				return false;
		}
	}

	return true;

}


int CMeAcqData09File01E::serializeSeegInfo20171006(CArchive& ar, int bOpen2AllTrials)
{

	BOOL bHasData;
	if (ar.IsStoring()) {
		CMeAcqTrialxj* pTrl = getTrialRecord();
		if (pTrl) {
			bHasData = true;
			ar << bHasData;
		} else {
			bHasData = false;
			return false;
		}
		__int64 nP = pTrl->m_paSeegProbe.GetSize();
		ar << nP;
		for (int c = 0; c < nP; c++) {
			CSeegProbexj* pSp = (CSeegProbexj*)pTrl->m_paSeegProbe.GetAt(c);
			if (pSp) {
				bHasData = true;
				ar << bHasData;
				pSp->serializexj(ar);
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}


	} else {

		//read SEEg;
		ar >> bHasData;
		if (!bHasData) return true;
		__int64 nP = 0;
		ar >> nP;
		CPtrArray paSEEG;
		for (int c = 0; c < nP; c++) {
			ar >> bHasData;
			if (bHasData) {
				CSeegProbexj* pSp = new CSeegProbexj();
				if (!pSp) return false;
				pSp->serializexj(ar);
				paSEEG.Add(pSp);
			}
		}

		if (bOpen2AllTrials) {
			for (int t = 0; t < m_nTotalTrial; t++) {
				CMeAcqTrialxj* pTrl = getTrialRecord(t);
				if (!pTrl) continue;
				pTrl->cleanSeegProbe();

				__int64 nP = paSEEG.GetSize();
				for (__int64 s = 0; s < nP; s++) {
					CSeegProbexj* pSold = (CSeegProbexj*)paSEEG.GetAt(s);
					if (!pSold) continue;

					CSeegProbexj* pSp = new CSeegProbexj();
					if (!pSp) return false;
					(*pSp) = (*pSold);

					pTrl->m_paSeegProbe.Add(pSp);
				}
			}

			//clean up;
			__int64 nP = paSEEG.GetSize();
			for (__int64 s = 0; s < nP; s++) {
				CSeegProbexj* pSold = (CSeegProbexj*)paSEEG.GetAt(s);
				delete pSold;
			}
			paSEEG.RemoveAll();

		} else {

			CMeAcqTrialxj* pTrl = getTrialRecord(-1);
			if (pTrl) {
				pTrl->cleanSeegProbe();

				__int64 nP = paSEEG.GetSize();
				for (__int64 s = 0; s < nP; s++) {
					CSeegProbexj* pSold = (CSeegProbexj*)paSEEG.GetAt(s);
					pTrl->m_paSeegProbe.Add(pSold);
				}

				paSEEG.RemoveAll();
			}
		}

	}

	return true;

}


int CMeAcqData09File01E::serializeElectrodeInfo(CArchive& ar, bool bOpen2AllTrial)
{
	DWORD   version = 20170726;
	CString magcod = _T("ELECTRODINFOFILE");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (this->serializeElectrodeInfo20170726(ar, bOpen2AllTrial)) {
			return true;
		} else {
			return false;
		}
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not electrode information file or corrupted!"));
			return false;
		}
		ar >> version;

		switch (version) {
			case 20170726:
				return this->serializeElectrodeInfo20170726(ar, bOpen2AllTrial);
				break;
			default:
				::AfxMessageBox(_T("Wrong electrode information file format!!?"));
				return false;
		}
	}

	return true;
}

int CMeAcqData09File01E::serializeElectrodeInfo20170726(CArchive& ar, bool bOpen2AllTrial)
{
	BOOL bHasData;
	if (ar.IsStoring()) {
		CMeAcqTrialxj* pTrl = getTrialRecord();  ASSERT(pTrl);
		if (!pTrl) return false;

		CMeAcgChannelxj** ppC = pTrl->getAllChannelPt(); ASSERT(ppC);
		if (NULL == ppC) return false;
		int nTc = pTrl->getTotalChannel();		   ASSERT(nTc >= 1);
		if (nTc <= 0) return false;

		ar << nTc;
		for (int c = 0; c < nTc; c++) {
			if ((NULL == ppC[c]) || (!ppC[c]->isEEGChannel()) || (!ppC[c]->getEegElectrode(false))) {
				bHasData = false;
				ar << bHasData;
			} else {
				bHasData = true;
				ar << bHasData;

				ar << ppC[c]->m_nChannelType;
				CEEGelectrodexj* pE = ppC[c]->getEegElectrode(false);  ASSERT(pE);
				pE->serializexj(ar);
			}

		}


	} else {
		int nTc = 0;
		ar >> nTc;
		if (nTc <= 0) return false;

		int* pChnlType = new int[nTc]; if (!pChnlType) return false;
		CEEGelectrodexj** pE = new 	 CEEGelectrodexj*[nTc];	 if (!pE) return false;

		for (int c = 0; c < nTc; c++) {
			ar >> bHasData;
			if (bHasData) {
				ar >> pChnlType[c];
				pE[c] = new CEEGelectrodexj();
				if (!pE[c]) {  //clean return;

					for (int cc = c; cc >= 0; cc--) {
						if (pE[cc]) delete pE[cc];
					}
					delete pE;
					return false;
				}

				pE[c]->serializexj(ar);
			} else {
				pE[c] = NULL;
				pChnlType[c] = CHNL_TYPE_NONE;
			}
		}

		//set to trial or all trials;
		BOOL bCheckChnl = true;
		int nTb = m_nCurntTrial;
		int nTe = m_nCurntTrial;
		if (bOpen2AllTrial) {
			nTb = 0;
			nTe = getTotalTrial() - 1;
		}
		for (int t = nTb; t <= nTe; t++) {
			CMeAcqTrialxj* pTrl = getTrialRecord(t);
			if (!pTrl) continue;
			CMeAcgChannelxj** ppC = pTrl->getAllChannelPt(); ASSERT(ppC);
			if (NULL == ppC)continue;
			int nTcOld = pTrl->getTotalChannel();
			if (nTcOld <= 0)continue;
			if (bCheckChnl) {
				if (nTc != nTcOld) {
					CString s;
					s.Format(_T("Channel number does not match: %d->%d ! Continue?"), nTcOld, nTc);
					if (IDNO == AfxMessageBox(s, MB_YESNO)) {
						//CLEAR AND RETURN;

						return false;
					}
					bCheckChnl = false;
				}
			}

			for (int c = 0; c < nTc; c++) {
				if (!pE[c]) continue;
				if (c >= nTcOld) break;

				if (!ppC[c]->m_Geom.pEetd) {
					if (ppC[c]->m_Geom.pMsns) {
						delete	ppC[c]->m_Geom.pMsns;
						ppC[c]->m_Geom.pMsns = NULL;
					}
					if (ppC[c]->m_Geom.pStimTrig) {
						delete	ppC[c]->m_Geom.pStimTrig;
						ppC[c]->m_Geom.pStimTrig = NULL;
					}
					if (ppC[c]->m_Geom.pMisc) {
						delete	ppC[c]->m_Geom.pMisc;
						ppC[c]->m_Geom.pMisc = NULL;
					}
					ppC[c]->m_Geom.pEetd = new CEEGelectrodexj();
					if (!ppC[c]->m_Geom.pEetd) {
						break;
					}
				}

				ASSERT(ppC[c]->m_Geom.pEetd);
				(*ppC[c]->m_Geom.pEetd) = (*pE[c]);
				ppC[c]->m_nChannelType = pChnlType[c];

			}

		}

		//clean up;
		delete[]pChnlType;
		for (int c = 0; c < nTc; c++) {
			if (pE[c]) delete pE[c];
		}
		delete[]pE;

	}


	return true;
}

