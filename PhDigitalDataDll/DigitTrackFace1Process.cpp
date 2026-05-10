#include "stdafx.h"
#include "digittrackface1process.h"

CDigitTrackFace1Process::CDigitTrackFace1Process(void)
{
}

CDigitTrackFace1Process::~CDigitTrackFace1Process(void)
{
}

int CDigitTrackFace1Process::setRotate(double dRotateX, double dRotateY, double dRotateZ, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			pDD->setRotate(dRotateX,dRotateY,dRotateZ);
		}
	}

	return true;
}

int CDigitTrackFace1Process::getRotate(double& dRotateX, double& dRotateY, double& dRotateZ, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			pDD->getRotate(dRotateX,dRotateY,dRotateZ);
		}
	}

	return true;
}

int CDigitTrackFace1Process::processAllRawData2FiducialCnt(bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			pDD->processAllRawData2FiducialCnt();
		}
	}

	return true;
}
int CDigitTrackFace1Process::setAlignCenter(double x, double y, double z, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			pDD->setAlignCenter(x,y,z);
		}
	}

	return true;

}


int CDigitTrackFace1Process::getAlignCenter(double& x, double& y, double& z, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			pDD->getAlignCenter(x,y,z);
		}
	}

	return true;
}


double CDigitTrackFace1Process::getAlignRatio(bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->getAlignRatio();
		}
	}

	return 1;
}

int CDigitTrackFace1Process::setAlignRatio(double nr,bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->setAlignRatio(nr);
		}
	}

	return true;
}
