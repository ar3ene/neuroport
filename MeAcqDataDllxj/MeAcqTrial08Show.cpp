#include "stdafx.h"
#include "MeAcqTrial08Show.h"


CMeAcqTrial08Show::CMeAcqTrial08Show()
{
}


CMeAcqTrial08Show::~CMeAcqTrial08Show()
{
}

double CMeAcqTrial08Show::getRadius1stCoilMaxMeg(bool bRecalculateCoilDim)
{
	if (bRecalculateCoilDim) {
		if (!this->getMeasureMegCoilADimension()) return  -1;
	}
	double rx = (m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax - m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin) / 2.0;
	double ry = (m_cntMap2DInfo4MEG.m_fMe3dCntMapYmax - m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin) / 2.0;
	double rz = (m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax - m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin) / 2.0;

	double rMax = rx;
	if (rMax < ry) rMax = ry;
	if (rMax < rz) rMax = rz;

	return rMax;
}

double CMeAcqTrial08Show::getRadiusElectrodeMaxEeg(bool bRecalculateCoilDim)
{
	if (bRecalculateCoilDim) {
		if (!this->getMeasureEegElctDimension()) return -1;// getMeasureMegCoilADimension()) - 1;
	}
	double rx = (m_cntMap2DInfo4EEG.m_fMe3dCntMapXmax - m_cntMap2DInfo4EEG.m_fMe3dCntMapXmin) / 2.0;
	double ry = (m_cntMap2DInfo4EEG.m_fMe3dCntMapYmax - m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin) / 2.0;
	double rz = (m_cntMap2DInfo4EEG.m_fMe3dCntMapZmax - m_cntMap2DInfo4EEG.m_fMe3dCntMapZmin) / 2.0;

	double rMax = rx;
	if (rMax < ry) rMax = ry;
	if (rMax < rz) rMax = rz;

	return rMax;
}

int CMeAcqTrial08Show::projectMegMeasureSns3Dto2Dstd(double fCntMapScale, bool bRecalculateCoilDim)
{
	/*
	Listing of function
	function [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%ELEC_3D_2D : Project Cartesian 3D coordinates to a 2D plane.
	%
	% [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%
	% Project 3D electrode positions onto a 2D plane, using
	% gnomonic projection, which draws a line from a point
	% halfway between equator and south pole, through electrode,
	% to a plane tangential to north pole.
	%
	% Given:  Set of 3D Cartesian coordinates (X,Y,Z with Z > 0)
	%         X,Y midpoint at 0
	%         Zrad is radius in Z
	%
	% See also elec_2d_3d.m
	%

	% Licence:  GNU GPL, no implied or express warranties
	% History:  10/1999, Chris Harvey
	%           07/2001, Darren.Weber@flinders.edu.au
	%                    - using matrix algebra rather than indexed looping
	%
	%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	rad = Zrad / 2;

	t = (Z + rad) * ( 1/rad );

	Xt = X .* t;
	Yt = Y .* t;

	*/
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;
	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;

	if (bRecalculateCoilDim) {
		if (this->getMeasureMegCoilADimension() <= 0) {
			if (IDNO == AfxMessageBox(_T("No MEG sensor!?, Continue?"), MB_YESNO)) {
				return false;
			}
		}
	}

	//1. make sure the midpoint of X, Y (Z at my system)  at Zero;
	double midX = (m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin) / 2.0;
	double midZ = (m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin) / 2.0;
	//2. Make sure Z (Y at my 3D system) > 0;
	double pdY = 0;
	if (m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin < 0) pdY = m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin*(-1);//make sure positive;

	double* pX = new double[nChl];
	double* pY = new double[nChl];
	double* pZ = new double[nChl];
	double Zrad = DBL_MIN;//0;
	CBscMagSnsxj* pCoil = NULL;
	for (int c = 0; c < nChl; c++) {//MEG measure, sensor;
		if (!ppChl[c]) continue;
		if (!ppChl[c]->isMEGMeasureChannel()) continue; //20140621

		CMEGSensorxj* pSns = ppChl[c]->getMEGSensorxj();
		if (NULL == pSns) continue;
		pCoil = pSns->getCoil(0);//first one;
		double x, y, z;
		pCoil->getCoilPositionD(x, y, z);
		pX[c] = x - midX;//x->x;
		pY[c] = z - midZ;//z->y;
		pZ[c] = y - pdY;  //y->z;
		if (pZ[c] > Zrad) Zrad = pZ[c];
	}

	//3. find rad;
	ASSERT(Zrad > 0); //top;
	//double rd = Zrad/2;
	int nTotalMeg = 0;
	double  f2DXmin = 0, f2DXmax = 0, f2DYmin = 0, f2DYmax = 0;
	double  t = 1;
	bool bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//project;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		//if(!ppChl[ii]->isMEGMeasureChannel()) continue;

		//changed 20140526 for spatial show and name coding;
		CMEGSensorxj* pSns = ppChl[ii]->getMEGSensorxj();
		if (NULL == pSns) continue;
		//t =  (pZ[ii]+rd)*(1/rd);
		t = 1 + pZ[ii] / Zrad;// (pZ[ii] + Zrad)/Zrad;//pZ[ii]);
		//TRACE(_T("project t:%f \n"), t);
		ppChl[ii]->m_dMegCntMap2Dx = pX[ii] / t;
		ppChl[ii]->m_dMegCntMap2Dy = pY[ii] / t;

		if (bFirst) {
			f2DXmin = ppChl[ii]->m_dMegCntMap2Dx;
			f2DXmax = ppChl[ii]->m_dMegCntMap2Dx;
			f2DYmin = ppChl[ii]->m_dMegCntMap2Dy;
			f2DYmax = ppChl[ii]->m_dMegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dMegCntMap2Dx < f2DXmin) f2DXmin = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dx > f2DXmax) f2DXmax = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dy < f2DYmin) f2DYmin = ppChl[ii]->m_dMegCntMap2Dy;
			if (ppChl[ii]->m_dMegCntMap2Dy > f2DYmax) f2DYmax = ppChl[ii]->m_dMegCntMap2Dy;
		}
		//TRACE(_T("ca:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
		nTotalMeg++;
	}
	if (nTotalMeg <= 0) {
		if (IDNO == AfxMessageBox(_T("No EEG channel!?, Continue?"), MB_YESNO)) {
			return false;
		}
	}

	double f2DXmin2 = 0, f2DXmax2 = 0, f2DYmin2 = 0, f2DYmax2 = 0;

	bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		//shift;
		ppChl[ii]->m_dMegCntMap2Dx -= f2DXmin;
		ppChl[ii]->m_dMegCntMap2Dy -= f2DYmin;
		////scale;
		ppChl[ii]->m_dMegCntMap2Dx /= fCntMapScale;//scale;
		ppChl[ii]->m_dMegCntMap2Dy /= fCntMapScale;//scale;
		//check ranges;
		if (bFirst) {
			f2DXmin2 = ppChl[ii]->m_dMegCntMap2Dx;
			f2DXmax2 = ppChl[ii]->m_dMegCntMap2Dx;
			f2DYmin2 = ppChl[ii]->m_dMegCntMap2Dy;
			f2DYmax2 = ppChl[ii]->m_dMegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dMegCntMap2Dx < f2DXmin2) f2DXmin2 = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dx > f2DXmax2) f2DXmax2 = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dy < f2DYmin2) f2DYmin2 = ppChl[ii]->m_dMegCntMap2Dy;
			if (ppChl[ii]->m_dMegCntMap2Dy > f2DYmax2) f2DYmax2 = ppChl[ii]->m_dMegCntMap2Dy;
		}
		//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
	}

	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmin = f2DXmin2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmax = f2DXmax2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmin = f2DYmin2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmax = f2DYmax2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapScale = fCntMapScale;

	this->m_bMegSnsr2dPlaneDone = true;
	delete[]pX;
	delete[]pY;
	delete[]pZ;

	return true;

	////make the dimension in X and Y direction;
	//double wd = (f2DXmax2-f2DXmin2);
	//double hd = (f2DYmax2-f2DYmin2);
	//double r = (hd/wd);
	//double f2DXmin3 = 0,f2DXmax3=0, f2DYmin3=0,f2DYmax3=0;
	//bFirst = true;
	//for(ii=0; ii < nChl;ii++){//shift the center;
	//	if(!ppChl[ii]) continue;
	//	if(!ppChl[ii]->isMEGMeasureChannel()) continue;//exclude bad		if(!ppChl[ii]->m_bGoodChannel) continue;

	//	//shift;
	//	ppChl[ii]->m_dMegCntMap2Dx *= r;// make x equal to y;

	//	//check ranges;
	//	if(bFirst){
	//		f2DXmin3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		f2DXmax3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		f2DYmin3 = ppChl[ii]->m_dMegCntMap2Dy;
	//		f2DYmax3 = ppChl[ii]->m_dMegCntMap2Dy;
	//		bFirst = false;
	//	}else{
	//		if(ppChl[ii]->m_dMegCntMap2Dx < f2DXmin3) f2DXmin3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		if(ppChl[ii]->m_dMegCntMap2Dx > f2DXmax3) f2DXmax3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		if(ppChl[ii]->m_dMegCntMap2Dy < f2DYmin3) f2DYmin3 = ppChl[ii]->m_dMegCntMap2Dy;
	//		if(ppChl[ii]->m_dMegCntMap2Dy > f2DYmax3) f2DYmax3 = ppChl[ii]->m_dMegCntMap2Dy;
	//	}
	//	//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
	//}
	////
}

