// CUsbComPhFastRak.cpp : implementation file
//

#include "pch.h"
#include "CUsbComPhFastRak.h"
//#include "PDImfc.h"
#include <Winsock2.h>
#include <Ws2tcpip.h>
#include <strsafe.h>

PhBufFmdx g_pbf;
CUsbComPhFastRak* g_pUsbComPhFstrk = NULL;
static HANDLE  g_hParsePnoBuf2Record = NULL;

int addMsgData2Gui(CUsbComPhFastRak* pUsbComPhFt) { //external thread cann't call GUI update directly;

	if (pUsbComPhFt) {
		if (pUsbComPhFt->m_pDlgParent) {
			if (pUsbComPhFt->m_pDlgParent->IsWindowVisible()) {
				pUsbComPhFt->m_pDlgParent->PostMessageW(WM_TRACK_UPDATE_INFOCTL);
			}
		}
	}
	return true;
}

int addRecord(PhBufFmdx* pPhFt)
{
	ASSERT(pPhFt);
	ASSERT(pPhFt->nParse >= PH_SNS_MAX);
	ASSERT(g_pUsbComPhFstrk);
 	pPhFt->nAd2Rcd = 0;
	CLxyzRxyz poq;
	CPhRxxFloatSet poqSet;

	switch (g_pUsbComPhFstrk->m_pDigitDataxj->m_nDigitStage) {
	case DIGIT_STAGE_FIDUCIAL_BEGIN:
		pPhFt->nAd2Rcd = 0;
		g_pUsbComPhFstrk->m_pDigitDataxj->m_nDigitStage++;
		return 0;
		break;
	case DIGIT_STAGE_LEFT:
	case DIGIT_STAGE_RIGHT:
	case DIGIT_STAGE_FRONT://frontal;
	case DIGIT_STAGE_TOP:   //top;
	case DIGIT_STAGE_BACK: //back;
	case DIGIT_STAGE_BOTTOM:   //bottom is the last one;
		if (pPhFt->nParse >= PH_SNS_MAX) { //each time, we only get one point
			poqSet.m_Rstylus = pPhFt->db[0];	  //assuming stlyus is one?
			poqSet.m_Rfixed = pPhFt->db[0 + 1];

			poq.m_fLX = poqSet.m_Rstylus.m_fLX - poqSet.m_Rfixed.m_fLX;
			poq.m_fLY = poqSet.m_Rstylus.m_fLY - poqSet.m_Rfixed.m_fLY;
			poq.m_fLZ = poqSet.m_Rstylus.m_fLZ - poqSet.m_Rfixed.m_fLZ;
			poq.m_fRX = poqSet.m_Rstylus.m_fA;//Azimuth
			poq.m_fRY = poqSet.m_Rstylus.m_fE;//Elevation
			poq.m_fRZ = poqSet.m_Rstylus.m_fR;//Roll
			poq.m_nMark = true;
			poq.m_bSetPos = true;
			poq.m_bSetOrn = true;
			if (!g_pUsbComPhFstrk->m_pDigitDataxj->addInputRawData2FiducialPoints(poq, poqSet)) return 0;///data added to raw data;
			//m_pDigitDataxj->m_nDigitStage++; //auto added,  //forward position for updating;

			CDigitData::setNewPo(g_pUsbComPhFstrk->m_pDigitDataxj->m_fiducialPts[g_pUsbComPhFstrk->m_pDigitDataxj->m_nFiducialPt].m_ptA);
			//m_fPoNew[0] = m_pDigitDataxj->m_fiducialPts[m_pDigitDataxj->m_nFiducialPt].m_ptA.m_fLX;
			//m_fPoNew[1] = m_pDigitDataxj->m_fiducialPts[m_pDigitDataxj->m_nFiducialPt].m_ptA.m_fLY;
			//m_fPoNew[2] = m_pDigitDataxj->m_fiducialPts[m_pDigitDataxj->m_nFiducialPt].m_ptA.m_fLZ;

			pPhFt->nAd2Rcd += 2;
			if (g_pUsbComPhFstrk->m_nShowDlgDataManager) {
				g_pUsbComPhFstrk->m_pDigitDataxj->showDlgDataManagerFdc();
			}
			//TRACE(_T("stage:%d fiducial pt:%d \n"),m_nDigitStage,m_pDigitDataxj->m_nFiducialPt);	
			return 1;
		}
		break;
	case DIGIT_STAGE_FIDUCIALDONE:
		g_pUsbComPhFstrk->m_pDigitDataxj->m_nDigitStage++;
		return 0;
		break;

	case DIGIT_STAGE_SENSOR:
		if (pPhFt->nParse >= 2) { //each time, we only get one point
			poqSet.m_Rstylus = pPhFt->db[0];
			poqSet.m_Rfixed = pPhFt->db[0 + 1];

			poq.m_fLX = poqSet.m_Rstylus.m_fLX - poqSet.m_Rfixed.m_fLX;
			poq.m_fLY = poqSet.m_Rstylus.m_fLY - poqSet.m_Rfixed.m_fLY;
			poq.m_fLZ = poqSet.m_Rstylus.m_fLZ - poqSet.m_Rfixed.m_fLZ;
			poq.m_fRX = poqSet.m_Rstylus.m_fA;//Azimuth
			poq.m_fRY = poqSet.m_Rstylus.m_fE;//Elevation
			poq.m_fRZ = poqSet.m_Rstylus.m_fR;//Roll
			poq.m_nMark = true;
			poq.m_bSetPos = true;
			poq.m_bSetOrn = true;
			if (!g_pUsbComPhFstrk->m_pDigitDataxj->addInputRawData2SensorPoints(poq, poqSet)) return 0;
			//forward position for updating;

			if (g_pUsbComPhFstrk->m_pDigitDataxj->m_nHdwSet) {
				if (g_pUsbComPhFstrk->m_pDigitDataxj->m_nSensorPt >= (g_pUsbComPhFstrk->m_pDigitDataxj->m_nHdwChnlMax)) {
					g_pUsbComPhFstrk->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;
				}
			} else {
				if (g_pUsbComPhFstrk->m_pDigitDataxj->m_nSensorPt >= (MAX_SENSOR_PTS - 1)) {
					g_pUsbComPhFstrk->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_SHAPE;
				}
			}
			CDigitData::setNewPo(g_pUsbComPhFstrk->m_pDigitDataxj->m_sensorPts[g_pUsbComPhFstrk->m_pDigitDataxj->m_nSensorPt].m_ptA);

			//m_fPoNew[0] = m_pDigitDataxj->m_sensorPts[m_pDigitDataxj->m_nSensorPt].m_ptA.m_fLX;
			//m_fPoNew[1] = m_pDigitDataxj->m_sensorPts[m_pDigitDataxj->m_nSensorPt].m_ptA.m_fLY;
			//m_fPoNew[2] = m_pDigitDataxj->m_sensorPts[m_pDigitDataxj->m_nSensorPt].m_ptA.m_fLZ;

			pPhFt->nParse += 2;
			//g_pUsbComPhFstrk->m_nDbRead = 0; //signal processed
			if (g_pUsbComPhFstrk->m_nShowDlgDataManager) {
				g_pUsbComPhFstrk->m_pDigitDataxj->showDlgDataManagerSns();
			}
			return 1;
		}
		break;
	case DIGIT_STAGE_SHAPE:
		for (int i = 0; i < pPhFt->nParse; i += 2) {  //get all points?	  FSTRK_SNS_TOTAL=2?
			poqSet.m_Rstylus = pPhFt->db[i];
			poqSet.m_Rfixed = pPhFt->db[i + 1];

			poq.m_fLX = poqSet.m_Rstylus.m_fLX - poqSet.m_Rfixed.m_fLX;
			poq.m_fLY = poqSet.m_Rstylus.m_fLY - poqSet.m_Rfixed.m_fLY;
			poq.m_fLZ = poqSet.m_Rstylus.m_fLZ - poqSet.m_Rfixed.m_fLZ;
			poq.m_fRX = poqSet.m_Rstylus.m_fA;//Azimuth
			poq.m_fRY = poqSet.m_Rstylus.m_fE;//Elevation
			poq.m_fRZ = poqSet.m_Rstylus.m_fR;//Roll
			poq.m_nMark = true;
			poq.m_bSetPos = true;
			poq.m_bSetOrn = true;

			if (!g_pUsbComPhFstrk->m_pDigitDataxj->addInputRawData2ShapePoints(poq, poqSet)) return 0;
			//forward position for updating; 
			pPhFt->nParse += 2;
			if (g_pUsbComPhFstrk->m_pDigitDataxj->m_nShapePt >= (MAX_SHAPE_PTS - 1)) {
 				g_pUsbComPhFstrk->m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK; //m_pDigitDataxj->m_nDigitStage = DIGIT_STAGE_TRACK;
				break;
			}
		}
		CDigitData::setNewPo(g_pUsbComPhFstrk->m_pDigitDataxj->m_shapePts[g_pUsbComPhFstrk->m_pDigitDataxj->m_nShapePt].m_ptA);
 		//g_pUsbComPhFstrk->m_nDbRead = 0; //signal processed
		if (g_pUsbComPhFstrk->m_nShowDlgDataManager) {
			g_pUsbComPhFstrk->m_pDigitDataxj->showDlgDataManagerShp();
		}
		return 1;
		//	m_fPoNew[0] = m_pDigitDataxj->m_shapePts[m_pDigitDataxj->m_nShapePt].m_ptA.m_fLX;
			//m_fPoNew[1] = m_pDigitDataxj->m_shapePts[m_pDigitDataxj->m_nShapePt].m_ptA.m_fLY;
			//m_fPoNew[2] = m_pDigitDataxj->m_shapePts[m_pDigitDataxj->m_nShapePt].m_ptA.m_fLZ;


		break;
	case DIGIT_STAGE_TRACK:
		for (int i = 0; i < pPhFt->nParse; i += 2) {  //get all points?	  FSTRK_SNS_TOTAL=2?
			poqSet.m_Rstylus = pPhFt->db[i];
			poqSet.m_Rfixed = pPhFt->db[i + 1];

			poq.m_fLX = poqSet.m_Rstylus.m_fLX - poqSet.m_Rfixed.m_fLX;
			poq.m_fLY = poqSet.m_Rstylus.m_fLY - poqSet.m_Rfixed.m_fLY;
			poq.m_fLZ = poqSet.m_Rstylus.m_fLZ - poqSet.m_Rfixed.m_fLZ;
			poq.m_fRX = poqSet.m_Rstylus.m_fA;//Azimuth
			poq.m_fRY = poqSet.m_Rstylus.m_fE;//Elevation
			poq.m_fRZ = poqSet.m_Rstylus.m_fR;//Roll
			poq.m_nMark = true;
			poq.m_bSetPos = true;
			poq.m_bSetOrn = true;
			if (!g_pUsbComPhFstrk->m_pDigitDataxj->addInputRawData2TrackPoints(poq, poqSet)) return 0;
			//forward position for updating;

			pPhFt->nParse += 2;
			if (g_pUsbComPhFstrk->m_pDigitDataxj->m_nTrackPoints >= (MAX_SHAPE_PTS - 1)) {
				g_pUsbComPhFstrk->m_pDigitDataxj->m_nTrackPtFull++;
				g_pUsbComPhFstrk->m_pDigitDataxj->m_nTrackPoints = 0;
				break;
			}
		}
		CDigitData::setNewPo(g_pUsbComPhFstrk->m_pDigitDataxj->m_trackPts[g_pUsbComPhFstrk->m_pDigitDataxj->m_nTrackPoints].m_ptA);
		//pPhFt->m_nDbRead = 0; //signal processed
		if (g_pUsbComPhFstrk->m_nShowDlgDataManager) {
			g_pUsbComPhFstrk->m_pDigitDataxj->showDlgDataManagerTrk();
		}
		//m_fPoNew[0] = m_pDigitDataxj->m_trackPts[m_pDigitDataxj->m_nTrackPoints].m_ptA.m_fLX;
		//m_fPoNew[1] = m_pDigitDataxj->m_trackPts[m_pDigitDataxj->m_nTrackPoints].m_ptA.m_fLY;
		//m_fPoNew[2] = m_pDigitDataxj->m_trackPts[m_pDigitDataxj->m_nTrackPoints].m_ptA.m_fLZ;

		return 1;
		break;
	default:
		TRACE(_T("non-processing digit stage! \n"));
		return 0;
	}


	return 1;
}

