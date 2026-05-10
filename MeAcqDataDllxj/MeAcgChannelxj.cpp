#include "stdafx.h"
#include "MeAcgChannelxj.h"


CMeAcgChannelxj::CMeAcgChannelxj()
{
}


CMeAcgChannelxj::~CMeAcgChannelxj()
{
}

int CMeAcgChannelxj::copyChannelInfo(CMeAcgChannelxj* pChnl)
{
	if (!pChnl) return false;
	//1.clean old hard ware information and then copy the data;;
	this->_cleanGeomHw();
	m_sChnlTypeName = pChnl->m_sChnlTypeName;
	m_nChannelType = pChnl->m_nChannelType;	// TYPE_MEG, TYPE_EEG, etc.
	//m_nGoemType = pChnl->m_nGoemType;	// TYPE_MEG, TYPE_EEG, etc.
	
 		switch (pChnl->m_nGeomType) {
			case GEOM_MEG_SNSR:
				{
					if (pChnl->m_Geom.pMsns) {
						m_Geom.pMsns = new CMEGSensorxj();
						if (!m_Geom.pMsns) {
							::AfxMessageBox(_T("Is there enough memory?!"));
							return false;
						}
						(*m_Geom.pMsns) = (*pChnl->m_Geom.pMsns);
 					}
 				}
				break;
			case GEOM_EEG_ELTD:
				{
					if (pChnl->m_Geom.pEetd) {
						m_Geom.pEetd = new CEEGelectrodexj();
						if (!m_Geom.pEetd) {
							::AfxMessageBox(_T("Is there enough memory?!"));
							return false;
						}
						(*m_Geom.pEetd) = (*pChnl->m_Geom.pEetd);
 					}
				}

				break;
			case GEOM_STIM_TRIG:
				{
 					if (pChnl->m_Geom.pStimTrig) {
						m_Geom.pStimTrig = new CStimTrigxj();
						if (!m_Geom.pStimTrig) {
							::AfxMessageBox(_T("Is there enough memory?!"));
							return false;
						}
						(*m_Geom.pStimTrig) = (*pChnl->m_Geom.pStimTrig);
 					}
				}
				break;
			case GEOM_MSC_INFO:
				{
					if (pChnl->m_Geom.pMisc) {
						m_Geom.pMisc = new CMisceSnsrxj();
						if (!m_Geom.pMisc) {
							::AfxMessageBox(_T("Is there enough memory?!"));
							return false;
						}
						(*m_Geom.pMisc) = (*pChnl->m_Geom.pMisc);
					}
 				}
				break;
			default:
				TRACE(_T("no  geom \n"));
				//m_Geom.pMsns = NULL;
		}

	//}
	m_nBalOrder = pChnl->m_nBalOrder;
	m_nNumBal = pChnl->m_nNumBal;
	if (pChnl->m_pBalance) {
		ASSERT(m_nNumBal > 0);
		this->m_pBalance = new MEG_BalInfo[m_nNumBal];
		if (!m_pBalance) {
			::AfxMessageBox(_T("Is there enough memory?!"));
			return false;
		}

		for (int i = 0; i < m_nNumBal; i++) {
			this->m_pBalance[i].RefChanID = pChnl->m_pBalance[i].RefChanID;
			this->m_pBalance[i].RefChanName = pChnl->m_pBalance[i].RefChanName;
			this->m_pBalance[i].Weight = pChnl->m_pBalance[i].Weight;
		}
	}
	//channel information;
	m_nMegListID = pChnl->m_nMegListID;
	m_nEegListID = pChnl->m_nEegListID;

	m_fEpochTime = pChnl->m_fEpochTime;	//new added 2006 06 12
	m_dMegCntMap2Dx = pChnl->m_dMegCntMap2Dx;
	m_dMegCntMap2Dy = pChnl->m_dMegCntMap2Dy;
	m_bShow1TC = pChnl->m_bShow1TC;
	m_bSelect = pChnl->m_bSelect;
	m_bGood1TC = pChnl->m_bGood1TC;
	m_nFlag = pChnl->m_nFlag;		// flag for editing, etc.
	m_nChannelNumber = pChnl->m_nChannelNumber;	// physical channel in a/d multiplexed list order
	m_nUnits = pChnl->m_nUnits;		// physical quantity measured -- UNIT_TESLA, UNIT_VOLTS, etc.
	m_dScale = pChnl->m_dScale;		// multiplier for data (when using integer types, only)
	m_dAnalogHpFreq = pChnl->m_dAnalogHpFreq;	// high-pass analog filter (Hz)
	m_dAnalogLpFreq = pChnl->m_dAnalogLpFreq;	// low-pass analog filter frequency (Hz)
	m_sNameShow = pChnl->m_sNameShow; // channel name for display
	m_sNameRaw = pChnl->m_sNameRaw;  // channel name from raw;

	return true;
}

