#include "pch.h"
#include "AdcPhCom6record.h"
#include "CDlgAcqPolhemusPro.h"
#include "CDlgPolhemusConnectBsc.h"

CAdcPhCom6Record::CAdcPhCom6Record(void)
{
	this->_01initDigitBuff();
}

CAdcPhCom6Record::~CAdcPhCom6Record(void)
{
}

int CAdcPhCom6Record::_01initDigitBuff(void)
{
	for(int i=0; i < MAX_DIGITBUF;i++){
		this->m_DB[i].bNewDigit = false;
		this->m_DB[i].m_ptARaw.zeroPt();
		this->m_DB[i].m_RxxFloatSet.zeroPts(); 
	}
	this->m_nDigitReadID = -1;
	this->m_nDigitProcID = -1;

	return true;
}

int CAdcPhCom6Record::readNewPt(CString& sMsg)
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (!pDlgPhmCnt) return -2;
	} else {
		return -2;
	}
	//wait and read the data;
	CLxyzRxyz fData;
	CPhRxxFloatSet rxxFloatSet;
	CString sData;
	if (DIGIT_STAGE_REST == m_pDigitDataxj->m_nDigitStage) {
		if (pDlgPhmCnt) {
			pDlgPhmCnt->readOnePnoBuf(fData, rxxFloatSet, sData);
		}
	}else if (pDlgPhmCnt) {
		if (pDlgPhmCnt->readOnePnoBuf(fData, rxxFloatSet, sData)) {
			if (fData.m_nMark) {//readed;
				this->m_nDigitReadID++;
				if (this->m_nDigitReadID >= MAX_DIGITBUF) {
					this->m_nDigitReadID = 0;
				}
				this->m_DB[m_nDigitReadID].m_ptARaw = fData;
				this->m_DB[m_nDigitReadID].m_RxxFloatSet = rxxFloatSet;
				this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
				this->m_DB[m_nDigitReadID].bNewDigit = true;
				sMsg.Format(_T("Polhemus2020 Read id:%d \n"), m_nDigitReadID);
				//if (m_pDlgAcqParent) {
				//	CDlgAcqPolhemusPro* pDlgAcqP = (CDlgAcqPolhemusPro*)m_pDlgAcqParent;
				//	if (pDlgAcqP) {
				//		pDlgAcqP->addMsg2output(s);
				//	}
				//}
				return 1;
			} else {
				return 0;
			}
		} else {
			sMsg.Format(_T("Polhemus2020 Read None?! \n"));
			return -1;
		}
	}
	//		
	//		
	//		if(DIGIT_STAGE_REST == m_pDigitDataxj->m_nDigitStage){
	//	switch (m_uDigiTrackSystem)
	//	{
	//	case POLHEM_FASTRAK1999:
	//		if (m_pCom4Polhemus) {
	//			m_pCom4Polhemus->readPohemusTrackerPosition(fData, rxxFloatSet);
	//		}
	//		break;
	//	case POLHEM_FASTRAK2020:
	//		if (m_pFacePhmAcq) {
	//			m_pFacePhmAcq->readOnePnoBuf(fData, rxxFloatSet, sData);
	//		}
	//	case AURORA_SYSTEM:
	//	case POLARIS_SYSTEM:
	//	case ACCEDO_SYSTEM:
	//		if (m_pDtc4Nd) {
	//			this->m_pDtc4Nd->readDigiTrackData(fData, rxxFloatSet);
	//		}
	//		break;
	//	default:
	//		break;
	//	}
	//	return 0;//no process at all
	//}else{
	//	switch (m_uDigiTrackSystem)
	//	{
	//	case POLHEM_FASTRAK1999:
	//		if (m_pCom4Polhemus) {
	//			if (m_pCom4Polhemus->readPohemusTrackerPosition(fData, rxxFloatSet)) {
	//				if (fData.m_nMark) {//readed;
	//					this->m_nDigitReadID++;
	//					if (this->m_nDigitReadID >= MAX_DIGITBUF) {
	//						this->m_nDigitReadID = 0;
	//					}
	//					this->m_DB[m_nDigitReadID].m_ptARaw = fData;
	//					this->m_DB[m_nDigitReadID].m_RxxFloatSet = rxxFloatSet;
	//					this->m_DB[m_nDigitReadID].bNewDigit = true;
	//					//TRACE(_T("Read id:%d \n"), m_nDigitReadID);
	//					return 1;
	//				} else {
	//					return 0;
	//				}
	//			} else {
	//				return -1;
	//			}
	//		}
	//		break;
	//	case POLHEM_FASTRAK2020:
	//		if (m_pFacePhmAcq) {
	//			if (m_pFacePhmAcq->readOnePnoBuf(fData, rxxFloatSet, sData)) {
	//				if (fData.m_nMark) {//readed;
	//					this->m_nDigitReadID++;
	//					if (this->m_nDigitReadID >= MAX_DIGITBUF) {
	//						this->m_nDigitReadID = 0;
	//					}
	//					this->m_DB[m_nDigitReadID].m_ptARaw = fData;
	//					this->m_DB[m_nDigitReadID].m_RxxFloatSet = rxxFloatSet;
 //						this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
	//					this->m_DB[m_nDigitReadID].bNewDigit = true;
	//					sMsg.Format(_T("Polhemus2020 Read id:%d \n"), m_nDigitReadID);
	//					//if (m_pDlgAcqParent) {
	//					//	CDlgAcqPolhemusPro* pDlgAcqP = (CDlgAcqPolhemusPro*)m_pDlgAcqParent;
	//					//	if (pDlgAcqP) {
	//					//		pDlgAcqP->addMsg2output(s);
	//					//	}
	//					//}
	//					return 1;
	//				} else {
	//					return 0;
	//				}
	//			} else {
	//				sMsg.Format(_T("Polhemus2020 Read None?! \n"));
 //					return -1;
	//			}
	//		}
	//		break;
	//	case AURORA_SYSTEM:
	//	case POLARIS_SYSTEM:
	//	case ACCEDO_SYSTEM:
	//		if (m_pDtc4Nd) {
	//			if (m_pDtc4Nd->readDigiTrackData(fData, rxxFloatSet)) {
	//				if (fData.m_nMark) {//readed;
	//					this->m_nDigitReadID++;
	//					if (this->m_nDigitReadID >= MAX_DIGITBUF) {
	//						this->m_nDigitReadID = 0;
	//					}
	//					this->m_DB[m_nDigitReadID].m_ptARaw = fData;
	//					this->m_DB[m_nDigitReadID].m_RxxFloatSet = rxxFloatSet;
	//					this->m_DB[m_nDigitReadID].bNewDigit = true;
	//					//TRACE(_T("Read id:%d \n"), m_nDigitReadID);
	//					return 1;
	//				} else {
	//					return 0;
	//				}
	//			} else {
	//				return -1;
	//			}
	//		}
	//		break;
	//	default:
	//		break;
	//	}

	//}
	////TRACE(_T("Read port \n"));
	//return -2;

}

