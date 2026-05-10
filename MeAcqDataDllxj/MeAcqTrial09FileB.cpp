#include "stdafx.h"
#include "MeAcqTrial09FileB.h"


CMeAcqTrial09FileB::CMeAcqTrial09FileB()
{
}


CMeAcqTrial09FileB::~CMeAcqTrial09FileB()
{
}

int CMeAcqTrial09FileB::_01serializeAcqTralBasic(CArchive& ar)
{
	__int64 m_nSelectPtB = 0;// for old compatible only
	__int64 m_nSelectPtE = 0;

	if (ar.IsStoring()) {
		ar << m_nFlag;
		ar << m_bGoodTrial;
		ar << m_bMegSnsr2dPlaneDone;
		ar << m_nSelectPtB;
		ar << m_nSelectPtE;
		ar << this->m_bHasData;
		ar << this->m_bDataLoaded;
		ar << this->m_sTrialName;
		ar << this->m_sFilePath;
		ar << this->m_bVirtualTrial;
		ar << this->m_nTrialType;
		ar << this->m_nTrialID;


		ar << m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin;
		ar << m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax;
		ar << m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin;
		ar << m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax;
		ar << m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin;
		ar << m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax;

		//contour map;
		ar << m_cntMap2DInfo4MEG.m_f2dCntMapXmin;
		ar << m_cntMap2DInfo4MEG.m_f2dCntMapXmax;
		ar << m_cntMap2DInfo4MEG.m_f2dCntMapYmin;
		ar << m_cntMap2DInfo4MEG.m_f2dCntMapYmax;
		ar << m_cntMap2DInfo4MEG.m_f2dCntMapScale;


	} else {
		ar >> m_nFlag;
		ar >> m_bGoodTrial;
		ar >> m_bMegSnsr2dPlaneDone;
		ar >> m_nSelectPtB;
		ar >> m_nSelectPtE;
		ar >> this->m_bHasData;
		ar >> this->m_bDataLoaded;
		ar >> this->m_sTrialName;
		ar >> this->m_sFilePath;
		ar >> this->m_bVirtualTrial;
		ar >> this->m_nTrialType;
		ar >> this->m_nTrialID;


		ar >> m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin;
		ar >> m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax;
		ar >> m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin;
		ar >> m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax;
		ar >> m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin;
		ar >> m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax;

		//contour map;
		ar >> m_cntMap2DInfo4MEG.m_f2dCntMapXmin;
		ar >> m_cntMap2DInfo4MEG.m_f2dCntMapXmax;
		ar >> m_cntMap2DInfo4MEG.m_f2dCntMapYmin;
		ar >> m_cntMap2DInfo4MEG.m_f2dCntMapYmax;
		ar >> m_cntMap2DInfo4MEG.m_f2dCntMapScale;

	}

	return true;
}

int CMeAcqTrial09FileB::_02serializeAcqTralChnls(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_nCurntChannel;
		ar << m_nTotalChannel;
		bHasData = false;
		if (m_ppMDChannelxj) {
			bHasData = true;
			ar << bHasData;
			for (int i = 0; i < m_nTotalChannel; i++) {
				//TRACE(_T("****save channel:%d\n"), i);
				if (m_ppMDChannelxj[i]) {
					bHasData = true;
					ar << bHasData;
					if (!this->m_ppMDChannelxj[i]->serializeAcqxj(ar)) return false;
				} else {
					bHasData = false;
					ar << bHasData;
				}

			}
		} else {
			bHasData = false;
			ar << bHasData;
		}
	} else {
		//clean;
		this->_cleanTrialChannels();
		//this->_bkFileOpen(this->m_sFilePath);
		//
		ar >> m_nCurntChannel;
		ar >> m_nTotalChannel;
		bHasData = false;
		ar >> bHasData;
		if (bHasData) {
			CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(m_nTotalChannel*sizeof(CMeAcgChannelxj *));
			if (!pNC) {
				::AfxMessageBox(_T("Not enough memory!"));
				return false;
			}
			for (int i = 0; i < m_nTotalChannel; i++) {
				//TRACE(_T("****read channel:%d \n"), i);
				ar >> bHasData;
				if (bHasData) {
					pNC[i] = new CMeAcgChannelxj();
					if (!pNC[i]) {
						::AfxMessageBox(_T("Not enough memory?"));
						break;
					}
					if (!pNC[i]->serializeAcqxj(ar)) return false;
				} else {
					pNC[i] = NULL;
				}
			}
			this->m_ppMDChannelxj = pNC;
		} else {
			this->m_ppMDChannelxj = NULL;
		}
	}

	return true;

}

