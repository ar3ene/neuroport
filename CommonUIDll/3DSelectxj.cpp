#include "stdafx.h"
#include "3DSelectxj.h"

C3DSelectxj::C3DSelectxj()
{

	this->m_nD = 66;
	this->m_nH = 66;
	this->m_nW = 66;

	this->m_nX = 0;
	this->m_nY = 0;
	this->m_nZ = 0;

	this->m_bShowSelect = true;
	//
	//this->m_p3DRoot = NULL;

	this->m_dSpaceX = 1.0;
	this->m_dSpaceY = 1.0;
	this->m_dSpaceZ = 1.0;

	//high funciton;
	this->m_colorSelect = 0x000000FF;
	this->m_colorNonSelect = 0x00FF0000;
	this->m_uCutEdgeColorMode = CUTEDGE_COLOR_GRAY;
	this->m_colorFrame = 0xFFFFFFFF;
	//****************
	this->m_uMax = 4000;
	this->m_uMin = 0;
}

C3DSelectxj::~C3DSelectxj()
{

}



int C3DSelectxj::setDrawCutEdgeColor()
{
 	CColorDialog cd;
 	if(cd.DoModal() == IDOK){
 		this->m_colorCutEdge = cd.GetColor();
		return true;
	}
	return false;
}

C3DSelectxj& C3DSelectxj::operator =(const C3DSelectxj &adxj)
{
	this->m_nD = adxj.m_nD;
	this->m_nH = adxj.m_nH;
	this->m_nW = adxj.m_nW;
	this->m_nX = adxj.m_nX;
	this->m_nY = adxj.m_nY;
	this->m_nZ = adxj.m_nZ;
	this->m_bShowSelect = adxj.m_bShowSelect;

	this->m_dSpaceX = adxj.m_dSpaceX;
	this->m_dSpaceY = adxj.m_dSpaceY;
	this->m_dSpaceZ = adxj.m_dSpaceZ;

	//high funciton;
	this->m_colorSelect = adxj.m_colorSelect;
	this->m_colorNonSelect = adxj.m_colorNonSelect;
	this->m_uCutEdgeColorMode = adxj.m_uCutEdgeColorMode;
	this->m_colorFrame =adxj.m_colorFrame;
	//****************
	this->m_uMax = adxj.m_uMax;
	this->m_uMin = adxj.m_uMin;

	return *this;
}

bool C3DSelectxj::isSameSelection(C3DSelectxj* p3DSelectxj)
{
	if(this->m_nX != p3DSelectxj->m_nX) return false;
	if(this->m_nY != p3DSelectxj->m_nY) return false;
	if(this->m_nZ != p3DSelectxj->m_nZ) return false;
	if(this->m_nD != p3DSelectxj->m_nD) return false;
	if(this->m_nH != p3DSelectxj->m_nH) return false;
	if(this->m_nW != p3DSelectxj->m_nW) return false;
	//if(this->m_dSpaceX != p3DSelectxj->m_dSpaceX) return false;
	//if(this->m_dSpaceY != p3DSelectxj->m_dSpaceY)return  false;
	//if(this->m_dSpaceZ != p3DSelectxj->m_dSpaceZ) return false;
	return true;
}


int C3DSelectxj::serialize(CArchive& ar)
{
	DWORD version = 20050516;
	CString MWORD = "3DSelectxj";
	if (ar.IsStoring()){
		ar << MWORD;
		ar << version;
		this->serialize20050516(ar);
		ar.Flush();
	}else{
		ar >> MWORD;
		if(0 != MWORD.CompareNoCase(_T("3DSelectxj"))){//NEW VERSION;
			::AfxMessageBox(_T("Wrong selection file format or version "));
			return false;
		}
		ar >> version;
		switch(version){
		case 20050516:
			this->serialize20050516(ar);
			break;
		default:
			::AfxMessageBox(_T("Wrong selection file format or version "));
			return false;
		}
	}
	return true;
}