int CAdcPhCom6Record::sendNewPt(CLxyzRxyz* pData, CPhRxxFloatSet* pRawDataSet)
{
	CDlgPolhemusConnectBsc* pDlgPhmCnt = NULL;
	if (this->m_pDlgPhmsCnctBsc) {
		pDlgPhmCnt = (CDlgPolhemusConnectBsc*)this->m_pDlgPhmsCnctBsc;
		if (!pDlgPhmCnt) return -2;
	} else {
		return -2;
	}
	CString sData;
	if (DIGIT_STAGE_REST == m_pDigitDataxj->m_nDigitStage) {
		TRACE("Rest stage: received data without processing \n");
		return 0;//no process at all
	} else {	//wait and read the data;
		if ((pData) && (pRawDataSet)) {
			if (pData->m_nMark) {//readed;
				this->m_nDigitReadID++;
				if (this->m_nDigitReadID >= MAX_DIGITBUF) {
					this->m_nDigitReadID = 0;
				}
				this->m_DB[m_nDigitReadID].m_ptARaw = (*pData);
				this->m_DB[m_nDigitReadID].m_RxxFloatSet = (*pRawDataSet);
				this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
				this->m_DB[m_nDigitReadID].bNewDigit = true;
				delete pData;
				delete pRawDataSet;
				return 1;
			} else {
				delete pData;
				delete pRawDataSet;
				return 0;
			}
		} else {
			if (pData) delete pData;
			if (pRawDataSet) delete pRawDataSet;
		}

	}
	return -2;
	//CString sData;
	//if (DIGIT_STAGE_REST == m_pDigitDataxj->m_nDigitStage) {
	//	TRACE("Rest stage: received data without processing \n");
	//	return 0;//no process at all
	//} else {
	//	switch (m_uDigiTrackSystem)
	//	{
	//	case POLHEM_FASTRAK1999:
	//		if (m_pCom4Polhemus) {
	//			TRACE("POLHEM_FASTRAK1999 not supported\n");
	//		}
	//		break;
	//	case POLHEM_FASTRAK2020:
	//		if ((pData) && (pRawDataSet)) {
	//			if (pData->m_nMark) {//readed;
	//				this->m_nDigitReadID++;
	//				if (this->m_nDigitReadID >= MAX_DIGITBUF) {
	//					this->m_nDigitReadID = 0;
	//				}
	//				this->m_DB[m_nDigitReadID].m_ptARaw = (*pData);
	//				this->m_DB[m_nDigitReadID].m_RxxFloatSet = (*pRawDataSet);
	//				this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
	//				this->m_DB[m_nDigitReadID].bNewDigit = true;
	//				delete pData;
	//				delete pRawDataSet;
	//				return 1;
	//			} else {
	//				delete pData;
	//				delete pRawDataSet;
	//				return 0;
	//			}
	//		} else {
	//			if (pData) delete pData;
	//			if (pRawDataSet) delete pRawDataSet;
	//		}

	//		break;
	//	case AURORA_SYSTEM:
	//	case POLARIS_SYSTEM:
	//	case ACCEDO_SYSTEM:
	//		if (m_pDtc4Nd) {
	//			TRACE("POLHEM_FASTRAK1999 not supported\n");
	//		}
	//		break;
	//	default:
	//		break;
	//	}

	//}
	////TRACE(_T("Read port \n"));
	//return -2;

}

