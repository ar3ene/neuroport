#include "stdafx.h"
#include "SerialPortxj6TrigFile.h"


CSerialPortxj6TrigFile::CSerialPortxj6TrigFile()
{
}


CSerialPortxj6TrigFile::~CSerialPortxj6TrigFile()
{
}


int CSerialPortxj6TrigFile::serializeTrig(CArchive &ar)
{
	DWORD version = 20140821;
	CString MAGICWORD = _T("SERIALPORTPARAM");

	if (ar.IsStoring()){
		ar << MAGICWORD;
		ar << version;
		return this->serializeTrig20140821(ar);
 	} else{
		ar >> MAGICWORD;
		if (0 != MAGICWORD.CompareNoCase(_T("SERIALPORTPARAM"))){
			::AfxMessageBox(_T("CSerialPortxj6TrigFile error!"));
			return false;
		}
		ar >> version;
		switch (version){
		case 20140821:
			return this->serializeTrig20140821(ar);
			break;
		default:
			::AfxMessageBox(_T("CSerialPortxj6TrigFile error!"));
			return false;
		}
	}

	return false;

}


int CSerialPortxj6TrigFile::serializeTrig20140821(CArchive &ar)
{
	if (ar.IsStoring()){
		//store settin parameters;
		ar << this->m_stCurrentPortName;
		ar << this->m_dwEvtMask;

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

		ar << this->m_comTimeOuts.ReadIntervalTimeout;
		ar << this->m_comTimeOuts.ReadTotalTimeoutMultiplier;
		ar << this->m_comTimeOuts.ReadTotalTimeoutConstant;
		ar << this->m_comTimeOuts.WriteTotalTimeoutMultiplier;
		ar << this->m_comTimeOuts.WriteTotalTimeoutConstant;
		ar << this->m_dwReadBuff;
		ar << this->m_dwWriteBuff;
		//
		ar << this->m_dwTrigSendTime;

	}
	else{
		//read settin parameters;
		ar >> this->m_stCurrentPortName;
		ar >> this->m_dwEvtMask;
		//begin dcb;
		ar >> this->m_dcb.BaudRate;
		::memset(&this->m_dcb, 0, sizeof(this->m_dcb));
		this->m_dcb.DCBlength = sizeof(this->m_dcb);
		DWORD dwTemp;
		ar >> dwTemp;		this->m_dcb.fBinary = dwTemp;
		ar >> dwTemp;		this->m_dcb.fParity = dwTemp;
		ar >> dwTemp;		this->m_dcb.fOutxCtsFlow = dwTemp;
		ar >> dwTemp;		this->m_dcb.fOutxDsrFlow = dwTemp;
		ar >> dwTemp;		this->m_dcb.fDtrControl = dwTemp;
		ar >> dwTemp;		this->m_dcb.fDsrSensitivity = dwTemp;
		ar >> dwTemp;		this->m_dcb.fTXContinueOnXoff = dwTemp;
		ar >> dwTemp;		this->m_dcb.fOutX = dwTemp;
		ar >> dwTemp;		this->m_dcb.fInX = dwTemp;
		ar >> dwTemp;		this->m_dcb.fErrorChar = dwTemp;
		ar >> dwTemp;		this->m_dcb.fNull = dwTemp;
		ar >> dwTemp;		this->m_dcb.fRtsControl = dwTemp;
		ar >> dwTemp;		this->m_dcb.fAbortOnError = dwTemp;
		ar >> dwTemp;		this->m_dcb.fDummy2 = dwTemp;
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

		ar >> this->m_comTimeOuts.ReadIntervalTimeout;
		ar >> this->m_comTimeOuts.ReadTotalTimeoutMultiplier;
		ar >> this->m_comTimeOuts.ReadTotalTimeoutConstant;
		ar >> this->m_comTimeOuts.WriteTotalTimeoutMultiplier;
		ar >> this->m_comTimeOuts.WriteTotalTimeoutConstant;
		ar >> this->m_dwReadBuff;
		ar >> this->m_dwWriteBuff;
		//
		ar >> this->m_dwTrigSendTime;
	}

	return true;
}