int parsePnoBuf2Msg(PhBufFmdx* pPhFt) // PBYTE pBuf, DWORD dwSize, CUsbComPhFastRak* pPhFt) //ParseFrame(PBYTE pBuf, DWORD dwSize, BOOL bToFile/*=FALSE*/)
{
	ASSERT(pPhFt);
	ASSERT(g_pUsbComPhFstrk);
 	PBYTE pBuf = pPhFt->pPhUsbBuf;
	DWORD dwSize = pPhFt->uSizePb;
	if (!pBuf) return false;
	if (dwSize <= 0) return false;

	CString	msg,  tmp;
	INT		nItemCount = pPhFt->pdiMDat.NumItems();
	DWORD	i = 0, r = 0;

	while ((i <  dwSize) && (!g_pUsbComPhFstrk->m_bStopParseAddrecord))
	{
		BYTE ucSensor = pBuf[i + 2];

		// skip rest of header
		i += 8;

		FLOAT x, y, z;
		FLOAT az, el, ro, q4 = 0;
		DWORD fc = 0;
		DWORD ts = 0;
		DWORD digio = 0;
		CHAR  ch1, ch2;

		msg.Format(_T("Dataset %d :\n"), 1 + r);// .Empty();
		tmp.Format(_T("Sensor %d|  "), ucSensor);
		msg += tmp;
		//switch (s) {
		//case 0:
		//	pItmSet->m_Rstylus.m_nRxID = ucSensor;
		//	break;
		//case 1:
		//	pItmSet->m_Rfixed.m_nRxID = ucSensor;
		//	break;
		//}
		BOOL bCRLFinOL = FALSE;

		for (INT j = 0; j < nItemCount; j++)
		{
			switch (pPhFt->pdiMDat.ItemAt(j))
			{
			case PDI_MODATA_TIMESTAMP:
				ts = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("% 10d mSec|  "), ts);
				msg += tmp;//	msg += tmp;

				break;

			case PDI_MODATA_POS:
				x = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				y = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				z = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);
				msg += tmp;//msg += tmp;

				//switch (s) {
				//case 0:
				//	pItmSet->m_Rstylus.m_fLX = x;
				//	pItmSet->m_Rstylus.m_fLY = y;
				//	pItmSet->m_Rstylus.m_fLZ = z;
				//	break;
				//case 1:
				//	pItmSet->m_Rfixed.m_fLX = x;
				//	pItmSet->m_Rfixed.m_fLY = y;
				//	pItmSet->m_Rfixed.m_fLZ = z;
				//	break;
				//}
				break;
			case PDI_MODATA_ORI:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);
				msg += tmp;//msg += tmp;

				//switch (s) {
				//case 0:
				//	pItmSet->m_Rstylus.m_fA = az;
				//	pItmSet->m_Rstylus.m_fE = el;
				//	pItmSet->m_Rstylus.m_fR = ro;
				//	break;
				//case 1:
				//	pItmSet->m_Rfixed.m_fA = az;
				//	pItmSet->m_Rfixed.m_fE = el;
				//	pItmSet->m_Rfixed.m_fR = ro;
				//	break;
				//}
				break;
			case PDI_MODATA_QTRN:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				q4 = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);
				msg += tmp;//msg += tmp;
				break;

			case PDI_MODATA_DIRCOS:
				for (int n = 0; n < 3; n++)
				{
					FLOAT f1, f2, f3;
					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3);
					msg += tmp;//msg += tmp;
				}
				break;


			case PDI_MODATA_FRAMECOUNT:
				fc = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("%05d|  "), fc);
				msg += tmp;//msg += tmp;

				break;
			case PDI_MODATA_DIGIO:
				digio = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("0x%08x|  "), digio);
				msg += tmp;//msg += tmp;
				break;

			case PDI_MODATA_CRLF:

				ch1 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);
				ch2 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);

				tmp.Format(_T("%c%c"), ch1, ch2);
				msg += tmp;//msg += tmp;
				bCRLFinOL = TRUE;
				break;

			default:
				break;
			}
		}

		if (!bCRLFinOL)
			msg += _T("\r\n");//msg += _T("\r\n");

		g_pUsbComPhFstrk->m_sMsg = msg;
		addMsgData2Gui(g_pUsbComPhFstrk);

	}
	//AddMsg(msg);
	g_pUsbComPhFstrk->m_dwFramesDisplayed++;
	return true;// g_pUsbComPhFstrk->m_dwFramesDisplayed;

	//if (s >= 2) {
	//	//read all the position and oreintation;
	//	CLxyzRxyz* poq = new CLxyzRxyz();

	//	poq->m_fLX = pItmSet->m_Rstylus.m_fLX - pItmSet->m_Rfixed.m_fLX;
	//	poq->m_fLY = pItmSet->m_Rstylus.m_fLY - pItmSet->m_Rfixed.m_fLY;
	//	poq->m_fLZ = pItmSet->m_Rstylus.m_fLZ - pItmSet->m_Rfixed.m_fLZ;
	//	poq->m_fRX = pItmSet->m_Rstylus.m_fA;//Azimuth
	//	poq->m_fRY = pItmSet->m_Rstylus.m_fE;//Elevation
	//	poq->m_fRZ = pItmSet->m_Rstylus.m_fR;//Roll
	//	poq->m_nMark = true;
	//	if (m_pDlgParent) {
	//		m_pDlgParent->PostMessageW(WM_TRACK_STYLUSPOX_SEND, (WPARAM)poq, (LPARAM)pItmSet);
	//	}
		// TRACE(_T("ReadSinglePno \r\n"));

	//CPhRxxFloatSet* pItmSet = new CPhRxxFloatSet();
	//if (!pItmSet) {
	//	AfxMessageBox(_T("Initialize dataset memory failed?!"));
	//	return;
	//}

		//m_sMsg = msg;
		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
		//if (bFile)
		//{
		//	file.Write((PVOID)(LPCTSTR)msg, msg.GetLength() * sizeof(TCHAR));
		//} else
		//{
		//	AddMsg(msg);
		//}

}

