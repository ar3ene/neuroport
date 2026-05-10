#pragma once
#include "coordinateprocess.h"

class AFX_EXT_CLASS CCoordinateProcess02MD : public CCoordinateProcess
{
public:
	CCoordinateProcess02MD(void);
	~CCoordinateProcess02MD(void);
public:
	static int setFidsXj2Ctf(const CFiducialxj& fidXj, CPoint3Du& na, CPoint3Du& le, CPoint3Du& re);
	static int setXjFid2CtfFid(const CFiducialxj& fidXj, Fid3Points& fidCtf);

	static int setFidsCtf2Xj(const CPoint3Du& na, const CPoint3Du& le, const CPoint3Du& re, CFiducialxj& fidXj);

	static int setPuCtf2XjA4(const CPoint3Du& Pctf, double Axj[4]);
};
	//int setCtfPts2XjFids(CFiducialxj* pFidx, CPoint3Du* pNa, CPoint3Du* pLe, CPoint3Du* pRe, CPoint3Du* pIn, CPoint3Du* pCz, CPoint3Du* pSpare);

 //int CMultiModalUtility::setCtfPts2XjFids(CFiducialxj* pFidx, CPoint3Du* pNa, CPoint3Du* pLe, CPoint3Du* pRe, CPoint3Du* pIn, CPoint3Du* pCz, CPoint3Du* pSpare)
 //{
	// if(!pFidx) return false;
	////ctf (matlab)->xj(openGL) : y->x; z->y; x->z; 

	// if(pNa){
	//	 pFidx->NLRITB[0].setFidPtPosition(pNa->c.y,pNa->c.z, pNa->c.x);
	// }
	// if(pLe){
	//	 pFidx->NLRITB[1].setFidPtPosition(pLe->c.y, pLe->c.z,pLe->c.x);
	// }
	// if(pRe){
	//	 pFidx->NLRITB[2].setFidPtPosition(pRe->c.y, pRe->c.z,pRe->c.x);
	// }
	// if(pIn){
	//	 pFidx->NLRITB[3].setFidPtPosition(pIn->c.y, pIn->c.z,pIn->c.x);
	// }
	// if(pCz){
	//	 pFidx->NLRITB[4].setFidPtPosition(pCz->c.y, pCz->c.z,pCz->c.x);
	// }
	// if(pSpare){
	//	 pFidx->NLRITB[5].setFidPtPosition(pSpare->c.y, pSpare->c.z,pSpare->c.x);
	// }


	// return true;
 //}

