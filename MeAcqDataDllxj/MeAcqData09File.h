#pragma once
#include "MeAcqData08Show.h"
class AFX_EXT_CLASS CMeAcqData09File : public CMeAcqData08Show {
public:
	CMeAcqData09File();
	~CMeAcqData09File();
public:
	int saveDataset4Record();  //assuming trials have been saved;
	int serializexj(CArchive& ar);
protected:
	int checkFilePath(CArchive* pArchFile);
	int _00serializeMDTrialInfo(CArchive& ar);
	int _01serializeAcqFiducialPts(CArchive& ar);
	int _02serializeAcqTrgMkSgTrPtAm(CArchive& ar);
	int _03serializeAcqSensors(CArchive& ar);
	int _04serializeAcqProcessInfo(CArchive& ar);
	int _04serializeAcqFilterInfo(CArchive& ar);
	int _06serializeAcqRecordInfo(CArchive& ar);
	int _09serializeAcqShowInfo(CArchive& ar);
	int _10serializeAcqMEGOthers(CArchive& ar);
	int _11serializeAcqROI(CArchive& ar);
	int _12serializeAcqParam4AllTrlChnlShow(CArchive& ar);
	int _13serializeAcqMkMgSelect4Cut(CArchive& ar);
	int _14serializeAcqEegData(CArchive& ar);

	int _20serializeAcqTrials(BOOL bIsStoring);


private:
	int serializeAcq20200727(CArchive& ar);

};
//
// 	int _00serializeAcqMDTrialxj_doubleStoreOpenTrl(CArchive& ar);
//
//int CMeAcqData09File::_00serializeAcqMDTrialxj_doubleStoreOpenTrl(CArchive& ar)
//{
//	BOOL bHasData = false;
//	if (ar.IsStoring()) {
//		ar << this->m_nTotalTrial;
//		ar << this->m_nCurntTrial;
//		ar << this->m_nTrialRecord;
//		ar << this->m_nTrialVirtual;
//		//file path;
//		ar << this->m_sDirectory;
//		const __int64 nSize = m_saTrlFilePaths.GetSize();
//		ar << nSize;
//		for (__int64 i = 0; i < nSize; i++) {
//			CString s = this->m_saTrlFilePaths.GetAt(i);
//			ar << s;
//		}
//		ar << this->m_sDocName;
//		ar << this->m_sSesionName;
//		ar << this->m_nDataType;
//
//		bHasData = false;
//		if (this->m_ppTrialRecord) {
//			bHasData = true;
//			ar << bHasData;
//			for (int i = 0; i < this->m_nTotalTrial; i++) {
//				if (this->m_ppTrialRecord[i]) {
//					bHasData = true;
//					ar << bHasData;
//					this->m_ppTrialRecord[i]->serializexj(ar);
//				} else {
//					bHasData = false;
//					ar << bHasData;
//				}
//			}
//		} else {
//			bHasData = false;
//			ar << bHasData;
//		}
//	} else {
//		//clean old;
//		this->_cleanTrialRecord();
//		this->m_saTrlFilePaths.RemoveAll();
//
//
//		//read new;
//		ar >> this->m_nTotalTrial;
//		ar >> this->m_nCurntTrial;
//		ar >> this->m_nTrialRecord;
//		ar >> this->m_nTrialVirtual;
//		//file path;
//		ar >> this->m_sDirectory;
//		__int64 nSize = 0;
//		ar >> nSize;
//		for (__int64 i = 0; i < nSize; i++) {
//			CString s;
//			ar >> s;
//			this->m_saTrlFilePaths.Add(s);
//		}
//		ar >> this->m_sDocName;
//		ar >> this->m_sSesionName;
//		ar >> this->m_nDataType;
//
//		bHasData = false;
//		ar >> bHasData;
//		if (bHasData) {
//			m_ppTrialRecord = (CMeAcqTrialxj**)::malloc(m_nTotalTrial * sizeof(CMeAcqTrialxj*));
//			if (!m_ppTrialRecord) {
//				::AfxMessageBox(_T("Not enough memory?!"));
//				return false;
//			}
//			for (int i = 0; i < this->m_nTotalTrial; i++) {
//				ar >> bHasData;
//				if (bHasData) {
//					this->m_ppTrialRecord[i] = new CMeAcqTrialxj();
//					if (!this->m_ppTrialRecord[i]) {
//						::AfxMessageBox(_T("Is there enough memory for read MEG trial data?"));
//						return false;
//					}
//					this->m_ppTrialRecord[i]->serializexj(ar);
//				} else {
//					this->m_ppTrialRecord[i] = NULL;
//				}
//			}
//		} else {
//			m_ppTrialRecord = NULL;
//		}
//
//	}
//	return true;
//}
//