int CAdcPhCom6Record::processNewPt(float* postornt)
{
	//check for new data;
	this->m_nDigitProcID++;
	if(this->m_nDigitProcID >= MAX_DIGITBUF){
		this->m_nDigitProcID = 0;
	}
	ASSERT(m_nDigitProcID >= 0);
	if(!this->m_DB[this->m_nDigitProcID].bNewDigit) return 0;
	//process data;
	this->m_DB[this->m_nDigitProcID].bNewDigit = false;
	//TRACE(_T("Process ID:%d \n"), m_nDigitProcID);

	switch(m_pDigitDataxj->m_nDigitStage){
		case DIGIT_STAGE_FIDUCIAL_BEGIN:
			m_pDigitDataxj->m_nDigitStage++;
			return 0;
			break;
		case DIGIT_STAGE_LEFT:
		case DIGIT_STAGE_RIGHT:
		case DIGIT_STAGE_FRONT://frontal;
		case DIGIT_STAGE_TOP:   //top;
		case DIGIT_STAGE_BACK: //back;
		case DIGIT_STAGE_BOTTOM:   //bottom is the last one;
			if(!m_pDigitDataxj->addInputRawData2FiducialPoints(m_DB[m_nDigitProcID].m_ptARaw,m_DB[m_nDigitProcID].m_RxxFloatSet))return 0;///data added to raw data;
			//forward position for updating;
			postornt[0] = m_pDigitDataxj->m_fiducialPts[m_pDigitDataxj->m_nFiducialPt].m_ptA.m_fLX;
			postornt[1] = m_pDigitDataxj->m_fiducialPts[m_pDigitDataxj->m_nFiducialPt].m_ptA.m_fLY;
			postornt[2] = m_pDigitDataxj->m_fiducialPts[m_pDigitDataxj->m_nFiducialPt].m_ptA.m_fLZ;
			//m_pDigitDataxj->m_nDigitStage++;
			//TRACE(_T("stage:%d fiducial pt:%d \n"),m_nDigitStage,m_pDigitDataxj->m_nFiducialPt);
			return 1;
			break;
		case DIGIT_STAGE_FIDUCIALDONE:
			m_pDigitDataxj->m_nDigitStage++;
			return 0;
			break;

		case DIGIT_STAGE_SENSOR:
			if(!m_pDigitDataxj->addInputRawData2SensorPoints(m_DB[m_nDigitProcID].m_ptARaw,m_DB[m_nDigitProcID].m_RxxFloatSet)) return 0;
			//forward position for updating;
			postornt[0] = m_pDigitDataxj->m_sensorPts[m_pDigitDataxj->m_nSensorPt].m_ptA.m_fLX;
			postornt[1] = m_pDigitDataxj->m_sensorPts[m_pDigitDataxj->m_nSensorPt].m_ptA.m_fLY;
			postornt[2] = m_pDigitDataxj->m_sensorPts[m_pDigitDataxj->m_nSensorPt].m_ptA.m_fLZ;
			if(m_pDigitDataxj->m_nSensorPt >= (MAX_SENSOR_PTS-1)){
				//m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;
				m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;
			}
			return 1;
			break;
		case DIGIT_STAGE_SHAPE:
			if(!this->m_pDigitDataxj->addInputRawData2ShapePoints(m_DB[m_nDigitProcID].m_ptARaw,m_DB[m_nDigitProcID].m_RxxFloatSet)) return 0;
			//forward position for updating;
			postornt[0] = m_pDigitDataxj->m_shapePts[m_pDigitDataxj->m_nShapePt].m_ptA.m_fLX;
			postornt[1] = m_pDigitDataxj->m_shapePts[m_pDigitDataxj->m_nShapePt].m_ptA.m_fLY;
			postornt[2] = m_pDigitDataxj->m_shapePts[m_pDigitDataxj->m_nShapePt].m_ptA.m_fLZ;
			if(this->m_pDigitDataxj->m_nShapePt >= (MAX_SHAPE_PTS-1)){
				//m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK;
				m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK;
			}
			return 1;
			break;
		case DIGIT_STAGE_TRACK:
			if(!this->m_pDigitDataxj->addInputRawData2TrackPoints(m_DB[m_nDigitProcID].m_ptARaw,m_DB[m_nDigitProcID].m_RxxFloatSet)) return 0;
			//forward position for updating;
			postornt[0] = m_pDigitDataxj->m_trackPts[m_pDigitDataxj->m_nTrackPoints].m_ptA.m_fLX;
			postornt[1] = m_pDigitDataxj->m_trackPts[m_pDigitDataxj->m_nTrackPoints].m_ptA.m_fLY;
			postornt[2] = m_pDigitDataxj->m_trackPts[m_pDigitDataxj->m_nTrackPoints].m_ptA.m_fLZ;
			return 1;
			break;
		default:
			TRACE(_T("non-processing digit stage! \n"));
			return 0;
	}


	return 1;
}