int  parsePnoBuf2dataset(PhBufFmdx* pPhFt) //PBYTE pBuf, DWORD dwSize, int bOne, CUsbComPhFastRak* pPhFt)
{
	ASSERT(pPhFt);
	ASSERT(g_pUsbComPhFstrk);
	PBYTE pBuf = pPhFt->pPhUsbBuf;	 ASSERT(pBuf);
	DWORD dwSize = pPhFt->uSizePb;	 ASSERT(dwSize > 0);

	if (!pBuf) return false;
	if (dwSize <= 0) return false;

	 
	INT		nItemCount = pPhFt->pdiMDat.NumItems();
	DWORD	i = 0, r = 0;

	while ((i < dwSize) && (!g_pUsbComPhFstrk->m_bStopParseAddrecord))
	{
		BYTE ucSensor = pBuf[i + 2];

		// skip rest of header
		i += 8;

		FLOAT x, y, z;
		FLOAT az, el, ro, q4 = 0;
		DWORD fc = 0;
		DWORD ts = 0;
		DWORD digio = 0;
		CHAR  ch1, ch2;

		//msg.Empty();
		//tmp.Format(_T("Sensor %d|  "), ucSensor);
		//msg += tmp;
 		pPhFt->db[r].m_nRxID = ucSensor;



		BOOL bCRLFinOL = FALSE;

		for (INT j = 0; j < nItemCount; j++)
		{
			switch (pPhFt->pdiMDat.ItemAt(j))
			{
			case PDI_MODATA_TIMESTAMP:
				ts = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				//tmp.Format(_T("% 10d mSec|  "), ts);
				//msg += tmp;

				break;

			case PDI_MODATA_POS:
				x = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				y = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				z = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				//tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
				//msg += tmp;
				////by jing
				pPhFt->db[r].m_fLX = x;
				pPhFt->db[r].m_fLY = y;
				pPhFt->db[r].m_fLZ = z;

				break;
			case PDI_MODATA_ORI:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				//tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
				//msg += tmp;
				//by jing
				pPhFt->db[r].m_fA = az;
				pPhFt->db[r].m_fE = el;
				pPhFt->db[r].m_fR = ro;
				break;
			case PDI_MODATA_QTRN:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				q4 = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				//tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
				//msg += tmp;
				////by jing
				pPhFt->db[r].m_fAz = az;
				pPhFt->db[r].m_fEl = el;
				pPhFt->db[r].m_fRo = ro;
				pPhFt->db[r].m_fQ4 = q4;
				pPhFt->db[r].m_bSetQua = true;

				break;

			case PDI_MODATA_DIRCOS:
				for (int n = 0; n < 3; n++)
				{
					FLOAT f1, f2, f3;
					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

					//tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
					//msg += tmp;

					pPhFt->db[r].m_fDcx[n] = f1;
					pPhFt->db[r].m_fDcy[n] = f2;
					pPhFt->db[r].m_fDcz[n] = f3;

				}
				break;


			case PDI_MODATA_FRAMECOUNT:
				fc = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				//tmp.Format(_T("%05d|  "), fc);
				//msg += tmp;

				break;
			case PDI_MODATA_DIGIO:
				digio = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				//tmp.Format(_T("0x%08x|  "), digio);
				//msg += tmp;
				break;

			case PDI_MODATA_CRLF:

				ch1 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);
				ch2 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);

				//tmp.Format(_T("%c%c"), ch1, ch2);
				//msg += tmp;
				bCRLFinOL = TRUE;
				break;

			default:
				break;
			}
		}

		r++;
		if ((pPhFt->bParseOne) && (r >= PH_SNS_MAX)) {//just read one?
			pPhFt->nParse = r;
 			addRecord(pPhFt);
			r = 0;
			break;
		} else if ((r >= PH_SNS_MAX) && (0 == (r % PH_SNS_MAX))) { //just read oneset?
			pPhFt->nParse = r;
			addRecord(pPhFt);
			r = 0;
		}

		if (!bCRLFinOL)
			TRACE(_T("\r\n"));//	msg += _T("\r\n");

		//sData += msg;
		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
		//TRACE(msg);
	}

	g_pUsbComPhFstrk->m_dwFramesDisplayed++;
	TRACE(_T("Parse Pno buf is done \r\n"));

	return true;
	//if (s >= 2) {
	//	//read all the position and oreintation;
	//	poq.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
	//	poq.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
	//	poq.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
	//	poq.m_fRX = rxxFloatSet.m_Rstylus.m_fA;//Azimuth
	//	poq.m_fRY = rxxFloatSet.m_Rstylus.m_fE;//Elevation
	//	poq.m_fRZ = rxxFloatSet.m_Rstylus.m_fR;//Roll
	//	poq.m_nMark = true;
	//	poq.m_bSetPos = true;
	//	poq.m_bSetOrn = true;
	//	return true;// TRACE(_T("ReadSinglePno \r\n"));
	//}

}

