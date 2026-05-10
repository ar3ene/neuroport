// DigitData2Receiver2Center.cpp: implementation of the CDigitData2Receiver2Center class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData2Receiver2Center.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData2Receiver2Center::CDigitData2Receiver2Center()
{
//	this->m_nFixSubxyzF = 0;
}

CDigitData2Receiver2Center::~CDigitData2Receiver2Center()
{

}
/*

int CDigitData2Receiver2Center::_b01interpretPolhemusData(CString& strRX, CLxyzRxyz& fData,CPhRxxFloatSet& rxxFloatSet)
{
	if((-1 != strRX.Find(_T("D")) ||
		(-1 != strRX.Find(_T("E")) ||
		(-1 != strRX.Find(_T("F"))){
			TRACE(_T("Polhemus raw data is wrong, please reset the system"));
			//return false;
		}
	//first one;
	if(0 != strRX.Find(_T("01")){
		TRACE(_T("Add polhemus raw string error: no 0:"));
		TRACE(_T("%s \n"), strRX);
		return false;
	}
	//second one;
	int nl = strRX.Find(_T("\n"));//find the first new line for second sensors;
	//	int nll = strRX.Find(_T("\\n"));
	
	int n2 =  strRX.Find(_T("02"),nl);
	if((nl+1) != n2){
		TRACE(_T("Add polhemus raw string error: no 02: "));
		TRACE(_T("%s \n"), strRX);
		return false;
	}
	//scan stylus and fixed receiver raw data;
	//CPhRxxFloatSet rxxFloatSet;
	//int n = swscanf(strRX, "%d %6f %6f %6f %6f %6f %6f \n%d %6f %6f %6f %6f %6f %6f"),
	int n = swscanf(strRX, "%d %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),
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
		n = swscanf(strRX, "%dF %f %f %f %f %f %f \n %d %f %f %f %f %f %f"),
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
			n = swscanf(strRX, "%d %f %f %f %f %f %f \n %dF %f %f %f %f %f %f"),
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
		TRACE(_T("scan polhemus raw data err:%d \n"),n);
		TRACE(_T("%s \n"),strRX);
		return false;
	}
	//read all the position and oreintation;
	fData.m_fLX = rxxFloatSet.m_Rstylus.m_fLX - rxxFloatSet.m_Rfixed.m_fLX;
	fData.m_fLY = rxxFloatSet.m_Rstylus.m_fLY - rxxFloatSet.m_Rfixed.m_fLY;
	fData.m_fLZ = rxxFloatSet.m_Rstylus.m_fLZ - rxxFloatSet.m_Rfixed.m_fLZ;

	//calculate the orientations;
	this->_b04EulerAngleToDirection(rxxFloatSet,fData);

	return true;
}
*/
int CDigitData2Receiver2Center::_b02processRawDataset(CLxyzRxyz& rawData)
{
	//change unit;
	rawData.changePositionUnit(this->m_dAlignRatio);

	//align raw center;
	if(this->m_bAlignCenterRaw){
		rawData.m_fLX -= this->m_alignCenterRaw.m_fLX;
		rawData.m_fLY -= this->m_alignCenterRaw.m_fLY;
		rawData.m_fLZ -= this->m_alignCenterRaw.m_fLZ;
		//TRACE(_T("i:%d  x:%f y:%f z:%f \n"), i,m_fiducialPts[i].m_ptA.m_fLX,this->m_fiducialPts[i].m_ptA.m_fLY,this->m_fiducialPts[i].m_ptA.m_fLZ);
	}

	//exchange directions;
	if(this->m_bX2Y){
		double tmpx = rawData.m_fLX;
		rawData.m_fLX  = rawData.m_fLY;
		rawData.m_fLY  = tmpx;
		/*
		tmpx = rawData.m_fRX;
		rawData.m_fRX  = rawData.m_fRY;
		rawData.m_fRY  = tmpx; */
	}
	if(this->m_bX2Z){
		double tmpx = rawData.m_fLX;
		rawData.m_fLX  = rawData.m_fLZ;
		rawData.m_fLZ  = tmpx;
		
		/*
		tmpx = rawData.m_fRX;
		rawData.m_fRX  = rawData.m_fRZ;
		rawData.m_fRZ  = tmpx;*/

	}
	if(this->m_bY2Z){
		double tmpy = rawData.m_fLY;
		rawData.m_fLY  = rawData.m_fLZ;
		rawData.m_fLZ  = tmpy;
		/*
		tmpy = rawData.m_fRY;
		rawData.m_fRY  = rawData.m_fRZ;
		rawData.m_fRZ  = tmpy;*/

	}

	//change the coordinates to head system;
	if(this->m_bReverseX){//left and right reverse;
		rawData.m_fLX *= -1.0;

		//rawData.m_fRX *= -1.0;
	}
	if(this->m_bReverseZ){//left and right reverse;
		rawData.m_fLZ *= -1.0;

		//rawData.m_fRZ *= -1.0;
	}
	if(this->m_bReverseY){//left and right reverse;
		rawData.m_fLY *= -1.0;

		//rawData.m_fRY *= -1.0;
	}



	//
	//move raw center again;
	if(this->m_bAlignCenterResults){
		rawData.m_fLX -= this->m_alignCenter.m_fLX;
		rawData.m_fLY -= this->m_alignCenter.m_fLY;
		rawData.m_fLZ -= this->m_alignCenter.m_fLZ;
	}

	//change the coordinates to head system;
	if(this->m_bRotateResults){
		this->_b03rotateDataset(rawData,m_rotateURdn.m_fLX,m_rotateURdn.m_fLY,m_rotateURdn.m_fLZ);
	}


	return true;

}

