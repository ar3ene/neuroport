// Fiducial.cpp: implementation of the CFiducial class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Fiducial.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CFiducial::CFiducial()
: m_bShowFiducialPoints(true)
, m_nFiducialSize2D(6)
, m_bFiducial2DOverlap(FALSE)
{
	resetAllFiducialPt();
	//
	this->m_nSetFdpTotal = 0;
	this->m_fRadian = 0;
	this->m_fFiducialSize3D  = 6;//mm;
	this->m_bMeasured = false;

	//this->setFidDirXYZ_vctXYRD_Std(true);
	this->setFidDirXYZ_vctXYRD_Std();
	this->setFiducialColorDefault();
}

CFiducial::~CFiducial()
{

}

int CFiducial::resetAllFiducialPt()
{

	this->NLRITB[0].reset();
	this->NLRITB[0].m_posXYZW[2] = -1.0;//
	this->NLRITB[0].m_clrRGBA[2] = 1.0;
	this->NLRITB[0].m_sName = _T("Nasion");

	this->NLRITB[1].reset();
	this->NLRITB[1].m_posXYZW[0] = 1.0;//
	this->NLRITB[1].m_clrRGBA[1] = 1.0;//green;
	this->NLRITB[1].m_sName = _T("Left");

	this->NLRITB[2].reset();
	this->NLRITB[2].m_posXYZW[0] = -1.0;//
	this->NLRITB[2].m_clrRGBA[0] = 1.0;//red color;
	this->NLRITB[2].m_sName = _T("Right");

	this->NLRITB[3].reset();
	this->NLRITB[3].m_posXYZW[2] = 1.0;//
	this->NLRITB[3].m_clrRGBA[2] = 1.0;
	this->NLRITB[3].m_clrRGBA[1] = 1.0;
	this->NLRITB[3].m_sName = _T("Inion");

	this->NLRITB[4].reset();
	this->NLRITB[4].m_posXYZW[1] = 1.0;//
	this->NLRITB[4].m_clrRGBA[0] = 1.0;
	this->NLRITB[4].m_clrRGBA[2] = 1.0;
	this->NLRITB[4].m_sName = _T("Top");

	this->NLRITB[5].reset();
	this->NLRITB[4].m_posXYZW[1] = -1.0;//
	this->NLRITB[5].m_clrRGBA[1] = 1.0;
	this->NLRITB[5].m_clrRGBA[0] = 1.0;
	this->NLRITB[5].m_sName = _T("Bottom");


	this->m_nSetFdpTotal = 0;
	this->m_fRadian = 0;
	return true;
}


int CFiducial::setAllFiducialPtShap(UINT uShape)
{
	this->NLRITB[5].m_uDrawShape = uShape;
	this->NLRITB[3].m_uDrawShape = uShape;
	this->NLRITB[1].m_uDrawShape = uShape;
	this->NLRITB[0].m_uDrawShape = uShape;
	this->NLRITB[2].m_uDrawShape = uShape;
	this->NLRITB[4].m_uDrawShape = uShape;

	return true;
}

int CFiducial::setAllFiducial2DOverlap(BOOL bOverlap)
{
	this->NLRITB[5].m_bDrawFiducial2DOverlap = bOverlap;
	this->NLRITB[3].m_bDrawFiducial2DOverlap = bOverlap;
	this->NLRITB[1].m_bDrawFiducial2DOverlap = bOverlap;
	this->NLRITB[0].m_bDrawFiducial2DOverlap = bOverlap;
	this->NLRITB[2].m_bDrawFiducial2DOverlap = bOverlap;
	this->NLRITB[4].m_bDrawFiducial2DOverlap = bOverlap;
	this->m_bFiducial2DOverlap = bOverlap;

	return true;
}
int CFiducial::setAllFiducialSize3D(double ns)
{
	this->NLRITB[0].m_fFiducialSize3D = ns;
	this->NLRITB[1].m_fFiducialSize3D = ns;
	this->NLRITB[2].m_fFiducialSize3D = ns;//red color;
	this->NLRITB[3].m_fFiducialSize3D = ns;
	this->NLRITB[4].m_fFiducialSize3D = ns;
	this->NLRITB[5].m_fFiducialSize3D = ns;
	this->m_fFiducialSize3D = ns;
	return true;
}

