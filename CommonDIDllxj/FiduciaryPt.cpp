// FiduciaryPt.cpp: implementation of the CFiduciaryPt class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "FiduciaryPt.h"
#include <math.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
//C3DOperationMatrixxj CFiduciaryPt::m_3dOMX;

CFiduciaryPt::CFiduciaryPt()
: m_bDrawFiducial2DOverlap(FALSE)
, m_nFiducialSize2D(6)
, m_sName(_T(""))
{
  	this->reset();
}

CFiduciaryPt::~CFiduciaryPt()
{

}

int CFiduciaryPt::reset()
{
	for(int i=0; i < 4; i++){
		this->m_posXYZW[i] = 0;
		this->m_dirXYZW[i] = 0;
		this->m_vctXYRD[i] = 0;
		this->m_clrRGBA[i] = 0;
	}
	//
	this->m_bSet = false;
	this->m_uDrawShape = DFSP_SPHERE;
	this->m_bDrawFiducial2DOverlap = true;
	this->m_fFiducialSize3D = 10;
	this->m_nFiducialSize2D = 6;

	this->m_sName.Empty();

	return true;
}

int CFiduciaryPt::setFidPtPosition(double nx, double ny, double nz)
{
	this->m_posXYZW[0] = nx;
	this->m_posXYZW[1] = ny;
	this->m_posXYZW[2] = nz;

	return true;
}


int CFiduciaryPt::shiftFidPtPosition(double nx, double ny, double nz)
{
	this->m_posXYZW[0] += nx;
	this->m_posXYZW[1] += ny;
	this->m_posXYZW[2] += nz;

	return true;
}
int CFiduciaryPt::dirXYZ2vctXYRD(const double x, const double y, double z, double& xv,double& yv,double& rr, double& rd)
{

	//1. calculate normalized direction for coils;
	double  v = ::sqrt(x*x + y*y + z*z);
 
	//2. calculate openGL/D3D rotation 
	 //Determine the Rotation Angle
	 if(0.0 == v){
		 xv = 0;
		 yv = 0;
		 rr = 0;
		 rd = 0;
		 return false;
	 }

	 static double r2d = 57.29577951;//(180)/3.1415926538;//(PI);
	 if(0.0 == z){
		 z = 0.0001;
	 }	
	 double ax = acos( z/v ); // rotation angle
	 if ( z <= 0.0 ) ax = -ax;

	 //Determine the Axis of Rotation
	 xv = -y*z;
	 yv = +x*z;
	 rr = ax;///r2d;
	 rd = r2d*x;

	 return true;
}
int CFiduciaryPt::setFidPtDirRxy(double x, double y, double z)
{
	double n = sqrt(x*x + y*y + z*z);
	if(n <= 0) return false;
	this->m_dirXYZW[0] = x/n;
	this->m_dirXYZW[1] = y/n;
	this->m_dirXYZW[2] = z/n;
	dirXYZ2vctXYRD(x,y,z,m_vctXYRD[0],m_vctXYRD[1],m_vctXYRD[2],m_vctXYRD[3]);

	return true;
}

int CFiduciaryPt::setFidPtDirRxy4Pos(void)
{
	double x= this->m_posXYZW[0];
	double y= this->m_posXYZW[1];
	double z= this->m_posXYZW[2];
	return this->setFidPtDirRxy(x,y,z);
}

int CFiduciaryPt::setFidPtVctXYRD4DirXYZ(void)
{
	double x = m_dirXYZW[0];
	double y = m_dirXYZW[1];
	double z = m_dirXYZW[2];
	double n = sqrt(x*x + y*y + z*z);
	if(n <= 0) return false;
	this->m_dirXYZW[0] = x/n;
	this->m_dirXYZW[1] = y/n;
	this->m_dirXYZW[2] = z/n;
	dirXYZ2vctXYRD(x,y,z,m_vctXYRD[0],m_vctXYRD[1],m_vctXYRD[2],m_vctXYRD[3]);

	return true;
}
