// SerialPortxj5Read1OL1Ph.cpp: implementation of the CSerialPortxj7ReadOLPolhemus class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SerialPortxj5Read1OL1Ph.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSerialPortxj7ReadOLPolhemus::CSerialPortxj7ReadOLPolhemus()
{

}

CSerialPortxj7ReadOLPolhemus::~CSerialPortxj7ReadOLPolhemus()
{

}
int CSerialPortxj7ReadOLPolhemus::readSPolRx48(CString &strDataSet, DWORD &dwReaded)
{
	if((this->m_bIsReading) || (this->m_hCom == INVALID_HANDLE_VALUE) ) return false; 
	//now is reading, do not make new, or serial port has closed, return;

	//if(!this->initReadOLEvt()) return false; //move to wait event;


	TCHAR *pDataSet = (TCHAR *)strDataSet.GetBuffer(48);
	m_dwReadSizeTotal = 48; //set 0 indicate begin;

	this->m_bIsReading = true; //make sure now it is not reading;
	BOOL bRS = ::ReadFile(m_hCom, pDataSet,m_dwReadSizeTotal, &dwReaded, &this->m_OLRead);//

	if(!bRS){
		DWORD dwErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwErr){
			TRACE(_T("readSPolRx48 err:%d\n"), ::GetLastError());
			dwReaded = 0;
			this->m_bIsReading = false;
			if(!this->clearReadErr()) return false;
 			this->purgeComRead();
		}else{
			if(!this->waitReadOLTimedR(16,dwReaded)) return false;
		}
	 }

	if(!::CloseHandle(this->m_OLRead.hEvent)){
		TRACE(_T("Close overlapped reading handle err:%d \n"), ::GetLastError());
		return false;
	}
	
	return true;

}

int CSerialPortxj7ReadOLPolhemus::setTimeOutForPHt(DWORD dwRIT)
{
	//	if(!getComTimeOut()) return false;
	//Pohemus mechanic period: 2 receiver: 60 Hz;
	this->m_comTimeOuts.ReadIntervalTimeout = 1000/60/2;//100;
	this->m_comTimeOuts.ReadTotalTimeoutConstant = 0;//1000/60/2;//read data time;;
	this->m_comTimeOuts.ReadTotalTimeoutMultiplier = 0;

	return true;
}

int CSerialPortxj7ReadOLPolhemus::initReadOLPh()
{
	//this->openComORW(_T("COM2"));
	this->openComDefORW();//(_T("COM2"));
	this->setSPBuff();
	this->setDCB();
	this->setSPEvtMask();
	this->setTimeOutForPHt(16);

//	this->setTimeOutForPHt

	return true;
}
//this is the default read function;
int CSerialPortxj7ReadOLPolhemus::readSP_PhLoop()
{
	while(this->m_hCom != INVALID_HANDLE_VALUE){
		if(this->waitComCharOL()){
			//this->readSPolRx48();
		}
		else{
			this->closeComRead();
			break;
		}
	}
		return true;

}


int CSerialPortxj7ReadOLPolhemus::readSerialPortA(TCHAR *pReadBuff, DWORD &dwReaded)
{
	if((this->m_bIsReading) || (this->m_hCom == INVALID_HANDLE_VALUE)) return false; 
	//now is reading, do not make new, or serial port has closed, return;

	//if(!this->initReadOLEvt()) return false; //move to wait event;

	this->getReadInQueSize();

	this->m_bIsReading = true; //make sure now it is not reading;
	BOOL bRS = ::ReadFile(m_hCom, pReadBuff,m_dwReadSizeTotal, &dwReaded, &this->m_OLRead);//

	if(!bRS){
		DWORD dwErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwErr){
			TRACE(_T("readSerialPortA err:%d\n"), ::GetLastError());
			dwReaded = 0;
			this->m_bIsReading = false;
			if(!this->clearReadErr()) return false;
 			this->purgeComRead();
		}else{
			if(!this->waitReadOLTimedR(16,dwReaded)) return false;
		}
	 }

	if(!::CloseHandle(this->m_OLRead.hEvent)){
		TRACE(_T("Close overlapped reading handle err:%d \n"), ::GetLastError());
		return false;
	}
	
	return true;
}

int CSerialPortxj7ReadOLPolhemus::initReadOLB()
{
	this->setDCB();
	this->setSPBuff();
	this->setSPEvtMask();
	this->setSPComTimeOuts();//>setTimeOuts2ReceivedChars();
	this->purgeComRead();
	return true;

}