int  parsePnoBuf2datasetMsg(PhBufFmdx* pPhFt) //PBYTE pBuf, DWORD dwSize, int bOne, CUsbComPhFastRak* pPhFt)
{
	ASSERT(pPhFt);
	ASSERT(g_pUsbComPhFstrk);
	PBYTE pBuf = pPhFt->pPhUsbBuf;	  ASSERT(pBuf);
	DWORD dwSize = pPhFt->uSizePb;	  ASSERT(dwSize>0);
	if (!pBuf) return false;
	if (dwSize <= 0) return false;
 
	CString	tmp, msg;
	INT		nItemCount = pPhFt->pdiMDat.NumItems();
	DWORD	i = 0, r = 0;
	while ((i < dwSize)	 && (!g_pUsbComPhFstrk->m_bStopParseAddrecord))
	{
		BYTE ucSensor = pBuf[i + 2];

		// skip rest of header
		i += 8;

		FLOAT x, y, z;
		FLOAT az, el, ro, q4 = 0;
		DWORD fc = 0;
		DWORD ts = 0;
		DWORD digio = 0;
		CHAR  ch1, ch2;

		msg.Format(_T("Dataset %d :\n"), 1 + r);// .Empty();
		tmp.Format(_T("Sensor %d|  "), ucSensor);
		msg += tmp;
		pPhFt->db[r].m_nRxID = ucSensor;
 
		BOOL bCRLFinOL = FALSE;

		for (INT j = 0; j < nItemCount; j++)
		{
			switch (pPhFt->pdiMDat.ItemAt(j))
			{
			case PDI_MODATA_TIMESTAMP:
				ts = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("% 10d mSec|  "), ts);
				msg += tmp;//	msg += tmp;

				break;

			case PDI_MODATA_POS:
				x = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				y = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				z = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
				msg += tmp;//msg += tmp;
				////by jing 
				pPhFt->db[r].m_fLX = x;
				pPhFt->db[r].m_fLY = y;
				pPhFt->db[r].m_fLZ = z;
				pPhFt->db[r].m_bSetPos = true;
				break;
			case PDI_MODATA_ORI:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
				msg += tmp;//msg += tmp;
				//by jing
				pPhFt->db[r].m_fA = az;
				pPhFt->db[r].m_fE = el;
				pPhFt->db[r].m_fR = ro;
				pPhFt->db[r].m_bSetOrn = true;
				break;
			case PDI_MODATA_QTRN:
				az = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				el = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				ro = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);
				q4 = *((PFLOAT)&pBuf[i]);
				i += sizeof(FLOAT);

				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
				msg += tmp;//msg += tmp;
				////by jing
				pPhFt->db[r].m_fAz = az;
				pPhFt->db[r].m_fEl = el;
				pPhFt->db[r].m_fRo = ro;
				pPhFt->db[r].m_fQ4 = q4;
				pPhFt->db[r].m_bSetQua = true;

				break;

			case PDI_MODATA_DIRCOS:
				for (int n = 0; n < 3; n++)
				{
					FLOAT f1, f2, f3;
					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);

					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
					msg += tmp;//msg += tmp;

					pPhFt->db[r].m_fDcx[n] = f1;
					pPhFt->db[r].m_fDcy[n] = f2;
					pPhFt->db[r].m_fDcz[n] = f3;

				}
				pPhFt->db[r].m_bSetDcm = true;
				break;


			case PDI_MODATA_FRAMECOUNT:
				fc = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("%05d|  "), fc);
				msg += tmp;//msg += tmp;

				break;
			case PDI_MODATA_DIGIO:
				digio = *((DWORD*)&pBuf[i]);
				i += sizeof(DWORD);

				tmp.Format(_T("0x%08x|  "), digio);
				msg += tmp;//msg += tmp;
				break;

			case PDI_MODATA_CRLF:

				ch1 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);
				ch2 = *((CHAR*)&pBuf[i]);
				i += sizeof(CHAR);

				tmp.Format(_T("%c%c"), ch1, ch2);
				msg += tmp;//msg += tmp;
				bCRLFinOL = TRUE;
				break;

			default:
				break;
			}
		}

		r++;
		if ((pPhFt->bParseOne) && (r >= PH_SNS_MAX)) {//just read one?
			pPhFt->nParse = r;
			addRecord(pPhFt);
			r = 0;
			break;
		} else if ((r >= PH_SNS_MAX) && (0 == (r % PH_SNS_MAX))) { //just read oneset?
			pPhFt->nParse = r;
			addRecord(pPhFt);
			r = 0;
		}
		if (!bCRLFinOL)
			msg += _T("\r\n");//msg += _T("\r\n");

		addMsgData2Gui(g_pUsbComPhFstrk);
 
		//sData += msg;
		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
		//TRACE(msg);
	}
	//pPhFt->m_nDbRead = r;
	//addRecord();
	//AddMsg(msg);

	g_pUsbComPhFstrk->m_dwFramesDisplayed++;
	TRACE(_T("Parse Pno buf is done \r\n"));

	return true;
	//if (s >= 2) {
	//	//read all the position and oreintation;
	//	m_DB[r].m_ptARaw.m_fLX = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fLX - m_DB[r].m_RxxFloatSet.m_Rfixed.m_fLX;
	//	m_DB[r].m_ptARaw.m_fLY = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fLY - m_DB[r].m_RxxFloatSet.m_Rfixed.m_fLY;
	//	m_DB[r].m_ptARaw.m_fLZ = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fLZ - m_DB[r].m_RxxFloatSet.m_Rfixed.m_fLZ;
	//	m_DB[r].m_ptARaw.m_fRX = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fA;//Azimuth
	//	m_DB[r].m_ptARaw.m_fRY = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fE;//Elevation
	//	m_DB[r].m_ptARaw.m_fRZ = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fR;//Roll
	//	m_DB[r].m_ptARaw.m_nMark = true;
	//	m_DB[r].m_ptARaw.m_bSetPos = true;
	//	m_DB[r].m_ptARaw.m_bSetOrn = true;
	//	return true;// TRACE(_T("ReadSinglePno \r\n"));
	//}
}