int CMeAcqTrial09FileB::_05serializeAcqTrigMarks(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_lStartTime;	    // real (clock) time at start of epoch
		ar << m_dStimulusTime;	// seconds from StartTime
		ar << m_uStimulusCode;	// stimulus code (0-255)
		ar << m_nTrigName;
		ar << m_nTrigValue;
		ar << m_nTrigPrePts;
	} else {
		ar >> m_lStartTime;	    // real (clock) time at start of epoch
		ar >> m_dStimulusTime;	// seconds from StartTime
		ar >> m_uStimulusCode;	// stimulus code (0-255)
		ar >> m_nTrigName;
		ar >> m_nTrigValue;
		ar >> m_nTrigPrePts;
	}

	return true;
}

int CMeAcqTrial09FileB::_06serializeAcqTrialHeadLocation(CArchive& ar)
{
	return this->m_HLtrial.serializexj(ar);
	//return true;
}

int CMeAcqTrial09FileB::exportMEGData2TxtFile(CFile& file, int nChannel, __int64 nSelectB, __int64 nSelectE, BOOL bSelect)
{
	if (this->m_nTotalChannel <= 0) return false;

	if (-1 == nChannel) {
		nChannel = this->m_nCurntChannel;
	}
	if (nChannel < 0) nChannel = 0;
	if (nChannel >= this->m_nTotalChannel) nChannel = this->m_nTotalChannel - 1;
	if (!this->m_ppMDChannelxj[nChannel]) return false;

	return this->m_ppMDChannelxj[nChannel]->exportMEGData2TxtFile(file, nSelectB, nSelectE, bSelect);

	//return 0;
}

int CMeAcqTrial09FileB::exportSnsrInf2TxtFile(CFile& file)
{
	int cw = 0;
	for (int c = 0; c< this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		this->m_ppMDChannelxj[c]->exportSnsrInf2TxtFile(file);
		cw++;
	}

	return cw;
}

int CMeAcqTrial09FileB::serializexj(CArchive& ar)
{
 	DWORD   version = 20200727;
	CString magcod = _T("MEACQTRIALXJ");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (this->serializexj20200727(ar)) {
			ar.Flush();
			return true;
		} else {
			return false;
		}
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			AfxMessageBox(_T("The opened file is not trial or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20200727:
				if (!this->serializexj20200727(ar)) return false;
				break;
			default:
				::AfxMessageBox(_T("Wrong MeAcqTrial file format!!?"));
				return false;
		}
	}

	return true;

}

