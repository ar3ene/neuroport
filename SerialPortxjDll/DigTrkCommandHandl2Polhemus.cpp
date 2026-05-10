#include "stdafx.h"
#include "digtrkcommandhandl2polhemus.h"

CDigTrkCommandHandl2Polhemus::CDigTrkCommandHandl2Polhemus(void)
{
}

CDigTrkCommandHandl2Polhemus::~CDigTrkCommandHandl2Polhemus(void)
{
}

int CDigTrkCommandHandl2Polhemus::resetPolhemusSystem(void)
{
	if(this->m_pSerialPortxjx){
		this->m_pSerialPortxjx->stopCurrentReading();
		return this->m_pSerialPortxjx->closeComDefORW();
	}
	return false;
}

int CDigTrkCommandHandl2Polhemus::checkPolhemusRawASIIData(CString strRx)
{
	if((-1 != strRx.Find(_T("D"))) ||
		(-1 != strRx.Find(_T("E"))) ||
		(-1 != strRx.Find(_T("F")))){
		::AfxMessageBox(_T("Polhemus raw data is wrong, please reset the system"));
		return false;
	}
	//first one;
	if(0 != strRx.Find(_T("01"))){
		TRACE(_T("Add polhemus raw string error: no 0:"));
		TRACE(_T("%s \n"), strRx);
		return false;
	}
	//second one;
	int nl = strRx.Find(_T("\n"));//find the first new line for second sensors;
	//	int nll = strRx.Find(_T("\\n");
	
	int n2 =  strRx.Find(_T("02"),nl);
	if((nl+1) != n2){
		TRACE(_T("Add polhemus raw string error: no 02: "));
		TRACE(_T("%s \n"), strRx);
		return false;
	}
	//scan stylus and fixed receiver raw data;
	CPhRxxFloatSet rxxFloatSet;
	//	int n = swscanf(strRx, "%d %6f %6f %6f %6f %6f %6f \n%d %6f %6f %6f %6f %6f %6f"),
	int n = swscanf(strRx, _T("%d %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),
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
	
	if((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)){
		TRACE(_T("scan polhemus raw data err:%d \n"),n);
		TRACE(_T("%s \n"),strRx);
		return false;
	}
	
	return true;
}

int CDigTrkCommandHandl2Polhemus::_b01interpretPolhemusData(CString& strRX, CLxyzRxyz& fData, CPhRxxFloatSet& rxxFloatSet)
{
	if((-1 != strRX.Find(_T("D"))) ||
		(-1 != strRX.Find(_T("E"))) ||
		(-1 != strRX.Find(_T("F")))){
			//TRACE(_T("Polhemus raw data is wrong, please reset the system");
			//return false;
		}
	//first one;
	if(0 != strRX.Find(_T("01"))){
		//TRACE(_T("Add polhemus raw string error: no 0:");
		//TRACE(_T("%s \n"), strRX);
		return false;
	}
	//second one;
	int nl = strRX.Find(_T("\n"));//find the first new line for second sensors;
	//	int nll = strRX.Find(_T("\\n");
	
	int n2 =  strRX.Find(_T("02"),nl);
	if((nl+1) != n2){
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
	if((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)){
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
		if((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)){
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
			if((14 != n) || (1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)){
				//TRACE(_T("%s \n"),strRx);
				TRACE(_T("scan polhemus raw data err:%d \n"),n);
					return false;
			}
		}
	}
	
	if((1 != rxxFloatSet.m_Rstylus.m_nRxID) || (2 != rxxFloatSet.m_Rfixed.m_nRxID)){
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

int CDigTrkCommandHandl2Polhemus::readPohemusTrackerPosition(CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	CString sDataset;
	DWORD dwReaded=0;
	if(this->m_pSerialPortxjx->readPolhemusData2Rx(sDataset,dwReaded) == -1){
		return -1;
	}
	if(dwReaded < 48) return 0;
	//now we should have the data;
	return this->_b01interpretPolhemusData(sDataset,fData,rxxFloatSet);
}
