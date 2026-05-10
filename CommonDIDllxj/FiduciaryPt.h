#pragma once

#include "Spherexj.h"
//
#define	 DRWORG_MODE_2D2D_LFTTOP0 0	 //To show 2D image in 2D, the left top is the origin
#define	 DRWORG_MODE_3D2D_RCTCNT0 1  //To show 3D image	in 2D, the rectangle center is the origin;

#define MIX_FIDUCIAL_PT_NASION 0  //nasion
#define MIX_FIDUCIAL_PT_LFTEAR 1  //left ear
#define MIX_FIDUCIAL_PT_RITEAR 2  //right ear
#define MIX_FIDUCIAL_PT_INIONB 3  //inion back;
#define MIX_FIDUCIAL_PT_TOPUP  4
#define MIX_FIDUCIAL_PT_BOTTOM 5
 
//draw type;
#define DFSP_SPHERE 1
#define DFSP_CUBE   2
#define DFSP_CROSS  3  //old as point	POINT
#define DFSP_SPHLIN 4  //SPHERE and a line;

class AFX_EXT_CLASS CFiduciaryPt  
{
public:
	CFiduciaryPt();
	virtual ~CFiduciaryPt();

public:
 	double m_posXYZW[4];//position/location;
 	double m_dirXYZW[4];//direction /orientationin X,Y,Z;
	double m_vctXYRD[4];//3D vector XY rotation in Radian and degreee (for D3D/OpenGL);
 	double m_clrRGBA[4];//color
	BOOL m_bSet;
	UINT m_uDrawShape;
	BOOL m_bDrawFiducial2DOverlap;
	double m_fFiducialSize3D;
	int m_nFiducialSize2D;
	CString m_sName;
private:

public:
	static int dirXYZ2vctXYRD(const double x, const double y, double z, double& xv,double& yv,double& rr, double& rd);

public:
	int reset();
	int setFidPtPosition(double nx, double ny, double nz);
	int setFidPtDirRxy(double x, double y, double z);
	int shiftFidPtPosition(double nx, double ny, double nz);
	int setFidPtDirRxy4Pos(void);
	int setFidPtVctXYRD4DirXYZ(void);
};
////	//does not work
//	static int dirXYZ2vctXYRD01(const double x, const double y,double z, double& xv,double& yv,double& rr, double& rd);

