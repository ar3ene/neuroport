#pragma once
#include <math.h>
#include "FiduciaryPtxj.h"	// Added by ClassView

class AFX_EXT_CLASS CFiducial  
{
public:
	CFiducial();
	virtual ~CFiducial();

public:
	CFiduciaryPtxj NLRITB[6];//nasion, left ear, right ear, innion, top, bottom;
	int m_nSetFdpTotal;
	BOOL m_bShowFiducialPoints;
	BOOL m_bFiducial2DOverlap;
	BOOL m_bMeasured;
	double m_fFiducialSize3D;
	int m_nFiducialSize2D;
	double m_fRadian;

public:
	int resetAllFiducialPt();
	int getLeftRightFiduciaryPtsCenter(double &fX, double &fY, double &fZ);
	int setAllFiducialSize3D(double ns);
	int setAllFiducialPtShap(UINT uShape);

	CFiduciaryPtxj* getFiducialNum(int i);

private:

public:
	int getTotalFiduciaryPts(bool bCheck);
	int setAllFiducialSize2D(int nSize);
	int setAllFiducial2DOverlap(BOOL bOverlap);
	double getFiducialPointsRadius(void);
	int setFiducialColorDefault(void);
	int setFidDirXYZ_vctXYRD_Std();
	int setFidDirXYZ_vctXYRD_Pos(void);
	int getFidPtsDimension(double& Xmin, double& Xmax, double& Ymin, double& Ymax, double& Zmin, double& Zmax);
	int setFidVctXYRD4DirXYZ(void);
};

//	int setFidVectXYRD(void);
 
//int CFiducial::setFidVectXYRD(void)
//{
//	//by default, the orientation is anterior <-> posterior;
//	//therefore, Z is alway 0, and the rotation degree take place;
//	//the X,Y will be used to create vector (x,y,0);
//	static double r2d = (180)/3.1415926538;//(PI);
//
//	//1. Nasion, rotate nothing; 
//	this->NLRITB[0].m_vctXYRD[0] = 0.0;
//	this->NLRITB[0].m_vctXYRD[1] = 0.0;
//	this->NLRITB[0].m_vctXYRD[2] = 0.0;
//	this->NLRITB[0].m_vctXYRD[3] = 0.0;
//
//	//2. left ear, rotate around Y axis (0,1,0) about -90 degree
//	this->NLRITB[1].m_vctXYRD[0] = 0.0;//right
//	this->NLRITB[1].m_vctXYRD[1] = 1.0;
//	this->NLRITB[1].m_vctXYRD[2] = -90.0/r2d; //90.0;
//	this->NLRITB[1].m_vctXYRD[3] = -90.0; //90.0;
//
//	//3. right ear, rotate around Y axis (0,1,0) about -90 degree
//	this->NLRITB[2].m_vctXYRD[0] = 0.0;
//	this->NLRITB[2].m_vctXYRD[1] = 1.0;//-90.0;//left
//	this->NLRITB[2].m_vctXYRD[2] = 90.0/r2d;
//	this->NLRITB[2].m_vctXYRD[3] = 90.0;
//
//	//4. back, no rotation;
//	this->NLRITB[3].m_vctXYRD[0] = 0.0;
//	this->NLRITB[3].m_vctXYRD[1] = 0.0;//back
//	this->NLRITB[3].m_vctXYRD[2] = 0.0;
//	this->NLRITB[3].m_vctXYRD[3] = 0.0;
//
//	//5. top, rotate around X axis (1,0,0) about -90 degree
//	this->NLRITB[4].m_vctXYRD[0] = 1.0;
//	this->NLRITB[4].m_vctXYRD[1] = 0.0;//top
//	this->NLRITB[4].m_vctXYRD[2] = -90.0/r2d;
//	this->NLRITB[4].m_vctXYRD[3] = -90.0;
//
//	//6. bottom, rotate around X axis (1,0,0) about -90 degree
//	this->NLRITB[5].m_vctXYRD[0] =  1.0;
//	this->NLRITB[5].m_vctXYRD[1] =  0.0; 
//	this->NLRITB[5].m_vctXYRD[2] =  90.0/r2d;
//	this->NLRITB[5].m_vctXYRD[2] =  90.0;
//
//	return true;
//}
//

