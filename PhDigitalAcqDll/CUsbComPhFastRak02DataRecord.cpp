// CUsbComPhFastRak02DataRecord.cpp : implementation file
//

#include "pch.h"
#include "CUsbComPhFastRak02DataRecord.h"


// CUsbComPhFastRak02DataRecord

CUsbComPhFastRak02DataRecord::CUsbComPhFastRak02DataRecord()
{
	this->_01initDigitBuff();

}

CUsbComPhFastRak02DataRecord::~CUsbComPhFastRak02DataRecord()
{
}

int CUsbComPhFastRak02DataRecord::setRecordDataset(CDigitDataxj* pDigitDataxj)
{
	if (pDigitDataxj) {
 		this->m_pDigitDataxj = pDigitDataxj;
		if (this->m_pDigitDataxj) {
			this->m_pDigitDataxj->m_bReadingData = true;
		}
	} else {
		this->m_pDigitDataxj = NULL;
	}
	return true;
}

int CUsbComPhFastRak02DataRecord::_01initDigitBuff(void)
{
	ZeroMemory(m_pPhUsbBuf, BUFFER_SIZE);
	m_pFirstUsbCapFrm = 0;
	m_uFirstUsbCapFrmSize = 0;

	//for (int i = 0; i < MAX_DIGITBUF; i++) {
 //		this->g[i].zeroPt();
 //	}
	//this->m_nDbRead = 0;
 //	this->m_nDbPrcs = 0;
 
	return true;
}

//int CUsbComPhFastRak02DataRecord::readNewPt(CString& sMsg)
//{
//		//readOnePnoBuf(fData, rxxFloatSet, sData);
////	ASSERT(m_pDigitDataxj);
////	//wait and read the data;
////	CLxyzRxyz fData;
////	CPhRxxFloatSet rxxFloatSet;
////	CString sData;
////	if ((DIGIT_STAGE_POST <= m_pDigitDataxj->m_nDigitStage) ||
////	(DIGIT_STAGE_OPENPH >= m_pDigitDataxj->m_nDigitStage)){
////		readOnePnoBuf(fData, rxxFloatSet, sData);
////		return 0;//no process at all
////	} else {
////
////		if (readOnePnoBuf(fData, rxxFloatSet, sData)) {
////			if (fData.m_nMark) {//readed;
////				this->m_nDigitReadID++;
////				if (this->m_nDigitReadID >= MAX_DIGITBUF) {
////					this->m_nDigitReadID = 0;
////				}
////				this->m_DB[m_nDigitReadID].m_ptARaw = fData;
////				this->m_DB[m_nDigitReadID].m_RxxFloatSet = rxxFloatSet;
////				this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
////				this->m_DB[m_nDigitReadID].bNewDigit = true;
////				sMsg.Format(_T("Polhemus2020 Read id:%d \n"), m_nDigitReadID);
////				//if (m_pDlgAcqParent) {
////				//	CDlgAcqPolhemusPro* pDlgAcqP = (CDlgAcqPolhemusPro*)m_pDlgAcqParent;
////				//	if (pDlgAcqP) {
////				//		pDlgAcqP->addMsg2output(s);
////				//	}
////				//}
////				return 1;
////			} else {
////				return 0;
////			}
////		} else {
////			sMsg.Format(_T("Polhemus2020 Read None?! \n"));
////			return -1;
////		}
////
////	}
////	//TRACE(_T("Read port \n"));
////	return -2;
////
////}
////
//int CUsbComPhFastRak02DataRecord::readLastPt(CString& sMsg)
//{
//	//wait and read the data;
//	ASSERT(m_pDigitDataxj);
//	CLxyzRxyz fData;
//	CPhRxxFloatSet rxxFloatSet;
//	CString sData;
//	if ((DIGIT_STAGE_POST <= m_pDigitDataxj->m_nDigitStage) ||
//		(DIGIT_STAGE_OPENPH >= m_pDigitDataxj->m_nDigitStage)) {
//		readLastPnoBuf(fData, rxxFloatSet, sData);
//		return 0;//no process at all
//	} else {
// 		if (readLastPnoBuf(fData, rxxFloatSet, sData)) {
//			if (fData.m_nMark) {//readed;
//				this->m_nDigitReadID++;
//				if (this->m_nDigitReadID >= MAX_DIGITBUF) {
//					this->m_nDigitReadID = 0;
//				}
//				this->m_DB[m_nDigitReadID].m_ptARaw = fData;
//				this->m_DB[m_nDigitReadID].m_RxxFloatSet = rxxFloatSet;
//				this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
//				this->m_DB[m_nDigitReadID].bNewDigit = true;
//				sMsg.Format(_T("Polhemus2020 Read id:%d \n"), m_nDigitReadID);
//				//if (m_pDlgAcqParent) {
//				//	CDlgAcqPolhemusPro* pDlgAcqP = (CDlgAcqPolhemusPro*)m_pDlgAcqParent;
//				//	if (pDlgAcqP) {
//				//		pDlgAcqP->addMsg2output(s);
//				//	}
//				//}
//				return 1;
//			} else {
//				return 0;
//			}
//		} else {
//			sMsg.Format(_T("Polhemus2020 Read None?! \n"));
//			return -1;
//		}
// 	}
//	//TRACE(_T("Read port \n"));
//	return -2;
//
//}
//
////int CUsbComPhFastRak02DataRecord::sendNewPt(CLxyzRxyz* pData, CPhRxxFloatSet* pRawDataSet)
////{
////	ASSERT(m_pDigitDataxj);
////	//wait and read the data;
////	CString sData;
////	if ((DIGIT_STAGE_POST <= m_pDigitDataxj->m_nDigitStage) ||
////		(DIGIT_STAGE_OPENPH >= m_pDigitDataxj->m_nDigitStage)) {
////		TRACE("Rest stage: received data without processing \n");
////		return 0;//no process at all
////	} else {
////
////		if ((pData) && (pRawDataSet)) {
////			if (pData->m_nMark) {//readed;
////				this->m_nDigitReadID++;
////				if (this->m_nDigitReadID >= MAX_DIGITBUF) {
////					this->m_nDigitReadID = 0;
////				}
////				this->m_DB[m_nDigitReadID].m_ptARaw = (*pData);
////				this->m_DB[m_nDigitReadID].m_RxxFloatSet = (*pRawDataSet);
////				this->m_DB[m_nDigitReadID].m_sData = sData;// rxxFloatSet;
////				this->m_DB[m_nDigitReadID].bNewDigit = true;
////				delete pData;
////				delete pRawDataSet;
////				return 1;
////			} else {
////				delete pData;
////				delete pRawDataSet;
////				return 0;
////			}
////		} else {
////			if (pData) delete pData;
////			if (pRawDataSet) delete pRawDataSet;
////		}
////
////	}
////	//TRACE(_T("Read port \n"));
////	return -2;
////
////}

