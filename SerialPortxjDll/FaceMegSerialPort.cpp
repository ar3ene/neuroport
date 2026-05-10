#include "stdafx.h"
#include "FaceMegSerialPort.h"
#include "MegSerialPortxj.h"

CFaceMegSerialPort::CFaceMegSerialPort()
	: m_nSerialPortCurrent(0)
	, m_pDlgSerialPortManager(NULL)
	, m_bOpenAllSyn(0)
{
	for (UINT i = 0; i < ME_NUM_COM_MAX; i++) {
		//Form the Raw device name ATL::CAtlString sPort;
		this->m_sPortNameAll[i].Format(_T("\\\\.\\COM%u"), 1+i);
	}
}


CFaceMegSerialPort::~CFaceMegSerialPort()
{
	closeAllPorts();
	if (m_pDlgSerialPortManager) {
		delete m_pDlgSerialPortManager;
		m_pDlgSerialPortManager = NULL;
	}

}


CMegSerialPortxj*  CFaceMegSerialPort::openSelectID(int nID, BOOL bSyn)
{
	if (nID < 0) nID = 0;
	if (nID >= ME_NUM_COM_MAX) nID = ME_NUM_COM_MAX - 1;

	//it may already open;
	CMegSerialPortxj* pCom = findPort4Name(m_sPortNameAll[nID]);
	if (pCom) return pCom;

	//try to open it;
	pCom = new CMegSerialPortxj();
	if (!pCom) return NULL;

	if (pCom->openRW(m_sPortNameAll[nID],bSyn, true)) {
		m_sNameA.push_back(m_sPortNameAll[nID]);
		m_uPortA.push_back(nID);
		m_paSerialPort.Add(pCom);
	} else {
		delete pCom;
	}
	return pCom;
}

CMegSerialPortxj*  CFaceMegSerialPort::openSelectName(CString sName, BOOL bSyn)
{
	if (sName.IsEmpty()) return NULL;  

	//it may already open;
	CMegSerialPortxj* pCom = findPort4Name(sName);
	if (pCom) {
		if (bSyn != pCom->m_bOpenSyn) {	 //not opened the same way? re-open it.
			pCom->close();
			pCom->openRW(sName, bSyn, true);
		}
		return pCom;
	}

	//try to open it;
	pCom = new CMegSerialPortxj();
	if (!pCom) return NULL;

	if (pCom->openRW(sName, bSyn, true)) {
		m_sNameA.push_back(sName);
		//m_uPortA.push_back(nID);
		m_paSerialPort.Add(pCom);
	} else {
		delete pCom;
		pCom = NULL;
	}
	return pCom;
}


int CFaceMegSerialPort::getCurrentSPNameID(void)
{
	if (m_paSerialPort.GetSize() <= 0) return -1;
	if (m_paSerialPort.GetSize() <= m_nSerialPortCurrent) {
		m_nSerialPortCurrent = m_paSerialPort.GetSize() - 1;
		return -1;
	}
	return m_nSerialPortCurrent;

	//int si = 0;
	//for (int i = 0; i<ME_NUM_COM_MAX; i++) {
	//	if (0 == this->m_stCurrentPortName.CompareNoCase(this->m_staPortName[i])) {
	//		return i;
	//	}
	//}
	//return 0;
}

int CFaceMegSerialPort::acquireCom(CString sPortName)
{
	// port is already in use -> return false immediately
	if (isLocked(sPortName) == true)
		return false;

	m_mutex.lock();
	CMegSerialPortxj* newCom = new CMegSerialPortxj();
	if (newCom) {
		newCom->m_stCurrentPortName = sPortName;
		m_paSerialPort.Add(newCom);
 	}
 	m_mutex.unlock();

	return true;
 }


int CFaceMegSerialPort::isLocked(CString sPortName)
{
	m_mutex.lock();

	const int numPorts = m_paSerialPort.GetSize();
	for (int i = 0; i<numPorts; ++i) {
		CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_paSerialPort.GetAt(i);
		if (!pCom) continue;
		// compare port names
		if (pCom->m_stCurrentPortName.Compare(sPortName) == 0) {
			m_mutex.unlock();
			return true;
		}
	}

	m_mutex.unlock();

	return false;
}


int CFaceMegSerialPort::releaseCom(CString sPortName)
{
	m_mutex.lock();

	const int numPorts = m_paSerialPort.GetSize();
	for (int i = 0; i<numPorts; ++i) {
		// delete port from list if found
		CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_paSerialPort.GetAt(i);
		if (!pCom) continue;
		if (pCom->m_stCurrentPortName.Compare(sPortName) == 0) {
			delete pCom;
			m_paSerialPort.RemoveAt(i);
			m_mutex.unlock();
			return true;
		}
	}

	m_mutex.unlock();

	return false;
}


int CFaceMegSerialPort::lockList()
{
	m_mutexLIst.lock();

	return true;
}


int CFaceMegSerialPort::unlockList()
{
	m_mutexLIst.unlock();

	return true;
}