int CMeAcqTrial08Show::projectEegMeasureElectrode3Dto2Dstd(double fCntMapScale, bool bRecalculateCoilDim)
{
	/*
	Listing of function
	function [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%ELEC_3D_2D : Project Cartesian 3D coordinates to a 2D plane.
	%
	% [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%
	% Project 3D electrode positions onto a 2D plane, using
	% gnomonic projection, which draws a line from a point
	% halfway between equator and south pole, through electrode,
	% to a plane tangential to north pole.
	%
	% Given:  Set of 3D Cartesian coordinates (X,Y,Z with Z > 0)
	%         X,Y midpoint at 0
	%         Zrad is radius in Z
	%
	% See also elec_2d_3d.m
	%

	% Licence:  GNU GPL, no implied or express warranties
	% History:  10/1999, Chris Harvey
	%           07/2001, Darren.Weber@flinders.edu.au
	%                    - using matrix algebra rather than indexed looping
	%
	%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	rad = Zrad / 2;

	t = (Z + rad) * ( 1/rad );

	Xt = X .* t;
	Yt = Y .* t;

	*/
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;
	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;

	if (bRecalculateCoilDim) {
		if (this->getMeasureEegElctDimension() <= 0) {
			if (IDNO == AfxMessageBox(_T("No EEG channel!?, Continue?"), MB_YESNO)) {
				return false;
			}
		}
	}

	//1. make sure the midpoint of X, Y (Z at my system)  at Zero;
	double midX = (m_cntMap2DInfo4EEG.m_fMe3dCntMapXmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapXmin) / 2.0;
	double midZ = (m_cntMap2DInfo4EEG.m_fMe3dCntMapZmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapZmin) / 2.0;
	//2. Make sure Z (Y at my 3D system) > 0;
	double pdY = 0;
	if (m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin < 0) pdY = m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin*(-1);//make sure positive;

	double* pX = new double[nChl];
	double* pY = new double[nChl];
	double* pZ = new double[nChl];
	double Zrad = DBL_MIN;//0;

	for (int c = 0; c < nChl; c++) {//MEG measure, sensor;
		if (!ppChl[c]) continue;
		if (!ppChl[c]->isEEGMeasureChannel()) continue;// isMEGMeasureChannel()) continue; //20140621

		CEEGelectrodexj* pElectrod = ppChl[c]->getEegElectrode(true);
		if (NULL == pElectrod) continue;
		double x, y, z;
		pElectrod->getElectrodePositionD(x, y, z);
		pX[c] = x - midX;//x->x;
		pY[c] = z - midZ;//z->y;
		pZ[c] = y - pdY;  //y->z;
		if (pZ[c] > Zrad) Zrad = pZ[c];
	}

	//3. find rad;
	ASSERT(Zrad > 0); //top;
	//double rd = Zrad/2;
	int nTotalEeg = 0;
	double  f2DXmin = 0, f2DXmax = 0, f2DYmin = 0, f2DYmax = 0;
	double  t = 1;
	bool bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//project;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isEEGMeasureChannel()) continue;

		CEEGelectrodexj* pElectrod = ppChl[ii]->getEegElectrode(true);
		if (NULL == pElectrod) continue;
		t = 1 + pZ[ii] / Zrad;// (pZ[ii] + Zrad)/Zrad;//pZ[ii]);
		//TRACE(_T("project t:%f \n"), t);
		ppChl[ii]->m_dEegCntMap2Dx = pX[ii] / t;
		ppChl[ii]->m_dEegCntMap2Dy = pY[ii] / t;

		if (bFirst) {
			f2DXmin = ppChl[ii]->m_dEegCntMap2Dx;
			f2DXmax = ppChl[ii]->m_dEegCntMap2Dx;
			f2DYmin = ppChl[ii]->m_dEegCntMap2Dy;
			f2DYmax = ppChl[ii]->m_dEegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dEegCntMap2Dx < f2DXmin) f2DXmin = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dx > f2DXmax) f2DXmax = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dy < f2DYmin) f2DYmin = ppChl[ii]->m_dEegCntMap2Dy;
			if (ppChl[ii]->m_dEegCntMap2Dy > f2DYmax) f2DYmax = ppChl[ii]->m_dEegCntMap2Dy;
		}
		//TRACE(_T("ca:%d (%f %f) \n"), ii, ppChl[ii]->m_dEegCntMap2Dx,ppChl[ii]->m_dEegCntMap2Dy);

		nTotalEeg++;
	}
	if (nTotalEeg <= 0) {
		if (IDNO == AfxMessageBox(_T("No EEG channel!?, Continue?"), MB_YESNO)) {
			return false;
		}
	}

	double f2DXmin2 = 0, f2DXmax2 = 0, f2DYmin2 = 0, f2DYmax2 = 0;

	bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isEEGMeasureChannel()) continue;
		//shift;
		ppChl[ii]->m_dEegCntMap2Dx -= f2DXmin;
		ppChl[ii]->m_dEegCntMap2Dy -= f2DYmin;
		////scale;
		ppChl[ii]->m_dEegCntMap2Dx /= fCntMapScale;//scale;
		ppChl[ii]->m_dEegCntMap2Dy /= fCntMapScale;//scale;
		//check ranges;
		if (bFirst) {
			f2DXmin2 = ppChl[ii]->m_dEegCntMap2Dx;
			f2DXmax2 = ppChl[ii]->m_dEegCntMap2Dx;
			f2DYmin2 = ppChl[ii]->m_dEegCntMap2Dy;
			f2DYmax2 = ppChl[ii]->m_dEegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dEegCntMap2Dx < f2DXmin2) f2DXmin2 = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dx > f2DXmax2) f2DXmax2 = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dy < f2DYmin2) f2DYmin2 = ppChl[ii]->m_dEegCntMap2Dy;
			if (ppChl[ii]->m_dEegCntMap2Dy > f2DYmax2) f2DYmax2 = ppChl[ii]->m_dEegCntMap2Dy;
		}
		//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dEegCntMap2Dx,ppChl[ii]->m_dEegCntMap2Dy);
	}

	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmin = f2DXmin2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmax = f2DXmax2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmin = f2DYmin2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmax = f2DYmax2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapScale = fCntMapScale;

	this->m_bEegElectrod2dPlaneDone = true;
	delete[]pX;
	delete[]pY;
	delete[]pZ;

	return true;
}