int CUsbComPhFastRak02DataRecord::xCheckSensorData4NewDigit(void)
{
	//m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SENSOR;

	if (m_pDigitDataxj->m_nSensorPt >= 0) {
		if (IDYES == ::AfxMessageBox(_T("Would you like to delete all recorded sensor points?"), MB_YESNO)) {
			m_pDigitDataxj->m_nSensorPt = -1;
			return true;
		} else {
			if (m_pDigitDataxj->m_nSensorPt >= (MAX_SENSOR_PTS - 1)) {
				CString s;
				s.Format(_T("The maximum sensor points is %d!,it is full!"), MAX_SENSOR_PTS);
				::AfxMessageBox(s);
				return false;
			}
		}
	}
	this->_01initDigitBuff();
	if (m_pDigitDataxj->m_pWnd3DView && m_pDigitDataxj->m_pWnd3DView->IsWindowVisible()) {
		this->m_pDigitDataxj->m_pWnd3DView->Invalidate(false);
	}

	return true;
}

int CUsbComPhFastRak02DataRecord::xCheckShapeData4NewDigit(void)
{
	//m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;

	if (this->m_pDigitDataxj->m_nShapePt >= 0) {
		if (IDYES == ::AfxMessageBox(_T("Would you like to delete all recorded sensor points?"), MB_YESNO)) {
			this->m_pDigitDataxj->m_nShapePt = -1;
			return true;
		} else {
			if (this->m_pDigitDataxj->m_nShapePt >= (MAX_SHAPE_PTS - 1)) {
				CString s;
				s.Format(_T("The maximum sensor points is %d!,it is full!"), MAX_SHAPE_PTS);
				::AfxMessageBox(s);
				return false;
			}
		}
	}
	this->_01initDigitBuff();
	if (m_pDigitDataxj->m_pWnd3DView && m_pDigitDataxj->m_pWnd3DView->IsWindowVisible()) {
		this->m_pDigitDataxj->m_pWnd3DView->Invalidate(false);
	}

	return true;
}

int CUsbComPhFastRak02DataRecord::xCheckFiducialData4NewDigit(void)
{
	//m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_FIDUCIAL_BEGIN;
	//read the points;
	if (this->m_pDigitDataxj->m_saFiducialInput.GetSize() > 0) {
		if (IDYES == ::AfxMessageBox(_T("Would you like to delete all recorded fiducial points?"), MB_YESNO)) {
			m_pDigitDataxj->m_nFiducialPt = -1;
			this->m_pDigitDataxj->m_saFiducialInput.RemoveAll();
			return true;
		}
	}
	this->_01initDigitBuff();
	if (m_pDigitDataxj->m_pWnd3DView && m_pDigitDataxj->m_pWnd3DView->IsWindowVisible()) {
		this->m_pDigitDataxj->m_pWnd3DView->Invalidate(false);
	}
	return true;

}

int CUsbComPhFastRak02DataRecord::xCheckTrackData4NewDigit(void)
{
	//m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_REST;//no data process;
	m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK;
	this->_01initDigitBuff();
	return true;
}
