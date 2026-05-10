#include "stdafx.h"
#include "DataGridRect4Impedance.h"


CDataGridRect4Impedance::CDataGridRect4Impedance()
	: m_nCntSnsr2DNumb(0)
	, m_bSnsLocNml2Siz(0)
	, m_nCentralChnl(-1)
	, m_dGrdAbsMin(0)
{
	//1. flatten sensor location;
	this->m_nCntSnsr2DNumb = 0;
	this->m_pSnsrLocIndx2D = NULL;
	this->m_rngSnsrLoc2D.xb = 0;
	this->m_rngSnsrLoc2D.xe = 0;
	this->m_rngSnsrLoc2D.yb = 0;
	this->m_rngSnsrLoc2D.ye = 0;
	//this->m_rngDataVgrd.dMin = 0;
	//this->m_rngDataVgrd.dMax = 0;
	//this->m_rngDataVraw.dMin = 0;
	//this->m_rngDataVraw.dMax = 0;
	this->m_dGrdAbsMax = 0;
	this->m_dGrdAbsMin = 0;

	//2. sensor location matrix;
	this->m_nW = 0;
	this->m_nH = 0;        //size for grid == m_nCntSnsrLocMtxSiz
	//this->m_ppCntSnsrLocMtx = NULL;//square m_nW == m_nH = m_nCntSnsrLocMtxSiz;
	////3. sensor weight matrix;
	//this->m_ppSnsrWt4GridMtx = NULL;//square m_nW == m_nH = m_nCntSnsrLocMtxSiz;

	//4. Grid data;
	this->m_ppdDataGrd = 0; //size = m_nW*m_nH;
	this->m_nXb = 0;
	this->m_nXe = 0; //index: 0 -> m_nW-1
	this->m_nYb = 0;
	this->m_nYe = 0; //index: 0 -> m_nH-1;

	this->m_pdX = NULL;         //size = m_nW; coordinates;
	this->m_pdY = NULL;         //size = m_nH; coordinates;

	////5. Level;
	//this->m_nLvlNum = 0;
	//this->m_pLvlValue = NULL;
	this->m_nFindSnsrRadius = 10;
	this->m_dRawSnsLoc2CntMapZoom = 1;
	this->m_dStepX = 1.0;
	this->m_dStepY = 1.0;
	this->m_nPadCnt4Sns = 1;
}


CDataGridRect4Impedance::~CDataGridRect4Impedance()
{
	this->cleanDataGridRect();
	this->cleanSnsrLoc2D();
}

int CDataGridRect4Impedance::cleanDataGridRect(void)
{
	//sensor location;
	if (m_ppCntSnsrLocMtx) {
		for (int x = 0; x < m_nW; x++) {
			delete[]this->m_ppCntSnsrLocMtx[x];
			this->m_ppCntSnsrLocMtx[x] = NULL;
		}
		delete[]this->m_ppCntSnsrLocMtx;
	}
	this->m_ppCntSnsrLocMtx = NULL;

	////sensor wrights;
	//if (this->m_ppSnsrWt4GridMtx) {
	//	for (int row = 0; row < m_nW; row++) {
	//		for (int col = 0; col < m_nH; col++) {
	//			if (m_ppSnsrWt4GridMtx[row][col].pnChnlID) {
	//				delete[]m_ppSnsrWt4GridMtx[row][col].pnChnlID;
	//				m_ppSnsrWt4GridMtx[row][col].pnChnlID = NULL;
	//			}
	//			if (m_ppSnsrWt4GridMtx[row][col].pnCxcID) {
	//				delete[]m_ppSnsrWt4GridMtx[row][col].pnCxcID;
	//				m_ppSnsrWt4GridMtx[row][col].pnCxcID = NULL;
	//			}
	//			if (m_ppSnsrWt4GridMtx[row][col].pdWeight) {
	//				delete[]m_ppSnsrWt4GridMtx[row][col].pdWeight;
	//				m_ppSnsrWt4GridMtx[row][col].pdWeight = NULL;
	//			}
	//			this->m_ppSnsrWt4GridMtx[row][col].nTotal = 0;
	//		}
	//		delete[]this->m_ppSnsrWt4GridMtx[row];
	//		this->m_ppSnsrWt4GridMtx[row] = NULL;
	//	}
	//	delete[]this->m_ppSnsrWt4GridMtx;
	//	this->m_ppSnsrWt4GridMtx = NULL;
	//}

	if (this->m_pdX) {
		delete[]this->m_pdX; this->m_pdX = NULL;
	}
	if (this->m_pdY) {
		delete[]this->m_pdY; this->m_pdY = NULL;
	}
	//grid data;
	if (m_ppdDataGrd) {
		for (int x = 0; x < m_nW; x++) {
			delete[]this->m_ppdDataGrd[x];
			this->m_ppdDataGrd[x] = NULL;
		}
		delete[]this->m_ppdDataGrd;
	}
	this->m_ppdDataGrd = NULL;
	this->m_nW = 0;
	this->m_nH = 0;
	this->m_nXb = 0;
	this->m_nXe = 0;
	this->m_nYb = 0;
	this->m_nYe = 0;


	return true;
}

