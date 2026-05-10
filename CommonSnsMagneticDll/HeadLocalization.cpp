#include "stdafx.h"
#include "HeadLocalization.h"

CHeadLocalization::CHeadLocalization(void)
: m_nFidRealTimeWorkID(0)
{
	this->m_nHeadLocalDataType = HEADLOCALIZE_EPOCH_AVERAGE;
	this->m_nHeadLocalRecordType = HEADLOCALRECORD_BEFOREAFTERTEST;
	this->m_nFidWorkMode = FIDWORK_HEAD;
	this->m_dSensorAlign = 10.0;//cm to mm;
	this->m_fidSnsTran.zeroSphere();
	this->m_fidSnsRota.zeroSphere();
}

CHeadLocalization::~CHeadLocalization(void)
{
}


int CHeadLocalization::getStdCTFheadCnt(double &x, double &y, double &z)
{
	x = (-2.82843 + 2.82843)/2.0;
	y = (-2.82843 + 2.82843)/2.0;
	z = (-27 + -27)/2.0;

	CCoordinateProcessxj::cvtCtf_D3Dxj(x,y,z);//convertCTF2XJcoordinateF(x,y,z);

	return true;
}
int CHeadLocalization::resetSensorPosDirName(void)
{
 	//this->m_fidSnsTran.zeroSphere();
	//this->m_fidSnsRota.zeroSphere();
	return true;
}
int CHeadLocalization::initDefaultHeadLocalParams(void)
{
	double defaultHeadRadius = 8.0;
	double defaultZoffset = -21.0;

	this->m_stdFidsDewar.NLRITB[0].setFidPtPosition(0.0,defaultZoffset,defaultHeadRadius);
	this->m_stdFidsDewar.NLRITB[1].setFidPtPosition(defaultHeadRadius,defaultZoffset,0.0);
	this->m_stdFidsDewar.NLRITB[2].setFidPtPosition(-defaultHeadRadius,defaultZoffset,0.0);
	this->m_stdFidsDewar.NLRITB[3].setFidPtPosition(0.0,defaultZoffset,-defaultHeadRadius);
	this->m_stdFidsDewar.NLRITB[4].setFidPtPosition(0.0,defaultZoffset + defaultHeadRadius,0.0);
	this->m_stdFidsDewar.NLRITB[5].setFidPtPosition(0.0,0.0,0.0);//buttom is spare


	return true;
	//this->m_this->m_hdLocatMeg.setActiveFiducialxj(&this->m_stdFidsDewar);
	// set values in cm
	//ctf (matlab)->xj(openGL) : x->z; y->x; z->y
	/*_nominalNa = ::Cartesian( defaultHeadRadius, 0.0, defaultZoffset );
	_nominalLe = ::Cartesian( 0.0, defaultHeadRadius, defaultZoffset );
	_nominalRe = ::Cartesian( 0.0, -defaultHeadRadius, defaultZoffset );
	_nominalIn = ::Cartesian( -defaultHeadRadius, 0.0, defaultZoffset );
	_nominalCz = ::Cartesian( 0.0 , 0.0, defaultZoffset + defaultHeadRadius );
	_nominalSpare = ::Cartesian( 0.0, 0.0, 0.0 );*/

	//initial
	//_na = _nominalNa;
	//_le = _nominalLe;
	//_re = _nominalRe;
	//_in = _nominalIn;
	//_cz = _nominalCz;
	//_spare = _nominalSpare;
	//
	//_extraPointsValid = false;
	//_spareCoilValid = false;
	

}