UINT parsePnoBuf2Recordx(LPVOID pPE) {
	ASSERT(g_pUsbComPhFstrk);
	ASSERT(g_hParsePnoBuf2Record);

	PhBufFmdx* pPhFt = (PhBufFmdx*)pPE;
	if (!pPhFt) {
		::AfxMessageBox(_T(" PhBufFmdx for parsing and adding to record is NULL!"));
		return false;
	}
	ASSERT(pPhFt->uSizePb > 0);

	if (!ResetEvent(g_hParsePnoBuf2Record)) {  //let later one to wait...
		::AfxMessageBox(_T("Reset parse handle error!"));
		return false;
	}
	switch (g_pUsbComPhFstrk->m_nParsePhbufType) {
	case PARSE_PHBUF2MSGR:
		parsePnoBuf2Msg(pPhFt);// ->pPhUsbBuf, pPhFt->uSizePb, pPhFt);
		break;
	case PARSE_PHBUF2RECORD:
		parsePnoBuf2dataset(pPhFt);// ->p_pPhUsbBuf, pPhFt->m_uSizePb, pPhFt->m_bParseOne, pPhFt);
		break;
	default:
		parsePnoBuf2datasetMsg(pPhFt);// ->p_pPhUsbBuf, pPhFt->m_uSizePb, pPhFt->m_bParseOne, pPhFt);
	}
	pPhFt->uSizePb = 0;
	if (!::SetEvent(g_hParsePnoBuf2Record)) {
		::AfxMessageBox(_T("Set port reading handle error!"));
		return false;
	}
	return true;
}



