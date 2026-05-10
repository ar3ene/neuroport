#include "stdafx.h"
#include "MeAcqData09File.h"


CMeAcqData09File::CMeAcqData09File()
{
}

CMeAcqData09File::~CMeAcqData09File()
{

}

int CMeAcqData09File::checkFilePath(CArchive* pArchFile)
{
	if (!pArchFile) return false;
	CFile* pFile = pArchFile->GetFile();
	if (!pFile) return false;

	m_sFilePathArchive = pFile->GetFilePath();

	return true;
}

int CMeAcqData09File::saveDataset4Record()
{
	//check if  trials  have been saved;
	//LASTINPUTINFO info;
	//info.cbSize = sizeof(info);
	//GetLastInputInfo(&info);
 	// ULONGLONG tickCount64 = GetTickCount64();
	DWORD tm0 = GetTickCount();
	BOOL bWait = true;
	while ((m_pThread4SaveTrl) && (bWait)) {
		Sleep(ACQMEGX_TRIALSAVE_TIME_MIN);
		DWORD tmn = GetTickCount();
		if ((tmn - tm0) > ACQMEGX_TRIALSAVE_TIME_MAX) {
			if (IDNO == AfxMessageBox(_T("Would you like to wait for Trial-saving?"), MB_YESNO)) {
				bWait = false; //end waiting;
			} else {
				tm0 = GetTickCount();//wait again!
			}
		}
	}

	//assumging the save-trial funciton end, save the dataset;
	if (m_sRecordFold.IsEmpty()) {
		AfxMessageBox(_T("Please setup fold first!"));
		return false;
	}
	if (m_sFileName.IsEmpty()) {
		AfxMessageBox(_T("Please setup name first!"));
		return false;
	}
	m_sFileName.TrimRight(ACQMEGX_DATASET_FILE_EXT);  //in case it has?

	CString sPath;
	sPath.Format(_T("%s\\%s%s"), m_sRecordFold, m_sFileName, ACQMEGX_DATASET_FILE_EXT);

	CFile file;
	CFileException e;

	if (!file.Open(sPath, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive, &e)) {

		TCHAR szError[1024];
		e.GetErrorMessage(szError, 1024);
		CString error(szError);
		AfxMessageBox(error);

		return false;
	}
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
}

int CMeAcqData09File::serializexj(CArchive& ar)
{

	DWORD   version = 20200727;
	CString magcod = _T("MEACQDATASETXJ");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (!this->serializeAcq20200727(ar)) {
			return false;
		}
		ar.Flush();
		return true;

	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not MEG acquisition file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20200727:
				return serializeAcq20200727(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong MEG acquisition file format!!?"));
				return false;
		}
	}
	return true;
}

int CMeAcqData09File::_00serializeMDTrialInfo(CArchive& ar)
{
	//keep the file path of the main file;
	this->m_sRecordFold.Empty();
	this->checkFilePath(&ar);

	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << this->m_nTotalTrial;
		ar << this->m_nCurntTrial;
		ar << this->m_nTrialRecord;
		ar << this->m_nTrialVirtual;

		ar << this->m_sDocName;
		ar << this->m_sSesionName;
		ar << this->m_nDataType;

		//file path;
		ar << this->m_sDirectory;
		const __int64 nSize = m_saTrlFilePaths.GetSize();
		ar << nSize;
		for (__int64 i = 0; i < nSize; i++) {
			CString s = this->m_saTrlFilePaths.GetAt(i);
			ar << s;
		}
		bHasData = false;
		if (this->m_ppTrialRecord) {
			bHasData = true;
			ar << bHasData;
		} else {
			bHasData = false;
			ar << bHasData;
		}
	} else {
		//clean old;
		this->_cleanTrialRecord();
		this->m_saTrlFilePaths.RemoveAll();


		//read new;
		ar >> this->m_nTotalTrial;
		ar >> this->m_nCurntTrial;
		ar >> this->m_nTrialRecord;
		ar >> this->m_nTrialVirtual;

		ar >> this->m_sDocName;
		ar >> this->m_sSesionName;
		ar >> this->m_nDataType;

		//file path;
		ar >> this->m_sDirectory;
		__int64 nSize = 0;
		ar >> nSize;
		for (__int64 i = 0; i < nSize; i++) {
			CString s;
			ar >> s;
			this->m_saTrlFilePaths.Add(s);
		}

		bHasData = false;
		ar >> bHasData;
		if (bHasData) {
			m_ppTrialRecord = (CMeAcqTrialxj**)::malloc(m_nTotalTrial * sizeof(CMeAcqTrialxj*));
			if (!m_ppTrialRecord) {
				::AfxMessageBox(_T("Not enough memory?!"));
				return false;
			}
			for (int i = 0; i < this->m_nTotalTrial; i++) {//has to be NULLED;
				this->m_ppTrialRecord[i] = NULL;
			}
		} else {
			m_ppTrialRecord = NULL;
		}

	}
	return true;
}

