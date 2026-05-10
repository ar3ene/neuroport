#include "stdafx.h"
#include "MeAcgChannel09File.h"


CMeAcgChannel09File::CMeAcgChannel09File()
{
}


CMeAcgChannel09File::~CMeAcgChannel09File()
{
}

int CMeAcgChannel09File::serializeAcqxj(CArchive& ar)
{
	DWORD   version = 20200727;
	CString magcod = _T("ACQMECHANNELXJ");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (this->serializeAcq20200727(ar)) {
 			return true;
		} else {
			return false;
		}

	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not channel file or corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20200727:
				return this->serializeAcq20200727(ar);
				break;
			default:
				::AfxMessageBox(_T("Wrong channel file format!!?"));
				return false;
		}
	}

	return true;

}

int CMeAcgChannel09File::exportMEGData2TxtFile(CFile& file, __int64 nSelectB, __int64 nSelectE, BOOL bSelect)
{
	CString sInfo, s;
	s.Format(_T(" %s "), this->m_sNameShow);	    sInfo += s;
	s.Format(_T("Samples: %I64d "), this->m_i64TotalSamples); 	sInfo += s;

	//channel information;
	//if (m_pGeomBsc) {
		switch (m_nGeomType) {
			case GEOM_MEG_SNSR:
				{
					CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
					if (pMsns) {
						double dx = 0, dy = 0, dz = 0;
						m_Geom.pMsns->getSnsPos(-1, 0, dx, dy, dz);
						s.Format(_T("Coil_Position: %f %f %f "), dx, dy, dz); sInfo += s;

						//s.Format(_T("Coil_Position: %f %f %f "), pMsns->m_megCoilWork[0].m_dPositionA4[0],
						//		 pMsns->m_megCoilWork[0].m_dPositionA4[1], pMsns->m_megCoilWork[0].m_dPositionA4[2]); 	sInfo += s;
					} else {
						sInfo += _T("No_MEG_Sensor_Info");
					}
				}
				break;
			case GEOM_EEG_ELTD:
				{
					CEEGelectrodexj* pEetd = (CEEGelectrodexj*)m_Geom.pEetd;
					if (pEetd) {
						s.Format(_T("Electrode_Position: %f %f %f "), pEetd->m_dPos4[0],
								 pEetd->m_dPos4[1], pEetd->m_dPos4[2]); 	sInfo += s;
					} else {
						sInfo += _T("No_EEEG_Electrode_Info");
					}
				}
				break;
			case GEOM_STIM_TRIG:
				{
					CStimTrigxj* pTrg = (CStimTrigxj*)m_Geom.pStimTrig;
					if (pTrg) {
						sInfo += pTrg->m_sInfo;
					} else {
						sInfo += _T("No_Trig_Info");
					}
				}
				break;
			case GEOM_MSC_INFO:
				{
					CMisceSnsrxj* pMisc = (CMisceSnsrxj*)m_Geom.pMisc;
					if (pMisc) {
						sInfo += pMisc->m_sName;
					} else {
						sInfo += _T("No_Misc_Channel_Info");
					}
				}
				break;	
			default:
				//TRACE(_T(" channel Geom SAVE NOTHING \n"));
				sInfo += _T("Unknown Geometry");
			;
		}

	sInfo += _T("\n");

	//selected data or entire dataset;
	if (bSelect) {
		for (__int64 i = nSelectB; i <= nSelectE; i++) {
			if (i < 0) continue;
			if (i >= this->m_i64TotalSamples) break;

			s.Format(_T("%f "), m_pData[i]);
			sInfo += s;
		}
	} else {
		for (__int64 i = 0; i < this->m_i64TotalSamples; i++) {
			s.Format(_T("%f "), m_pData[i]);
			sInfo += s;
		}
	}


	sInfo += _T("\n");

	__int64 iChars = 1 + sInfo.GetLength();
	file.Write((LPVOID)(LPCTSTR)sInfo, iChars * sizeof(TCHAR));
	//file.Flush();

	return true;
  	 
}