int CMeAcqTrial09FileB::saveTrialData(CString& sPath, const CDocument* pDoc, CString sMainPath, bool bMakeNew)
{
	CString sNewPath = sPath;
	if (!bMakeNew) {//not make new one, try to find the old one;
		sNewPath = this->findFile4FilePath(sPath, pDoc, sMainPath, false);
	}

	CFile file;
	CFileException e;

	if (!file.Open(sNewPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive, &e)) {
		TCHAR szError[1024];
		e.GetErrorMessage(szError, 1024);
		CString error(szError);
		AfxMessageBox(error);

		CString s;
		s.Format(_T("File save error:%s %d, would you like to save as a new file?"), sNewPath, e.m_cause);

		if (IDNO == ::AfxMessageBox(s, MB_YESNO)) return false;
		static int nFilterIndex = 1;
		TCHAR szFilter[] = _T("MEG trial files (*.trl)|*.trl|All Files (*.*)|*.*||");

		//potential file name;
		CString findPath, filenam;
		findPath = sNewPath;
		TCHAR drive[_MAX_DRIVE];
		TCHAR dir[_MAX_DIR];
		TCHAR fname[_MAX_FNAME];
		TCHAR ext[_MAX_EXT];
		errno_t err;

		err = _wsplitpath_s(findPath, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
		if (err == 0) {
			filenam = fname;
		}
		CFileDialog FileDlg(FALSE, NULL, filenam, OFN_ENABLESIZING, szFilter);
		FileDlg.m_ofn.nFilterIndex = (DWORD)nFilterIndex;

		if (FileDlg.DoModal() != IDOK) return false;

		nFilterIndex = FileDlg.m_ofn.nFilterIndex;
		findPath = FileDlg.GetPathName();
		if (!file.Open(findPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive, &e)) {
			return false;
		}
		sNewPath = findPath;
	}
	this->m_sFilePath = sNewPath;     //put here so as to be saved;
	CArchive ar(&file, CArchive::store);
	if (!this->serializexj(ar)) {
		::AfxMessageBox(_T("Save trail data error!"));
		return false;
	}
	ar.Flush();
	ar.Close();
	file.Flush();
	file.Close();

	return true;
	//this->_bkFileOpen(sPath);
}

int CMeAcqTrial09FileB::saveTrialData4Acq(CString& sPath, CString& sDir)
{
	ASSERT(!sPath.IsEmpty());
	sDir.Empty();

	CFile file;
	CFileException e;
	int r = true;
	if (!file.Open(sPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive, &e)) {
		TCHAR szError[1024];
		e.GetErrorMessage(szError, 1024);
		CString error(szError);
		AfxMessageBox(error);

		CString s;
		s.Format(_T("File save error:%s %d, would you like to save as a new file?"), sPath, e.m_cause);

		if (IDNO == ::AfxMessageBox(s, MB_YESNO)) return false;
		static int nFilterIndex = 1;
		TCHAR szFilter[] = _T("Trial acquired files (*.trla)|*.trla|All Files (*.*)|*.*||");

		//potential file name;
		CString findPath, filenam;
		findPath = sPath;
		TCHAR drive[_MAX_DRIVE];
		TCHAR dir[_MAX_DIR];
		TCHAR fname[_MAX_FNAME];
		TCHAR ext[_MAX_EXT];
		errno_t err;

		err = _wsplitpath_s(findPath, drive, _MAX_DRIVE, dir, _MAX_DIR, fname, _MAX_FNAME, ext, _MAX_EXT);
		if (err == 0) {
			filenam = fname;
		}
		CFileDialog FileDlg(FALSE, NULL, filenam, OFN_ENABLESIZING, szFilter);
		FileDlg.m_ofn.nFilterIndex = (DWORD)nFilterIndex;

		if (FileDlg.DoModal() != IDOK) return false;

		nFilterIndex = FileDlg.m_ofn.nFilterIndex;
		findPath = FileDlg.GetPathName();
		if (!file.Open(findPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive, &e)) {
			return false;
		}
		sPath = findPath;
		sDir = FileDlg.GetFolderPath();
		r = 2;
	}

	//put here so as to be saved;
	this->m_sFilePath = sPath;    
	CArchive ar(&file, CArchive::store);
	if (!this->serializexj(ar)) {
		::AfxMessageBox(_T("Save trail data error!"));
		return false;
	}
	ar.Flush();
	ar.Close();
	//file.Flush();
	file.Close();

	return true;
}

int CMeAcqTrial09FileB::openTrialAcq(CString& sPath, CString& sDir)
{
	//CString sNewPath = findFile4FilePath(sPath, pDoc, sMainPath, true);
	//if (sNewPath.IsEmpty()) {
	//	return false;
	//}
	CFile file;
	CFileException e;

	if (!file.Open(sPath, CFile::modeRead | CFile::shareExclusive, &e)) {
		return false;
	}
	CArchive ar(&file, CArchive::load);
	if (!this->serializexj(ar)) {
		::AfxMessageBox(_T("Save trail data error!"));
		return false;
	}
	ar.Close();
	file.Close();
	//keep it;
	this->m_sFilePath = sPath;
	return true;
}

int CMeAcqTrial09FileB::openTrialData4Acq(CString& sPath)
{
 	if (sPath.IsEmpty()) {
		AfxMessageBox(_T("Trial path is empty!?"));
		return false;
	}
	////check if a file / directory exists is to use
	if (GetFileAttributes(sPath) == INVALID_FILE_ATTRIBUTES) {
		AfxMessageBox(_T("%s already existing?!"));
		return false;
	}


	CFile file;
	CFileException e;

	if (!file.Open(sPath, CFile::modeRead | CFile::shareExclusive, &e)) {
		return false;
	}
	CArchive ar(&file, CArchive::load);
	if (!this->serializexj(ar)) {
		::AfxMessageBox(_T("Save trail data error!"));
		return false;
	}
	ar.Close();
	file.Close();
	//keep it;
	this->m_sFilePath = sPath;
	return true;
}

int CMeAcqTrial09FileB::_11serializeAcqMontages(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << this->m_bHasDoneMtgCrW;
		ar << this->m_bHasDoneMtgIr;

		if (m_pMtgUnit4CommonRefxj) {
			bHasData = true;
			ar << m_bHasData;
			m_pMtgUnit4CommonRefxj->serialize(ar);
		} else {
			bHasData = false;
			ar << bHasData;
		}

		__int64 n = m_paMtgUnit4IndividualRefxj.GetSize();
		ar << n;
		for (int i = 0; i < n; i++) {
			CMtgUnit4IndividualRefxj* pIr = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(i);
			if (pIr) {
				bHasData = true;
				ar << bHasData;
				pIr->serialize(ar);
			} else {
				bHasData = false;
				ar << bHasData;
			}

		}

	} else {
		this->cleanMontageCrInfo();
		this->cleanMontageIrInfo();


		ar >> this->m_bHasDoneMtgCrW;
		ar >> this->m_bHasDoneMtgIr;

		ar >> bHasData;
		if (bHasData) {
			m_pMtgUnit4CommonRefxj = new CMtgUnit4CommonRefxj();
			if (!m_pMtgUnit4CommonRefxj->serialize(ar)) return false;
		}

		__int64 n = 0;// m_paMtgUnit4IndividualRefxj.GetSize();
		ar >> n;
		for (int i = 0; i < n; i++) {
			ar >> bHasData;
			if (bHasData) {
				CMtgUnit4IndividualRefxj* pIr = new CMtgUnit4IndividualRefxj();
				if (!pIr->serialize(ar)) return false;
				m_paMtgUnit4IndividualRefxj.Add(pIr);
			}
		}

	}

	return true;
}