int CMeAcqTrial08Show::projectMegMeasureSns3Dto2Dpro(int nTotalChnlParam, int* pnGoodChnl)
{
	/*
	Listing of function
	function [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%ELEC_3D_2D : Project Cartesian 3D coordinates to a 2D plane.
	%
	% [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%
	% Project 3D electrode positions onto a 2D plane, using
	% gnomonic projection, which draws a line from a point
	% halfway between equator and south pole, through electrode,
	% to a plane tangential to north pole.
	%
	% Given:  Set of 3D Cartesian coordinates (X,Y,Z with Z > 0)
	%         X,Y midpoint at 0
	%         Zrad is radius in Z
	%
	% See also elec_2d_3d.m
	%

	% Licence:  GNU GPL, no implied or express warranties
	% History:  10/1999, Chris Harvey
	%           07/2001, Darren.Weber@flinders.edu.au
	%                    - using matrix algebra rather than indexed looping
	%
	%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	rad = Zrad / 2;

	t = (Z + rad) * ( 1/rad );

	Xt = X .* t;
	Yt = Y .* t;

	*/
	ASSERT(pnGoodChnl);
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;
	if (nTotalChnlParam != m_nTotalChannel) {
		::AfxMessageBox(_T("Bad channel setting error!"));
		return false;
	}

	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;

	//1. make sure the midpoint of X, Y (Z at my system)  at Zero;
	double midX = (m_cntMap2DInfo4MEG.m_fMe3dCntMapXmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapXmin) / 2.0;
	double midZ = (m_cntMap2DInfo4MEG.m_fMe3dCntMapZmax + m_cntMap2DInfo4MEG.m_fMe3dCntMapZmin) / 2.0;
	//2. Make sure Z (Y at my 3D system) > 0;
	double pdY = 0;
	if (m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin < 0) pdY = m_cntMap2DInfo4MEG.m_fMe3dCntMapYmin*(-1);//make sure positive;

	double* pX = new double[nChl];
	double* pY = new double[nChl];
	double* pZ = new double[nChl];
	double Zrad = DBL_MIN;//0;
	CBscMagSnsxj* pCoil = NULL;
	for (int c = 0; c < nChl; c++) {//MEG measure, sensor;
		if (!ppChl[c]) continue;
		if (!ppChl[c]->isMEGMeasureChannel()) continue; //20140621  MEG measuring channel;
		if (!pnGoodChnl[c]) continue;                   //20140714 //good channel

		CMEGSensorxj* pSns = ppChl[c]->getMEGSensorxj();
		if (NULL == pSns) continue;

		pCoil = pSns->getCoil(0);//first one;
		double x, y, z;
		pCoil->getCoilPositionD(x, y, z);
		pX[c] = x - midX;//x->x;
		pY[c] = z - midZ;//z->y;
		pZ[c] = y - pdY;  //y->z;
		if (pZ[c] > Zrad) Zrad = pZ[c];
	}

	//3. find rad;
	ASSERT(Zrad > 0); //top;
	Zrad *= 2.0;	 //  bug;

	double dRangeMin = -400;
	double dRangeMax = 400;

	BOOL bLimitRange = true;// 200;
	BOOL askLimitRange = true;
	//double rd = Zrad/2;
	double  f2DXmin = 0, f2DXmax = 0, f2DYmin = 0, f2DYmax = 0;
	double  t = 1;
	bool bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//project;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		if (!pnGoodChnl[ii]) continue;                   //20140714 //good channel

		//changed 20140526 for spatial show and name coding;
		CMEGSensorxj* pSns = ppChl[ii]->getMEGSensorxj();
		if (NULL == pSns) continue;
		//t =  (pZ[ii]+rd)*(1/rd);
		t = 1 + pZ[ii] / Zrad;// (pZ[ii] + Zrad)/Zrad;//pZ[ii]);
		//TRACE(_T("project t:%f \n"), t);
		double xx = pX[ii] / t;
		double yy = pY[ii] / t;
		if ((fabs(xx) > dRangeMax) || (abs(yy) > dRangeMax)) {
			if (bLimitRange) {
				if (askLimitRange) {
					if (IDYES == AfxMessageBox(_T("Limit contcour map size to 300 mm?"), MB_YESNO)) {
						bLimitRange = true;
						askLimitRange = false;
					}
				}
				if (bLimitRange) {
					if (xx > dRangeMax) xx = dRangeMax;
					if (xx < dRangeMin) xx = dRangeMin;
					if (yy > dRangeMax) yy = dRangeMax;
					if (yy < dRangeMin) yy = dRangeMin;
				}
			}
		}


		ppChl[ii]->m_dMegCntMap2Dx = xx;
		ppChl[ii]->m_dMegCntMap2Dy = yy;

		if (bFirst) {
			f2DXmin = ppChl[ii]->m_dMegCntMap2Dx;
			f2DXmax = ppChl[ii]->m_dMegCntMap2Dx;
			f2DYmin = ppChl[ii]->m_dMegCntMap2Dy;
			f2DYmax = ppChl[ii]->m_dMegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dMegCntMap2Dx < f2DXmin) f2DXmin = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dx > f2DXmax) f2DXmax = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dy < f2DYmin) f2DYmin = ppChl[ii]->m_dMegCntMap2Dy;
			if (ppChl[ii]->m_dMegCntMap2Dy > f2DYmax) f2DYmax = ppChl[ii]->m_dMegCntMap2Dy;
		}
		//TRACE(_T("ca:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
	}


	double f2DXmin2 = 0, f2DXmax2 = 0, f2DYmin2 = 0, f2DYmax2 = 0;

	bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		if (!pnGoodChnl[ii]) continue;                   //20140714 //good channel

		//shift;
		ppChl[ii]->m_dMegCntMap2Dx -= f2DXmin;
		ppChl[ii]->m_dMegCntMap2Dy -= f2DYmin;
		//////scale;
		//ppChl[ii]->m_dMegCntMap2Dx /= fCntMapScale;//scale;
		//ppChl[ii]->m_dMegCntMap2Dy /= fCntMapScale;//scale;
		//check ranges;
		if (bFirst) {
			f2DXmin2 = ppChl[ii]->m_dMegCntMap2Dx;
			f2DXmax2 = ppChl[ii]->m_dMegCntMap2Dx;
			f2DYmin2 = ppChl[ii]->m_dMegCntMap2Dy;
			f2DYmax2 = ppChl[ii]->m_dMegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dMegCntMap2Dx < f2DXmin2) f2DXmin2 = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dx > f2DXmax2) f2DXmax2 = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dy < f2DYmin2) f2DYmin2 = ppChl[ii]->m_dMegCntMap2Dy;
			if (ppChl[ii]->m_dMegCntMap2Dy > f2DYmax2) f2DYmax2 = ppChl[ii]->m_dMegCntMap2Dy;
		}
		//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
	}

	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmin = f2DXmin2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmax = f2DXmax2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmin = f2DYmin2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmax = f2DYmax2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapScale = 1.0;	//no scale;

	this->m_bMegSnsr2dPlaneDone = true;
	delete[]pX;
	delete[]pY;
	delete[]pZ;

	return true;

	////make the dimension in X and Y direction;
	//double wd = (f2DXmax2-f2DXmin2);
	//double hd = (f2DYmax2-f2DYmin2);
	//double r = (hd/wd);
	//double f2DXmin3 = 0,f2DXmax3=0, f2DYmin3=0,f2DYmax3=0;
	//bFirst = true;
	//for(ii=0; ii < nChl;ii++){//shift the center;
	//	if(!ppChl[ii]) continue;
	//	if(!ppChl[ii]->isMEGMeasureChannel()) continue;//exclude bad		if(!ppChl[ii]->m_bGoodChannel) continue;

	//	//shift;
	//	ppChl[ii]->m_dMegCntMap2Dx *= r;// make x equal to y;

	//	//check ranges;
	//	if(bFirst){
	//		f2DXmin3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		f2DXmax3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		f2DYmin3 = ppChl[ii]->m_dMegCntMap2Dy;
	//		f2DYmax3 = ppChl[ii]->m_dMegCntMap2Dy;
	//		bFirst = false;
	//	}else{
	//		if(ppChl[ii]->m_dMegCntMap2Dx < f2DXmin3) f2DXmin3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		if(ppChl[ii]->m_dMegCntMap2Dx > f2DXmax3) f2DXmax3 = ppChl[ii]->m_dMegCntMap2Dx;
	//		if(ppChl[ii]->m_dMegCntMap2Dy < f2DYmin3) f2DYmin3 = ppChl[ii]->m_dMegCntMap2Dy;
	//		if(ppChl[ii]->m_dMegCntMap2Dy > f2DYmax3) f2DYmax3 = ppChl[ii]->m_dMegCntMap2Dy;
	//	}
	//	//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
	//}
	////
}

