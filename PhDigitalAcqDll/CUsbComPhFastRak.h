#pragma once
#include "..\CommonDIDllxj\LxyzRxyz.h"
#include "..\CommonDIDllxj\CLxyzRxyzSets.h"
#include "..\CommonDIDllxj\PhRxxFloatSet.h"
#include "..\PhDigitalDataDll\DigitDataxj.h"
#include "PADK140/Inc/PDI.h"

#include "CPhAcqDefines.h"

#define PH_USBCOM_TIMEID_EVENT 180 //maximum 300 seconds;
//Polhemus fastrak read style;

#define PHFSTRK_NOT4READ     -1
#define PHFSTRK_CLICK_READ	 0
#define PHFSTRK_STYLUS_SEND  1
#define PHFSTRK_CONTINU_SEND 2
#define PHFSTRK_CAPTIME_SEND 3

#define MAX_DIGITBUF 1000
#define PH_SNS_MAX 2

#define PARSE_PHBUF2MSGRECORD 0
#define PARSE_PHBUF2MSGR	 1
#define PARSE_PHBUF2RECORD	 2

typedef struct PhBufFmdx {
	BYTE	pPhUsbBuf[BUFFER_SIZE];//buff for data processing	 and add to record;
	DWORD	uSizePb;
	CPDImdat pdiMDat;
	int bParseOne;

	CPhRxFloatSet db[PH_SNS_MAX];
	int nParse = 0;
	int nAd2Rcd = 0;
	void set4ParseAdd() {
		for (int i = 0; i < PH_SNS_MAX; i++) {
			db[i].zeroPt();
		}
		nParse = 0;
		nAd2Rcd = 0;
 	}
} PhBufFmdx;

class AFX_EXT_CLASS CUsbComPhFastRak
{
public:
	CUsbComPhFastRak();
	virtual ~CUsbComPhFastRak();
public:
	LPCTSTR g_szTTypeUsb[PI_TRK_MAX + 1] = {
   _T("PI_TRK_LIBERTY")
   , _T("PI_TRK_PATRIOT")
   , _T("PI_TRK_LATUS")
   , _T("PI_TRK_MINUTEMAN")
   , _T("PI_TRK_PALATUS")
   , _T("PI_TRK_SCOUT")
   , _T("PI_TRK_G4")
   , _T("PI_TRK_FASTRAK")
   , _T("PI_TRK_FT3")

   , _T("PI_TRK_UNKNOWN")

	};


	//typedef struct PHFSTRK_DATA_BUF {
	//	CPhRxFloatSet phRx;// [MAX_DIGITBUF] ;keep the raw for recalculation;
 //		bool bNew;
	//}PHFSTRK_DATA_BUF;

public:
	BOOL	m_bCnxReady;
	BOOL	m_bStyPno;
	BOOL	m_bCont;
	BOOL	m_bCapture;
	BOOL m_bSockExport;
	BOOL m_bUsePDIsockList;

	int		m_nStylus;
	CPDIdev* m_pDev;
	CPDIdev			m_pdiDev;
	CPDIg4			m_pdiG4;
	CPDIfastrak		m_pdiFT;
	CPDImdat		m_pdiMDat;
	CPDImdat		m_pdiMDat_forSock;
	CPDIser			m_pdiSer;
	DWORD			m_dwFrameSize;
	ePiTrackerType	m_eTrackerType;	  //Polhemus Fastrak, G4....

	DWORD m_dwContSize;
	DWORD m_dwStationMap;
	CString	m_csFCount;
	DWORD m_dwContFrameCount;
	DWORD m_dwOverflowCount;
	DWORD m_dwFramesDisplayed;
	CString m_sMsg;

	CString m_csElapsed;
	int m_nDurationSec;	//seconds;
	UINT_PTR m_uIDTimer;
	CTime m_timeStart;
	CTime m_timeStop;

	CFont m_font;
	HICON m_hIcon;

	INT m_nTextSize;
	INT m_nTextLimit;

