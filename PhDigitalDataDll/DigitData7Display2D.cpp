// DigitData7Display2D.cpp: implementation of the CDigitData7Display2D class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData7Display2D.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData7Display2D::CDigitData7Display2D()
{
	this->m_pWnd2DView = NULL;
	this->m_pWnd3DView = NULL;
	this->m_nDigitStage = DIGIT_STAGE_PRE;
}

CDigitData7Display2D::~CDigitData7Display2D()
{

}

int CDigitData7Display2D::updateLinkWnd()
{
	if(this->m_pWnd2DView){
		this->m_pWnd2DView->Invalidate(false);
	}
	if(this->m_pWnd3DView){
		this->m_pWnd3DView->Invalidate(false);
	}
		return true;

}

int CDigitData7Display2D::draw2DView(CDC *pDC, CRect Rxy, CRect Rxz, CRect Ryz)
{
	//Drawing X and Y;
	float zoomX = (Rxy.Width()/this->m_allDigitDataParm.ranX);
	float zoomY = (Rxy.Height()/this->m_allDigitDataParm.ranY);
	float h = Rxy.Height();
	for(int i=0; i< this->m_nShapePt; i++){
		int x =(int)(zoomX*(this->m_shapePts[i].m_ptA.m_fLX-this->m_allDigitDataParm.minX)) + Rxy.left - 1;
		int y = h - (int)(zoomY*(this->m_shapePts[i].m_ptA.m_fLY-this->m_allDigitDataParm.minY)) + Rxy.top -1;//Y is reverse on bitmap;
		pDC->FillSolidRect(x, y, 2, 2, 0x000000FF);
		//pDC->Ellipse(x, y, 3+x, 3+y);
	}
	
	//show fiducial;
	for(int i=0; i<= this->m_nFiducialPt; i++){
		int x =(int)(zoomX*(this->m_fiducialPts[i].m_ptA.m_fLX-this->m_allDigitDataParm.minX)) + Rxy.left - 1;
		int y = h - (int)(zoomY*(this->m_fiducialPts[i].m_ptA.m_fLY-this->m_allDigitDataParm.minY)) + Rxy.top -1;//Y is reverse on bitmap;
		COLORREF color = RGB(255,255,255);
		switch(i){
			case 0:
				color = 0x00FFFFFF & RGB(0,255,0);
				break;
			case 1:
				color = 0x00FFFFFF & RGB(255,0,0);
				break;
			case 2:
				color = 0x00FFFFFF & RGB(0,0,255);
				break;
			case 3:
				color = 0x00FFFFFF & RGB(255,255,0);
				break;
			case 4:
				color = 0x00FFFFFF & RGB(0,255,255);
				break;
			case 5:
				color = 0x00FFFFFF & RGB(255,0,255);
				break;
		}
		pDC->FillSolidRect(x, y, 4, 4, color);
	}
	//show electrodes;
	for(int i=0; i<this->m_nSensorPt; i++){
		int x =(int)(zoomX*(this->m_sensorPts[i].m_ptA.m_fLX-this->m_allDigitDataParm.minX)) + Rxy.left - 1;
		int y = h - (int)(zoomY*(this->m_sensorPts[i].m_ptA.m_fLY-this->m_allDigitDataParm.minY)) + Rxy.top -1;//Y is reverse on bitmap;
		pDC->FillSolidRect(x, y, 2, 2, 0x00FFFF00);
	}

 //Draw X and Z;
	float zoomZ = (Rxz.Height()/m_allDigitDataParm.ranZ);
	zoomX = (Rxz.Width()/m_allDigitDataParm.ranX);
	h = Rxz.Height();
	for(int i=0; i<= this->m_nFiducialPt; i++){
		int x =(int)(zoomX*(this->m_fiducialPts[i].m_ptA.m_fLX-this->m_allDigitDataParm.minX)) + Rxz.left - 1;
		int y =h-(int)(zoomZ*(this->m_fiducialPts[i].m_ptA.m_fLZ-this->m_allDigitDataParm.minZ)) + Rxz.top -1;//Y is reverse on bitmap;
		COLORREF color = RGB(255,255,255);
		switch(i){
			case 0:
				color = 0x00FFFFFF & RGB(0,255,0);
				break;
			case 1:
				color = 0x00FFFFFF & RGB(255,0,0);
				break;
			case 2:
				color = 0x00FFFFFF & RGB(0,0,255);
				break;
			case 3:
				color = 0x00FFFFFF & RGB(255,255,0);
				break;
			case 4:
				color = 0x00FFFFFF & RGB(0,255,255);
				break;
			case 5:
				color = 0x00FFFFFF & RGB(255,0,255);
				break;
		}
		pDC->FillSolidRect(x, y, 4, 4, color);
		
		
		//pDC->FillSolidRect(x, y, 4, 4, 0x0000FFFF);
	}
	for(int i=0; i<= this->m_nShapePt; i++){
		int x =(int)(zoomX*(this->m_shapePts[i].m_ptA.m_fLX-this->m_allDigitDataParm.minX)) + Rxz.left - 1;
		int y =h-(int)(zoomZ*(this->m_shapePts[i].m_ptA.m_fLZ-this->m_allDigitDataParm.minZ)) + Rxz.top -1;//Y is reverse on bitmap;
		pDC->FillSolidRect(x, y, 2, 2, 0x000000FF);
	}
	for(int i=0; i< this->m_nSensorPt; i++){
		int x =(int)(zoomX*(this->m_sensorPts[i].m_ptA.m_fLX-this->m_allDigitDataParm.minX)) + Rxz.left-1;
		int y =h-(int)(zoomZ*(this->m_sensorPts[i].m_ptA.m_fLZ-this->m_allDigitDataParm.minZ)) + Rxz.top-1;//Y is reverse on bitmap;
		pDC->FillSolidRect(x, y, 2, 2, 0x00FFFF00);
	}

 

	//Draw Y Z;
	zoomY = (Ryz.Width()/m_allDigitDataParm.ranY);
	zoomZ = (Ryz.Height()/m_allDigitDataParm.ranZ);
	h = Ryz.Height();
	for(int i=0; i<= this->m_nFiducialPt; i++){
		int x = (int)(zoomZ*(this->m_fiducialPts[i].m_ptA.m_fLZ-this->m_allDigitDataParm.minZ)) + Ryz.left - 1;//Y is reverse on bitmap;
		int y = h-(int)(zoomY*(this->m_fiducialPts[i].m_ptA.m_fLY-this->m_allDigitDataParm.minY)) + Ryz.top -1;
		COLORREF color = RGB(255,255,255);
		switch(i){
			case 0:
				color = 0x00FFFFFF & RGB(0,255,0);
				break;
			case 1:
				color = 0x00FFFFFF & RGB(255,0,0);
				break;
			case 2:
				color = 0x00FFFFFF & RGB(0,0,255);
				break;
			case 3:
				color = 0x00FFFFFF & RGB(255,255,0);
				break;
			case 4:
				color = 0x00FFFFFF & RGB(0,255,255);
				break;
			case 5:
				color = 0x00FFFFFF & RGB(255,0,255);
				break;
		}
		pDC->FillSolidRect(x, y, 4, 4, color);

		//pDC->FillSolidRect(x, y, 2, 2, 0x0000FFFF);
	}
	for(int i=0; i<= this->m_nShapePt; i++){
		int x = (int)(zoomZ*(this->m_shapePts[i].m_ptA.m_fLZ-this->m_allDigitDataParm.minZ)) + Ryz.left - 1;//Y is reverse on bitmap;
		int y = h-(int)(zoomY*(this->m_shapePts[i].m_ptA.m_fLY-this->m_allDigitDataParm.minY)) + Ryz.top -1;
		pDC->FillSolidRect(x, y, 2, 2, 0x000000FF);
	}
	for(int i=0; i<= this->m_nSensorPt; i++){
		int x = (int)(zoomZ*(this->m_sensorPts[i].m_ptA.m_fLZ-this->m_allDigitDataParm.minZ)) + Ryz.left - 1;//Y is reverse on bitmap;
		int y = h-(int)(zoomY*(this->m_sensorPts[i].m_ptA.m_fLY-this->m_allDigitDataParm.minY)) + Ryz.top -1;
		pDC->FillSolidRect(x, y, 2, 2, 0x00FF00FF);
	}

	return true;
}


int CDigitData7Display2D::autoFitData4Rnd(void)
{
	if(this->m_cfAutoFitData4Rnd){
		return this->m_cfAutoFitData4Rnd(this->m_pWnd3DView,true);
	}
 	return 0;
}