int CDigitData2Receiver2Center::_b03rotateDataset(CLxyzRxyz& dataset, double xa, double ya, double za)
{

	//degree to radian;
	//dr = 0.017453293 (3.14159265358979/180.0)
	/*while(xa > 360){
		xa -= 360;
	}
	while(ya > 360){
		ya -= 360;
	}
	while(za > 360){
		za -= 360;
	}*/
	if(!this->m_bRotateResults) return false;
	//rotate X;
	if((xa != 0)){

		double y = dataset.m_fLY;
		double z = dataset.m_fLZ;

		dataset.m_fLY = cos(xa)*y - sin(xa)*z;
		dataset.m_fLZ = sin(xa)*y + cos(xa)*z;
		//TRACE(_T("rateX %f \n"), xa);
		/*
		y = dataset.m_fRY;
		z = dataset.m_fRZ;

		dataset.m_fRY = cos(xa)*y - sin(xa)*z;
		dataset.m_fRZ = sin(xa)*y + cos(xa)*z;*/
	}

	//rotate y;
	if((ya != 0)){
		//double yar = ya*0.017453293;
		double x = dataset.m_fLX;
		double z = dataset.m_fLZ;

		dataset.m_fLX = cos(ya)*x - sin(ya)*z;
		dataset.m_fLZ = sin(ya)*x + cos(ya)*z;
		//TRACE(_T("rateY %f \n"), ya);
		/*
		x = dataset.m_fRX;
		z = dataset.m_fRZ;
		dataset.m_fRX = cos(ya)*x - sin(ya)*z;
		dataset.m_fRZ = sin(ya)*x + cos(ya)*z;*/

	}

	
	//rotate Z;
	if((za != 0)){
		double x = dataset.m_fLX;
		double y = dataset.m_fLY;

		dataset.m_fLX = cos(za)*x - sin(za)*y;
		dataset.m_fLY = sin(za)*x + cos(za)*y;
		//TRACE(_T("rateZ %f \n"), za);
		/*
		x = dataset.m_fRX;
		y = dataset.m_fRY;
		dataset.m_fRX = cos(za)*x - sin(za)*y;
		dataset.m_fRY = sin(za)*x + cos(za)*y;*/

	}

	return true;
}