int CMeAcgChannel09File::exportSnsrInf2TxtFile(CFile& file)
{
 	this->exportCString(file, this->m_sNameShow);
 
	return true;
}

int CMeAcgChannel09File::exportDouble(CFile& file, double dValue)
{
	CString me;
	me.Format(_T("%.32f \n"), dValue);
	int n = me.GetLength();
	TCHAR* pOld = me.GetBuffer();
	//.file.Write(&n, sizeof(n));
	file.Write(pOld, n);
	me.ReleaseBuffer();

	return true;
}

int CMeAcgChannel09File::exportDWORD(CFile& file, unsigned int uValue)
{
	CString me;
	me.Format(_T("%d \n"), uValue);
	int n = 1 + me.GetLength();
	TCHAR* pOld = me.GetBuffer();

	file.Write(pOld, n*sizeof(TCHAR));

	me.ReleaseBuffer();

	return true;
}

int CMeAcgChannel09File::exportCString(CFile& file, CString s)
{
	CString me;
	me.Format(_T("%s \n"), s);
	int n = 1 + me.GetLength();
	TCHAR* pOld = me.GetBuffer();

	file.Write(pOld, n*sizeof(TCHAR));

	me.ReleaseBuffer();

	return true;
}

int CMeAcgChannel09File::_03serializeAcqTimeData(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		//back up data;
		ar << this->m_nBkSize;
		if (this->m_bkData) {
			bHasData = true;
			ar << bHasData;
			ar.Write(m_bkData, m_nBkSize*sizeof(double));
		} else {
			bHasData = false;
			ar << bHasData;
		}
		//real data at the end;
		ar << this->m_i64TotalSamples;
		ar << this->m_i64CurntSample;
		if (this->m_pData) {
			bHasData = true;
			ar << bHasData;
			ar.Write(this->m_pData, m_i64TotalSamples*sizeof(double));
		} else {
			bHasData = false;
			ar << bHasData;
		}

	} else {
		//clean old;
		this->_cleanTimeDataC(true);

		//read new data;
		ar >> this->m_nBkSize;
		ar >> bHasData;
		if (bHasData) {
			m_bkData = new double[m_nBkSize];
			if (!m_bkData) {
				::AfxMessageBox(_T("Not enough memory!"));
				return false;
			}
			const UINT uSzR = ar.Read(m_bkData, m_nBkSize*sizeof(double));
			if (uSzR <= 0) {
				::AfxMessageBox(_T("Read back up data error!?"));
				return false;
			}
		}

		ar >> this->m_i64TotalSamples;
		ar >> this->m_i64CurntSample;
		ar >> bHasData;
		if (bHasData) {
			m_pData = new double[m_i64TotalSamples];
			if (!m_pData) {
				::AfxMessageBox(_T("Not enough memory!"));
				return false;
			}
			const UINT uSzR = ar.Read(m_pData, m_i64TotalSamples*sizeof(double));
			if (uSzR <= 0) {
				::AfxMessageBox(_T("Read back up data error!?"));
				return false;
			}
		}
	}

	return true;
}