int CMeAcqData09File::_01serializeAcqFiducialPts(CArchive& ar)
{
	if (!this->m_hdLocatMeg.serializexj(ar)) return false;


	return true;
}

int CMeAcqData09File::_02serializeAcqTrgMkSgTrPtAm(CArchive& ar)
{
	if (!this->m_trigger.serializeMLM(ar)) return false;
	if (!this->m_trigRecord.serializeMLM(ar)) return false;

	if (!this->m_marker.serializeMLM(ar)) return false;
	if (!this->m_segment.serializeMLM(ar)) return false;
	if (!this->m_classify.serializeMLM(ar)) return false;
	if (!this->m_threshodMkPD.serializeMLM(ar)) return false;
	if (!this->m_patternMkCrl.serializeMLM(ar)) return false;
	if (!this->m_aiMarkWave2Disease.serializeMLM(ar)) return false;

	return true;
}

int CMeAcqData09File::_03serializeAcqSensors(CArchive& ar)
{
	if (ar.IsStoring()) {

	} else {

	}

	return true;
}

int CMeAcqData09File::_04serializeAcqProcessInfo(CArchive& ar)
{
	if (!this->m_fltDcLtSx.serializexj(ar)) {
		return false;
	}

	if (ar.IsStoring()) {
		ar << this->m_nFilterTime;
		ar << this->m_sMEGDataProcessNote;
	} else {
		ar >> this->m_nFilterTime;
		ar >> this->m_sMEGDataProcessNote;
	}

	return true;
}
int CMeAcqData09File::_04serializeAcqFilterInfo(CArchive& ar)
{


	if (ar.IsStoring()) {
		ar << this->m_nFilterTime;
		ar << this->m_nSpctmFiltDcoffTime;
	} else {
		ar >> this->m_nFilterTime;
		ar >> this->m_nSpctmFiltDcoffTime;
	}
	if (!this->m_fltDcLtSx.serializexj(ar)) return false;
	if (!this->m_spctmFilterDCoff.serializexj(ar)) return false;

	return true;
}

int CMeAcqData09File::_06serializeAcqRecordInfo(CArchive& ar)
{
	return this->m_MEGRecordInfoxj.serialize(ar);

}