//
// 	int _12serializeAcqParam4AllTrlChnlShow(CArchive& ar);
//
//int CMeAcqData09File::_12serializeAcqParam4AllTrlChnlShow(CArchive& ar)
//{
//	//keep bad/hidden channel for all trials;
//	BOOL bHasData = true;
//	if (ar.IsStoring()) {
//		ar << this->m_nTotalChnlParam;
//		if (this->m_pnGoodChnl4AllTrials) {
//			bHasData = true;
//			ar << bHasData;
//			for (int i = 0; i < m_nTotalChnlParam; i++) {
//				ar << this->m_pnGoodChnl4AllTrials[i];
//			}
//		} else {
//			bHasData = false;
//			ar << bHasData;
//		}
//		if (this->m_pnShowChnl4AllTrials) {
//			bHasData = true;
//			ar << bHasData;
//			for (int i = 0; i < m_nTotalChnlParam; i++) {
//				ar << this->m_pnShowChnl4AllTrials[i];
//			}
//		} else {
//			bHasData = false;
//			ar << bHasData;
//		}
//	} else {
//		this->_cleanChnlParam();
//
//		ar >> this->m_nTotalChnlParam;
//
//		ar >> bHasData;
//		if (bHasData) {
//			this->m_pnGoodChnl4AllTrials = new int[m_nTotalChnlParam];
//			if (!this->m_pnGoodChnl4AllTrials) return false;
//
//			for (int i = 0; i < m_nTotalChnlParam; i++) {
//				ar >> this->m_pnGoodChnl4AllTrials[i];
//			}
//		}
//
//		ar >> bHasData;
//		if (bHasData) {
//			this->m_pnShowChnl4AllTrials = new int[m_nTotalChnlParam];
//			if (!this->m_pnShowChnl4AllTrials) return false;
//
//			for (int i = 0; i < m_nTotalChnlParam; i++) {
//				ar >> this->m_pnShowChnl4AllTrials[i];
//			}
//		}
//	}
//
//	return true;
//}
//
//
//int _09serializeShowInfo_obsolete20120419(CArchive& ar);
//
//int CMeAcqData09File::_09serializeShowInfo_obsolete20120419(CArchive& ar)
//{
//	double m_fShowZoomVcMeg = 1.0;
//	double m_fShowZoomVcEeg = 1.0;
//	double m_fShowZoomVcSrc = 1.0;
//	if (ar.IsStoring()) {
//		ar << m_bShowEegElectrodecOLOR;
//		ar << m_bShowSensorColor;
//		ar << m_bShowSensor2DOverlay;
//		ar << m_bShowMEGSensor;
//		ar << m_bShowEegElectrodeOverlay;
//		ar << m_bAutofitSensorColor;
//
//		//for display, in Y axis;
//		ar << m_fShowZoomMegSnsr;
//		ar << m_fShowZoomMegRefs;
//		ar << m_fShowZoomEegSnsr;
//		ar << m_fShowZoomEegRef;
//		ar << m_fShowZoomVcMeg;
//		ar << m_fShowZoomVcEeg;
//		ar << m_fShowZoomVcSrc;
//		ar << m_fShowZoomTrig;
//		ar << m_fShowZoomOther;
//
//		// in X axis (time scale) is same for all;
//		ar << m_dShowTimeScaleX;
//
//
//		ar << m_nSensorSize2D;
//		ar << m_fSensorSize3D;
//		ar << m_fContMapMegRatioN;//positive;
//		ar << m_fContMapMegRatioP;//Negative;
//		ar << m_fCntMapMegThresholdP; //must > 0;
//		ar << m_fCntMapMegThresholdN; //Must < 0;
//		ar << m_bShowSnsrOrnt;
//		ar << m_fSnsrOrntLength;
//		ar << m_fSnsrOrntSize;
//
//	} else {
//		ar >> m_bShowEegElectrodecOLOR;
//		ar >> m_bShowSensorColor;
//		ar >> m_bShowSensor2DOverlay;
//		ar >> m_bShowMEGSensor;
//		ar >> m_bShowEegElectrodeOverlay;
//		ar >> m_bAutofitSensorColor;
//
//		//for display, in Y axis;
//		ar >> m_fShowZoomMegSnsr;
//		ar >> m_fShowZoomMegRefs;
//		ar >> m_fShowZoomEegSnsr;
//		ar >> m_fShowZoomEegRef;
//		ar >> m_fShowZoomVcMeg;
//		ar >> m_fShowZoomVcEeg;
//		ar >> m_fShowZoomVcSrc;
//		ar >> m_fShowZoomTrig;
//		ar >> m_fShowZoomOther;
//
//		// in X axis (time scale) is same for all;
//		ar >> m_dShowTimeScaleX;
//
//
//		ar >> m_nSensorSize2D;
//		ar >> m_fSensorSize3D;
//		ar >> m_fContMapMegRatioN;//positive;
//		ar >> m_fContMapMegRatioP;//Negative;
//		ar >> m_fCntMapMegThresholdP; //must > 0;
//		ar >> m_fCntMapMegThresholdN; //Must < 0;
//		ar >> m_bShowSnsrOrnt;
//		ar >> m_fSnsrOrntLength;
//		ar >> m_fSnsrOrntSize;
//	}
//
//	return true;
//}
//