int CSerialPortxj7ReadOLPolhemus::initializePolhemus()
{
	this->m_dwReadBuff = 1024;
	this->m_dwWriteBuff = 128;
	this->m_comTimeOuts.ReadIntervalTimeout = 16;
	this->m_comTimeOuts.ReadTotalTimeoutConstant = 100;
	this->m_comTimeOuts.ReadTotalTimeoutMultiplier = 160;
	this->m_comTimeOuts.WriteTotalTimeoutConstant = 0;
	this->m_comTimeOuts.WriteTotalTimeoutMultiplier = 0;

	//set up the serial port according to current default set;
	if(!this->isSerialPortOpening()){
		return false;
	}
	if(!this->setSPBuff(1024,128)){
		return false;
	}
	if(!this->setSPComTimeOuts(NULL)){
		return false;
	}
	if(!this->setSPEvtMask(EV_RXCHAR)){
		return false;
	}
	return true;

}

int CSerialPortxj7ReadOLPolhemus::readPolhemusData2Rx(CString &strDataSet, DWORD &dwReaded, DWORD dwToRead)
{
	if((this->m_bIsReading) || (this->m_hCom == INVALID_HANDLE_VALUE) ) return false; 
	//now is reading, do not make new, or serial port has closed, return;
	ASSERT(this->m_OLRead.hEvent);
	::ResetEvent(this->m_OLRead.hEvent);
	/*
	if(!this->m_OLRead.hEvent){
		if(!this->initReadOLEvt(false)) return false; //move to wait event;
	}else{
		::ResetEvent(this->m_OLRead.hEvent);
	}
	*/
	this->m_dwReadSizeTotal = dwToRead; //set 0 indicate begin;
	TCHAR *pDataSet = (TCHAR *)strDataSet.GetBuffer(m_dwReadSizeTotal);

	this->m_bIsReading = true; //make sure now it is not reading;
	if(!::ReadFile(m_hCom, pDataSet,m_dwReadSizeTotal, &dwReaded, &this->m_OLRead)){
		DWORD dwErr = ::GetLastError();
		if(ERROR_IO_PENDING != dwErr){
			TRACE(_T("readPolhemusData2Rx err:%d\n"), ::GetLastError());
			dwReaded = 0;
			if(!this->clearReadErr()){//;// return false;
				if(!this->purgeComRead()){//;
					goto ErrorReturn;
				}
			}
		}else{
			if(!this->waitReadOLTimedR(m_dwReadWaitOLTime,dwReaded)){
				TRACE(_T("Wait data error"));//return false;
				dwReaded = 0;
			}
		}
	}
	/*
	if(!::CloseHandle(this->m_OLRead.hEvent)){
		TRACE(_T("Close overlapped reading handle err:%d \n"), ::GetLastError());
	}
	*/
	strDataSet.ReleaseBuffer(dwReaded);
	//TRACE(_T("read:\n %s \n"), strDataSet);
	this->m_bIsReading = false;
	::SetEvent(this->m_OLRead.hEvent);

	return dwReaded;

ErrorReturn:
	strDataSet.ReleaseBuffer(dwReaded);
	//TRACE(_T("read:\n %s \n"), strDataSet);
	this->m_bIsReading = false;
	::SetEvent(this->m_OLRead.hEvent);

	return -1;


}