int CMeAcgChannel09File::_02serializeAcqGeomHwx(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_sChnlTypeName;
		ar << m_nChannelType;	// TYPE_MEG, TYPE_EEG, etc.

		ar << m_nGeomType;	// TYPE_MEG, TYPE_EEG, etc.
		switch (m_nGeomType) {
			case GEOM_MEG_SNSR:
				{
					CMEGSensorxj* pMsns = (CMEGSensorxj*)m_Geom.pMsns;
					if (pMsns) {
						bHasData = true;
						ar << bHasData;
						pMsns->serializexj(ar);
					} else {
						bHasData = false;
						ar << bHasData;
					}
				}
				break;
			case GEOM_EEG_ELTD:
				{
					CEEGelectrodexj* pEetd = (CEEGelectrodexj*)m_Geom.pEetd;
					if (pEetd) {
						bHasData = true;
						ar << bHasData;
						pEetd->serializexj(ar);
					} else {
						bHasData = false;
						ar << bHasData;
					}
				}
				break;
			case GEOM_STIM_TRIG:
				{
					CStimTrigxj* pStim = (CStimTrigxj*)m_Geom.pStimTrig;
					if (pStim) {
						bHasData = true;
						ar << bHasData;
						pStim->serializexj(ar);
					} else {
						bHasData = false;
						ar << bHasData;
					}
				}
				break;
			case GEOM_SNS_ACC:
				{
					CSensorAcceleratorxj* pAcc = m_Geom.pAcc;
					if (pAcc) {
						bHasData = true;
						ar << bHasData;
						pAcc->serializexj(ar);
					} else {
						bHasData = false;
						ar << bHasData;
					}
				}
				break;
			case GEOM_MSC_INFO:
				{
					CMisceSnsrxj* pMisc = (CMisceSnsrxj*)m_Geom.pMisc;
					if (pMisc) {
						bHasData = true;
						ar << bHasData;
						pMisc->serializexj(ar);
					} else {
						bHasData = false;
						ar << bHasData;
					}
				}
				break;
			default:
				bHasData = false;
				ar << bHasData;
		}


		ar << m_nBalOrder;
		ar << m_nNumBal;
		if (m_pBalance) {
			bHasData = true;
			ar << bHasData;
			for (int i = 0; i < m_nNumBal; i++) {
				ar << this->m_pBalance[i].RefChanID;
				ar << this->m_pBalance[i].RefChanName;
				ar << this->m_pBalance[i].Weight;
			}
		} else {
			bHasData = false;
			ar << bHasData;
		}
	} else {
		//clean old;
		this->_cleanGeomHw();

		//read new
		ar >> m_sChnlTypeName;
		ar >> m_nChannelType;	// TYPE_MEG, TYPE_EEG, etc.
		ar >> m_nGeomType;
		switch (m_nGeomType) {
			case GEOM_MEG_SNSR:
				ar >> bHasData;
				if (bHasData) {
					CMEGSensorxj* pMsns = new CMEGSensorxj();
					if (!pMsns) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					pMsns->serializexj(ar);
					m_Geom.pMsns = pMsns;
				}
				break;
			case GEOM_EEG_ELTD:
				ar >> bHasData;
				if (bHasData) {
					CEEGelectrodexj* pEetd = new CEEGelectrodexj();
					if (!pEetd) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					pEetd->serializexj(ar);
					m_Geom.pEetd = pEetd;
				}
				break;
			case GEOM_STIM_TRIG:
				ar >> bHasData;
				if (bHasData) {
					CStimTrigxj * pStiTrg = new CStimTrigxj();
					if (!pStiTrg) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					pStiTrg->serializexj(ar);
					m_Geom.pStimTrig = pStiTrg;
				}
				break;
			case GEOM_SNS_ACC:
				ar >> bHasData;
				if (bHasData) {
					CSensorAcceleratorxj* pAcl = new CSensorAcceleratorxj();
					if (!pAcl) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					pAcl->serializexj(ar);
					m_Geom.pAcc = pAcl;
				}
				break;
			case GEOM_MSC_INFO:
				ar >> bHasData;
				if (bHasData) {
					CMisceSnsrxj* pMisc = new CMisceSnsrxj();
					if (!pMisc) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					pMisc->serializexj(ar);
					m_Geom.pMisc = pMisc;
				}
				break;
			default:
				//TRACE(_T("read nothing \n"));
				ar >> bHasData;
		}

		ar >> m_nBalOrder;
		ar >> m_nNumBal;
		ar >> bHasData;
		if (bHasData) {
			ASSERT(m_nNumBal > 0);
			this->m_pBalance = new MEG_BalInfo[m_nNumBal];
			if (!m_pBalance) {
				::AfxMessageBox(_T("Is there enough memory?!"));
				return false;
			}

			for (int i = 0; i < m_nNumBal; i++) {
				ar >> this->m_pBalance[i].RefChanID;
				ar >> this->m_pBalance[i].RefChanName;
				ar >> this->m_pBalance[i].Weight;
			}
		}
	}

	return true;
}
 
