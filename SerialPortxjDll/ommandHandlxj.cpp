#include "stdafx.h"
#include "ommandhandlxj.h"
#include "DlgDigitrackSettings.h"



CDigTrkCommandHandlxj::CDigTrkCommandHandlxj(void)
{
	this->m_pDlgDigitracker = NULL;
}

CDigTrkCommandHandlxj::~CDigTrkCommandHandlxj(void)
{
	if(this->m_pDlgDigitracker){
		delete this->m_pDlgDigitracker;
		this->m_pDlgDigitracker = NULL;
	}
}

int CDigTrkCommandHandlxj::setSerialPortxjx(CSerialPortxjx* pSerialPortxjx)
{
	if(this->m_pSerialPortxjx){
		delete this->m_pSerialPortxjx;
		this->m_pSerialPortxjx = NULL;
	}
	this->m_pSerialPortxjx = pSerialPortxjx;
	this->bComPortOpen[0] = true;

	return true;
}

CSerialPortxjx* CDigTrkCommandHandlxj::getSerialPortxjx(void)
{
	return m_pSerialPortxjx;
}

int CDigTrkCommandHandlxj::setupDigiTracker()
{
	if(!this->m_pSerialPortxjx){
		this->m_pSerialPortxjx = new CSerialPortxjx();
		this->bComPortOpen[0] = true;
		this->m_pSerialPortxjx->initSerialPort();
		this->m_pSerialPortxjx->openDigiTrackSetting();
	}
	CDlgDigitrackSettings* pDDS = NULL;
	if(!this->m_pDlgDigitracker){
		pDDS = new CDlgDigitrackSettings();
		if(pDDS->Create(IDD_SP_DIGITRACK_SETTINGS)){
			this->m_pDlgDigitracker = pDDS;
		}
	}else{
		pDDS = (CDlgDigitrackSettings* ) this->m_pDlgDigitracker;
	}
	ASSERT(pDDS);
	pDDS->setDigTrkCommandHandlxj(this);//must be first
	//m_pSerialPortxjx->initNdiParamDefault();
	pDDS->ShowWindow(SW_SHOW);
	pDDS->_data2dlg();


	/*
	switch(m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			{
				CDlgDigitrackSettings* pDDS = NULL;
				if(!this->m_pDlgDigitracker){
					pDDS = new CDlgDigitrackSettings();
					if(pDDS->Create(IDD_SP_DIGITRACK_SETTINGS)){
						this->m_pDlgDigitracker = pDDS;
					}
				}else{
					pDDS = (CDlgDigitrackSettings* ) this->m_pDlgDigitracker;
				}
				ASSERT(pDDS);
				pDDS->setDigTrkCommandHandlxj(this);//must be first
				//m_pSerialPortxjx->initNdiParamDefault();
				pDDS->ShowWindow(SW_SHOW);
				pDDS->_data2dlg();
			}
			break;
		case POLHEM_FASTRAK1999:
		case STDSP_SYSTEM:
			if(this->m_pSerialPortxjx){
				this->m_pSerialPortxjx->showSerialPortSetDlg();
			}
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return false;
	}
	*/
	return true;
}

int CDigTrkCommandHandlxj::initDigiTracker()
{
	if(!this->m_pSerialPortxjx){
		this->m_pSerialPortxjx = new CSerialPortxjx();
		this->bComPortOpen[0] = true;
		this->m_pSerialPortxjx->initSerialPort();
		this->m_pSerialPortxjx->openDigiTrackSetting();
	}
	switch(m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			//this->m_pSerialPortxjx->initNdiParamDefault();
			if(this->initializeNDISystem()){
				if(this->activeNDIPorts()){
					//stop further call
					m_bIsTracking = true;
					m_bStopTracking = false;
					return true;
				}
			}
			//}
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			if(this->m_pSerialPortxjx){
				if(this->m_pSerialPortxjx->openComDefORW()){
					this->m_pSerialPortxjx->setComParmDefault();
					this->m_pSerialPortxjx->initializePolhemus();
					return true;
				}
				//this->m_pSerialPortxjx->initReadOLEvt(true);//new handle;
			}
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return NULL;
	}

	return false;
}