int CMeAcqTrial08Show::projectEegMeasureSns3Dto2Dpro(int nTotalChnlParam, int* pnGoodChnl)
{
	/*
	Listing of function
	function [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%ELEC_3D_2D : Project Cartesian 3D coordinates to a 2D plane.
	%
	% [Xt,Yt] = elec_3d_2d(X,Y,Z,Zrad)
	%
	% Project 3D electrode positions onto a 2D plane, using
	% gnomonic projection, which draws a line from a point
	% halfway between equator and south pole, through electrode,
	% to a plane tangential to north pole.
	%
	% Given:  Set of 3D Cartesian coordinates (X,Y,Z with Z > 0)
	%         X,Y midpoint at 0
	%         Zrad is radius in Z
	%
	% See also elec_2d_3d.m
	%

	% Licence:  GNU GPL, no implied or express warranties
	% History:  10/1999, Chris Harvey
	%           07/2001, Darren.Weber@flinders.edu.au
	%                    - using matrix algebra rather than indexed looping
	%
	%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

	rad = Zrad / 2;

	t = (Z + rad) * ( 1/rad );

	Xt = X .* t;
	Yt = Y .* t;

	*/
	ASSERT(pnGoodChnl);
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;
	if (nTotalChnlParam != m_nTotalChannel) {
		::AfxMessageBox(_T("Bad channel setting error!"));
		return false;
	}

	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;

	//1. make sure the midpoint of X, Y (Z at my system)  at Zero;
	double midX = (m_cntMap2DInfo4EEG.m_fMe3dCntMapXmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapXmin) / 2.0;
	double midZ = (m_cntMap2DInfo4EEG.m_fMe3dCntMapZmax + m_cntMap2DInfo4EEG.m_fMe3dCntMapZmin) / 2.0;
	//2. Make sure Z (Y at my 3D system) > 0;
	double pdY = 0;
	if (m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin < 0) pdY = m_cntMap2DInfo4EEG.m_fMe3dCntMapYmin*(-1);//make sure positive;

	double* pX = new double[nChl];
	double* pY = new double[nChl];
	double* pZ = new double[nChl];
	double Zrad = DBL_MIN;//0;

	for (int c = 0; c < nChl; c++) {//MEG measure, sensor;
		if (!ppChl[c]) continue;
		if (!ppChl[c]->isEEGMeasureChannel()) continue; //20140621  MEG measuring channel;
		if (!pnGoodChnl[c]) continue;                   //20140714 //good channel

		CEEGelectrodexj* pElectrod = ppChl[c]->getEegElectrode(true);
		if (NULL == pElectrod) continue;

		double x, y, z;
		pElectrod->getElectrodePositionD(x, y, z);
		pX[c] = x - midX;//x->x;
		pY[c] = z - midZ;//z->y;
		pZ[c] = y - pdY;  //y->z;
		if (pZ[c] > Zrad) Zrad = pZ[c];
	}

	//3. find rad;
	//double rd = Zrad/2;
	ASSERT(Zrad > 0); //top;
	Zrad *= 2.0;	 //  bug?;

	double dRangeMin = -400;
	double dRangeMax = 400;

	BOOL bLimitRange = true;// 200;
	BOOL askLimitRange = true;


	double  f2DXmin = 0, f2DXmax = 0, f2DYmin = 0, f2DYmax = 0;
	double  t = 1;
	bool bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//project;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isEEGMeasureChannel()) continue;
		if (!pnGoodChnl[ii]) continue;                   //20140714 //good channel

		//changed 20140526 for spatial show and name coding;
		CEEGelectrodexj* pElectrod = ppChl[ii]->getEegElectrode(true);
		if (NULL == pElectrod) continue;
		t = 1 + pZ[ii] / Zrad;// (pZ[ii] + Zrad)/Zrad;//pZ[ii]);
		//TRACE(_T("project t:%f \n"), t);

		double xx = pX[ii] / t;
		double yy = pY[ii] / t;
		if ((fabs(xx) > dRangeMax) || (abs(yy) > dRangeMax)) {
			if (bLimitRange) {
				if (askLimitRange) {
					if (IDYES == AfxMessageBox(_T("Limit contcour map size to 300 mm?"), MB_YESNO)) {
						bLimitRange = true;
						askLimitRange = false;
					}
				}
				if (bLimitRange) {
					if (xx > dRangeMax) xx = dRangeMax;
					if (xx < dRangeMin) xx = dRangeMin;
					if (yy > dRangeMax) yy = dRangeMax;
					if (yy < dRangeMin) yy = dRangeMin;
				}
			}
		}

		ppChl[ii]->m_dEegCntMap2Dx = xx;// pX[ii] / t;
		ppChl[ii]->m_dEegCntMap2Dy = yy;// pY[ii] / t;

		if (bFirst) {
			f2DXmin = ppChl[ii]->m_dEegCntMap2Dx;
			f2DXmax = ppChl[ii]->m_dEegCntMap2Dx;
			f2DYmin = ppChl[ii]->m_dEegCntMap2Dy;
			f2DYmax = ppChl[ii]->m_dEegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dEegCntMap2Dx < f2DXmin) f2DXmin = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dx > f2DXmax) f2DXmax = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dy < f2DYmin) f2DYmin = ppChl[ii]->m_dEegCntMap2Dy;
			if (ppChl[ii]->m_dEegCntMap2Dy > f2DYmax) f2DYmax = ppChl[ii]->m_dEegCntMap2Dy;
		}
		//TRACE(_T("ca:%d (%f %f) \n"), ii, ppChl[ii]->m_dEegCntMap2Dx,ppChl[ii]->m_dEegCntMap2Dy);
	}


	double f2DXmin2 = 0, f2DXmax2 = 0, f2DYmin2 = 0, f2DYmax2 = 0;

	bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isEEGMeasureChannel()) continue;
		if (!pnGoodChnl[ii]) continue;                   //20140714 //good channel

		//shift;
		ppChl[ii]->m_dEegCntMap2Dx -= f2DXmin;
		ppChl[ii]->m_dEegCntMap2Dy -= f2DYmin;
		//////scale;
		//ppChl[ii]->m_dEegCntMap2Dx /= fCntMapScale;//scale;
		//ppChl[ii]->m_dEegCntMap2Dy /= fCntMapScale;//scale;
		//check ranges;
		if (bFirst) {
			f2DXmin2 = ppChl[ii]->m_dEegCntMap2Dx;
			f2DXmax2 = ppChl[ii]->m_dEegCntMap2Dx;
			f2DYmin2 = ppChl[ii]->m_dEegCntMap2Dy;
			f2DYmax2 = ppChl[ii]->m_dEegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dEegCntMap2Dx < f2DXmin2) f2DXmin2 = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dx > f2DXmax2) f2DXmax2 = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dy < f2DYmin2) f2DYmin2 = ppChl[ii]->m_dEegCntMap2Dy;
			if (ppChl[ii]->m_dEegCntMap2Dy > f2DYmax2) f2DYmax2 = ppChl[ii]->m_dEegCntMap2Dy;
		}
		//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dEegCntMap2Dx,ppChl[ii]->m_dEegCntMap2Dy);
	}

	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmin = f2DXmin2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmax = f2DXmax2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmin = f2DYmin2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmax = f2DYmax2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapScale = 1.0;	//no scale;

	this->m_bEegElectrod2dPlaneDone = true;
	delete[]pX;
	delete[]pY;
	delete[]pZ;

	return true;

	////make the dimension in X and Y direction;
	//double wd = (f2DXmax2-f2DXmin2);
	//double hd = (f2DYmax2-f2DYmin2);
	//double r = (hd/wd);
	//double f2DXmin3 = 0,f2DXmax3=0, f2DYmin3=0,f2DYmax3=0;
	//bFirst = true;
	//for(ii=0; ii < nChl;ii++){//shift the center;
	//	if(!ppChl[ii]) continue;
	//	if(!ppChl[ii]->isMEGMeasureChannel()) continue;//exclude bad		if(!ppChl[ii]->m_bGoodChannel) continue;

	//	//shift;
	//	ppChl[ii]->m_dEegCntMap2Dx *= r;// make x equal to y;

	//	//check ranges;
	//	if(bFirst){
	//		f2DXmin3 = ppChl[ii]->m_dEegCntMap2Dx;
	//		f2DXmax3 = ppChl[ii]->m_dEegCntMap2Dx;
	//		f2DYmin3 = ppChl[ii]->m_dEegCntMap2Dy;
	//		f2DYmax3 = ppChl[ii]->m_dEegCntMap2Dy;
	//		bFirst = false;
	//	}else{
	//		if(ppChl[ii]->m_dEegCntMap2Dx < f2DXmin3) f2DXmin3 = ppChl[ii]->m_dEegCntMap2Dx;
	//		if(ppChl[ii]->m_dEegCntMap2Dx > f2DXmax3) f2DXmax3 = ppChl[ii]->m_dEegCntMap2Dx;
	//		if(ppChl[ii]->m_dEegCntMap2Dy < f2DYmin3) f2DYmin3 = ppChl[ii]->m_dEegCntMap2Dy;
	//		if(ppChl[ii]->m_dEegCntMap2Dy > f2DYmax3) f2DYmax3 = ppChl[ii]->m_dEegCntMap2Dy;
	//	}
	//	//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dEegCntMap2Dx,ppChl[ii]->m_dEegCntMap2Dy);
	//}
	////
}