int CMeAcqData09File::_09serializeAcqShowInfo(CArchive& ar)
{
	double m_fShowZoomVcMeg = 1.0;
	double m_fShowZoomVcEeg = 1.0;
	double m_fShowZoomVcSrc = 1.0;

	if (ar.IsStoring()) {
		ar << m_bShowEegElectrodecOLOR;
		ar << m_bShowSensorColor;
		ar << m_bShowSensor2DOverlay;
		ar << m_bShowMEGSensor;
		ar << m_bShowEegElectrodeOverlay;
		ar << m_bAutofitSensorColor;

		//for display, in Y axis;
		ar << m_fShowZoomMegSnsr;
		ar << m_fShowZoomMegRefs;
		ar << m_fShowZoomEegSnsr;
		ar << m_fShowZoomEegRef;
		ar << m_fShowZoomVcMeg;
		ar << m_fShowZoomVcEeg;
		ar << m_fShowZoomVcSrc;
		ar << m_fShowZoomTrig;
		ar << m_fShowZoomOther;

		// in X axis (time scale) is same for all;
		ar << m_dShowTimeScaleX;


		ar << m_nSensorSize2D;
		ar << m_fSensorSize3D;
		ar << m_fContMapMegRatioN;//positive;
		ar << m_fContMapMegRatioP;//Negative;
		ar << m_fCntMapMegThresholdP; //must > 0;
		ar << m_fCntMapMegThresholdN; //Must < 0;
		ar << m_bShowSnsrOrnt;
		ar << m_fSnsrOrntLength;
		ar << m_fSnsrOrntSize;

		ar << m_f3DCntMapMegAbsLow;  //must > 0;
		ar << m_f3DCntMapMegAbsHigh; //Must > 0;

		ar << m_n3DCntMapColorScl; //Must > 0;
		ar << m_bDataModify4Redraw;


	} else {
		ar >> m_bShowEegElectrodecOLOR;
		ar >> m_bShowSensorColor;
		ar >> m_bShowSensor2DOverlay;
		ar >> m_bShowMEGSensor;
		ar >> m_bShowEegElectrodeOverlay;
		ar >> m_bAutofitSensorColor;

		//for display, in Y axis;
		ar >> m_fShowZoomMegSnsr;
		ar >> m_fShowZoomMegRefs;
		ar >> m_fShowZoomEegSnsr;
		ar >> m_fShowZoomEegRef;
		ar >> m_fShowZoomVcMeg;
		ar >> m_fShowZoomVcEeg;
		ar >> m_fShowZoomVcSrc;
		ar >> m_fShowZoomTrig;
		ar >> m_fShowZoomOther;

		// in X axis (time scale) is same for all;
		ar >> m_dShowTimeScaleX;


		ar >> m_nSensorSize2D;
		ar >> m_fSensorSize3D;
		ar >> m_fContMapMegRatioN;//positive;
		ar >> m_fContMapMegRatioP;//Negative;
		ar >> m_fCntMapMegThresholdP; //must > 0;
		ar >> m_fCntMapMegThresholdN; //Must < 0;
		ar >> m_bShowSnsrOrnt;
		ar >> m_fSnsrOrntLength;
		ar >> m_fSnsrOrntSize;


		ar >> m_f3DCntMapMegAbsLow;  //must > 0;
		ar >> m_f3DCntMapMegAbsHigh; //Must > 0;

		ar >> m_n3DCntMapColorScl; //Must > 0;
		ar >> m_bDataModify4Redraw;

	}

	return true;
}
 
int CMeAcqData09File::_10serializeAcqMEGOthers(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_sMEGDataProcessNote;
	} else {
		ar >> this->m_sMEGDataProcessNote;
	}
	return true;
}


int CMeAcqData09File::_11serializeAcqROI(CArchive& ar)
{
	//keep the ROIdewar
	if (ar.IsStoring()) {
		ar << m_bShowROIDewar;
		ar << m_clROIDewar2D;
		ar << m_clROIDewar3D;
		ar << m_uROIdewarShape;
		for (int i = 0; i < MEG_DEWAR_ROIPARAM; i++) {
			ar << m_dROIdewar[i];
		}
	} else {
		ar >> m_bShowROIDewar;
		ar >> m_clROIDewar2D;
		ar >> m_clROIDewar3D;
		ar >> m_uROIdewarShape;
		for (int i = 0; i < MEG_DEWAR_ROIPARAM; i++) {
			ar >> m_dROIdewar[i];
		}
	}

	return 	true;
}

int CMeAcqData09File::_12serializeAcqParam4AllTrlChnlShow(CArchive& ar)
{
	//keep bad/hidden channel for all trials;
	BOOL bHasData = true;
	if (ar.IsStoring()) {
		ar << this->m_nTotalChnlParam;
		if (this->m_pnGoodChnl4AllTrials) {
			bHasData = true;
			ar << bHasData;
			for (int i = 0; i < m_nTotalChnlParam; i++) {
				ar << this->m_pnGoodChnl4AllTrials[i];
			}
		} else {
			bHasData = false;
			ar << bHasData;
		}
		if (this->m_pnShowChnl4AllTrials) {
			bHasData = true;
			ar << bHasData;
			for (int i = 0; i < m_nTotalChnlParam; i++) {
				ar << this->m_pnShowChnl4AllTrials[i];
			}
		} else {
			bHasData = false;
			ar << bHasData;
		}
		if (this->m_pnSelectChnl4AllTrials) {
			bHasData = true;
			ar << bHasData;
			for (int i = 0; i < m_nTotalChnlParam; i++) {
				ar << this->m_pnSelectChnl4AllTrials[i];
			}
		} else {
			bHasData = false;
			ar << bHasData;
		}
	} else {
		this->_cleanChnlParam();

		ar >> this->m_nTotalChnlParam;

		ar >> bHasData;
		if (bHasData) {
			this->m_pnGoodChnl4AllTrials = new int[m_nTotalChnlParam];
			if (!this->m_pnGoodChnl4AllTrials) return false;

			for (int i = 0; i < m_nTotalChnlParam; i++) {
				ar >> this->m_pnGoodChnl4AllTrials[i];
			}
		}

		ar >> bHasData;
		if (bHasData) {
			this->m_pnShowChnl4AllTrials = new int[m_nTotalChnlParam];
			if (!this->m_pnShowChnl4AllTrials) return false;

			for (int i = 0; i < m_nTotalChnlParam; i++) {
				ar >> this->m_pnShowChnl4AllTrials[i];
			}
		}
		ar >> bHasData;
		if (bHasData) {
			this->m_pnSelectChnl4AllTrials = new int[m_nTotalChnlParam];
			if (!this->m_pnSelectChnl4AllTrials) return false;

			for (int i = 0; i < m_nTotalChnlParam; i++) {
				ar >> this->m_pnSelectChnl4AllTrials[i];
			}
		}
	}

	return true;
}