CUsbComPhFastRak::CUsbComPhFastRak()
: m_bSockExport(FALSE)
, m_nDurationSec(180) //3 minutes
, m_csElapsed(_T("00:00"))
, m_eTrackerType(PI_TRK_UNKNOWN)
, m_bUsePDIsockList(FALSE)
, m_uTime4WaitParse(800)
{
	g_pUsbComPhFstrk = this;

	m_bCnxReady = FALSE;
	m_bCont = FALSE;
	m_csFCount = _T("");
	m_bStyPno = FALSE;
	m_bCapture = FALSE;
	m_nStylus = 1;
	//m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_POLHEMUS_ACQ);
	m_dwStationMap = 0;

	m_nTextSize = 0;
	m_nTextLimit = 0x2000;
	m_dwContFrameCount = 0;
	m_dwFramesDisplayed = 0;
	m_dwOverflowCount = 0;

	m_pdiDev.Trace(TRUE);
	m_pdiDev.SetPnoBuffer(m_pPhUsbBuf, BUFFER_SIZE);

	m_pdiG4.SetPnoBuffer(m_pPhUsbBuf, BUFFER_SIZE);

	m_pdiFT.SetPnoBuffer(m_pPhUsbBuf, BUFFER_SIZE);
	m_pdiFT.EmulateLibertyPno(TRUE);
	m_pdiFT.Trace(TRUE, 9);
	m_pdiFT.Log(TRUE);

	m_pDev = &m_pdiDev;

	m_pdiSer.SetPDISerialPort(1);
	m_pdiSer.SetBaudRate(PI_BR_115200);

	m_pLastBuf = 0;
 	m_sLink = "No connection";
	m_sDevice = "No device";
	m_pDlgParent = NULL;
	m_pEdtOutput = NULL;

	m_nShowDlgDataManager = true;
	m_nParsePhbufType = PARSE_PHBUF2MSGRECORD;
	m_bStopParseAddrecord = false;

}