//	int minusSphereCenter(double x, double y, double z);
//int CFiducial::minusSphereCenter(double x, double y, double z)
//{
//	return false;
//	/*
//	this->NLRITB[5].minusSphereCenter(x,y,z);
//	this->NLRITB[3].minusSphereCenter(x,y,z);
//	this->NLRITB[1].minusSphereCenter(x,y,z);
//	this->NLRITB[0].minusSphereCenter(x,y,z);
//	this->NLRITB[2].minusSphereCenter(x,y,z);
//	this->NLRITB[4].minusSphereCenter(x,y,z);
//	
//	this->m_vctXYRD[0] -= x;
//	this->m_vctXYRD[1] -= y;
//	this->m_vctXYRD[2] -= z;
//
//	this->NLRITB[5].m_posXYZW[0] -=x;
//	this->NLRITB[5].m_posXYZW[1] -=y;
//	this->NLRITB[5].m_posXYZW[2] -=z;
//
//	this->NLRITB[3].m_posXYZW[0] -=x;
//	this->NLRITB[3].m_posXYZW[1] -=y;
//	this->NLRITB[3].m_posXYZW[2] -=z;
//
//	this->NLRITB[1].m_posXYZW[0] -=x;
//	this->NLRITB[1].m_posXYZW[1] -=y;
//	this->NLRITB[1].m_posXYZW[2] -=z;
//
//	this->NLRITB[0].m_posXYZW[0] -=x;
//	this->NLRITB[0].m_posXYZW[1] -=y;
//	this->NLRITB[0].m_posXYZW[2] -=z;
//
//	this->NLRITB[2].m_posXYZW[0] -=x;
//	this->NLRITB[2].m_posXYZW[1] -=y;
//	this->NLRITB[2].m_posXYZW[2] -=z;
//
//	this->NLRITB[4].m_posXYZW[0] -=x;
//	this->NLRITB[4].m_posXYZW[1] -=y;
//	this->NLRITB[4].m_posXYZW[2] -=z;
//	*/
//}
//
//	int setFidPtPosition(double x, double y, double z);
   
//int CFiducial::setFidPtPosition(double x, double y, double z)
//{
//	return false;
///*	this->NLRITB[5].setFidPtPosition(x,y,z);
//	this->NLRITB[3].setFidPtPosition(x,y,z);
//	this->NLRITB[1].setFidPtPosition(x,y,z);
//	this->NLRITB[0].setFidPtPosition(x,y,z);
//	this->NLRITB[2].setFidPtPosition(x,y,z);
//	this->NLRITB[4].setFidPtPosition(x,y,z);
//
//	
//	double nx = x - this->m_vctXYRD[0];
//	double ny = y - this->m_vctXYRD[1];
//	double nz = z - this->m_vctXYRD[2];
//
//	this->NLRITB[5].m_posXYZW[0] +=nx;
//	this->NLRITB[5].m_posXYZW[1] +=ny;
//	this->NLRITB[5].m_posXYZW[2] +=nz;
//
//	this->NLRITB[3].m_posXYZW[0] +=nx;
//	this->NLRITB[3].m_posXYZW[1] +=ny;
//	this->NLRITB[3].m_posXYZW[2] +=nz;
//
//	this->NLRITB[1].m_posXYZW[0] +=nx;
//	this->NLRITB[1].m_posXYZW[1] +=ny;
//	this->NLRITB[1].m_posXYZW[2] +=nz;
//
//	this->NLRITB[0].m_posXYZW[0] +=nx;
//	this->NLRITB[0].m_posXYZW[1] +=ny;
//	this->NLRITB[0].m_posXYZW[2] +=nz;
//
//	this->NLRITB[2].m_posXYZW[0] +=nx;
//	this->NLRITB[2].m_posXYZW[1] +=ny;
//	this->NLRITB[2].m_posXYZW[2] +=nz;
//
//	this->NLRITB[4].m_posXYZW[0] +=nx;
//	this->NLRITB[4].m_posXYZW[1] +=ny;
//	this->NLRITB[4].m_posXYZW[2] +=nz;
//
//	this->m_vctXYRD[0] = x;
//	this->m_vctXYRD[1] = y;
//	this->m_vctXYRD[2] = z;
//	*/
//}
//

//	int shiftFidPtPosition(double x, double y, double z);
//int CFiducial::shiftFidPtPosition(double x, double y, double z)
//{
//	return false;
///*
//	this->NLRITB[5].shiftFidPtPosition(x,y,z);
//	this->NLRITB[3].shiftFidPtPosition(x,y,z);
//	this->NLRITB[1].shiftFidPtPosition(x,y,z);
//	this->NLRITB[0].shiftFidPtPosition(x,y,z);
//	this->NLRITB[2].shiftFidPtPosition(x,y,z);
//	this->NLRITB[4].shiftFidPtPosition(x,y,z);
//
//	 Nothing related to sphere center;
//	this->m_vctXYRD[0] -= x;
//	this->m_vctXYRD[1] -= y;
//	this->m_vctXYRD[2] -= z;
//	
//	this->NLRITB[5].m_posXYZW[0] -=x;
//	this->NLRITB[5].m_posXYZW[1] -=y;
//	this->NLRITB[5].m_posXYZW[2] -=z;
//
//	this->NLRITB[3].m_posXYZW[0] -=x;
//	this->NLRITB[3].m_posXYZW[1] -=y;
//	this->NLRITB[3].m_posXYZW[2] -=z;
//
//	this->NLRITB[1].m_posXYZW[0] -=x;
//	this->NLRITB[1].m_posXYZW[1] -=y;
//	this->NLRITB[1].m_posXYZW[2] -=z;
//
//	this->NLRITB[0].m_posXYZW[0] -=x;
//	this->NLRITB[0].m_posXYZW[1] -=y;
//	this->NLRITB[0].m_posXYZW[2] -=z;
//
//	this->NLRITB[2].m_posXYZW[0] -=x;
//	this->NLRITB[2].m_posXYZW[1] -=y;
//	this->NLRITB[2].m_posXYZW[2] -=z;
//
//	this->NLRITB[4].m_posXYZW[0] -=x;
//	this->NLRITB[4].m_posXYZW[1] -=y;
//	this->NLRITB[4].m_posXYZW[2] -=z;
//	//*/
//}
//
//
//