int CFiducial::setAllFiducialSize2D(int nSize)
{
	this->NLRITB[2].m_nFiducialSize2D = nSize;
	this->NLRITB[5].m_nFiducialSize2D = nSize;
	this->NLRITB[3].m_nFiducialSize2D = nSize;
	this->NLRITB[1].m_nFiducialSize2D = nSize;
	this->NLRITB[0].m_nFiducialSize2D = nSize;
	this->NLRITB[2].m_nFiducialSize2D = nSize;
	this->NLRITB[4].m_nFiducialSize2D = nSize;
	this->m_nFiducialSize2D = nSize;
	return true;
}

int CFiducial::getLeftRightFiduciaryPtsCenter(double &fX, double &fY, double &fZ)
{
	//currently, we use left and right ear;
	if((this->NLRITB[1].m_bSet) && (this->NLRITB[2].m_bSet)){
		fX = (NLRITB[1].m_posXYZW[0] + NLRITB[2].m_posXYZW[0])/2.0;
		fY = (NLRITB[1].m_posXYZW[1] + NLRITB[2].m_posXYZW[1])/2.0;
		fZ = (NLRITB[1].m_posXYZW[2] + NLRITB[2].m_posXYZW[2])/2.0;
		return true;
	}
	return false;
}

CFiduciaryPtxj* CFiducial::getFiducialNum(int i)
{
	switch(i){
		case 0:
			return &this->NLRITB[1];
			break;
		case 1:
			return &this->NLRITB[2];
			break;
		case 2:
			return &this->NLRITB[0];
			break;
		case 3:
			return &this->NLRITB[3];
			break;
		case 4:
			return &this->NLRITB[4];
			break;
		case 5:
			return &this->NLRITB[5];
			break;
		default:
			return NULL;
	}
	return NULL;
}

int CFiducial::getTotalFiduciaryPts(bool bCheck)
{
	if(bCheck){
		this->m_nSetFdpTotal = 0;
		for(int i=0; i < 6; i++){
			if(NLRITB[i].m_bSet){
				this->m_nSetFdpTotal++;
			}
		}
	}

	return this->m_nSetFdpTotal;
}

double CFiducial::getFiducialPointsRadius(void)
{

	//this function assumes that 0->nasion; 1->left ear; 2->right ear;
	double r=0;
	if((this->NLRITB[0].m_bSet) &&
		(this->NLRITB[1].m_bSet) &&
		(this->NLRITB[2].m_bSet)){
		double x = fabs(this->NLRITB[1].m_posXYZW[0] - NLRITB[2].m_posXYZW[0]);
 		/*
		if(x > 0){
			::AfxMessageBox(_T("Is left and right reversed?"));
		}*/

		double z1 = fabs(this->NLRITB[0].m_posXYZW[2] - this->NLRITB[2].m_posXYZW[2]);
		double z2 = fabs(this->NLRITB[0].m_posXYZW[2] - this->NLRITB[1].m_posXYZW[2]);
		double z = (z1 + z2)/2.0;
		/*
		if(z > x){
			::AfxMessageBox(_T("Please check the fiducial points carefully!"));
		}
		*/
		r = (x + z)/2.0;
	
		return r;
	}
	
	return 0;
}