	//added by jing
	BYTE  m_pPhUsbBuf[BUFFER_SIZE];//buff for read from port //BYTE	g_pPhUsbBuf[0x0800];  // 2K worth of data.  == 73 frames of XYZAER
	PBYTE m_pFirstUsbCapFrm = 0;
	DWORD m_uFirstUsbCapFrmSize = 0;

	 int m_nParsePhbufType;
	//BYTE	p_pPhUsbBuf[BUFFER_SIZE];//buff for data processing	 and add to record;
	//DWORD	m_uSizePb=0;
	//int m_bParseOne=true;

	WORD m_uTime4WaitParse;
	BOOL m_bStopParseAddrecord;

	//CPhRxFloatSet m_DB[MAX_DIGITBUF];
	//int m_nDbRead=0;
	//int m_nDbPrcs=0;

	CDigitDataxj* m_pDigitDataxj;		//pohemus

	PBYTE	m_pLastBuf;
	CString m_sDevice;	 	//CString m_sDlgPhBscTitle;
 	CString m_sLink;

	CDialog* m_pDlgParent;
	CEdit*	m_pEdtOutput;
	CString* m_pStnOutPut;
	int m_nShowDlgDataManager;
protected:
	VOID AddMsg(CString&);
	VOID AddResultMsg(LPCTSTR);
 	int errorMsg(LPTSTR lpszFunction);
	int updateData(int bTrue);

	int startParsePnoBuf(PBYTE pBuf, DWORD dwSize, int bOne);

public:
 	void addMsgCbGui();

};
//private:
	//int addRecord();
	//int parsePnoBuf2Msg(PBYTE pBuf, DWORD dwSize);
	//int parsePnoBuf2dataset(PBYTE pBuf, DWORD dwSize, int bOne);
	//int parsePnoBuf2datasetMsg(PBYTE pBuf, DWORD dwSize,  int bOne);

	//friend UINT parsePnoBuf2Recordx(LPVOID pPE);

//BOOL m_bSec;