int CMeAcqTrial08Show::projectMegCart3DCoilTo2DPlanVsm(void)
{
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;
	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;
	double  f2DXmin = 0, f2DXmax = 0, f2DYmin = 0, f2DYmax = 0;
	bool bFirst = true;
	CBscMagSnsxj* pCoil = NULL;
	for (int c = 0; c < nChl; c++) {//project;
		if (!ppChl[c]) continue;
		if (!ppChl[c]->isMEGMeasureChannel()) continue;//should be measuring channels?
		pCoil = ppChl[c]->getMEGCoilxj(0);//m_snsr.getCoil(0);//first one;
		if (!pCoil) continue;
		double x, y, z, x2d, y2d;
		pCoil->getCoilPositionD(x, y, z);
		pCoil->flatten3Dto2D(x, z, y, x2d, y2d);//here, y and z changed?
		ppChl[c]->m_dMegCntMap2Dx = x2d;
		ppChl[c]->m_dMegCntMap2Dy = y2d;
		if (bFirst) {
			f2DXmin = ppChl[c]->m_dMegCntMap2Dx;
			f2DXmax = ppChl[c]->m_dMegCntMap2Dx;
			f2DYmin = ppChl[c]->m_dMegCntMap2Dy;
			f2DYmax = ppChl[c]->m_dMegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[c]->m_dMegCntMap2Dx < f2DXmin) f2DXmin = ppChl[c]->m_dMegCntMap2Dx;
			if (ppChl[c]->m_dMegCntMap2Dx > f2DXmax) f2DXmax = ppChl[c]->m_dMegCntMap2Dx;
			if (ppChl[c]->m_dMegCntMap2Dy < f2DYmin) f2DYmin = ppChl[c]->m_dMegCntMap2Dy;
			if (ppChl[c]->m_dMegCntMap2Dy > f2DYmax) f2DYmax = ppChl[c]->m_dMegCntMap2Dy;
		}

	}


	double f2DXmin2 = 0, f2DXmax2 = 0, f2DYmin2 = 0, f2DYmax2 = 0;

	bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		//shift;
		ppChl[ii]->m_dMegCntMap2Dx -= f2DXmin;
		ppChl[ii]->m_dMegCntMap2Dy -= f2DYmin;
		////scale;
		ppChl[ii]->m_dMegCntMap2Dx /= 1;//fCntMapScale;//scale;
		ppChl[ii]->m_dMegCntMap2Dy /= 1;//fCntMapScale;//scale;
		//check ranges;
		if (bFirst) {
			f2DXmin2 = ppChl[ii]->m_dMegCntMap2Dx;
			f2DXmax2 = ppChl[ii]->m_dMegCntMap2Dx;
			f2DYmin2 = ppChl[ii]->m_dMegCntMap2Dy;
			f2DYmax2 = ppChl[ii]->m_dMegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dMegCntMap2Dx < f2DXmin2) f2DXmin2 = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dx > f2DXmax2) f2DXmax2 = ppChl[ii]->m_dMegCntMap2Dx;
			if (ppChl[ii]->m_dMegCntMap2Dy < f2DYmin2) f2DYmin2 = ppChl[ii]->m_dMegCntMap2Dy;
			if (ppChl[ii]->m_dMegCntMap2Dy > f2DYmax2) f2DYmax2 = ppChl[ii]->m_dMegCntMap2Dy;
		}
		//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dMegCntMap2Dx,ppChl[ii]->m_dMegCntMap2Dy);
	}

	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmin = f2DXmin2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmax = f2DXmax2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmin = f2DYmin2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmax = f2DYmax2;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapScale = 1;//fCntMapScale;

	this->m_bMegSnsr2dPlaneDone = true;

	return true;
}