CUsbComPhFastRak::~CUsbComPhFastRak()
{  
	m_pDlgParent = NULL;
	m_pEdtOutput = NULL;

}

VOID CUsbComPhFastRak::AddMsg(CString& csMsg)
{

	if (!m_pEdtOutput) return;
	if (!m_pEdtOutput->m_hWnd)	return;
	if (!m_pEdtOutput->IsWindowVisible()) return;
	m_nTextSize += csMsg.GetLength();

	INT		nCount = m_pEdtOutput->GetLineCount();
	INT		nLastLineIndex = m_pEdtOutput->LineIndex(nCount - 1);

	if (m_nTextSize >= m_nTextLimit)
	{
		//TRACE("Text Limit exceeded, textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
		// chop it in half by removing the first 50%
		m_pEdtOutput->SetSel(0, m_pEdtOutput->LineIndex(nCount / 2), TRUE);
		m_pEdtOutput->ReplaceSel(_T("\0"));

		nCount = m_pEdtOutput->GetLineCount();
		nLastLineIndex = m_pEdtOutput->LineIndex(nCount - 1);
		m_nTextSize = nLastLineIndex;
		//TRACE("Chopped: textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
	}

	// position cursor to end. 
	if (m_pDlgParent->IsWindowVisible()) { //add by jing
		m_pEdtOutput->SetSel(nLastLineIndex, nLastLineIndex, TRUE);

		m_pEdtOutput->ReplaceSel(csMsg);
		nCount = m_pEdtOutput->GetLineCount();
		nLastLineIndex = m_pEdtOutput->LineIndex(nCount - 1);

		// position cursor at end again, and scroll
		m_pEdtOutput->SetSel(nLastLineIndex, nLastLineIndex);

		m_pEdtOutput->SetModify(FALSE);
	}
	//if (m_pDlgParent) {
	//	m_pDlgParent->PostMessageW(WM_TRACK_UPDATE_INFOCTL);
	//}
}

VOID CUsbComPhFastRak::AddResultMsg(LPCTSTR szCmd)
{
	//AddMsgCb();
	CString msg;

	//// FT TEST
	////msg.Format(_T("%s result: %s\r\n"), szCmd, m_pdiFT.GetLastResultStr() );
	msg.Format(_T("%s result: %s\r\n"), szCmd, m_pDev->GetLastResultStr());
	AddMsg(msg);
	//m_sMsg.Format(_T("%s result: %s\r\n"), szCmd, m_pDev->GetLastResultStr());
}