int C3DSelectxj::serialize20050516(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->m_nD;
		ar <<this->m_nH;
		ar <<this->m_nW;
		ar <<this->m_nX;
		ar <<this->m_nY;
		ar <<this->m_nZ;
		ar <<this->m_bShowSelect;
		ar <<this->m_dSpaceX;
		ar <<this->m_dSpaceY;
		ar <<this->m_dSpaceZ;
		ar <<this->m_colorSelect;
		ar <<this->m_colorNonSelect;
		ar <<this->m_uCutEdgeColorMode;
		ar <<this->m_colorFrame;
		ar <<this->m_uMax;
		ar <<this->m_uMin;
	}else{
		ar >> this->m_nD;
		ar >> this->m_nH;
		ar >> this->m_nW;
		ar >> this->m_nX;
		ar >> this->m_nY;
		ar >> this->m_nZ;
		ar >> this->m_bShowSelect;
		ar >> this->m_dSpaceX;
		ar >> this->m_dSpaceY;
		ar >> this->m_dSpaceZ;
		ar >> this->m_colorSelect;
		ar >> this->m_colorNonSelect;
		ar >> this->m_uCutEdgeColorMode;
		ar >> this->m_colorFrame;
		ar >> this->m_uMax;
		ar >> this->m_uMin;

	}
	return true;
}
int C3DSelectxj::getSelectRange(__int64& nXb, __int64& nXe, __int64& nYb, __int64& nYe, __int64& nZb, __int64& nZe)
{
	//this should be corresponding to drawing? not
	//because the size is not corresponding;
	nXb = (this->m_nX - this->m_nW/2);
	nXe = (this->m_nX + this->m_nW/2);
	nYb = (this->m_nY - this->m_nH/2);
	nYe = (this->m_nY + this->m_nH/2);
	nZb = (this->m_nZ - this->m_nD/2);
	nZe = (this->m_nZ + this->m_nD/2);


	return true;
}
int C3DSelectxj::getSelect8Pts4Draw(double& dXb, double& dXe, double& dYb, double& dYe, double& dZb, double& dZe)
{
	double xs,ys,zs;

	xs = this->m_dSpaceX;
	ys = this->m_dSpaceY;
	zs = this->m_dSpaceZ;

	dXb = (this->m_nX - this->m_nW/2)*xs;
	dXe = (this->m_nX + this->m_nW/2)*xs;

	dYb = (this->m_nY - this->m_nH/2)*ys;
	dYe = (this->m_nY + this->m_nH/2)*ys;

	dZb = (this->m_nZ - this->m_nD/2)*zs;
	dZe = (this->m_nZ + this->m_nD/2)*zs;

	return true;
}

int C3DSelectxj::getSelectResolution(double dResX, double dResY, double dResZ)
{
	dResX = this->m_dSpaceX;
	dResY = this->m_dSpaceY;
	dResZ = this->m_dSpaceZ;

	return true;
}

int C3DSelectxj::synLocation(C3DSelectxj* pSelectx)
{
	if(!pSelectx) return false;

	this->m_nX = (pSelectx->m_nX*pSelectx->m_dSpaceX)/this->m_dSpaceX;
	this->m_nY = (pSelectx->m_nY*pSelectx->m_dSpaceY)/this->m_dSpaceY;
	this->m_nZ = (pSelectx->m_nZ*pSelectx->m_dSpaceZ)/this->m_dSpaceZ;


	return true;
}

int C3DSelectxj::zoomSize(int nS)
{
	this->m_nW += nS;  if(m_nW < 2) m_nW = 2;
	this->m_nH += nS;  if(m_nH < 2) m_nH = 2;
	this->m_nD += nS;  if(m_nH < 2) m_nH = 2;

	return true;
}


int C3DSelectxj::setLocation(double location[3], double dSize)
{
	this->m_nX = (location[0])/this->m_dSpaceX;
	this->m_nY = (location[1])/this->m_dSpaceY;
	this->m_nZ = (location[2])/this->m_dSpaceZ;

	if(dSize > 0){
		this->m_nW = dSize*this->m_dSpaceX;
		this->m_nH = dSize*this->m_dSpaceY;
		this->m_nD = dSize*this->m_dSpaceZ;
	}

	return true;
 }