////int CFiduciaryPt::dirXYZ2vctXYRD01(const double x, const double y,double z, double& xv,double& yv,double& rr, double& rd)
//{
//	//by default, OpenGL/D3D is in Z direction, can't be zero;
//	if(0.0 == z){
//		z = 0.0001; //1.0e-3;
//	}	
//
//	//1. calculate normalized direction for coils;
//	double  v = ::sqrt(x*x + y*y + z*z);
//
//	//2. calculate openGL/D3D rotation 
// 	//Determine the Rotation Angle
//	if(0.0 == v){
//		xv = 0;
//		yv = 0;
//		rr = 0;
//		rd = 0;
//		return false;
//	}
//
//	double r2d = 57.29577951;//180/PI
//	double zero = 1.0e-3;
//	double ax = 0.0;
//	if (fabs(z) < zero){
//		ax =  acos( x/v ); // rotation angle in x-y plane
//		if ( x <= 0.0 ) ax = -ax;
//	}else{
//		ax = acos( z/v ); // rotation angle
//		if ( z <= 0.0 ) ax = -ax;
//	}
//	xv = -y*z;
//	yv = +x*z;
//	rr = ax;///r2d;
//	rd = r2d*x;
//
//
//	return true;
//}
//
//
////	int setLocat(double dX, double dY, double dZ);
////int CFiduciaryPt::setLocat(double dX, double dY, double dZ)
////{
////	this->m_posXYZW[0] =dX;
////	this->m_posXYZW[1] =dY;
////	this->m_posXYZW[2] =dZ;
////
////	return true;
////}
////
////#endif // !defined(AFX_FIDUCIARYPT_H__81960739_E919_4363_ADF2_6C21D190E436__INCLUDED_)
////// FiduciaryPt.h: interface for the CFiduciaryPt class.
//////
//////////////////////////////////////////////////////////////////////////
////
////#if !defined(AFX_FIDUCIARYPT_H__81960739_E919_4363_ADF2_6C21D190E436__INCLUDED_)
////#define AFX_FIDUCIARYPT_H__81960739_E919_4363_ADF2_6C21D190E436__INCLUDED_
////
////#if _MSC_VER > 1000
////#pragma once
////#endif // _MSC_VER > 1000//
////	int minusSphereCenter(double nx, double ny, double nz);
////
////int CFiduciaryPt::minusSphereCenter(double nx, double ny, double nz)
////{
////	this->m_vctXYRD[0] -= nx;
////	this->m_vctXYRD[1] -= ny;
////	this->m_vctXYRD[2] -= nz;
////
////	this->m_posXYZW[0] -= nx;
////	this->m_posXYZW[1] -= ny;
////	this->m_posXYZW[2] -= nz;
////
////	return true;
////}////	
////int CFiduciaryPt::shiftRotateME(CSpherexj* pLocation, CSpherexj * pRotation)
////{
////
////	double xa = m_posXYZW[0];
////	double ya = m_posXYZW[1];
////	double za = m_posXYZW[2];
////	double xb = m_posXYZW[0];
////	double yb = m_posXYZW[1];
////	double zb = m_posXYZW[2];
////	shiftRotate(xa,ya,za,pLocation,pRotation,xb,yb,zb);
////	m_posXYZW[0] = xb;
////	m_posXYZW[1] = yb;
////	m_posXYZW[2] = zb;
////	 //,
////	//if(pLocation){
////	//	xb += pLocation->m_XYZR[0];
////	//	yb += pLocation->m_XYZR[1];
////	//	zb += pLocation->m_XYZR[2];
////	//}
////	//if(pRotation){
////	//	//rotating X;
////	//	if(fabs(pRotation->m_XYZR[0]) > 0.0001){
////	//		double  xr = pRotation->m_XYZR[0] *0.017453293;
////	//		double y = yb;
////	//		double z = zb;
////	//		yb = cos(xr)*y - sin(xr)*z;
////	//		zb = sin(xr)*y + cos(xr)*z;
////	//	}
////	//	//rotating Y;
////	//	if(fabs(pRotation->m_XYZR[1])> 0.0001){
////	//		double  yr = pRotation->m_XYZR[1] *0.017453293;
////	//		double x = xb;
////	//		double z = zb;
////	//		xb = cos(yr)*x - sin(yr)*z;
////	//		zb = sin(yr)*x + cos(yr)*z;
////	//	}
////	//	//rotating Z;
////	//	if(fabs(pRotation->m_XYZR[2]) > 0.0001){
////	//		double  zr = pRotation->m_XYZR[2] *0.017453293;
////	//		double x = xb;
////	//		double y = yb;
////	//		xb = cos(zr)*x - sin(zr)*y;
////	//		yb = sin(zr)*x + cos(zr)*y;
////	//	}
////	//}
////
////	////give back;
////	//m_posXYZW[0] = xb;
////	//m_posXYZW[1] = yb;
////	//m_posXYZW[2] = zb;
////	return true;
////}
////
////	int shiftRotateME(CSpherexj* pLocation, CSpherexj * pRotation);
//
////	static int shiftRotatef(double xaf, double yaf, double zaf, CSpherexj* pLocation, CSpherexj * pRotation, double& xbf, double& ybf, double& zbf);
////	static int shiftRotate(double xa, double ya, double za, CSpherexj * pLocation, CSpherexj * pRotation, double& xb, double& yb, double& zb);
////
////int CFiduciaryPt::shiftRotatef(double xaf, double yaf, double zaf, CSpherexj* pLocation, CSpherexj * pRotation, double& xbf, double& ybf, double& zbf)
////{
////	double xa = xaf;
////	double ya = yaf;
////	double za = zaf;
////	double xb = xa;
////	double yb = ya;
////	double zb = za;
////	CFiduciaryPt::shiftRotate(xa,ya,za,pLocation,pRotation,xb,yb,zb);
////	xbf = xb;
////	ybf = yb;
////	zbf = zb;
////	return true;
////	/*
////	if(pLocation){
////		xb += pLocation->m_XYZR[0];
////		yb += pLocation->m_XYZR[1];
////		zb += pLocation->m_XYZR[2];
////	}
////	if(pRotation){
////		//rotating X;
////		if(fabs(pRotation->m_XYZR[0]) > 0.0001){
////			double  xr = pRotation->m_XYZR[0] *0.017453293;
////			double y = yb;
////			double z = zb;
////			yb = cos(xr)*y - sin(xr)*z;
////			zb = sin(xr)*y + cos(xr)*z;
////		}
////		//rotating Y;
////		if(fabs(pRotation->m_XYZR[1])> 0.0001){
////			double  yr = pRotation->m_XYZR[1] *0.017453293;
////			double x = xb;
////			double z = zb;
////			xb = cos(yr)*x - sin(yr)*z;
////			zb = sin(yr)*x + cos(yr)*z;
////		}
////		//rotating Z;
////		if(fabs(pRotation->m_XYZR[2]) > 0.0001){
////			double  zr = pRotation->m_XYZR[2] *0.017453293;
////			double x = xb;
////			double y = yb;
////			xb = cos(zr)*x - sin(zr)*y;
////			yb = sin(zr)*x + cos(zr)*y;
////		}
////	}
////	return true;*/
////}
////
////
////int CFiduciaryPt::shiftRotate(double xa, double ya, double za, CSpherexj* pLocation, CSpherexj * pRotation, double& xb, double& yb, double& zb)
////{
////
////	xb = xa;
////	yb = ya;
////	zb = za;
////	if(pLocation){
////		xb += pLocation->m_XYZR[0];
////		yb += pLocation->m_XYZR[1];
////		zb += pLocation->m_XYZR[2];
////	}
////	//if(pRotation){
////	//	return m_3dOMX.doTransRotatX(xb,yb,zb,NULL,pRotation,xb,yb,zb);
////	//}
////	//return true;
////	double epson = 0.0001;
////	if(pRotation){
////		//rotating X;
////		if(fabs(pRotation->m_XYZR[0]) > epson){
////			double  xr = pRotation->m_XYZR[0] *0.017453293;
////			double y = yb;
////			double z = zb;
////			yb = cos(xr)*y - sin(xr)*z;
////			zb = sin(xr)*y + cos(xr)*z;
////		}
////		//rotating Y;
////		if(fabs(pRotation->m_XYZR[1])> epson){
////			double  yr = pRotation->m_XYZR[1] *0.017453293;
////			double x = xb;
////			double z = zb;
////			xb = cos(yr)*x - sin(yr)*z;
////			zb = sin(yr)*x + cos(yr)*z;
////		}
////		//rotating Z;
////		if(fabs(pRotation->m_XYZR[2]) > epson){
////			double  zr = pRotation->m_XYZR[2] *0.017453293;
////			double x = xb;
////			double y = yb;
////			xb = cos(zr)*x - sin(zr)*y;
////			yb = sin(zr)*x + cos(zr)*y;
////		}
////	}
////	return true;
////
////	//double x = xa;
////	//double y = ya;
////	//double z = za;
////	//if(pLocation){
////	//	x += pLocation->m_XYZR[0];
////	//	y += pLocation->m_XYZR[1];
////	//	z += pLocation->m_XYZR[2];
////	//}
////	//if(pRotation){
////	//	return m_3dOMX.doTransRotatX(x,y,z,NULL,pRotation,xb,yb,zb);
////	//}else{
////	//	xb = x;
////	//	yb = y;
////	//	zb = z;
////	//	return true;
////	//}
////
////}
////
//
////#include "../GLxjDll/GLmaterialxj1Face.h" //jing
////#include "../GLxjDll/GLPointxj.h" //jing
////#include "..\GLopen\glut3_7_6\glut.h"              // Added by ClassView
//	//double m_posXYZW[0];
//	//double m_posXYZW[1];//y;
//	//double m_posXYZW[2];//z;
//	//double m_vctXYRD[0];
//	//double m_vctXYRD[1];
//	//double m_vctXYRD[2];
//	//double m_clrRGBA[0];
//	//double m_clrRGBA[1];
//	//double m_clrRGBA[2];
//	//double m_clrRGBA[3];
//
//	//static C3DOperationMatrixxj	 m_3dOMX;