double** CDataGridRect4Impedance::initDataGridRect(int nW, int nH)
{
	if (nW <= 0) return NULL;
	if (nH <= 0) return NULL;

	////for sensor location in 2D;
	SPointImp** ppSLM = new SPointImp*[nW];//(SPointImp** )::malloc(nSize * sizeof(SPointImp*));
	if (NULL == ppSLM) {
		return false;
	}
	for (int x = 0; x < nW; x++) {
		ppSLM[x] = NULL;        //initialize it for free
	}

	for (int x = 0; x < nW; x++) {
		ppSLM[x] = new SPointImp[nH];//(SPointImp* )::malloc(nSize* sizeof(SPointImp));
		if (NULL == ppSLM[x]) {
			return false;
		}
	}
	this->m_ppCntSnsrLocMtx = ppSLM;

	//for sensor weights in 2D;

	//for (int row = 0; row < nW; row++) {
	//	ppCoefMatrix[row] = NULL;
	//}
 //	NmlSnsrWt4CntmpPxl**  ppCoefMatrix = new NmlSnsrWt4CntmpPxl*[nW];
	//if (NULL == ppCoefMatrix) {
	//	return false;
	//}
	//for (int row = 0; row < nW; row++) {
	//	// allocate space for each row of NmlSnsrWt4CntmpPxl
	//	ppCoefMatrix[row] = new NmlSnsrWt4CntmpPxl[nH];
	//	if (NULL == ppCoefMatrix[row]) {
	//		return false;
	//	}
	//	for (int col = 0; col < nH; col++) {
	//		ppCoefMatrix[row][col].nTotal = 0;
	//		ppCoefMatrix[row][col].pnChnlID = NULL;
	//		ppCoefMatrix[row][col].pnCxcID = NULL;
	//		ppCoefMatrix[row][col].pdWeight = NULL;
	//	}
	//}

	//this->m_ppSnsrWt4GridMtx = ppCoefMatrix;


	//coordinate;
	//keep the coordinate;
	double* pXc = new double[nW];
	if (NULL == pXc) {
		return false;
	}
	double* pYc = new double[nH];
	if (NULL == pYc) {
		return false;
	}
	this->m_pdX = pXc;
	this->m_pdY = pYc;


	//grid data;
	double** ppDG = new double*[nW];
	if (NULL == ppDG) {
		return NULL;
	}
	for (int x = 0; x < nW; x++) {
		ppDG[x] = new double[nH];
		if (NULL == ppDG[x]) {
			for (; x < nW; x++) {
				ppDG[x] = NULL;
			}
			m_nW = nW;
			m_ppdDataGrd = ppDG;
			cleanDataGridRect();
			return NULL;
		}
	}
	this->m_ppdDataGrd = ppDG;
	this->m_nW = nW;
	this->m_nH = nH;
	this->m_nXb = 0;
	this->m_nXe = nW - 1;
	this->m_nYb = 0;
	this->m_nYe = nH - 1;

	this->m_nCentralChnl = -1;

	return m_ppdDataGrd;
}

int CDataGridRect4Impedance::cleanSnsrLoc2D(void)
{
	if (this->m_pSnsrLocIndx2D) {
		delete this->m_pSnsrLocIndx2D;
		this->m_pSnsrLocIndx2D = NULL;
	}
	this->m_nCntSnsr2DNumb = 0;
	this->m_rngSnsrLoc2D.xb = 0;
	this->m_rngSnsrLoc2D.xe = 0;
	this->m_rngSnsrLoc2D.yb = 0;
	this->m_rngSnsrLoc2D.ye = 0;

	return true;
}

SnsrLocIndImp* CDataGridRect4Impedance::checkInitSnsrLoc2D(int nChl)
{
	if (this->m_nCntSnsr2DNumb != nChl) {
		delete[]this->m_pSnsrLocIndx2D;
		this->m_pSnsrLocIndx2D = NULL;
		this->m_nCntSnsr2DNumb = 0;
	}
	if (nChl <= 0) return NULL;

	if (NULL == this->m_pSnsrLocIndx2D) {
		SnsrLocIndImp* pSLI = new SnsrLocIndImp[nChl];
		if (!pSLI) {
			return NULL;
		}
		this->m_pSnsrLocIndx2D = pSLI;
		this->m_nCntSnsr2DNumb = nChl;
	} else {
		this->resetSnsrLoc2D();
	}

	return this->m_pSnsrLocIndx2D;
}

int CDataGridRect4Impedance::resetSnsrLoc2D(void)
{
	if (this->m_pSnsrLocIndx2D) {
		for (int i = 0; i < this->m_nCntSnsr2DNumb; i++) {
			this->m_pSnsrLocIndx2D[i].x = 0;
			this->m_pSnsrLocIndx2D[i].y = 0;
			this->m_pSnsrLocIndx2D[i].nChnlID = -1;
			this->m_pSnsrLocIndx2D[i].nCxcID = -1;
		}
	}

	this->m_nCentralChnl = -1;

	return true;
}

int CDataGridRect4Impedance::findCloesestSensor(int x, int y)
{
	int theClosestSensor = 0;
	int delta_x, delta_y, d;// i;
	int min_d = 1000000;
	double xValue, yValue;

	for (int i = 0; i< this->m_nCntSnsr2DNumb; i++) {
		xValue = m_pSnsrLocIndx2D[i].x;
		yValue = m_pSnsrLocIndx2D[i].y;

		// ignore any hidden sensors
		if (xValue >= HUGE_VAL || yValue >= HUGE_VAL) {
			continue;
		}

		delta_x = (int)xValue - x;
		delta_y = (int)yValue - y;

		d = delta_x*delta_x + delta_y*delta_y;

		if (d < min_d) {
			min_d = d;
			theClosestSensor = i;
		}
	}

	int r = int(sqrt((double)min_d));

	if (r < this->m_nFindSnsrRadius) {
		return theClosestSensor;
	} else {
		return -1;
	}

	return -1;
}