// // Fiducial.h: interface for the CFiducial class.
////
////////////////////////////////////////////////////////////////////////
//
//#if !defined(AFX_FIDUCIAL_H__9644737C_502A_43DA_BBB8_3A2851E3D915__INCLUDED_)
//#define AFX_FIDUCIAL_H__9644737C_502A_43DA_BBB8_3A2851E3D915__INCLUDED_
//
//
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000
//#endif // !defined(AFX_FIDUCIAL_H__9644737C_502A_43DA_BBB8_3A2851E3D915__INCLUDED_)
//
//	int dirXYZ2vctXYRD(void);
//int CFiducial::dirXYZ2vctXYRD(void)
//{
//	if(NLRITB[0].m_bSet){//suppose to be nasion
//		NLRITB[0].dirXYZ2vctXYRD(0,0,1);
//	}
//	if(NLRITB[1].m_bSet){//suppose to be nasion
//		NLRITB[1].dirXYZ2vctXYRD(1,0,0);
//	}
//	if(NLRITB[2].m_bSet){//suppose to be nasion
//		NLRITB[2].dirXYZ2vctXYRD(-1,0,0);
//	}
//	return true;
//}
 		//this->NLRITB[0].m_vctXYRD[0] = 0.0;
		//this->NLRITB[0].m_vctXYRD[1] = 0.0;//anterior
		//this->NLRITB[0].m_vctXYRD[2] = 1.0;

		//this->NLRITB[1].m_vctXYRD[0] = 0.0;//right
		//this->NLRITB[1].m_vctXYRD[1] = -1.0;
		//this->NLRITB[1].m_vctXYRD[2] = 0.0;

		//this->NLRITB[2].m_vctXYRD[0] = 0.0;
		//this->NLRITB[2].m_vctXYRD[1] = 1.0;//left
		//this->NLRITB[2].m_vctXYRD[2] = 0.0;

		//this->NLRITB[3].m_vctXYRD[0] = 0.0;
		//this->NLRITB[3].m_vctXYRD[1] = 0.0;//back
		//this->NLRITB[3].m_vctXYRD[2] = -1.0;

		//this->NLRITB[4].m_vctXYRD[0] = 1.0;
		//this->NLRITB[4].m_vctXYRD[1] = 0.0;//top
		//this->NLRITB[4].m_vctXYRD[2] = 0.0;

		//this->NLRITB[5].m_vctXYRD[0] = -1.0;
		//this->NLRITB[5].m_vctXYRD[1] =  0.0;//left
		//this->NLRITB[5].m_vctXYRD[2] =  0.0;

//	int shiftRotateME(CSpherexj* pLocation, CSpherexj* pRotation);
//int CFiducial::shiftRotateME(CSpherexj* pLocation, CSpherexj* pRotation)
//{
//	//
//	if(this->NLRITB[5].m_bSet){
//		this->NLRITB[5].shiftRotateME(pLocation,pRotation);
//	}
//
//	if(this->NLRITB[3].m_bSet){
//		this->NLRITB[3].shiftRotateME(pLocation,pRotation);
//	}
//
//	if(this->NLRITB[1].m_bSet){
//		this->NLRITB[1].shiftRotateME(pLocation,pRotation);
//	}
//
//	if(this->NLRITB[0].m_bSet){
//		this->NLRITB[0].shiftRotateME(pLocation,pRotation);
//	}
//
//	if(this->NLRITB[2].m_bSet){
//		this->NLRITB[2].shiftRotateME(pLocation,pRotation);
//	}
//
//	if(this->NLRITB[4].m_bSet){
//		this->NLRITB[4].shiftRotateME(pLocation,pRotation);
//	}
//
//	return true;
//}
//

//Point	_nominalNa;		//!< nominal position for Nasion( Spine, sternum ) coil
	//Point	_nominalLe;		//!< nominal position for Left  ear( hip ) coil
	//Point	_nominalRe;		//!< nominal position for Right ear( hip ) coil
	//Point	_nominalIn;		//!< nominal position for Inion coil
	//Point	_nominalCz;		//!< nominal position for Vertex coil
	//Point	_nominalSpare;	//!< nominal position for Spare coil