int CMeAcqData09File::_13serializeAcqMkMgSelect4Cut(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << this->m_bDoSelectRemove;
		ar << this->m_bSelectRemove2PrePts;
	} else {
		ar >> this->m_bDoSelectRemove;
		ar >> this->m_bSelectRemove2PrePts;
	}

	return this->m_MkMg4Remove.serializeMLM(ar);
}

int CMeAcqData09File::_14serializeAcqEegData(CArchive& ar)
{
	if (!this->m_fidEegRaw.serialize(ar)) return false;
	if (!this->m_fidEegWk.serialize(ar)) return false;

	if (ar.IsStoring()) {

		ar << m_bShowEegElectrode;
		ar << m_fElectrodeSize3D;
		ar << m_nElectrodeSize2D;

		ar << m_fContMapEegRatioN;//positive;
		ar << m_fContMapEegRatioP;//Negative;
		ar << m_fCntMapEegThresholdP; //must > 0;
		ar << m_fCntMapEegThresholdN; //Must < 0;

		ar << m_f3DCntMapEegAbsLow;  //must > 0;
		ar << m_f3DCntMapEegAbsHigh; //Must > 0;
	} else {

		ar >> m_bShowEegElectrode;
		ar >> m_fElectrodeSize3D;
		ar >> m_nElectrodeSize2D;

		ar >> m_fContMapEegRatioN;//positive;
		ar >> m_fContMapEegRatioP;//Negative;
		ar >> m_fCntMapEegThresholdP; //must > 0;
		ar >> m_fCntMapEegThresholdN; //Must < 0;

		ar >> m_f3DCntMapEegAbsLow;  //must > 0;
		ar >> m_f3DCntMapEegAbsHigh; //Must > 0;
	}

	return true;
}