int CMeAcqTrial08Show::projectEegCart3DCoilTo2DPlanVsm(void)
{
	if (!this->m_ppMDChannelxj) return false;
	if (m_nTotalChannel <= 1) return false;
	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;
	double  f2DXmin = 0, f2DXmax = 0, f2DYmin = 0, f2DYmax = 0;
	bool bFirst = true;
	CEEGelectrodexj* pElectrode = NULL;
	for (int c = 0; c < nChl; c++) {//project;
		if (!ppChl[c]) continue;
		if (!ppChl[c]->isEEGMeasureChannel()) continue;//should be measuring channels?
		pElectrode = ppChl[c]->getEegElectrode(true);// 
		if (!pElectrode) continue;
		double x, y, z, x2d, y2d;
		pElectrode->getElectrodePositionD(x, y, z);
		pElectrode->flatten3Dto2D(x, z, y, x2d, y2d);//here, y and z changed?

		ppChl[c]->m_dEegCntMap2Dx = x2d;
		ppChl[c]->m_dEegCntMap2Dy = y2d;
		if (bFirst) {
			f2DXmin = ppChl[c]->m_dEegCntMap2Dx;
			f2DXmax = ppChl[c]->m_dEegCntMap2Dx;
			f2DYmin = ppChl[c]->m_dEegCntMap2Dy;
			f2DYmax = ppChl[c]->m_dEegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[c]->m_dEegCntMap2Dx < f2DXmin) f2DXmin = ppChl[c]->m_dEegCntMap2Dx;
			if (ppChl[c]->m_dEegCntMap2Dx > f2DXmax) f2DXmax = ppChl[c]->m_dEegCntMap2Dx;
			if (ppChl[c]->m_dEegCntMap2Dy < f2DYmin) f2DYmin = ppChl[c]->m_dEegCntMap2Dy;
			if (ppChl[c]->m_dEegCntMap2Dy > f2DYmax) f2DYmax = ppChl[c]->m_dEegCntMap2Dy;
		}

	}


	double f2DXmin2 = 0, f2DXmax2 = 0, f2DYmin2 = 0, f2DYmax2 = 0;

	bFirst = true;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		//shift;
		ppChl[ii]->m_dEegCntMap2Dx -= f2DXmin;
		ppChl[ii]->m_dEegCntMap2Dy -= f2DYmin;
		////scale;
		ppChl[ii]->m_dEegCntMap2Dx /= 1;//fCntMapScale;//scale;
		ppChl[ii]->m_dEegCntMap2Dy /= 1;//fCntMapScale;//scale;
		//check ranges;
		if (bFirst) {
			f2DXmin2 = ppChl[ii]->m_dEegCntMap2Dx;
			f2DXmax2 = ppChl[ii]->m_dEegCntMap2Dx;
			f2DYmin2 = ppChl[ii]->m_dEegCntMap2Dy;
			f2DYmax2 = ppChl[ii]->m_dEegCntMap2Dy;
			bFirst = false;
		} else {
			if (ppChl[ii]->m_dEegCntMap2Dx < f2DXmin2) f2DXmin2 = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dx > f2DXmax2) f2DXmax2 = ppChl[ii]->m_dEegCntMap2Dx;
			if (ppChl[ii]->m_dEegCntMap2Dy < f2DYmin2) f2DYmin2 = ppChl[ii]->m_dEegCntMap2Dy;
			if (ppChl[ii]->m_dEegCntMap2Dy > f2DYmax2) f2DYmax2 = ppChl[ii]->m_dEegCntMap2Dy;
		}
		//TRACE(_T("cb:%d (%f %f) \n"), ii, ppChl[ii]->m_dEegCntMap2Dx,ppChl[ii]->m_dEegCntMap2Dy);
	}

	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmin = f2DXmin2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmax = f2DXmax2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmin = f2DYmin2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmax = f2DYmax2;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapScale = 1;//fCntMapScale;

	this->m_bEegElectrod2dPlaneDone = true;

	return true;
}