int CAdcPhCom6Record::xCheckSensorData4NewDigit(void)
{
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;

	if(m_pDigitDataxj->m_nSensorPt >= 0){
		if(IDYES == ::AfxMessageBox(_T("Would you like to delete all recorded sensor points?"), MB_YESNO)){
			m_pDigitDataxj->m_nSensorPt = -1;
			return true;
		}else{
			if(m_pDigitDataxj->m_nSensorPt >= (MAX_SENSOR_PTS-1)){
				CString s;
				s.Format(_T("The maximum sensor points is %d!,it is full!"), MAX_SENSOR_PTS);
				::AfxMessageBox(s);
				return false;
			}
		}
	}
	this->_01initDigitBuff();
	if(m_pDigitDataxj->m_pWnd3DView && m_pDigitDataxj->m_pWnd3DView->IsWindowVisible()){
		this->m_pDigitDataxj->m_pWnd3DView->Invalidate(false);
	}

	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SENSOR;
	return true;
}

int CAdcPhCom6Record::xCheckShapeData4NewDigit(void)
{
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	if(this->m_pDigitDataxj->m_nShapePt >= 0){
		if(IDYES == ::AfxMessageBox(_T("Would you like to delete all recorded sensor points?"), MB_YESNO)){
			this->m_pDigitDataxj->m_nShapePt = -1;
			return true;
		}else{
			if(this->m_pDigitDataxj->m_nShapePt >= (MAX_SHAPE_PTS-1)){
				CString s;
				s.Format(_T("The maximum sensor points is %d!,it is full!"), MAX_SHAPE_PTS);
				::AfxMessageBox(s);
				return false;
			}
		}
	}
	this->_01initDigitBuff();
	if(m_pDigitDataxj->m_pWnd3DView && m_pDigitDataxj->m_pWnd3DView->IsWindowVisible()){
		this->m_pDigitDataxj->m_pWnd3DView->Invalidate(false);
	}

	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;
	return true;
}

int CAdcPhCom6Record::xCheckFiducialData4NewDigit(void)
{
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	//read the points;
	m_pDigitDataxj->m_nFiducialPt = -1;
	if(this->m_pDigitDataxj->m_saFiducialInput.GetSize() > 0){
		this->m_pDigitDataxj->m_saFiducialInput.RemoveAll();
	}
	this->_01initDigitBuff();
	if(m_pDigitDataxj->m_pWnd3DView && m_pDigitDataxj->m_pWnd3DView->IsWindowVisible()){
		this->m_pDigitDataxj->m_pWnd3DView->Invalidate(false);
	}
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	return true;

}

int CAdcPhCom6Record::xCheckTrackData4NewDigit(void)
{
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	this->_01initDigitBuff();
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK;
	return true;
}