int CSerialPortxj7ReadOLPolhemus::_b01interpretPolhemusData(CString& strRX, CLxyzRxyz& fData, CPhRxxFloatSet& rxxFloatSet)
{
	if ((-1 != strRX.Find(_T("D"))) ||
		(-1 != strRX.Find(_T("E"))) ||
		(-1 != strRX.Find(_T("F")))) {
		//TRACE(_T("Polhemus raw data is wrong, please reset the system");
		//return false;
	}
	//first one;
	if (0 != strRX.Find(_T("01"))) {
		//TRACE(_T("Add polhemus raw string error: no 0:");
		//TRACE(_T("%s \n"), strRX);
		return false;
	}
	//second one;
	int nl = strRX.Find(_T("\n"));//find the first new line for second sensors;
	//	int nll = strRX.Find(_T("\\n");

	int n2 = strRX.Find(_T("02"), nl);
	if ((nl + 1) != n2) {
		//TRACE(_T("Add polhemus raw string error: no 02: ");
		//TRACE(_T("%s \n"), strRX);
		return false;
	}
	//scan stylus and fixed receiver raw data;
	//CPhRxxFloatSet rxxFloatSet;
	//int n = swscanf(strRX, "%d %6f %6f %6f %6f %6f %6f \n%d %6f %6f %6f %6f %6f %6f"),
	int n = swscanf(strRX, _T("%d %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),
		&rxxFloatSet.m_Rstylus.m_nRxID,//stylus receiver;01
		&rxxFloatSet.m_Rstylus.m_fLX,
		&rxxFloatSet.m_Rstylus.m_fLY,
		&rxxFloatSet.m_Rstylus.m_fLZ,
		&rxxFloatSet.m_Rstylus.m_fA,
		&rxxFloatSet.m_Rstylus.m_fE,
		&rxxFloatSet.m_Rstylus.m_fR,
		&rxxFloatSet.m_Rfixed.m_nRxID,//fixed receiver; 02
		&rxxFloatSet.m_Rfixed.m_fLX,
		&rxxFloatSet.m_Rfixed.m_fLY,
		&rxxFloatSet.m_Rfixed.m_fLZ,
		&rxxFloatSet.m_Rfixed.m_fA,
		&rxxFloatSet.m_Rfixed.m_fE,
		&rxxFloatSet.m_Rfixed.m_fR);

	//try error read;
	if ((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)) {
		//try error read first F;
		n = swscanf(strRX, _T("%dF %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),
			&rxxFloatSet.m_Rstylus.m_nRxID,//stylus receiver;01
			&rxxFloatSet.m_Rstylus.m_fLX,
			&rxxFloatSet.m_Rstylus.m_fLY,
			&rxxFloatSet.m_Rstylus.m_fLZ,
			&rxxFloatSet.m_Rstylus.m_fA,
			&rxxFloatSet.m_Rstylus.m_fE,
			&rxxFloatSet.m_Rstylus.m_fR,
			&rxxFloatSet.m_Rfixed.m_nRxID,//fixed receiver; 02
			&rxxFloatSet.m_Rfixed.m_fLX,
			&rxxFloatSet.m_Rfixed.m_fLY,
			&rxxFloatSet.m_Rfixed.m_fLZ,
			&rxxFloatSet.m_Rfixed.m_fA,
			&rxxFloatSet.m_Rfixed.m_fE,
			&rxxFloatSet.m_Rfixed.m_fR);
		if ((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)) {
			//try error read second f;
			n = swscanf(strRX, _T("%d %f %f %f %f %f %f \n %dF %f %f %f %f %f %f"),
				&rxxFloatSet.m_Rstylus.m_nRxID,//stylus receiver;01
				&rxxFloatSet.m_Rstylus.m_fLX,
				&rxxFloatSet.m_Rstylus.m_fLY,
				&rxxFloatSet.m_Rstylus.m_fLZ,
				&rxxFloatSet.m_Rstylus.m_fA,
				&rxxFloatSet.m_Rstylus.m_fE,
				&rxxFloatSet.m_Rstylus.m_fR,
				&rxxFloatSet.m_Rfixed.m_nRxID,//fixed receiver; 02
				&rxxFloatSet.m_Rfixed.m_fLX,
				&rxxFloatSet.m_Rfixed.m_fLY,
				&rxxFloatSet.m_Rfixed.m_fLZ,
				&rxxFloatSet.m_Rfixed.m_fA,
				&rxxFloatSet.m_Rfixed.m_fE,
				&rxxFloatSet.m_Rfixed.m_fR);
			if ((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)) {
				//TRACE(_T("%s \n"),strRx);
				TRACE(_T("scan polhemus raw data err:%d \n"), n);
				return false;
			}
		}
	}

	if ((1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)) {
		//TRACE(_T("scan polhemus raw data err:%d \n"),n);
		//TRACE(_T("%s \n"),strRX);
		return false;
	}
	//read all the position and oreintation;
	fData.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
	fData.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
	fData.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;
	fData.m_fRX = rxxFloatSet.m_Rstylus.m_fA;//Azimuth
	fData.m_fRY = rxxFloatSet.m_Rstylus.m_fE;//Elevation
	fData.m_fRZ = rxxFloatSet.m_Rstylus.m_fR;//Roll
	fData.m_nMark = true;

	//calculate the orientations;
	//this->_b04EulerAngleToDirection(rxxFloatSet,fData);

	return true;
}

int CSerialPortxj7ReadOLPolhemus::readPohemusTrackerPosition(CLxyzRxyz& fData, CPhRxxFloatSet& rxxFloatSet)
{
	CString sDataset;
	DWORD dwReaded = 0;
	if (readPolhemusData2Rx(sDataset, dwReaded) == -1) {
		return -1;
	}
	if (dwReaded < 48) return 0;
	//now we should have the data;
	return this->_b01interpretPolhemusData(sDataset, fData, rxxFloatSet);
}