bool CMeAcqTrial08Show::isMegSnsr2dPlaneDone(void)
{
	return m_bMegSnsr2dPlaneDone;
}

bool CMeAcqTrial08Show::isEegElectrod2dPlaneDone(void)
{
	return  m_bEegElectrod2dPlaneDone;// m_bMegSnsr2dPlaneDone;
}

int CMeAcqTrial08Show::scanMegMeasureSns2Dsz(double dSize)
{
	ASSERT((dSize > 10) && (dSize < 1000));
	if (!m_bMegSnsr2dPlaneDone) {
		::AfxMessageBox(_T("Please compute sensor 2D position first!"));
		return false;
	}

	double dSzX = m_cntMap2DInfo4MEG.m_f2dCntMapXmax - m_cntMap2DInfo4MEG.m_f2dCntMapXmin;
	double dSzY = m_cntMap2DInfo4MEG.m_f2dCntMapYmax - m_cntMap2DInfo4MEG.m_f2dCntMapYmin;
	double dSzM = (dSzX > dSzY) ? dSzX : dSzY;
	if (dSzM <= 0) return false;

	double fCntMapScale = dSize / dSzM;


	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isMEGMeasureChannel()) continue;
		//if(!pnGoodChnl[ii]) continue;                   //20140714 //good channel

		//////scale;
		ppChl[ii]->m_dMegCntMap2Dx *= fCntMapScale;//scale;
		ppChl[ii]->m_dMegCntMap2Dy *= fCntMapScale;//scale;

	}

	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmin *= fCntMapScale;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapXmax *= fCntMapScale;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmin *= fCntMapScale;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapYmax *= fCntMapScale;
	this->m_cntMap2DInfo4MEG.m_f2dCntMapScale = fCntMapScale;	//no scale;

	return true;

}

int CMeAcqTrial08Show::scanEegMeasureSns2Dsz(double dSize)
{
	ASSERT((dSize > 10) && (dSize < 1000));
	if (!m_bEegElectrod2dPlaneDone) {
		::AfxMessageBox(_T("Please compute EEG electrode 2D position first!"));
		return false;
	}

	double dSzX = m_cntMap2DInfo4EEG.m_f2dCntMapXmax - m_cntMap2DInfo4EEG.m_f2dCntMapXmin;
	double dSzY = m_cntMap2DInfo4EEG.m_f2dCntMapYmax - m_cntMap2DInfo4EEG.m_f2dCntMapYmin;
	double dSzM = (dSzX > dSzY) ? dSzX : dSzY;
	if (dSzM <= 0) return false;

	double fCntMapScale = dSize / dSzM;


	int nChl = this->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = this->m_ppMDChannelxj;
	for (int ii = 0; ii < nChl; ii++) {//shift the center, so that x > 0 and y > 0; they can be used for CDC paint;
		if (!ppChl[ii]) continue;
		if (!ppChl[ii]->isEEGMeasureChannel()) continue;
		//if(!pnGoodChnl[ii]) continue;                   //20140714 //good channel

		//////scale;
		ppChl[ii]->m_dEegCntMap2Dx *= fCntMapScale;//scale;
		ppChl[ii]->m_dEegCntMap2Dy *= fCntMapScale;//scale;

	}

	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmin *= fCntMapScale;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapXmax *= fCntMapScale;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmin *= fCntMapScale;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapYmax *= fCntMapScale;
	this->m_cntMap2DInfo4EEG.m_f2dCntMapScale = fCntMapScale;	//no scale;

	return true;

}

int CMeAcqTrial08Show::getChnlLoci_PhycVirt(int nChnl, bool bMegMeas, int nCoil, double* pLoci, double* pDir)
{
	if (nChnl < 0) return NULL;
	if (!pLoci) return false;
	//if(!pDir) return false;
	pLoci[0] = pLoci[1] = pLoci[2] = 0;
	if (pDir) {
		pDir[0] = pDir[1] = pDir[2] = 0;
	}

	//physcal MEG sensor or source sensor ;
	if (nChnl < m_nTotalChannel) {//physical sensor;
		if ((this->m_nTotalChannel > 0) && (this->m_ppMDChannelxj)) {
			if (!m_ppMDChannelxj[nChnl]) return false;
			if (bMegMeas) {
				if (!this->m_ppMDChannelxj[nChnl]->isMEGMeasureChannel()) return false;
			} else {
				if (!this->m_ppMDChannelxj[nChnl]->isMEGChannel()) return false;
			}
			CBscMagSnsxj* pCoil = m_ppMDChannelxj[nChnl]->getMEGCoilxj(nCoil);//m_snsr.getCoil(nCoil);
			if (!pCoil) false;
			pCoil->getCoilPositionD(pLoci[0], pLoci[1], pLoci[2]);
			if (pDir) {
				pCoil->getCoilVctXYRr(pDir[0], pDir[1], pDir[2]);
			}
			return true;
			//return this->m_ppMDChannelxj[nChnl]->m_pData;
		}
	}
	return false;
}

int CMeAcqTrial08Show::codeSnsLocation2Name(void)
{

	//get dimension in 2D (3D may not work?)
	//this->getMeasureCoilADimension();
	if (!this->m_bMegSnsr2dPlaneDone) {
		this->projectMegMeasureSns3Dto2Dstd(2, true);
	}

	//let's divide by four
	double dXh = (m_cntMap2DInfo4MEG.m_f2dCntMapXmax - m_cntMap2DInfo4MEG.m_f2dCntMapXmin) / 2;
	double dYh = (m_cntMap2DInfo4MEG.m_f2dCntMapYmax - m_cntMap2DInfo4MEG.m_f2dCntMapYmin) / 2;

	double dXsgm = (m_cntMap2DInfo4MEG.m_f2dCntMapXmax - m_cntMap2DInfo4MEG.m_f2dCntMapXmin) / 4;
	double dYsgm = (m_cntMap2DInfo4MEG.m_f2dCntMapYmax - m_cntMap2DInfo4MEG.m_f2dCntMapYmin) / 4;
	double dMid = 10;
	//double dFront = -dYsgm, dTmpR = -dXsgm;

	//only set all MEG sensor;
	CString sCode;
	for (int c = 0; c < this->m_nTotalChannel; c++) {
		if (!this->m_ppMDChannelxj[c]) continue;
		if (this->m_ppMDChannelxj[c]->isMEGMeasureChannel()) { //x direction in 2D only available for measured sensors; 
			//isMEGChannel()){	

			if (fabs(this->m_ppMDChannelxj[c]->m_dMegCntMap2Dx - dXh) < dMid) { //middle
				sCode = "MZ";
			} else if ((this->m_ppMDChannelxj[c]->m_dMegCntMap2Dx - dXh) > 0) {//left
				sCode = "ML";
			} else {										         //right;
				sCode = "MR";
			}

			//y direction in 2D
			if (fabs(this->m_ppMDChannelxj[c]->m_dMegCntMap2Dx - dXh) > dXsgm) {//temporal
				sCode += "T";
			} else {
				//y direction in 2D: 
				if ((this->m_ppMDChannelxj[c]->m_dMegCntMap2Dy - dYh) <	0) { //	frontal, center,
					if (fabs(this->m_ppMDChannelxj[c]->m_dMegCntMap2Dy - dYh) > dYsgm) {
						sCode += "F";
					} else {
						sCode += "C";
					}
				} else { // parietal and occipital;
					if (fabs(this->m_ppMDChannelxj[c]->m_dMegCntMap2Dy - dYh) > dYsgm) {
						sCode += "O";
					} else {
						sCode += "P";
					}
				}
			}

			this->m_ppMDChannelxj[c]->m_sNameShow = this->m_ppMDChannelxj[c]->m_sNameRaw;
			this->m_ppMDChannelxj[c]->m_sNameShow.Replace(_T("MEG"), sCode);
		}
	}

	return true;
}

