#include "stdafx.h"
#include "serialportxj8polhemusfile.h"

CSerialPortxj9File::CSerialPortxj9File(void)
{
}

CSerialPortxj9File::~CSerialPortxj9File(void)
{
}

int CSerialPortxj9File::serialize(CArchive &ar)
{
	DWORD version = 20050808;
	CString MAGICWORD = "SERIALPORTPARAM";
	if(ar.IsStoring()){
		ar << MAGICWORD;
		ar << version;
		this->serialize20050808(ar);
		ar.Flush();
	}else{
		ar >> MAGICWORD;
		if(0 != MAGICWORD.CompareNoCase(_T("SERIALPORTPARAM"))){
			::AfxMessageBox(_T("SerialPortxj9File error!"));
			return false;
		}
		ar >> version;
		switch(version){
			case 20050808:
				this->serialize20050808(ar);
				break;
			default:
			::AfxMessageBox(_T("SerialPortxj9File error!"));
			return false;
		}
	}
	return true;
}

int CSerialPortxj9File::saveDigiTrackSetting()
{
	//find window system program location;
	TCHAR *pWP = new TCHAR[MAX_PATH];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\DigiTrackSerialportxjP.ini"),pWP);
	CFile myFile;
	CFileException fileException;
	if ( !myFile.Open(s, CFile::modeCreate | CFile::modeWrite, &fileException )){
		TRACE(_T("Can't creat and write file %s, error = %u\n"),s, fileException.m_cause );
		return false;
	}
	
	//init CArchive;
	CArchive ar(&myFile, CArchive::store);
	this->serialize(ar);

	delete []pWP;

	return true;
}

int CSerialPortxj9File::openDigiTrackSetting()
{
	//find window system program location;
	TCHAR *pWP = new TCHAR[MAX_PATH];
	::GetWindowsDirectory(pWP, MAX_PATH);
	CString s;
	s.Format(_T("%s\\DigiTrackSerialportxjP.ini"),pWP);
	CFile myFile;
	CFileException fileException;
	
	if(!myFile.Open(s, CFile::modeRead, &fileException )){
		TRACE(_T("Can't open file %s, error = %u\n"),s, fileException.m_cause );
		return false;
	}
	
	//init CArchive;
	CArchive ar(&myFile,CArchive::load);
	this->serialize(ar);
	delete []pWP;

	return true;
}

int CSerialPortxj9File::serialize20050808(CArchive& ar)
{
	this->_01basicSerializeDcb(ar);
	this->_02basicSerializeComtime(ar);
	if(ar.IsStoring()){
		//store settin parameters;
		ar << this->m_stCurrentPortName;
		ar << this->m_uDigitrackSystem;
		ar << this->m_ulSerBreakDelay;
		ar << this->m_dwEvtMask;
		ar << this->m_dwEvtWait;
	}else{
		//read settin parameters;
		ar >> this->m_stCurrentPortName;
		ar >> this->m_uDigitrackSystem;
		ar >> this->m_ulSerBreakDelay;
		ar >> this->m_dwEvtMask;
		ar >> this->m_dwEvtWait;
	}
	return true;
}

int CSerialPortxj9File::_01basicSerializeDcb(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->m_dcb.BaudRate;
		ar << this->m_dcb.fBinary;
		ar << this->m_dcb.fParity;
		ar << this->m_dcb.fOutxCtsFlow;
		ar << this->m_dcb.fOutxDsrFlow;
 		ar << this->m_dcb.fDtrControl;
 		ar << this->m_dcb.fDsrSensitivity;
 		ar << this->m_dcb.fTXContinueOnXoff;
 		ar << this->m_dcb.fOutX;
 		ar << this->m_dcb.fInX;
 		ar << this->m_dcb.fErrorChar;
 		ar << this->m_dcb.fNull;
 		ar << this->m_dcb.fRtsControl;
 		ar << this->m_dcb.fAbortOnError;
 		ar << this->m_dcb.fDummy2;
 		ar << this->m_dcb.wReserved1;
 		ar << this->m_dcb.XonLim;
 		ar << this->m_dcb.XoffLim;
 		ar << this->m_dcb.ByteSize;
 		ar << this->m_dcb.Parity;
 		ar << this->m_dcb.StopBits;
 		ar << this->m_dcb.XonChar;
 		ar << this->m_dcb.XoffChar;
 		ar << this->m_dcb.ErrorChar;
 		ar << this->m_dcb.EofChar;
 		ar << this->m_dcb.EvtChar;

	}else{
		::memset(&this->m_dcb,0,sizeof(this->m_dcb));
		this->m_dcb.DCBlength = sizeof(this->m_dcb);
		//here must use the temp;
		ar >> this->m_dcb.BaudRate;
		DWORD dwTemp;
		ar >> dwTemp;		this->m_dcb.fBinary = dwTemp;
		ar >>dwTemp;		this->m_dcb.fParity = dwTemp;
		ar >> dwTemp;		this->m_dcb.fOutxCtsFlow = dwTemp;
		ar >> dwTemp;		this->m_dcb.fOutxDsrFlow = dwTemp;
 		ar >> dwTemp;		this->m_dcb.fDtrControl = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fDsrSensitivity = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fTXContinueOnXoff = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fOutX = dwTemp;
 		ar >> dwTemp;		this->m_dcb.fInX = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fErrorChar = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fNull = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fRtsControl = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fAbortOnError = dwTemp;
 		ar >>  dwTemp;		this->m_dcb.fDummy2 = dwTemp;
 		ar >> this->m_dcb.wReserved1;
 		ar >> this->m_dcb.XonLim;
 		ar >> this->m_dcb.XoffLim;
 		ar >> this->m_dcb.ByteSize;
 		ar >> this->m_dcb.Parity;
 		ar >> this->m_dcb.StopBits;
 		ar >> this->m_dcb.XonChar;
 		ar >> this->m_dcb.XoffChar;
 		ar >> this->m_dcb.ErrorChar;
 		ar >> this->m_dcb.EofChar;
 		ar >> this->m_dcb.EvtChar;
	}
	return true;
}

int CSerialPortxj9File::_02basicSerializeComtime(CArchive& ar)
{
	if(ar.IsStoring()){

 		ar << this->m_comTimeOuts.ReadIntervalTimeout;
 		ar << this->m_comTimeOuts.ReadTotalTimeoutMultiplier;
 		ar << this->m_comTimeOuts.ReadTotalTimeoutConstant;
 		ar << this->m_comTimeOuts.WriteTotalTimeoutMultiplier;
 		ar << this->m_comTimeOuts.WriteTotalTimeoutConstant;
	}else{
 		ar >> this->m_comTimeOuts.ReadIntervalTimeout;
 		ar >> this->m_comTimeOuts.ReadTotalTimeoutMultiplier;
 		ar >> this->m_comTimeOuts.ReadTotalTimeoutConstant;
 		ar >> this->m_comTimeOuts.WriteTotalTimeoutMultiplier;
 		ar >> this->m_comTimeOuts.WriteTotalTimeoutConstant;
	}
	return true;
}