int CFiducial::setFiducialColorDefault(void)
{
	this->NLRITB[0].m_clrRGBA[0] = 0.0;
	this->NLRITB[0].m_clrRGBA[1] = 0.0;//blue;
	this->NLRITB[0].m_clrRGBA[2] = 1.0;
	this->NLRITB[0].m_clrRGBA[3] = 1.0;

	this->NLRITB[1].m_clrRGBA[0] = 0.0;
	this->NLRITB[1].m_clrRGBA[1] = 1.0;//green;
	this->NLRITB[1].m_clrRGBA[2] = 0.0;
	this->NLRITB[1].m_clrRGBA[3] = 1.0;

	this->NLRITB[2].m_clrRGBA[0] = 1.0;
	this->NLRITB[2].m_clrRGBA[1] = 0.0;//red;
	this->NLRITB[2].m_clrRGBA[2] = 0.0;
	this->NLRITB[2].m_clrRGBA[3] = 1.0;

	this->NLRITB[3].m_clrRGBA[0] = 0.0;
	this->NLRITB[3].m_clrRGBA[1] = 1.0;//cyn;
	this->NLRITB[3].m_clrRGBA[2] = 1.0;
	this->NLRITB[3].m_clrRGBA[3] = 1.0;

	this->NLRITB[4].m_clrRGBA[0] = 1.0;
	this->NLRITB[4].m_clrRGBA[1] = 1.0;//cyn;
	this->NLRITB[4].m_clrRGBA[2] = 0.0;
	this->NLRITB[4].m_clrRGBA[3] = 1.0;

	this->NLRITB[5].m_clrRGBA[0] = 1.0;
	this->NLRITB[5].m_clrRGBA[1] = 0.0;//cyn;
	this->NLRITB[5].m_clrRGBA[2] = 1.0;
	this->NLRITB[5].m_clrRGBA[3] = 1.0;

	return true;
 }

int CFiducial::setFidDirXYZ_vctXYRD_Std()
{

	NLRITB[0].setFidPtDirRxy(0,0,1);
	NLRITB[1].setFidPtDirRxy(1,0,0);
	NLRITB[2].setFidPtDirRxy(-1,0,0);
	NLRITB[3].setFidPtDirRxy(0,0,-1);
	NLRITB[4].setFidPtDirRxy(0,1,0);
	NLRITB[5].setFidPtDirRxy(0,-1,0);

	return true;


}

int CFiducial::setFidDirXYZ_vctXYRD_Pos(void)
{
	if((!NLRITB[0].m_bSet) || (!NLRITB[1].m_bSet)||(!NLRITB[2].m_bSet)){
		return this->setFidDirXYZ_vctXYRD_Std();
	}

	for(int i=0; i < 6; i++){
		this->NLRITB[i].setFidPtDirRxy4Pos();
	}

	return true;
}

int CFiducial::setFidVctXYRD4DirXYZ(void)
{
	for(int i=0; i < 6; i++){
		this->NLRITB[i].setFidPtVctXYRD4DirXYZ();
	}
	return true;
}

int CFiducial::getFidPtsDimension(double& Xmin, double& Xmax, double& Ymin, double& Ymax, double& Zmin, double& Zmax)
{
	Xmin=Xmax=Ymin=Ymax=Zmin=Zmax=0;
	BOOL bFirst = true;
	this->m_nSetFdpTotal = 0;
	for(int i=0; i < 6; i++){
		if(NLRITB[i].m_bSet){
			if(bFirst){
				Xmin=Xmax=NLRITB[i].m_posXYZW[0];
				Ymin=Ymax=NLRITB[i].m_posXYZW[1];
				Zmin=Zmax=NLRITB[i].m_posXYZW[2];
				bFirst = false;
			}else{
				if(NLRITB[i].m_posXYZW[0] < Xmin) Xmin = NLRITB[i].m_posXYZW[0];
				if(NLRITB[i].m_posXYZW[0] > Xmax) Xmax = NLRITB[i].m_posXYZW[0];
				if(NLRITB[i].m_posXYZW[1] < Ymin) Ymin = NLRITB[i].m_posXYZW[1];
				if(NLRITB[i].m_posXYZW[1] > Ymax) Ymax = NLRITB[i].m_posXYZW[1];
				if(NLRITB[i].m_posXYZW[2] < Zmin) Zmin = NLRITB[i].m_posXYZW[2];
				if(NLRITB[i].m_posXYZW[2] > Zmax) Zmax = NLRITB[i].m_posXYZW[2];
 			}
 			this->m_nSetFdpTotal++;
		}
	}
	return m_nSetFdpTotal;
}