int CMeAcqTrial08Show::neuromagNum2name(void)
{
	CString right[100][3];
	for (int i = 0; i < 3; i++) {
		right[0][i].Format(_T("112%d"), i);
		right[1][i].Format(_T("113%d"), i);

		right[0][i].Format(_T("121%d"), i);
		right[1][i].Format(_T("122%d"), i);
		right[1][i].Format(_T("123%d"), i);
		right[1][i].Format(_T("124%d"), i);

		right[1][i].Format(_T("131%d"), i);
		right[1][i].Format(_T("132%d"), i);
		right[1][i].Format(_T("133%d"), i);
		right[1][i].Format(_T("134%d"), i);

		right[1][i].Format(_T("222%d"), i);

		right[1][i].Format(_T("241%d"), i);
		right[1][i].Format(_T("242%d"), i);
		right[1][i].Format(_T("243%d"), i);
		right[1][i].Format(_T("244%d"), i);

		right[1][i].Format(_T("252%d"), i);
		right[1][i].Format(_T("253%d"), i);

		right[1][i].Format(_T("261%d"), i);
		right[1][i].Format(_T("262%d"), i);
		right[1][i].Format(_T("263%d"), i);
		right[1][i].Format(_T("264%d"), i);
	}

	CString left[100][3];
	for (int i = 0; i < 3; i++) {
		left[0][i].Format(_T("031%d"), i);
		left[1][i].Format(_T("032%d"), i);
		left[0][i].Format(_T("033%d"), i);
		left[1][i].Format(_T("034%d"), i);

		left[0][i].Format(_T("011%d"), i);
		left[1][i].Format(_T("012%d"), i);
		left[1][i].Format(_T("013%d"), i);
		left[1][i].Format(_T("014%d"), i);

		left[1][i].Format(_T("021%d"), i);
		left[1][i].Format(_T("022%d"), i);
		left[1][i].Format(_T("023%d"), i);
		left[1][i].Format(_T("024%d"), i);

		left[1][i].Format(_T("041%d"), i);
		left[1][i].Format(_T("044%d"), i);

		left[1][i].Format(_T("151%d"), i);
		left[1][i].Format(_T("152%d"), i);
		left[1][i].Format(_T("153%d"), i);
		left[1][i].Format(_T("154%d"), i);

		left[1][i].Format(_T("161%d"), i);
		left[1][i].Format(_T("162%d"), i);
		left[1][i].Format(_T("163%d"), i);
		left[1][i].Format(_T("164%d"), i);

		left[1][i].Format(_T("171%d"), i);
		left[1][i].Format(_T("172%d"), i);

		left[1][i].Format(_T("181%d"), i);
	}

	CString front[100][3];
	for (int i = 0; i < 3; i++) {
		front[0][i].Format(_T("081%d"), i);
		front[1][i].Format(_T("082%d"), i);

		front[0][i].Format(_T("051%d"), i);
		front[1][i].Format(_T("052%d"), i);
		front[1][i].Format(_T("053%d"), i);
		front[1][i].Format(_T("054%d"), i);

		front[1][i].Format(_T("061%d"), i);
		front[1][i].Format(_T("062%d"), i);
		front[1][i].Format(_T("064%d"), i);

		front[1][i].Format(_T("091%d"), i);
		front[1][i].Format(_T("092%d"), i);
		front[1][i].Format(_T("093%d"), i);
		front[1][i].Format(_T("094%d"), i);

		front[1][i].Format(_T("101%d"), i);
		front[1][i].Format(_T("102%d"), i);

		front[1][i].Format(_T("103%d"), i);
	}

	CString vertex[100][3];	 //parietal
	for (int i = 0; i < 3; i++) {
		vertex[0][i].Format(_T("042%d"), i);
		vertex[1][i].Format(_T("043%d"), i);

		vertex[0][i].Format(_T("063%d"), i);

		vertex[1][i].Format(_T("071%d"), i);
		vertex[1][i].Format(_T("072%d"), i);
		vertex[1][i].Format(_T("073%d"), i);
		vertex[1][i].Format(_T("074%d"), i);

		vertex[1][i].Format(_T("104%d"), i);

		vertex[1][i].Format(_T("111%d"), i);
		vertex[1][i].Format(_T("114%d"), i);

		vertex[1][i].Format(_T("221%d"), i);
	}

	CString back[100][3];	 //occipital
	for (int i = 0; i < 3; i++) {
		back[0][i].Format(_T("183%d"), i);
		back[1][i].Format(_T("184%d"), i);

		back[1][i].Format(_T("191%d"), i);
		back[1][i].Format(_T("192%d"), i);
		back[1][i].Format(_T("193%d"), i);
		back[1][i].Format(_T("194%d"), i);


		back[0][i].Format(_T("173%d"), i);
		back[1][i].Format(_T("174%d"), i);

		back[1][i].Format(_T("201%d"), i);
		back[1][i].Format(_T("202%d"), i);
		back[1][i].Format(_T("203%d"), i);
		back[1][i].Format(_T("204%d"), i);

		back[1][i].Format(_T("211%d"), i);
		back[1][i].Format(_T("212%d"), i);
		back[1][i].Format(_T("213%d"), i);
		back[1][i].Format(_T("214%d"), i);

		back[1][i].Format(_T("223%d"), i);
		back[1][i].Format(_T("224%d"), i);

		back[1][i].Format(_T("231%d"), i);
		back[1][i].Format(_T("232%d"), i);
		back[1][i].Format(_T("233%d"), i);
		back[1][i].Format(_T("234%d"), i);

		back[1][i].Format(_T("251%d"), i);
		back[1][i].Format(_T("252%d"), i);
	}

	return true;
}