//
//int CUsbComPhFastRak::parsePnoBuf2Msg(PBYTE pBuf, DWORD dwSize) //ParseFrame(PBYTE pBuf, DWORD dwSize, BOOL bToFile/*=FALSE*/)
//{
//	//CString	msg;
// 	CString tmp;
//	INT		nItemCount = m_pdiMDat.NumItems();
//	DWORD	i = 0;// s = 0;
//
//	//CPhRxxFloatSet* pItmSet = new CPhRxxFloatSet();
//	//if (!pItmSet) {
//	//	AfxMessageBox(_T("Initialize dataset memory failed?!"));
//	//	return;
//	//}
//
//	while (i < dwSize)
//	{
//		BYTE ucSensor = pBuf[i + 2];
//
//		// skip rest of header
//		i += 8;
//
//		FLOAT x, y, z;
//		FLOAT az, el, ro, q4 = 0;
//		DWORD fc = 0;
//		DWORD ts = 0;
//		DWORD digio = 0;
//		CHAR  ch1, ch2;
//
//		//msg.Empty();
//		tmp.Format(_T("Sensor %d|  "), ucSensor);
//		m_sMsg += tmp;
//		//switch (s) {
//		//case 0:
//		//	pItmSet->m_Rstylus.m_nRxID = ucSensor;
//		//	break;
//		//case 1:
//		//	pItmSet->m_Rfixed.m_nRxID = ucSensor;
//		//	break;
//		//}
//		BOOL bCRLFinOL = FALSE;
//
//		for (INT j = 0; j < nItemCount; j++)
//		{
//			switch (m_pdiMDat.ItemAt(j))
//			{
//			case PDI_MODATA_TIMESTAMP:
//				ts = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				tmp.Format(_T("% 10d mSec|  "), ts);
//				m_sMsg += tmp;//	msg += tmp;
//
//				break;
//
//			case PDI_MODATA_POS:
//				x = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				y = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				z = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);
//				m_sMsg += tmp;//msg += tmp;
//
//				//switch (s) {
//				//case 0:
//				//	pItmSet->m_Rstylus.m_fLX = x;
//				//	pItmSet->m_Rstylus.m_fLY = y;
//				//	pItmSet->m_Rstylus.m_fLZ = z;
//				//	break;
//				//case 1:
//				//	pItmSet->m_Rfixed.m_fLX = x;
//				//	pItmSet->m_Rfixed.m_fLY = y;
//				//	pItmSet->m_Rfixed.m_fLZ = z;
//				//	break;
//				//}
//				break;
//			case PDI_MODATA_ORI:
//				az = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				el = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				ro = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);
//				m_sMsg += tmp;//msg += tmp;
//
//				//switch (s) {
//				//case 0:
//				//	pItmSet->m_Rstylus.m_fA = az;
//				//	pItmSet->m_Rstylus.m_fE = el;
//				//	pItmSet->m_Rstylus.m_fR = ro;
//				//	break;
//				//case 1:
//				//	pItmSet->m_Rfixed.m_fA = az;
//				//	pItmSet->m_Rfixed.m_fE = el;
//				//	pItmSet->m_Rfixed.m_fR = ro;
//				//	break;
//				//}
//				break;
//			case PDI_MODATA_QTRN:
//				az = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				el = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				ro = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				q4 = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);
//				m_sMsg += tmp;//msg += tmp;
//				break;
//
//			case PDI_MODATA_DIRCOS:
//				for (int n = 0; n < 3; n++)
//				{
//					FLOAT f1, f2, f3;
//					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//
//					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3);
//					m_sMsg += tmp;//msg += tmp;
//				}
//				break;
//
//
//			case PDI_MODATA_FRAMECOUNT:
//				fc = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				tmp.Format(_T("%05d|  "), fc);
//				m_sMsg += tmp;//msg += tmp;
//
//				break;
//			case PDI_MODATA_DIGIO:
//				digio = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				tmp.Format(_T("0x%08x|  "), digio);
//				m_sMsg += tmp;//msg += tmp;
//				break;
//
//			case PDI_MODATA_CRLF:
//
//				ch1 = *((CHAR*)&pBuf[i]);
//				i += sizeof(CHAR);
//				ch2 = *((CHAR*)&pBuf[i]);
//				i += sizeof(CHAR);
//
//				tmp.Format(_T("%c%c"), ch1, ch2);
//				m_sMsg += tmp;//msg += tmp;
//				bCRLFinOL = TRUE;
//				break;
//
//			default:
//				break;
//			}
//		}
//
//		if (!bCRLFinOL)
//			m_sMsg += _T("\r\n");//msg += _T("\r\n");
//		if (m_pDlgParent) {
//			m_pDlgParent->PostMessageW(WM_TRACK_UPDATE_INFOCTL);
//		 }
//		//m_sMsg = msg;
//		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
//		//if (bFile)
//		//{
//		//	file.Write((PVOID)(LPCTSTR)msg, msg.GetLength() * sizeof(TCHAR));
//		//} else
//		//{
//		//	AddMsg(msg);
//		//}
//	}
//	//AddMsg(msg);
//	m_dwFramesDisplayed++;
//	return m_dwFramesDisplayed;
//
//	//if (s >= 2) {
//	//	//read all the position and oreintation;
//	//	CLxyzRxyz* poq = new CLxyzRxyz();
//
//	//	poq->m_fLX = pItmSet->m_Rstylus.m_fLX - pItmSet->m_Rfixed.m_fLX;
//	//	poq->m_fLY = pItmSet->m_Rstylus.m_fLY - pItmSet->m_Rfixed.m_fLY;
//	//	poq->m_fLZ = pItmSet->m_Rstylus.m_fLZ - pItmSet->m_Rfixed.m_fLZ;
//	//	poq->m_fRX = pItmSet->m_Rstylus.m_fA;//Azimuth
//	//	poq->m_fRY = pItmSet->m_Rstylus.m_fE;//Elevation
//	//	poq->m_fRZ = pItmSet->m_Rstylus.m_fR;//Roll
//	//	poq->m_nMark = true;
//	//	if (m_pDlgParent) {
//	//		m_pDlgParent->PostMessageW(WM_TRACK_STYLUSPOX_SEND, (WPARAM)poq, (LPARAM)pItmSet);
//	//	}
//		// TRACE(_T("ReadSinglePno \r\n"));
//}

  //