void CUsbComPhFastRak::addMsgCbGui() //(CString& csMsg)
{
	if (!m_pEdtOutput) return;
	if (!m_pEdtOutput->m_hWnd)	return;
	if (!m_pEdtOutput->IsWindowVisible()) return;
	m_nTextSize += m_sMsg.GetLength();

	INT		nCount = m_pEdtOutput->GetLineCount();
	INT		nLastLineIndex = m_pEdtOutput->LineIndex(nCount - 1);

	if (m_nTextSize >= m_nTextLimit)
	{
		//TRACE("Text Limit exceeded, textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
		// chop it in half by removing the first 50%
		m_pEdtOutput->SetSel(0, m_pEdtOutput->LineIndex(nCount / 2), TRUE);
		m_pEdtOutput->ReplaceSel(_T("\0"));

		nCount = m_pEdtOutput->GetLineCount();
		nLastLineIndex = m_pEdtOutput->LineIndex(nCount - 1);
		m_nTextSize = nLastLineIndex;
		//TRACE("Chopped: textsize=%x, linecount=%d, llindex=%d\n", m_nTextSize,nCount,nLastLineIndex);
	}

	// position cursor to end. 
	if (m_pDlgParent->IsWindowVisible()) { //add by jing
		m_pEdtOutput->SetSel(nLastLineIndex, nLastLineIndex, TRUE);

		m_pEdtOutput->ReplaceSel(_T("guiCB:\n") + m_sMsg);
		nCount = m_pEdtOutput->GetLineCount();
		nLastLineIndex = m_pEdtOutput->LineIndex(nCount - 1);

		// position cursor at end again, and scroll
		m_pEdtOutput->SetSel(nLastLineIndex, nLastLineIndex);

		m_pEdtOutput->SetModify(FALSE);
	}

}


int CUsbComPhFastRak::updateData(int bTrue)
{
	if (m_pDlgParent) {
		return m_pDlgParent->UpdateData(bTrue);
	}
	return 0;
}

int CUsbComPhFastRak::errorMsg(LPTSTR lpszFunction)
{
	// Retrieve the system error message for the last-error code

	LPVOID lpMsgBuf;
	LPVOID lpDisplayBuf;
	DWORD dw = GetLastError();

	FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER |
		FORMAT_MESSAGE_FROM_SYSTEM |
		FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL,
		dw,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&lpMsgBuf,
		0, NULL);

	// Display the error message and exit the process

	lpDisplayBuf = (LPVOID)LocalAlloc(LMEM_ZEROINIT,
		(lstrlen((LPCTSTR)lpMsgBuf) + lstrlen((LPCTSTR)lpszFunction) + 40) * sizeof(TCHAR));
	StringCchPrintf((LPTSTR)lpDisplayBuf,
		LocalSize(lpDisplayBuf) / sizeof(TCHAR),
		TEXT("%s failed with error %d: %s"),
		lpszFunction, dw, lpMsgBuf);
	MessageBox(NULL, (LPCTSTR)lpDisplayBuf, TEXT("Error"), MB_OK);

	LocalFree(lpMsgBuf);
	LocalFree(lpDisplayBuf);	
	
	return 0;
}


int CUsbComPhFastRak::startParsePnoBuf(PBYTE pBuf, DWORD dwSize, int bOne)
{
	if ((!pBuf) || (dwSize <= 0)) {
		TRACE("No data ?!");
		AddResultMsg(_T("Start parsing no buf?! \n"));
		return false;
	}

	//1. to avoid conflict of using data, copy it;
	CopyMemory(g_pbf.pPhUsbBuf, m_pPhUsbBuf, dwSize);
	g_pbf.set4ParseAdd();
	g_pbf.uSizePb = dwSize;
	g_pbf.pdiMDat = m_pdiMDat;
	g_pbf.bParseOne = bOne;

	//2. check if there is ongoing parsing;
	if (!g_hParsePnoBuf2Record) {
		g_hParsePnoBuf2Record = ::CreateEvent(NULL, TRUE, TRUE, _T("PhFstrkParse"));
		if (!g_hParsePnoBuf2Record) {
			::AfxMessageBox(_T("Initialize Polhemus parse handle error!"));
			return false;
		}
	} else {
		//stop reading ;
		DWORD dr = ::WaitForSingleObject(g_hParsePnoBuf2Record, m_uTime4WaitParse);
		switch (dr) {
		case WAIT_OBJECT_0:
			break;//ok;
		default://WAIT_TIMEOUT,WAIT_ABANDONED
			::AfxMessageBox(_T("Busy with Parsing, ignore new one..."));
			return false;
		}
	}

	::AfxBeginThread(parsePnoBuf2Recordx, &g_pbf, THREAD_PRIORITY_NORMAL);// THREAD_PRIORITY_HIGHEST);

	return true;
}
