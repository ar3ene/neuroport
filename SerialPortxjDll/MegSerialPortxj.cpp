#include "stdafx.h"
#include "MegSerialPortxj.h"


CMegSerialPortxj::CMegSerialPortxj()
{
}

CMegSerialPortxj::CMegSerialPortxj(const CString sPortName)
{
	m_stCurrentPortName = sPortName;
}

CMegSerialPortxj::~CMegSerialPortxj()
{
}

int CMegSerialPortxj::getCurrentAllSpInfo()
{
	if (!this->isOpen()) {
		::AfxMessageBox(_T("No port to get information"));
		return false;
	}

	if (!this->getComStat()) {
		return false;
	}
	if (!this->getComTimeOut()) {
		return false;
	}
	if (!this->getDCB()) {
		return false;
	};
	if (!this->getEvtMask()) {
		return false;
	}
	if (!this->getModemStat()) {
		return false;
	}

	return true;
}

int CMegSerialPortxj::traceCurrentAllSPInfo()
{
	if (!getCurrentAllSpInfo()) {
		return false;
	}

	this->traceComErr();
	this->traceComEvtMask();
	this->traceComEvtWait();
	this->traceComStat();
	this->traceDCB();
	this->traceModemStat();

	return true;
}