//int CUsbComPhFastRak::parsePnoBuf2dataset(PBYTE pBuf, DWORD dwSize, int bOne)
//{
//	if (!pBuf) return false;
//	if (dwSize <= 0) return false;
//
//	ASSERT(pBuf);
//	ASSERT(dwSize > 0);
//
//	m_nDbRead = 0;
//	INT		nItemCount = m_pdiMDat.NumItems();
//	DWORD	i = 0, r = 0;
//	while (i < dwSize)
//	{
//		BYTE ucSensor = pBuf[i + 2];
//
//		// skip rest of header
//		i += 8;
//
//		FLOAT x, y, z;
//		FLOAT az, el, ro, q4 = 0;
//		DWORD fc = 0;
//		DWORD ts = 0;
//		DWORD digio = 0;
//		CHAR  ch1, ch2;
//
//		//msg.Empty();
//		//tmp.Format(_T("Sensor %d|  "), ucSensor);
//		//msg += tmp;
//		m_DB[r].m_nRxID = ucSensor;
//
//
//
//		BOOL bCRLFinOL = FALSE;
//
//		for (INT j = 0; j < nItemCount; j++)
//		{
//			switch (m_pdiMDat.ItemAt(j))
//			{
//			case PDI_MODATA_TIMESTAMP:
//				ts = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				//tmp.Format(_T("% 10d mSec|  "), ts);
//				//msg += tmp;
//
//				break;
//
//			case PDI_MODATA_POS:
//				x = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				y = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				z = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				//tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
//				//msg += tmp;
//				////by jing
//				m_DB[r].m_fLX = x;
//				m_DB[r].m_fLY = y;
//				m_DB[r].m_fLZ = z;
//
//				break;
//			case PDI_MODATA_ORI:
//				az = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				el = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				ro = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				//tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
//				//msg += tmp;
//				//by jing
//				m_DB[r].m_fA = az;
//				m_DB[r].m_fE = el;
//				m_DB[r].m_fR = ro;
//				break;
//			case PDI_MODATA_QTRN:
//				az = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				el = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				ro = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				q4 = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				//tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
//				//msg += tmp;
//				////by jing
//				m_DB[r].m_fAz = az;
//				m_DB[r].m_fEl = el;
//				m_DB[r].m_fRo = ro;
//				m_DB[r].m_fQ4 = q4;
//				m_DB[r].m_bSetQua = true;
//
//				break;
//
//			case PDI_MODATA_DIRCOS:
//				for (int n = 0; n < 3; n++)
//				{
//					FLOAT f1, f2, f3;
//					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//
//					//tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
//					//msg += tmp;
//
//					m_DB[r].m_fDcx[n] = f1;
//					m_DB[r].m_fDcy[n] = f2;
//					m_DB[r].m_fDcz[n] = f3;
//
//				}
//				break;
//
//
//			case PDI_MODATA_FRAMECOUNT:
//				fc = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				//tmp.Format(_T("%05d|  "), fc);
//				//msg += tmp;
//
//				break;
//			case PDI_MODATA_DIGIO:
//				digio = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				//tmp.Format(_T("0x%08x|  "), digio);
//				//msg += tmp;
//				break;
//
//			case PDI_MODATA_CRLF:
//
//				ch1 = *((CHAR*)&pBuf[i]);
//				i += sizeof(CHAR);
//				ch2 = *((CHAR*)&pBuf[i]);
//				i += sizeof(CHAR);
//
//				//tmp.Format(_T("%c%c"), ch1, ch2);
//				//msg += tmp;
//				bCRLFinOL = TRUE;
//				break;
//
//			default:
//				break;
//			}
//		}
//
//		if (!bCRLFinOL)
//			TRACE(_T("\r\n"));//	msg += _T("\r\n");
// 		r++;
//
//		if ((bOne) && (r >= PH_SNS_MAX)) {//just read one?
//			m_nDbRead = r;
//			addRecord();
//			break;
//		} else if ((r == PH_SNS_MAX) || (0 == (r % PH_SNS_MAX))) { //just read oneset?
//			m_nDbRead = r;
//			addRecord();
//			r = 0;
//		}
//
//		//sData += msg;
//		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
//		//TRACE(msg);
//	}
//
//	m_dwFramesDisplayed++;
//	TRACE(_T("Parse Pno buf is done \r\n"));
//
//	return true;
//	//if (s >= 2) {
//	//	//read all the position and oreintation;
//	//	poq.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
//	//	poq.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
//	//	poq.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
//	//	poq.m_fRX = rxxFloatSet.m_Rstylus.m_fA;//Azimuth
//	//	poq.m_fRY = rxxFloatSet.m_Rstylus.m_fE;//Elevation
//	//	poq.m_fRZ = rxxFloatSet.m_Rstylus.m_fR;//Roll
//	//	poq.m_nMark = true;
//	//	poq.m_bSetPos = true;
//	//	poq.m_bSetOrn = true;
//	//	return true;// TRACE(_T("ReadSinglePno \r\n"));
//	//}
//
//}
//
//int CUsbComPhFastRak::parsePnoBuf2datasetMsg(PBYTE pBuf, DWORD dwSize, int bOne)
//{
//	if (!pBuf) return false;
//	if (dwSize <= 0) return false;
//
//	ASSERT(pBuf);
//	ASSERT(dwSize > 0);
//	m_nDbRead = 0;//signal
//
//	CString	msg, tmp;
// 	INT		nItemCount = m_pdiMDat.NumItems();
//	DWORD	i = 0,  r=0;
//	while (i < dwSize)
//	{
//		BYTE ucSensor = pBuf[i + 2];
//
//		// skip rest of header
//		i += 8;
//
//		FLOAT x, y, z;
//		FLOAT az, el, ro, q4 = 0;
//		DWORD fc = 0;
//		DWORD ts = 0;
//		DWORD digio = 0;
//		CHAR  ch1, ch2;
//
//		//msg.Empty();
//		tmp.Format(_T("Sensor %d|  "), ucSensor);
//		msg += tmp;
//		m_DB[r].m_nRxID = ucSensor;
// 
//
//
//		BOOL bCRLFinOL = FALSE;
//
//		for (INT j = 0; j < nItemCount; j++)
//		{
//			switch (m_pdiMDat.ItemAt(j))
//			{
//			case PDI_MODATA_TIMESTAMP:
//				ts = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				tmp.Format(_T("% 10d mSec|  "), ts);
//				msg += tmp;
//
//				break;
//
//			case PDI_MODATA_POS:
//				x = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				y = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				z = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), x, y, z);	//x, y, z Cartesion pos coords
//				msg += tmp;
//				////by jing 
//				m_DB[r].m_fLX = x;
//				m_DB[r].m_fLY = y;
//				m_DB[r].m_fLZ = z;
//				m_DB[r].m_bSetPos = true;
// 				break;
//			case PDI_MODATA_ORI:
//				az = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				el = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				ro = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				tmp.Format(_T("% 8.3f % 8.3f % 8.3f|  "), az, el, ro);	 //az, el, ro Euler ori angles
//				msg += tmp;
//				//by jing
//					m_DB[r].m_fA = az;
//					m_DB[r].m_fE = el;
//					m_DB[r].m_fR = ro;
//					m_DB[r].m_bSetOrn = true;
//				break;
//			case PDI_MODATA_QTRN:
//				az = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				el = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				ro = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//				q4 = *((PFLOAT)&pBuf[i]);
//				i += sizeof(FLOAT);
//
//				tmp.Format(_T("% 8.4f % 8.4f % 8.4f % 8.4f|  "), az, el, ro, q4);	//Orientation Quaternion
//				msg += tmp;
//				////by jing
//				m_DB[r].m_fAz = az;
//				m_DB[r].m_fEl = el;
//				m_DB[r].m_fRo = ro;
//				m_DB[r].m_fQ4 = q4;
//				m_DB[r].m_bSetQua = true;
//
//				break;
//
//			case PDI_MODATA_DIRCOS:
//				for (int n = 0; n < 3; n++)
//				{
//					FLOAT f1, f2, f3;
//					f1 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//					f2 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//					f3 = *((PFLOAT)&pBuf[i]); i += sizeof(FLOAT);
//
//					tmp.Format(_T("|% 7.3f % 7.3f % 7.3f |"), f1, f2, f3); //Direction Cosine Matrix
//					msg += tmp;
//
//					m_DB[r].m_fDcx[n] = f1;
//					m_DB[r].m_fDcy[n] = f2;
//					m_DB[r].m_fDcz[n] = f3;
//
//				}
//				m_DB[r].m_bSetDcm = true;
//				break;
//
//
//			case PDI_MODATA_FRAMECOUNT:
//				fc = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				tmp.Format(_T("%05d|  "), fc);
//				msg += tmp;
//
//				break;
//			case PDI_MODATA_DIGIO:
//				digio = *((DWORD*)&pBuf[i]);
//				i += sizeof(DWORD);
//
//				tmp.Format(_T("0x%08x|  "), digio);
//				msg += tmp;
//				break;
//
//			case PDI_MODATA_CRLF:
//
//				ch1 = *((CHAR*)&pBuf[i]);
//				i += sizeof(CHAR);
//				ch2 = *((CHAR*)&pBuf[i]);
//				i += sizeof(CHAR);
//
//				tmp.Format(_T("%c%c"), ch1, ch2);
//				msg += tmp;
//				bCRLFinOL = TRUE;
//				break;
//
//			default:
//				break;
//			}
//		}
//
//		r++;
//		if (!bCRLFinOL)
//			msg += _T("\r\n");
//
//		//sData += msg;
//		//msg.Format( _T("Sensor %d: %d 0x%x % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f % 10.3f\r\n"), ucSensor, fc, digio, x, y, z, az, el, ro, q4 );
//		//TRACE(msg);
//	}
//	m_nDbRead = r;
//	addRecord();
//	AddMsg(msg);
//
//	m_dwFramesDisplayed++;
//	TRACE(_T("Parse Pno buf is done \r\n"));
//
//	return true;
// 	//if (s >= 2) {
//	//	//read all the position and oreintation;
//	//	m_DB[r].m_ptARaw.m_fLX = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fLX - m_DB[r].m_RxxFloatSet.m_Rfixed.m_fLX;
//	//	m_DB[r].m_ptARaw.m_fLY = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fLY - m_DB[r].m_RxxFloatSet.m_Rfixed.m_fLY;
//	//	m_DB[r].m_ptARaw.m_fLZ = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fLZ - m_DB[r].m_RxxFloatSet.m_Rfixed.m_fLZ;
//	//	m_DB[r].m_ptARaw.m_fRX = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fA;//Azimuth
//	//	m_DB[r].m_ptARaw.m_fRY = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fE;//Elevation
//	//	m_DB[r].m_ptARaw.m_fRZ = m_DB[r].m_RxxFloatSet.m_Rstylus.m_fR;//Roll
//	//	m_DB[r].m_ptARaw.m_nMark = true;
//	//	m_DB[r].m_ptARaw.m_bSetPos = true;
//	//	m_DB[r].m_ptARaw.m_bSetOrn = true;
//	//	return true;// TRACE(_T("ReadSinglePno \r\n"));
//	//}
//}