int CHeadLocalization::initSensorFiducial2HeadCenter(void)
{
	ASSERT(false);
	return false;
	//if(!this->m_paFidRealTimeWork.IsEmpty()){
	//	this->m_paFidRealTimeWork.RemoveAll();
	//}
	////by default, there are at least three fiducials,
	////the first is standdard, the second and third are before or after head localization;
	//if(this->m_paFidRealTimeR2Dewar.GetSize() == 0){
	//	::AfxMessageBox(_T("Head localization error!"));
	//	return false;
	//}else if(this->m_paFidRealTimeR2Dewar.GetSize() == 1){
	//	::AfxMessageBox(_T("Did you localize the head position during data recording?!"));
	//	//this fiducial is standard;
	//	CFiducialxj* pFdc = new CFiducialxj();
	//	if(!pFdc){
	//		::AfxMessageBox(_T("Initializing fiducial error!"));
	//		return false;
	//	}
	//	CFiducialxj* pFdcSnsr = (CFiducialxj *)this->m_paFidRealTimeR2Dewar.GetAt(0);
	//	if(pFdcSnsr){
	//		*pFdc = *pFdcSnsr;
	//		double xfd = 0,yfd=-27,zfd=0;
	//		CSpherexj sl; 
	//		CSpherexj sr; 
	//		pFdc->getLeftRightFiduciaryPtsCenter(xfd,yfd,zfd);
	//		sl.m_XYZR[0] = -xfd;
	//		sl.m_XYZR[1] = -yfd;
	//		sl.m_XYZR[2] = -zfd;
	//		//experiment defaults;
	//		sr.m_XYZR[0] = 0;
	//		sr.m_XYZR[1] = 45;
	//		sr.m_XYZR[2] = 0;
	//		pFdc->shiftRotateME(&sl,&sr);
	//		this->m_paFidRealTimeWork.Add(pFdc);
	//	}
	//	this->setHeadLocalizeTime(0);
	//} else if(this->m_paFidRealTimeR2Dewar.GetSize() == 2){
	//	::AfxMessageBox(_T("Did you localize the head position before and after data recording?!"));
	//	for(int i = 0; i < this->m_paFidRealTimeR2Dewar.GetSize(); i++){
	//		CFiducialxj* pFdc = new CFiducialxj();
	//		if(!pFdc){
	//			::AfxMessageBox(_T("Initializing fiducial error!"));
	//			return false;
	//		}
	//		CFiducialxj* pFdcSnsr = (CFiducialxj *)this->m_paFidRealTimeR2Dewar.GetAt(i);//one localization;
	//		if(pFdcSnsr){
	//			*pFdc = *pFdcSnsr;
	//			double xfd = 0,yfd=-27,zfd=0;
	//			CSpherexj sl; 
	//			CSpherexj sr; 
	//			pFdc->getLeftRightFiduciaryPtsCenter(xfd,yfd,zfd);
	//			sl.m_XYZR[0] = -xfd;
	//			sl.m_XYZR[1] = -yfd;
	//			sl.m_XYZR[2] = -zfd;
	//			//experiment defaults;
	//			sr.m_XYZR[0] = 0;
	//			sr.m_XYZR[1] = 45;
	//			sr.m_XYZR[2] = 0;
	//			pFdc->shiftRotateME(&sl,&sr);
	//			this->m_paFidRealTimeWork.Add(pFdc);
	//		}
	//	}
	//	this->setHeadLocalizeTime(1);

	//}else if(this->m_paFidRealTimeR2Dewar.GetSize() >= 3){//normally
	//	for(int i = 0; i < this->m_paFidRealTimeR2Dewar.GetSize(); i++){
	//		CFiducialxj* pFdc = new CFiducialxj();
	//		if(!pFdc){
	//			::AfxMessageBox(_T("Initializing fiducial error!"));
	//			return false;
	//		}
	//		CFiducialxj* pFdcSnsr = (CFiducialxj *)this->m_paFidRealTimeR2Dewar.GetAt(i);//one localization;
	//		if(pFdcSnsr){
	//			*pFdc = *pFdcSnsr;
	//			double xfd = 0,yfd=-27,zfd=0;
	//			CSpherexj sl; 
	//			CSpherexj sr; 
	//			pFdc->getLeftRightFiduciaryPtsCenter(xfd,yfd,zfd);
	//			sl.m_XYZR[0] = -xfd;
	//			sl.m_XYZR[1] = -yfd;
	//			sl.m_XYZR[2] = -zfd;
	//			//experiment defaults;
	//			sr.m_XYZR[0] = 0;
	//			sr.m_XYZR[1] = 45;
	//			sr.m_XYZR[2] = 0;
	//			pFdc->shiftRotateME(&sl,&sr);
	//			this->m_paFidRealTimeWork.Add(pFdc);
	//		}
	//	}
	//	this->setHeadLocalizeTime(1);
	//	/*
	//	CFiducialxj* pAverage = new CFiducialxj();
	//	if(!pAverage){
	//	::AfxMessageBox(_T("Initializing fiducial error!"));
	//	return false;
	//	}
	//	CFiducialxj* pA = (CFiducialxj*  )this->m_paFidRealTimeWork.GetAt(1);
	//	CFiducialxj* pB = (CFiducialxj*  )this->m_paFidRealTimeWork.GetAt(2);
	//	ASSERT(pA);
	//	ASSERT(pB);
	//	pAverage->average2Fiducial(pA,pB);
	//	this->m_paFidRealTimeWork.Add(pAverage);
	//	this->setHeadLocalizeTime(this->m_paFidRealTimeWork.GetUpperBound());*/
	//}
	//this->m_fidSnsTran.zeroSphere();
	//this->m_fidSnsRota.zeroSphere(); 
}