int CMeAcqTrial09FileB::_13serializeAcqSeegProbe(CArchive& ar)
{
	BOOL bHasData = true;
	if (ar.IsStoring()) {
		ar << this->m_nCrntSeegProbe;
		int n = m_paSeegProbe.GetSize();
		ar << n;
		for (int i = 0; i < n; i++) {
			CSeegProbexj* pSe = (CSeegProbexj*)m_paSeegProbe.GetAt(i);
			if (pSe) {
				bHasData = true;
				ar << bHasData;
				pSe->serializexj(ar);
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}

	} else {
		//clean old;
		int nOld = m_paSeegProbe.GetSize();
		for (int i = 0; i < nOld; i++) {
			CSeegProbexj* pSep = (CSeegProbexj*)m_paSeegProbe.GetAt(i);
			if (pSep) {
				delete pSep;
			}
		}
		m_paSeegProbe.RemoveAll();
		m_nCrntSeegProbe = -1;


		//read new 
		ar >> this->m_nCrntSeegProbe;
		int n = 0;
		ar >> n;
		for (int i = 0; i < n; i++) {
			ar >> bHasData;
			if (bHasData) {
				CSeegProbexj* pSe = new CSeegProbexj();// m_paSeegProbe.GetAt(i);
				if (pSe) {
					pSe->serializexj(ar);
					m_paSeegProbe.Add(pSe);
				} else {
					return false;
				}
			}

		}

		//check correct current;
		int nr = m_paSeegProbe.GetSize();
		if (m_nCrntSeegProbe > nr) m_nCrntSeegProbe = nr - 1;
		if (nr > 0) {
			if (m_nCrntSeegProbe < 0) m_nCrntSeegProbe = 0;
		}

	}

	return true;
}

int CMeAcqTrial09FileB::serializexj20200727(CArchive& ar)
{
	if (!this->_01serializeAcqTralBasic(ar)) return false;
	if (!this->_02serializeAcqTralChnls(ar)) return false;
	if (!this->_05serializeAcqTrigMarks(ar)) return false;
	if (!this->_06serializeAcqTrialHeadLocation(ar)) return false;
	if (!this->_11serializeAcqMontages(ar)) return false;
	if (!this->_13serializeAcqSeegProbe(ar)) return false;

	if (ar.IsStoring()) {
		ar << this->m_bAntiAliasLpFtMvAv;
		ar << this->m_nResampleFactor;
	} else {
		ar >> this->m_bAntiAliasLpFtMvAv;
		ar >> this->m_nResampleFactor;
	}

	return true;
}