int CMeAcgChannel09File::_01serializeAcqChnlInfo(CArchive& ar)
{
	if (ar.IsStoring()) {
		ar << m_nMegListID;
		ar << m_fEpochTime;	//new added 2006 06 12

		//for contour map displays;
		ar << m_dMegCntMap2Dx;
		ar << m_dMegCntMap2Dy;

		ar << m_bShow1TC;
		ar << m_bSelect;
		ar << m_bGood1TC;
		ar << m_nFlag;		// flag for editing, etc.
		ar << m_nApplySnsGain2Data;		// flag for editing, etc.


		ar << m_nChannelNumber;	// physical channel in a/d multiplexed list order
		ar << m_nUnits;		// physical quantity measured -- UNIT_TESLA, UNIT_VOLTS, etc.
		ar << m_dScale;		// multiplier for data (when using integer types, only)
		ar << m_dAnalogHpFreq;	// high-pass analog filter (Hz)
		ar << m_dAnalogLpFreq;	// low-pass analog filter frequency (Hz)
		ar << m_sNameShow; // channel name for display
		ar << m_sNameRaw;  // channel name from raw;
	} else {
		ar >> m_nMegListID;
		ar >> m_fEpochTime;	//new added 2006 06 12

		//for contour map displays;
		ar >> m_dMegCntMap2Dx;
		ar >> m_dMegCntMap2Dy;

		ar >> m_bShow1TC;
		ar >> m_bSelect;
		ar >> m_bGood1TC;
		ar >> m_nFlag;		// flag for editing, etc.
		ar >> m_nApplySnsGain2Data;		// flag for editing, etc.

		ar >> m_nChannelNumber;	// physical channel in a/d multiplexed list order
		ar >> m_nUnits;		// physical quantity measured -- UNIT_TESLA, UNIT_VOLTS, etc.
		ar >> m_dScale;		// multiplier for data (when using integer types, only)
		ar >> m_dAnalogHpFreq;	// high-pass analog filter (Hz)
		ar >> m_dAnalogLpFreq;	// low-pass analog filter frequency (Hz)
		ar >> m_sNameShow; // channel name for display
		ar >> m_sNameRaw;  // channel name from raw;
	}

	return true;
}

int CMeAcgChannel09File::serializeAcq20200727(CArchive& ar)
{
	if (!this->_01serializeAcqChnlInfo(ar)) return false;
	if (!this->_02serializeAcqGeomHwx(ar)) return false;
	if (!this->_03serializeAcqTimeData(ar)) return false;

	if (ar.IsStoring()) {
		ar << m_nLogicChnNo;
		ar << m_dMin;
		ar << m_dMean;
		ar << m_dMax;
		ar << m_dMaxAbsValue;

		//EDF
		ar << m_dMinPhysical;
		ar << m_dMaxPhysical;
		ar << m_sPhysicalDimensionUnit;
		ar << m_sInfoExt;
		ar << m_dAnalogHpFreq;
		ar << m_dAnalogLpFreq;
		ar << m_dNotchFilter;

	} else {
		ar >> m_nLogicChnNo;
		ar >> m_dMin;
		ar >> m_dMean;
		ar >> m_dMax;
		ar >> m_dMaxAbsValue;

		//EDF
		ar >> m_dMinPhysical;
		ar >> m_dMaxPhysical;
		ar >> m_sPhysicalDimensionUnit;
		ar >> m_sInfoExt;
		ar >> m_dAnalogHpFreq;
		ar >> m_dAnalogLpFreq;
		ar >> m_dNotchFilter;

	}

	return true;
}