CFiducialxj* CHeadLocalization::getCurntFiducailPts(void)
{
	return &this->m_wkFidsHead;
}
int CHeadLocalization::cleanFiducialPt(void)
{
	//if(this->m_pFidRealTimeWork){
	//	delete this->m_pFidRealTimeWork;
	//	this->m_pFidRealTimeWork = NULL;
	//}
	this->m_nFidRealTimeWorkID = -1;

	INT_PTR nTotal = this->m_paFidRealTimeR2Std.GetSize();
	for(INT_PTR i=0; i < nTotal; i++){
		HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Std.GetAt(i);
		if(pFDP){
			delete pFDP;
		}
	}
	this->m_paFidRealTimeR2Std.RemoveAll();


 	nTotal = this->m_paFidRealTimeR2Dewar.GetSize();
	for(INT_PTR i=0; i < nTotal; i++){
		HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Dewar.GetAt(i);
		if(pFDP){
			delete pFDP;
		}
	}
	this->m_paFidRealTimeR2Dewar.RemoveAll();

 	nTotal = this->m_paFidRealTimeR2Head.GetSize();
	for(INT_PTR i=0; i < nTotal; i++){
		HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Head.GetAt(i);
		if(pFDP){
			delete pFDP;
		}
	}
	this->m_paFidRealTimeR2Head.RemoveAll();
	
	//
	nTotal = this->m_paFidRealTimeWork.GetSize();
	for(INT_PTR i=0; i < nTotal; i++){
		HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Dewar.GetAt(i);
		if(pFDP){
			delete pFDP;
		}
	}
	this->m_paFidRealTimeR2Dewar.RemoveAll();

	m_sAChnlRawName.RemoveAll();

	return true;
}


int CHeadLocalization::resetSensorFdcPosDir(void)
{
	this->m_fidSnsTran.zeroSphere();
	this->m_fidSnsRota.zeroSphere();
	//this->updateSensorFdcLocationRotation();

	return true;
}

int CHeadLocalization::cleanFiducialPARaw(void)
{
	int nT = this->m_paFidRealTimeR2Dewar.GetSize();
	for(int i=0; i < nT; i++){
			CFiducialxj* pFDP = (CFiducialxj* )m_paFidRealTimeR2Dewar.GetAt(i);
			if(pFDP){
				delete pFDP;
			}
	}
	this->m_paFidRealTimeR2Dewar.RemoveAll();
	return true;

	//return 0;
}

int CHeadLocalization::cleanFiducialPA(void)
{
	int nT = this->m_paFidRealTimeWork.GetSize();
	for(int i=0; i < nT; i++){
			CFiducialxj* pFDP = (CFiducialxj* )m_paFidRealTimeWork.GetAt(i);
			if(pFDP){
				delete pFDP;
			}
	}
	this->m_paFidRealTimeWork.RemoveAll();
	return true;
}