int CMeAcqData09File::_20serializeAcqTrials(BOOL bIsStoring)
{

	if (bIsStoring) {
		for (int i = 0; i < m_nTotalTrial; i++) {
			if (this->m_ppTrialRecord[i]) {
				CMeAcqTrialxj* pSafeTmp = this->m_ppTrialRecord[i];  //using local temp to avoid being called externally;
				this->m_ppTrialRecord[i] = NULL;
				CString sPath = this->m_saTrlFilePaths.GetAt(i), sDir;
				if (pSafeTmp->saveTrialData4Acq(sPath, sDir)) {
					this->m_saTrlFilePaths.SetAt(i, pSafeTmp->m_sFilePath);//it may be changed;
				} else {
					::AfxMessageBox(_T("Save trial data error!"));
					break;
				}
				this->m_ppTrialRecord[i] = pSafeTmp;
			}
		}
	} else {
		if ((m_nTotalTrial <= 0) || (NULL == m_ppTrialRecord))	return true;

		//check file path;
		int nTF = this->m_saTrlFilePaths.GetSize();
		if (nTF <= 0) {
			::AfxMessageBox(_T("No trial path for opening trial!"));
			return false;
		}
		if (m_nTotalTrial != nTF) {
			::AfxMessageBox(_T("File path and trial error!"));
		}
		if (m_nCurntTrial >= m_nTotalTrial) m_nCurntTrial = m_nTotalTrial - 1;
		if (m_nCurntTrial >= nTF) m_nCurntTrial = nTF - 1;
		if (m_nCurntTrial < 0) m_nCurntTrial = 0;

		CString sPath = m_saTrlFilePaths.GetAt(m_nCurntTrial);
		CMeAcqTrialxj* pSafeTmp = NULL;  //using local temp to avoid being called externally;
		if (!this->m_ppTrialRecord[m_nCurntTrial]) {
			pSafeTmp = new CMeAcqTrialxj();
			if (!pSafeTmp) {
				return true;
			}
		}
		if (pSafeTmp->openTrialData4Acq(sPath)) {//it will call this->m_ppTrialRecord[nTrial]->_bksetFile2TrlChnl();
			this->m_saTrlFilePaths.SetAt(m_nCurntTrial, pSafeTmp->m_sFilePath);//may be changed;
			m_ppTrialRecord[m_nCurntTrial] = pSafeTmp;

			//check resample;
			CMeAcgChannelxj** ppChn = pSafeTmp->m_ppMDChannelxj;
			if (!ppChn)  return true;
			int nChannel = pSafeTmp->m_nTotalChannel;
			__int64 nSample = ppChn[0]->getTotalSample();
			//check if the resample is right 
			if (pSafeTmp->m_nResampleFactor != this->m_MEGRecordInfoxj.m_nResampleFactor) {//the trial and the recording does not match;	 using the trial;
				if (nSample != this->m_MEGRecordInfoxj.m_nSamples) {
					CString s;
					s.Format(_T("Sample has been changed: %I64d->%I64d, Please re-sample and check the data"), m_MEGRecordInfoxj.m_nSamples, nSample);
					::AfxMessageBox(s);// _T("Sampling rate has been changed, please re-sample and check the data!"));
				}
			}
			return true;
		} else {
			::AfxMessageBox(_T("Open trial data failed "));
			return false;
		}
	}

	return true;
}

int CMeAcqData09File::serializeAcq20200727(CArchive& ar)
{
	if (!this->_00serializeMDTrialInfo(ar)) return false;
	if (!this->_01serializeAcqFiducialPts(ar)) return false;
	if (!this->_02serializeAcqTrgMkSgTrPtAm(ar)) return false;
	if (!this->_03serializeAcqSensors(ar)) return false;
	if (!this->_04serializeAcqFilterInfo(ar)) return false;
	if (!this->_06serializeAcqRecordInfo(ar)) return false;
	if (!this->_09serializeAcqShowInfo(ar)) return false;
	if (!this->_10serializeAcqMEGOthers(ar)) return false;
	if (!this->_11serializeAcqROI(ar)) return false;
	if (!this->_12serializeAcqParam4AllTrlChnlShow(ar)) return false;
	if (!this->_13serializeAcqMkMgSelect4Cut(ar)) return false;
	if (!this->_14serializeAcqEegData(ar)) return false;

	if (ar.IsStoring()) {
		ar << this->m_nSelectPtB;
		ar << this->m_nSelectPtE;

		ar << m_bShowSnsCohConnect;
		ar << m_bShowSnsCohConnectColor;
		ar << m_dSnsCohConnectSize;

		ar << m_nShowMarkLineType;
		ar << m_nSyncMarkLineView;
		ar << m_nSyncViewOffset2PtB;
		ar << m_bMkLineInvertHighligh;

		ar << m_bShowSeegProble;
		ar << m_bShowSeegProbleColor;
		ar << m_bShowSeegProbeContact;
		ar << m_bShowSeegContact2Doverlapp;
		ar << m_bShowSeegProbe2DOverlap;
	} else {
		ar >> this->m_nSelectPtB;
		ar >> this->m_nSelectPtE;

		ar >> m_bShowSnsCohConnect;
		ar >> m_bShowSnsCohConnectColor;
		ar >> m_dSnsCohConnectSize;

		ar >> m_nShowMarkLineType;
		ar >> m_nSyncMarkLineView;
		ar >> m_nSyncViewOffset2PtB;
		ar >> m_bMkLineInvertHighligh;

		ar >> m_bShowSeegProble;
		ar >> m_bShowSeegProbleColor;
		ar >> m_bShowSeegProbeContact;
		ar >> m_bShowSeegContact2Doverlapp;
		ar >> m_bShowSeegProbe2DOverlap;
	}

	//read the trial at the end for checking;
	if (!_20serializeAcqTrials(ar.IsStoring())) {
		AfxMessageBox(_T("Serialize trial error!"));
	}
	return true;
}