int CFaceMegSerialPort::findAllPortIdNames()
{

	//Reset the output parameter
	clearAllPortIdNames();
	closeAllPorts();
 
	//Up to 255 COM ports are supported so we iterate through all of them seeing
	//if we can open them or if we fail to open them, get an access denied or general error error.
	//Both of these cases indicate that there is a COM port at that number. 
	for (UINT i = 0; i<ME_NUM_COM_MAX; i++) {
		////Form the Raw device name
		//ATL::CAtlString sPort;
		//sPort.Format(_T("\\\\.\\COM%u"), i);

		//Try to open the port
		bool bSuccess = false;
		HANDLE hCom = CreateFile(m_sPortNameAll[i], GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
		if (hCom == INVALID_HANDLE_VALUE) {
			const DWORD dwError = GetLastError();

			//Check to see if the error was because some other app had the port open or a general failure
			if ((dwError == ERROR_ACCESS_DENIED)
				|| (dwError == ERROR_GEN_FAILURE)
				|| (dwError == ERROR_SHARING_VIOLATION)
				|| (dwError == ERROR_SEM_TIMEOUT)) {
				TRACE("some other app had the port open or a general failure\n");
				bSuccess = false;
			}
		} else {
			//The port was opened successfully
			bSuccess = true;
			//close it now;
			CloseHandle(hCom);
		}

		//Add the port number to the array which will be returned
		if (bSuccess) {
			m_uPortA.push_back(i);
			m_sNameA.push_back(m_sPortNameAll[i]);
		}
	}

	//Return the success indicator
	return m_sNameA.size();
 }


int CFaceMegSerialPort::clearAllPortIdNames()
{
	m_uPortA.clear();
	m_sNameA.clear();

	return true;
}


int CFaceMegSerialPort::openAllPorts(BOOL bSyn)
{
	if (-1 == bSyn) {
		bSyn = m_bOpenAllSyn;
	} else {
		m_bOpenAllSyn = bSyn;
	}

	//Reset the output parameter
	closeAllPorts();
	clearAllPortIdNames();

	//Up to 255 COM ports are supported so we iterate through all of them seeing
	//if we can open them or if we fail to open them, get an access denied or general error error.
	//Both of these cases indicate that there is a COM port at that number. 
	m_nSerialPortCurrent = -1;
	for (UINT i = 0; i<ME_NUM_COM_MAX; i++) {
		CMegSerialPortxj* pNewPort = new CMegSerialPortxj();
		if (!pNewPort) return false;


		if (!pNewPort->openRW(m_sPortNameAll[i], m_bOpenAllSyn, true)) {
			delete pNewPort;
			pNewPort = NULL;
			continue;
		} else {
			m_paSerialPort.Add(pNewPort);

			CString sPort;
			sPort.Format(_T("Open %s sucessful! \n"), m_sPortNameAll[i]);
			TRACE(sPort);// "Open %s sucessful! \n", );
			m_sNameA.push_back(m_sPortNameAll[i]);
			m_uPortA.push_back(i);

			m_nSerialPortCurrent++;
		}

	}

	//Return the success indicator
	return m_paSerialPort.GetSize();
 }

int CFaceMegSerialPort::closeAllPorts()
{
	int n = m_paSerialPort.GetSize();
	for (int i = 0; i < n; i++) {
		CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_paSerialPort.GetAt(i);
		if (pCom) {
			pCom->closeComDefORW();
			delete pCom;
			pCom = NULL;
		}
	}
	m_paSerialPort.RemoveAll();

	return true;
}

int CFaceMegSerialPort::getAllPortConfig()
{
	//Reset the output parameter
	m_comFigA.clear();

	//Up to 255 COM ports are supported so we iterate through all of them seeing
	//if we can get the default configuration
	for (UINT i = 1; i<256; i++) {
		//Form the Raw device name
		ATL::CAtlString sPort;
		sPort.Format(_T("COM%u"), i);

		COMMCONFIG cc{};
		DWORD dwSize = sizeof(COMMCONFIG);
		if (GetDefaultCommConfig(sPort, &cc, &dwSize)) {
#pragma warning(suppress: 26489)
			m_comFigA.push_back(cc);
		} else {
			DWORD dw = GetLastError();
			TRACE("last error:%d", dw);
		}

	}

	//Return the success indicator
	return m_comFigA.size();
 }


CString CFaceMegSerialPort::getSelectPortName(int nSelect)
{
	if (nSelect < 0) nSelect = 0;
	if (nSelect >= ME_NUM_COM_MAX) nSelect = ME_NUM_COM_MAX - 1;

	if ((nSelect >= 0) && (nSelect < ME_NUM_COM_MAX)) {
		return this->m_sPortNameAll[nSelect];
	}
	return CString();
}



CMegSerialPortxj* CFaceMegSerialPort::getSerialPort4Id(int nId, BOOL bFlex)
{
	int nT = m_paSerialPort.GetSize();
	if (nT <= 0) return NULL;

	if (-1 == nId) {
		nId = m_nSerialPortCurrent;
	}

	if (bFlex) {
		if (nId < 0) nId = 0;
		if (nId >= nT) nId = nT - 1;
	} else {
		if (nId < 0) return NULL;
		if (nId >= nT) return NULL;
	}

	CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_paSerialPort.GetAt(nId);

	return pCom;
}


int CFaceMegSerialPort::setCurrentSerialPort(int nId)
{
	int nT = m_paSerialPort.GetSize();
	if(nT <= 0) return false;
	if (nId < 0) nId = 0;
	if (nId >= nT) nId = nT - 1;
 
	m_nSerialPortCurrent = nId;

	return m_nSerialPortCurrent;
}


CMegSerialPortxj* CFaceMegSerialPort::findPort4Name(CString sName)
{
	int n = m_paSerialPort.GetSize();
	for (int i = 0; i < n; i++) {
		CMegSerialPortxj* pCom = (CMegSerialPortxj*)m_paSerialPort.GetAt(i);
		if (pCom) {
			if (0 == sName.Compare(pCom->m_stCurrentPortName)) {
				return pCom;
			}
 		}
	}
 
	return NULL;
}