CFiducialxj* CHeadLocalization::getAverageFiducialPts(void)
{
	//if(!this->m_pFidRealTimeWork){
	//	this->m_pFidRealTimeWork = new CFiducialxj();
	//	if(!this->m_pFidRealTimeWork){
	//		return false;
	//	}
	//}

	switch(m_nHeadLocalDataType){
		case HEADLOCALIZE_DEFAULT:
			m_wkFidsHead = m_stdFidsDewar;
			return &m_wkFidsHead;
			break;
		case HEADLOCALIZE_EPOCH_AVERAGE:
			{
				m_wkFidsHead = m_msrFidsHead;
			return &m_wkFidsHead;
			}
			break;

 		case HEADLOCALIZE_CONTINUE:
			{
			{
				this->m_wkFidsHead.resetAllFiducialPt();
				CFiducialxj* pA = (CFiducialxj*  )this->m_paFidRealTimeWork.GetAt(0);//first one;
				CFiducialxj* pB = (CFiducialxj*  )this->m_paFidRealTimeWork.GetAt(1);//first one;
				if((NULL != pA) && (NULL != pB)){
					m_wkFidsHead.NLRITB[0].m_posXYZW[0]  =  (pA->NLRITB[0].m_posXYZW[0]+pB->NLRITB[0].m_posXYZW[0])/2.0;
					m_wkFidsHead.NLRITB[0].m_posXYZW[1]  =  (pA->NLRITB[0].m_posXYZW[1]+pB->NLRITB[0].m_posXYZW[1])/2.0;
					m_wkFidsHead.NLRITB[0].m_posXYZW[2]  =  (pA->NLRITB[0].m_posXYZW[2]+pB->NLRITB[0].m_posXYZW[2])/2.0;

					m_wkFidsHead.NLRITB[1].m_posXYZW[0]  =  (pA->NLRITB[1].m_posXYZW[0]+pB->NLRITB[1].m_posXYZW[0])/2.0;
					m_wkFidsHead.NLRITB[1].m_posXYZW[1]  =  (pA->NLRITB[1].m_posXYZW[1]+pB->NLRITB[1].m_posXYZW[1])/2.0;
					m_wkFidsHead.NLRITB[1].m_posXYZW[2]  =  (pA->NLRITB[1].m_posXYZW[2]+pB->NLRITB[1].m_posXYZW[2])/2.0;

					m_wkFidsHead.NLRITB[2].m_posXYZW[0]  =  (pA->NLRITB[2].m_posXYZW[0]+pB->NLRITB[2].m_posXYZW[0])/2.0;
					m_wkFidsHead.NLRITB[2].m_posXYZW[1]  =  (pA->NLRITB[2].m_posXYZW[1]+pB->NLRITB[2].m_posXYZW[1])/2.0;
					m_wkFidsHead.NLRITB[2].m_posXYZW[2]  =  (pA->NLRITB[2].m_posXYZW[2]+pB->NLRITB[2].m_posXYZW[2])/2.0;

					this->m_bIsCurntAvrg = true;
					return &this->m_wkFidsHead;

				}else{
					return NULL;
				}
			}
			////this is special, should be in the trial recordings;
				//this->m_wkFidsHead.resetAllFiducialPt();
				//if(!this->openTrial(this->m_nCurntTrial)){
				//	::AfxMessageBox(_T("Open trial data error!"));
				//	return false;
				//}
				//int nTotal = this->m_ppMDTrial[m_nCurntTrial]->m_aTrlfiducialxj.GetSize();
 			//	if(nTotal <= 0){
				//	return NULL;
				//}
				//for(int i=0; i < nTotal;i++){
				//	CFiducialxj* pA = (CFiducialxj*  )m_ppMDTrial[m_nCurntTrial]->m_aTrlfiducialxj.GetAt(i);//first one;
				//	if(NULL != pA){
				//		m_wkFidsHead.NLRITB[0].m_posXYZW[0]  +=  (pA->NLRITB[0].m_posXYZW[0]);
				//		m_wkFidsHead.NLRITB[0].m_posXYZW[1]  +=  (pA->NLRITB[0].m_posXYZW[1]);
				//		m_wkFidsHead.NLRITB[0].m_posXYZW[2]  +=  (pA->NLRITB[0].m_posXYZW[2]);

				//		m_wkFidsHead.NLRITB[1].m_posXYZW[0]  +=  (pA->NLRITB[1].m_posXYZW[0]);
				//		m_wkFidsHead.NLRITB[1].m_posXYZW[1]  +=  (pA->NLRITB[1].m_posXYZW[1]);
				//		m_wkFidsHead.NLRITB[1].m_posXYZW[2]  +=  (pA->NLRITB[1].m_posXYZW[2]);

				//		m_wkFidsHead.NLRITB[2].m_posXYZW[0]  +=  (pA->NLRITB[2].m_posXYZW[0]);
				//		m_wkFidsHead.NLRITB[2].m_posXYZW[1]  +=  (pA->NLRITB[2].m_posXYZW[1]);
				//		m_wkFidsHead.NLRITB[2].m_posXYZW[2]  +=  (pA->NLRITB[2].m_posXYZW[2]);

				//	}
				//}
				//m_wkFidsHead.NLRITB[0].m_posXYZW[0] /= nTotal;
				//m_wkFidsHead.NLRITB[0].m_posXYZW[1] /= nTotal;
				//m_wkFidsHead.NLRITB[0].m_posXYZW[2] /= nTotal;

				//m_wkFidsHead.NLRITB[1].m_posXYZW[0] /= nTotal;
				//m_wkFidsHead.NLRITB[1].m_posXYZW[1] /= nTotal;
				//m_wkFidsHead.NLRITB[1].m_posXYZW[2] /= nTotal;

				//m_wkFidsHead.NLRITB[2].m_posXYZW[0] /= nTotal;
				//m_wkFidsHead.NLRITB[2].m_posXYZW[1] /= nTotal;
				//m_wkFidsHead.NLRITB[2].m_posXYZW[2] /= nTotal;

				//return this->m_pFidRealTimeWork;
			}
			break;
		default:
			::AfxMessageBox(_T("head localization type error"));
			return NULL;
	}

	return NULL;
 		//case HEADLOCALIZE_BEFORE_TEST:
		//case HEADLOCALIZE_AFTER_TEST:
		//case HEADLOCALIZE_BEFOREAFTER_TEST:
}
int CHeadLocalization::setActiveFiducialxj(CFiducialxj* pFiducialxj)
{
 
	if(pFiducialxj){
		m_wkFidsHead = *pFiducialxj;
		return true;
	}

	return false;
}