int CMeAcgChannelxj::operateChnl(CMeAcgChannelxj* pChnlA, CMeAcgChannelxj* pChnlB, bool bInit, int nOperator)
{
	if (!pChnlA) return false;
	if (pChnlA->m_i64TotalSamples <= 0) return false;
	if (!pChnlA->m_pData) return false;

	if (!pChnlB) return false;
	if (pChnlB->m_i64TotalSamples <= 0) return false;
	if (!pChnlB->m_pData) return false;

	if (!this->initData(pChnlA->m_i64TotalSamples, false)) return false;

	switch (nOperator) {
		case MEG_2DATA_SUB:
			for (__int64 nT = 0; nT <pChnlA->m_i64TotalSamples; nT++) {
				this->m_pData[nT] = (pChnlA->m_pData[nT] - pChnlB->m_pData[nT]);
				this->m_bkData[nT] = this->m_pData[nT];
			}
			break;
		case MEG_2DATA_ADD:
			for (__int64 nT = 0; nT <pChnlA->m_i64TotalSamples; nT++) {
				this->m_pData[nT] = (pChnlA->m_pData[nT] + pChnlB->m_pData[nT]);
				this->m_bkData[nT] = this->m_pData[nT];
			}
			break;
		case MEG_2DATA_TIM:
			for (__int64 nT = 0; nT <pChnlA->m_i64TotalSamples; nT++) {
				this->m_pData[nT] = (pChnlA->m_pData[nT] * pChnlB->m_pData[nT]);
				this->m_bkData[nT] = this->m_pData[nT];
			}
			break;
		default:
			return false;
	}

	return true;
}


int CMeAcgChannelxj::setChnlGeom(CAcqChnlGeomxj* pChnlGeom)
{
	_cleanGeomHw();
	this->_cleanGeomHw();
	if (!pChnlGeom) return false;
  

 
	switch (pChnlGeom->nGeoType) {
		case GEOM_MEG_SNSR:
			{
				if (pChnlGeom->geom.pMsns) {
					m_Geom.pMsns = new CMEGSensorxj();
					if (!m_Geom.pMsns) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					(*m_Geom.pMsns) = (*pChnlGeom->geom.pMsns);
					m_nGeomType = pChnlGeom->nGeoType;
					m_nChannelType = m_Geom.pMsns->m_nChannelType; //CHNL_TYPE_MEG_SNSR;
					m_sNameRaw = m_Geom.pMsns->m_sNameRaw;
					m_sNameShow = m_Geom.pMsns->m_sNameShow;
				}
			}
			break;
		case GEOM_EEG_ELTD:
			{
				if (pChnlGeom->geom.pEetd) {
					m_Geom.pEetd = new CEEGelectrodexj();
					if (!m_Geom.pEetd) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					(*m_Geom.pEetd) = (*pChnlGeom->geom.pEetd);
					m_nGeomType = pChnlGeom->nGeoType;
					m_nChannelType = m_Geom.pEetd->m_nChannelType;// CHNL_TYPE_EEG_SNSR;
					m_sNameRaw = m_Geom.pEetd->m_sHardwareName;
					m_sNameShow = m_Geom.pEetd->m_sGivenName;

				}
			}

			break;
		case GEOM_STIM_TRIG:
			{
				if (pChnlGeom->geom.pStimTrig) {
					m_Geom.pStimTrig = new CStimTrigxj();
					if (!m_Geom.pStimTrig) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					(*m_Geom.pStimTrig) = (*pChnlGeom->geom.pStimTrig);
					m_nGeomType = pChnlGeom->nGeoType;
					m_nChannelType = m_Geom.pStimTrig->m_nStimChnlType;// CHNL_TYPE_STIM;
					m_sNameRaw = m_Geom.pStimTrig->m_sName;
					m_sNameShow = m_Geom.pStimTrig->m_sName;
				}
			}
			break;
		case GEOM_SNS_ACC:
			{
				if (pChnlGeom->geom.pStimTrig) {
					m_Geom.pAcc = new CSensorAcceleratorxj();
					if (!m_Geom.pAcc) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					(*m_Geom.pAcc) = (*pChnlGeom->geom.pAcc);
					m_nGeomType = pChnlGeom->nGeoType;
					m_nChannelType = m_Geom.pAcc->m_nChnltype;// CHNL_TYPE_ACCELERAT + m_Geom.pAcc->m_nAccDir;
					m_sNameRaw = m_Geom.pAcc->m_sInfo;
					m_sNameShow = m_Geom.pAcc->m_sName;
 				}
			}
			break;	
		case GEOM_MSC_INFO:
			{
				if (pChnlGeom->geom.pMisc) {
					m_Geom.pMisc = new CMisceSnsrxj();
					if (!m_Geom.pMisc) {
						::AfxMessageBox(_T("Is there enough memory?!"));
						return false;
					}
					(*m_Geom.pMisc) = (*pChnlGeom->geom.pMisc);
					m_nGeomType = pChnlGeom->nGeoType;
					m_nChannelType = CHNL_TYPE_MISC_CH;
					m_sNameRaw = m_Geom.pMisc->m_sName;
					m_sNameShow = m_Geom.pMisc->m_sName;
				}
			}
			break;
		default:
			TRACE(_T("no  geom \n"));
			//m_Geom.pMsns = NULL;
			return false;
	}

	return true;
}
