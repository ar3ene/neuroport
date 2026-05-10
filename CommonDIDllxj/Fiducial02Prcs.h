#pragma once
#include "fiducial.h"

class AFX_EXT_CLASS CFiducial02Prcs : public CFiducial
{
public:
	CFiducial02Prcs(void);
	~CFiducial02Prcs(void);
	
public:
	int flipY2Z();
	int flipX2Z();
	int flipX2Y();
	int reverseX();
	int reverseY();
	int reverseZ();

	int addXYZ2FidPts(double dX, double dY, double dZ);
};
//	int getCntLocatRotat4HeadCntRad(double location[4], double rotation[4]);
	//int getCntLocatRotat4HeadCntDeg(double location[4], double rotation[4]);

//  
//int CFiducial02Prcs::getCntLocatRotat4HeadCntRad(double location[4], double rotation[4])
//{
//	//check if there are at least three fiducial points;
//	if((!this->NLRITB[0].m_bSet)|| (!this->NLRITB[1].m_bSet) || (!this->NLRITB[2].m_bSet)){
//		TRACE("three fiducial points have not been set?!\n");
//		return false;
//	}
//
//	//find the fiducial center related to the image center;
//	double xm = (this->NLRITB[1].m_posXYZW[0] + this->NLRITB[2].m_posXYZW[0])/2.0;
//	double ym = (this->NLRITB[1].m_posXYZW[1] + this->NLRITB[2].m_posXYZW[1])/2.0;
//	double zm = (this->NLRITB[1].m_posXYZW[2] + this->NLRITB[2].m_posXYZW[2])/2.0;
//
//	//if shifted, this should be zero;
//	location[0] = xm;
//	location[1] = ym;
//	location[2] = zm;
//
//	//Added by jing
//	//pi = 3.14159265358979;
//	//tangent = opposite/adjacent;
//
//	//use nasion to calculate the X axis;
//	double xr = 0;
//	if(0.0 != NLRITB[0].m_posXYZW[2]){
//		xr = tan(NLRITB[0].m_posXYZW[1]/NLRITB[0].m_posXYZW[2]); //rotate around x axis=tan(y/z);
//	}
// 	//using nasion and right ear (left) to compute Y rotation;
//	double yr1 = 0;//compute with nasion;
//	if(0.0 != NLRITB[0].m_posXYZW[2]){
//		yr1 = tan(NLRITB[0].m_posXYZW[0]/NLRITB[0].m_posXYZW[2]); //rotate around y axis= tan(x/z);
//	}
//
//	double yr2 = 0;//compute with right ear;
//	if(0.0 != NLRITB[2].m_posXYZW[0]){
//		yr2 = tan(NLRITB[2].m_posXYZW[2]/NLRITB[2].m_posXYZW[0]); //rotate around y axis = tan(z/x);
//	}
// 	//using   right ear (left) to compute Z rotation;
//	double zr = 0;
//	if(0.0 != NLRITB[1].m_posXYZW[0]){
//		tan(NLRITB[1].m_posXYZW[1]/NLRITB[1].m_posXYZW[0]); //rotate around z axis;
//	}
// 
//	rotation[0] = xr;
//	rotation[1] = (yr1+yr2)/2.0;
//	rotation[2] = zr;
//
//	return true;
//}
//
//int CFiducial02Prcs::getCntLocatRotat4HeadCntDeg(double location[4], double rotation[4])
//{
//	if((!this->NLRITB[0].m_bSet)|| (!this->NLRITB[1].m_bSet) || (!this->NLRITB[2].m_bSet)){
//		TRACE("three fiducial points have not been set?!\n");
//		return false;
//	}
//	double rotR[4];
//	if(this->getCntLocatRotat4HeadCntRad(location,rotR)){
//		rotation[0] = rotR[0]*180/3.14159265358979;
//		rotation[1] = rotR[1]*180/3.14159265358979;
//		rotation[2] = rotR[2]*180/3.14159265358979;
//		return true;
//	}
//
//	return false;
//}
//
	//int rotateZr(double ar);
	//int rotateYr(double ar);
	//int rotateXr(double ar);