int CHeadLocalization::setHeadLocalizeTime(int i)
{
	if(this->m_paFidRealTimeWork.IsEmpty()) return false;
	int n = this->m_paFidRealTimeWork.GetSize();
	if(i < 0) i=0; 
	if(i > n) i=n-1;


	this->m_nFidRealTimeWorkID = i;
	CFiducialxj* pFDP = (CFiducialxj *)this->m_paFidRealTimeWork.GetAt(i);
	if(pFDP){
		m_wkFidsHead = *pFDP;
		return true;
	}

	return false;
}

int CHeadLocalization::getHeadLocalizeTime(void)
{
	if(this->m_paFidRealTimeWork.IsEmpty()) return 0;
	return this->m_paFidRealTimeWork.GetSize();
}

int CHeadLocalization::getSensorLocation(double& x, double& y, double& z)
{
	x = this->m_fidSnsTran.m_XYZR[0];
	y = this->m_fidSnsTran.m_XYZR[1];
	z = this->m_fidSnsTran.m_XYZR[2];

	return true;
}

int CHeadLocalization::setSensorLocation(double x, double y, double z)
{
	//prevent repeadly change;
	this->m_fidSnsTran.m_XYZR[0] = x;
	this->m_fidSnsTran.m_XYZR[1] = y;
	this->m_fidSnsTran.m_XYZR[2] = z;

	//this->updateSensorFdcLocationRotation();

	return true;

}

int CHeadLocalization::getSensorRotation(double& x, double& y, double& z)
{
	x = this->m_fidSnsRota.m_XYZR[0];
	y = this->m_fidSnsRota.m_XYZR[1];
	z = this->m_fidSnsRota.m_XYZR[2];

	return true;
}

int CHeadLocalization::setSensorRotation(double x, double y, double z)
{
	this->m_fidSnsRota.m_XYZR[0] = x;
	this->m_fidSnsRota.m_XYZR[1] = y;
	this->m_fidSnsRota.m_XYZR[2] = z;

	//this->updateSensorFdcLocationRotation();

	return true;
}