int CDigTrkCommandHandlxj::setupSerialPort(void)
{
	if(!this->m_pSerialPortxjx){
		this->m_pSerialPortxjx = new CSerialPortxjx();
		this->m_pSerialPortxjx->initSerialPort();
		this->bComPortOpen[0] = true;
	}

	if(this->m_pSerialPortxjx){
		this->m_pSerialPortxjx->showSerialPortSetDlg();
	}

	return true;
}

int CDigTrkCommandHandlxj::readDigiTrackData(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	//it has been done before here;
	//fData.zeroPt();
	//rxxFloatSet.zeroPts();
	if(!this->m_pSerialPortxjx) -1;
	switch(this->m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			return this->readNDI2Rx(fData,rxxFloatSet);
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			return this->readPohemusTrackerPosition(fData,rxxFloatSet);
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return -1;
	}
	return false;
}

int CDigTrkCommandHandlxj::portCloseClean(void)
{

	if(!this->m_pSerialPortxjx) return false;
	switch(this->m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			return this->stopTracking(); 
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			this->m_pSerialPortxjx->stopCurrentReading();
			return this->m_pSerialPortxjx->closeComDefORW();
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return -1;
	}
	return false;
}

int CDigTrkCommandHandlxj::resetDigitTrackSystem(void)
{
	if(!this->m_pSerialPortxjx) return false;
	switch(this->m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			return this->resetNDIsystem();
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			return this->resetPolhemusSystem();
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return false;
	}
	return false;
}

int CDigTrkCommandHandlxj::digiTrackStop(void)
{
	if(!this->m_pSerialPortxjx) -1;
	switch(this->m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			this->stopTracking();
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			return this->m_pSerialPortxjx->stopCurrentReading();
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return -1;
	}
	return false;
}

int CDigTrkCommandHandlxj::isReady4Read(void)
{
	if(!this->m_pSerialPortxjx) return false;
	switch(this->m_pSerialPortxjx->m_uDigitrackSystem){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			if(this->m_pSerialPortxjx){
				if(this->m_pSerialPortxjx->isSerialPortOpening()){
					if(!this->m_pSerialPortxjx->purgeComRead()){
						if(!this->m_pSerialPortxjx->clearReadErr()){
							::AfxMessageBox(_T("error in prepare for clean reading!"));
							return false;
						}
					}
				}else{
					//::AfxMessageBox(_T("Is the Digital Device turn on?!"));
					return false;
				}
			}else{
				//::AfxMessageBox(_T("Please open the port first!"));
				return false;
			}
			return this->m_bSystemInitialized;
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			if(this->m_pSerialPortxjx){
				if(this->m_pSerialPortxjx->isSerialPortOpening()){
					if(!this->m_pSerialPortxjx->purgeComRead()){
						if(!this->m_pSerialPortxjx->clearReadErr()){
							::AfxMessageBox(_T("error in prepare for clean reading!"));
							return false;
						}
					}
				}else{
					//::AfxMessageBox(_T("Is the Digital Device turn on?!"));
					TRACE(_T("Is the Digital Device turn on?! \n"));
					return false;
				}
			}else{
				::AfxMessageBox(_T("Please open the port first!"));
				return false;
			}
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return false;
	}
	return true;
}

int CDigTrkCommandHandlxj::digiTrackStart(void)
{
	ASSERT(this->m_pSerialPortxjx);
	switch(m_pSerialPortxjx->m_uDigitrackSystem ){
		case AURORA_SYSTEM:
		case POLARIS_SYSTEM:
		case ACCEDO_SYSTEM:
			if(!this->m_bSystemInitialized){
				this->initializeNDISystem();
			}
			if(!this->m_bPortsActivated){
				this->activeNDIPorts();
			}
			this->startTracking();
			//}
			break;
		case POLHEM_FASTRAK1999:
		//case STDSP_SYSTEM:
			if(this->m_pSerialPortxjx){
				this->m_pSerialPortxjx->readEventHandleOpen();//initReadOLEvt(true);//new handle;
			}
			break;
		default:
			::AfxMessageBox(_T("Wrong Digital Tracking system?!"));
			return false;
	}
	m_bIsTracking = true;
	m_bStopTracking = false;

	return true;
}