int CDigitData2Receiver2Center::_b04EulerAngleToDirection(CPhRxxFloatSet& rxxFloatSet, CLxyzRxyz& fVector)
{
	
	double xa = rxxFloatSet.m_Rstylus.m_fA;// - rxxFloatSet.m_Rfixed.m_fA;
	double ya = rxxFloatSet.m_Rstylus.m_fE;// - rxxFloatSet.m_Rfixed.m_fE;
	double za = rxxFloatSet.m_Rstylus.m_fR;// - rxxFloatSet.m_Rfixed.m_fR;
/*	
	double xa = rxxFloatSet.m_Rstylus.m_fA - rxxFloatSet.m_Rfixed.m_fA;
	double ya = rxxFloatSet.m_Rstylus.m_fE - rxxFloatSet.m_Rfixed.m_fE;
	double za = rxxFloatSet.m_Rstylus.m_fR - rxxFloatSet.m_Rfixed.m_fR;
*/
	/*
	double xa = fVector.m_fRX;//.m_fA;// - rxxFloatSet.m_Rfixed.m_fA;
	double ya = fVector.m_fRY;//rxxFloatSet.m_Rstylus.m_fE;// - rxxFloatSet.m_Rfixed.m_fE;
	double za = fVector.m_fRZ;//rxxFloatSet.m_Rstylus.m_fR;// - rxxFloatSet.m_Rfixed.m_fR;
	
	//degree to radian;
	//dr = 0.017453293 (3.14159265358979/180.0)
	while(xa > 360){
		xa -= 360;
	}
	while(ya > 360){
		ya -= 360;
	}
	while(za > 360){
		za -= 360;
	}*/
	/*
	fData.m_fRX = 1;//rxxFloatSet.m_Rstylus.m_fA - rxxFloatSet.m_Rfixed.m_fA;
	fData.m_fRY = 1;//rxxFloatSet.m_Rstylus.m_fE - rxxFloatSet.m_Rfixed.m_fE;
	fData.m_fRZ = 1;//rxxFloatSet.m_Rstylus.m_fR - rxxFloatSet.m_Rfixed.m_fR;*/
	//rotate X;
	xa *= 0.017453293;
	ya *= 0.017453293;
	ya *= 0.017453293;

	//azimuth, elevation and roll;
	double SA = sin(xa),SE = sin(ya),SR=sin(za);
	double CA = cos(xa), CE = cos(ya),CR=cos(za);
	fVector.m_fRX = (CA*CE)+ (SA*CE)-SE;
	fVector.m_fRY = (CA*SE*SR-SA*CR) + (CA*CR-SA*SE*SR) + CE*SR;
	fVector.m_fRZ = (CA*SE*CR+SA*SR) + (SA*SE*CR-CA*SR) + CE*CR;
	//fVector.normalizeDirection();

	CLxyzRxyz fix;
	xa = rxxFloatSet.m_Rfixed.m_fA;
	ya = rxxFloatSet.m_Rfixed.m_fE;
	za = rxxFloatSet.m_Rfixed.m_fR;
	xa *= 0.017453293;
	ya *= 0.017453293;
	ya *= 0.017453293;
	SA = sin(xa);SE = sin(ya);SR=sin(za);
	CA = cos(xa); CE = cos(ya);CR=cos(za);
	fix.m_fRX = (CA*CE)+ (SA*CE)-SE;
	fix.m_fRY = (CA*SE*SR-SA*CR) + (CA*CR-SA*SE*SR) + CE*SR;
	fix.m_fRZ = (CA*SE*CR+SA*SR) + (SA*SE*CR-CA*SR) + CE*CR;
	//fix.normalizeDirection();
	
	//substract
	fVector.m_fRX -= fix.m_fRX;
	fVector.m_fRY -= fix.m_fRY;
	fVector.m_fRZ -= fix.m_fRZ;

	fVector.normalizeDirection();
	TRACE(_T("orientation:%f %f %f \n"), fVector.m_fRX,fVector.m_fRY,fVector.m_fRZ);
	/*
	if((xa != 0)){
		double y = fData.m_fRY;
		double z = fData.m_fRZ;
		fData.m_fRY = cos(xa)*y - sin(xa)*z;
		fData.m_fRZ = sin(xa)*y + cos(xa)*z;
	}

	//rotate y;
	if((ya != 0)){
		double x = fData.m_fRX;
		double z = fData.m_fRZ;
		fData.m_fRX = cos(ya)*x - sin(ya)*z;
		fData.m_fRZ = sin(ya)*x + cos(ya)*z;

	}
	//rotate Z;
	if((za != 0)){
		double x = fData.m_fRX;
		double y = fData.m_fRY;
		fData.m_fRX = cos(za)*x - sin(za)*y;
		fData.m_fRY = sin(za)*x + cos(za)*y;

	}
	 */
	return true;
}

int CDigitData2Receiver2Center::setPohemusTransform(void)
{
	this->m_bX2Y = true;
	this->m_bY2Z = true;
	this->m_bReverseX = true;
	this->m_bReverseY = true;

	return true;
}


int CDigitData2Receiver2Center::getFiducialCenter4FirstTwo(double fc[])
{
	//left, right, nasion, inion, top,bottom;
	if(this->m_nFiducialPt < 5) return false;

	//left, right, nasion, inion, top,bottom;
	//

	fc[0] = (this->m_fiducialPts[0].m_ptA.m_fLX + this->m_fiducialPts[1].m_ptA.m_fLX)/2;// - this->m_allDigitDataParm.minX - xh;
	fc[1] = (this->m_fiducialPts[0].m_ptA.m_fLY + this->m_fiducialPts[1].m_ptA.m_fLY)/2;// - this->m_allDigitDataParm.minY - yh;
	fc[2] = (this->m_fiducialPts[0].m_ptA.m_fLZ + this->m_fiducialPts[1].m_ptA.m_fLZ)/2;// - this->m_allDigitDataParm.minZ - zh;
	
	return true;
}

int CDigitData2Receiver2Center::set4DHeadshapTransform(void)
{
	this->m_dAlignRatio = 1.0;
	this->m_bAlignCenterRaw = false;
	this->m_bAlignCenterResults = true;
	this->m_bRotateResults = true;
	this->m_bReverseX = false;
	this->m_bReverseY = false;
	this->m_bReverseZ = false;
	this->m_bX2Y = false;
	this->m_bX2Z = false;
	this->m_bY2Z = false;

	return true;
}