int CHeadLocalization::registerMEGFiducial2MRIFiducialPts(CFiducialxj* pMiFiducailxj,bool bRotate,CSpherexj* pMriSphere, int nW, int nH, int nD, double fMSX, double fMSY, double fMSZ)
{
	//back to original data;
	this->resetSensorFdcPosDir();//return to origin;

	//according to experience, the SAM head start and end are based on the 
	//head coordinage system, zero fiducial points;
	//this->m_MriFiducialVoxel.compare3FiducialPts(pMriFiducailxj,0.5);	
	//pMriFiducailxj is used for CTF original check only;

	//calculate the MRI coordinate, use the imported one;
	//for calculation, use the passed one, because the imaging may have changed.
	//however, the passed one has also get changed, so delimited it;
	CFiducialxj cf = *pMiFiducailxj;
	double hdX = (fMSX*nW)/2;//the fiduciary x,y and z are not voxel anymore;
	double hdY = (fMSY*nH)/2;
	double hdZ = (fMSZ*nD)/2;
	int xm = (cf.NLRITB[1].m_posXYZW[0] + cf.NLRITB[2].m_posXYZW[0] - 2*hdX)/2;
	int ym = (cf.NLRITB[1].m_posXYZW[1] + cf.NLRITB[2].m_posXYZW[1] - 2*hdY)/2;
	int zm = (cf.NLRITB[1].m_posXYZW[2] + cf.NLRITB[2].m_posXYZW[2] - 2*hdZ)/2;

	//transfer CTF MRI coordinates to our coordinates ;
	double dMriOrig[3]; 
	dMriOrig[0] = ((cf.NLRITB[1].m_posXYZW[0]-hdX) + (cf.NLRITB[2].m_posXYZW[0]-hdX))/2.0;
	dMriOrig[1] = ((cf.NLRITB[1].m_posXYZW[1]-hdY) + (cf.NLRITB[2].m_posXYZW[1]-hdY))/2.0;
	dMriOrig[2] = ((cf.NLRITB[1].m_posXYZW[2]-hdZ) + (cf.NLRITB[2].m_posXYZW[2]-hdZ))/2.0;
	
	//calculate the difference of MRI and sensor coordinates;
	//The difference is the actuall shift origin;
	this->m_fidSnsTran.m_XYZR[0] +=  dMriOrig[0];
	this->m_fidSnsTran.m_XYZR[1] +=  dMriOrig[1];
    this->m_fidSnsTran.m_XYZR[2] +=  dMriOrig[2];
	
	if(bRotate){
		/**/
		double xr = tan((cf.NLRITB[0].m_posXYZW[1]-ym-hdY)/(cf.NLRITB[0].m_posXYZW[2]-zm-hdZ)); //rotate around x axis;
		double xd = xr*180/3.14159265358979;

		double yr = tan((cf.NLRITB[2].m_posXYZW[2]-zm-hdZ) /(cf.NLRITB[2].m_posXYZW[0]-xm-hdX)); //rotate around x axis;
		double yd = yr*180/3.14159265358979;

		double zr = tan((cf.NLRITB[1].m_posXYZW[1]-ym-hdY) /(cf.NLRITB[1].m_posXYZW[0]-xm-hdX)); //rotate around x axis;
		double zd = zr*180/3.14159265358979;
		this->m_fidSnsRota.m_XYZR[0] = 0+xd;
		this->m_fidSnsRota.m_XYZR[1] = 0 + yd;
		this->m_fidSnsRota.m_XYZR[2] = 0+zd;
		//experiments parameters;

	}

	return true;

	//this->updateSensorFdcLocationRotation();
	/*
	this->setHeadLocalizeTime(this->m_nFidRealTimeWorkID);
	if(!this->m_pFidRealTimeWork) return false;
	//move it to the fiducial center, close to the head;
    double xfd = 0,yfd=-27,zfd=0;
	this->m_wkFidsHead.getLeftRightFiduciaryPtsCenter(xfd,yfd,zfd);
	this->m_fidSnsTran.m_XYZR[0] = -xfd;
	this->m_fidSnsTran.m_XYZR[1] = -yfd;
	this->m_fidSnsTran.m_XYZR[2] = -zfd;
	//no rotation;
	this->m_fidSnsRota.zeroSphere();
	*/
/*
		this->m_fidSnsRota.m_XYZR[0] = 0+xd;
		this->m_fidSnsRota.m_XYZR[1] = 45 + yd;
		this->m_fidSnsRota.m_XYZR[2] = 0+zd;

		
		double xr = tan((m_wkFidsHead.NLRITB[0].m_posXYZW[1]-yfd)/(m_wkFidsHead.NLRITB[0].m_posXYZW[2]-zfd)); //rotate around x axis;
		double xd = xr*180/3.14159265358979;

		double yr = tan((m_wkFidsHead.NLRITB[2].m_posXYZW[2]-zfd) /(m_wkFidsHead.NLRITB[2].m_posXYZW[0]-xfd)); //rotate around x axis;
		double yd = yr*180/3.14159265358979;

		double zr = tan((m_wkFidsHead.NLRITB[1].m_posXYZW[1]-yfd) /(m_wkFidsHead.NLRITB[1].m_posXYZW[0]-xfd)); //rotate around x axis;
		double zd = zr*180/3.14159265358979;
		
		this->m_fidSnsRota.m_XYZR[0] = -xd;
		this->m_fidSnsRota.m_XYZR[1] = -yd;
		this->m_fidSnsRota.m_XYZR[2] = -zd;
		*/
}