//int CFiducial::rotateXr(double ar)
//{
//	//check condition;
//	//double ar = angle*0.017453293;
//	double y, z;//temporal;
//	y = this->NLRITB[1].m_posXYZW[1];
//	z = this->NLRITB[1].m_posXYZW[2];
//	this->NLRITB[1].m_posXYZW[1] = cos(ar)*y - sin(ar)*z;
//	this->NLRITB[1].m_posXYZW[2] = sin(ar)*y + cos(ar)*z;
//
//	y = this->NLRITB[2].m_posXYZW[1];
//	z = this->NLRITB[2].m_posXYZW[2];
//	this->NLRITB[2].m_posXYZW[1] = cos(ar)*y - sin(ar)*z;
//	this->NLRITB[2].m_posXYZW[2] = sin(ar)*y + cos(ar)*z;
//
//	y = this->NLRITB[0].m_posXYZW[1];
//	z = this->NLRITB[0].m_posXYZW[2];
//	this->NLRITB[0].m_posXYZW[1] = cos(ar)*y - sin(ar)*z;
//	this->NLRITB[0].m_posXYZW[2] = sin(ar)*y + cos(ar)*z;
//
//	y = this->NLRITB[3].m_posXYZW[1];
//	z = this->NLRITB[3].m_posXYZW[2];
//	this->NLRITB[3].m_posXYZW[1] = cos(ar)*y - sin(ar)*z;
//	this->NLRITB[3].m_posXYZW[2] = sin(ar)*y + cos(ar)*z;
//
//	//
//	y = this->NLRITB[5].m_posXYZW[1];
//	z = this->NLRITB[5].m_posXYZW[2];
//	this->NLRITB[5].m_posXYZW[1] = cos(ar)*y - sin(ar)*z;
//	this->NLRITB[5].m_posXYZW[2] = sin(ar)*y + cos(ar)*z;
//
//	//
//	y = this->NLRITB[4].m_posXYZW[1];
//	z = this->NLRITB[4].m_posXYZW[2];
//	this->NLRITB[4].m_posXYZW[1] = cos(ar)*y - sin(ar)*z;
//	this->NLRITB[4].m_posXYZW[2] = sin(ar)*y + cos(ar)*z;
//
//	return true;
//}
//
//int CFiducial::rotateYr(double ar)
//{
//	//check condition;
//	//double ar = angle*0.017453293;
//	double x, z;//temporal;
//	x = this->NLRITB[1].m_posXYZW[0];
//	z = this->NLRITB[1].m_posXYZW[2];
//	this->NLRITB[1].m_posXYZW[0] = cos(ar)*x - sin(ar)*z;
//	this->NLRITB[1].m_posXYZW[2] = sin(ar)*x + cos(ar)*z;
//
//	x = this->NLRITB[2].m_posXYZW[0];
//	z = this->NLRITB[2].m_posXYZW[2];
//	this->NLRITB[2].m_posXYZW[0] = cos(ar)*x - sin(ar)*z;
//	this->NLRITB[2].m_posXYZW[2] = sin(ar)*x + cos(ar)*z;
//
//	x = this->NLRITB[0].m_posXYZW[0];
//	z = this->NLRITB[0].m_posXYZW[2];
//	this->NLRITB[0].m_posXYZW[0] = cos(ar)*x - sin(ar)*z;
//	this->NLRITB[0].m_posXYZW[2] = sin(ar)*x + cos(ar)*z;
//
//	x = this->NLRITB[3].m_posXYZW[0];
//	z = this->NLRITB[3].m_posXYZW[2];
//	this->NLRITB[3].m_posXYZW[0] = cos(ar)*x - sin(ar)*z;
//	this->NLRITB[3].m_posXYZW[2] = sin(ar)*x + cos(ar)*z;
//
//	//
//	x = this->NLRITB[5].m_posXYZW[0];
//	z = this->NLRITB[5].m_posXYZW[2];
//	this->NLRITB[5].m_posXYZW[0] = cos(ar)*x - sin(ar)*z;
//	this->NLRITB[5].m_posXYZW[2] = sin(ar)*x + cos(ar)*z;
//
//	//
//	x = this->NLRITB[4].m_posXYZW[0];
//	z = this->NLRITB[4].m_posXYZW[2];
//	this->NLRITB[4].m_posXYZW[0] = cos(ar)*x - sin(ar)*z;
//	this->NLRITB[4].m_posXYZW[2] = sin(ar)*x + cos(ar)*z;
//
//	return true;
//
//}
//
//int CFiducial::rotateZr(double ar)
//{
//	//check condition;
//	//double ar = angle*0.017453293;
//	double x, y;//temporal;
//	x = this->NLRITB[1].m_posXYZW[0];
//	y = this->NLRITB[1].m_posXYZW[1];
//	this->NLRITB[1].m_posXYZW[0] = cos(ar)*x - sin(ar)*y;
//	this->NLRITB[1].m_posXYZW[1] = sin(ar)*x + cos(ar)*y;
//
//	x = this->NLRITB[2].m_posXYZW[0];
//	y = this->NLRITB[2].m_posXYZW[1];
//	this->NLRITB[2].m_posXYZW[0] = cos(ar)*x - sin(ar)*y;
//	this->NLRITB[2].m_posXYZW[1] = sin(ar)*x + cos(ar)*y;
//
//	x = this->NLRITB[0].m_posXYZW[0];
//	y = this->NLRITB[0].m_posXYZW[1];
//	this->NLRITB[0].m_posXYZW[0] = cos(ar)*x - sin(ar)*y;
//	this->NLRITB[0].m_posXYZW[1] = sin(ar)*x + cos(ar)*y;
//
//	x = this->NLRITB[3].m_posXYZW[0];
//	y = this->NLRITB[3].m_posXYZW[1];
//	this->NLRITB[3].m_posXYZW[0] = cos(ar)*x - sin(ar)*y;
//	this->NLRITB[3].m_posXYZW[1] = sin(ar)*x + cos(ar)*y;
//
//	//
//	x = this->NLRITB[5].m_posXYZW[0];
//	y = this->NLRITB[5].m_posXYZW[1];
//	this->NLRITB[5].m_posXYZW[0] = cos(ar)*x - sin(ar)*y;
//	this->NLRITB[5].m_posXYZW[1] = sin(ar)*x + cos(ar)*y;
//
//	//
//	x = this->NLRITB[4].m_posXYZW[0];
//	y = this->NLRITB[4].m_posXYZW[1];
//	this->NLRITB[4].m_posXYZW[0] = cos(ar)*x - sin(ar)*y;
//	this->NLRITB[4].m_posXYZW[1] = sin(ar)*x + cos(ar)*y;
//
//	return true;
//}
//
