#include "stdafx.h"
#include "digittrackface2show.h"

CDigitTrackFace2Show::CDigitTrackFace2Show(void)
{
}

CDigitTrackFace2Show::~CDigitTrackFace2Show(void)
{
}

int CDigitTrackFace2Show::showDigitData(void)
{
	int nTotal = this->m_ptrADigitDataxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(i);
		if(pDD){
			//pDD->showDigitData();
		}
	}

	return true;
}

double CDigitTrackFace2Show::getTrackSize(bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->getTrackSize();
		}
	}

	return 1;
}

int CDigitTrackFace2Show::setTrackSize(double dSize, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->setTrackSize(dSize);
		}
	}

	return true;
}

int CDigitTrackFace2Show::getTrackArrowSizeLength(double& dSize, double& dLength, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->getTrackArrowSizeLength(dSize,dLength);
		}
	}

	return 1;
}

int CDigitTrackFace2Show::setTrackArrowSizeLength(double dSize, double dLength, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->setTrackArrowSizeLength(dSize,dLength);
		}
	}

	return 1;
}

int CDigitTrackFace2Show::toggleShowDigitalData(bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->toggleShowDigitalData();
		}
	}

	return 1;
}

int CDigitTrackFace2Show::isDigitDataShow(bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			return pDD->isDigitDataShow();
		}
	}

	return 1;
}

int CDigitTrackFace2Show::autoFitDigitalDataIn3DScence(bool bNewView, CWnd* p3DView, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			pDD->m_pWnd3DView = p3DView;
			return pDD->autoFitData4Rnd();//autoFitDigitalDataIn3DScence(p3DView,bNewView);
		}
	}

	return 1;
}

int CDigitTrackFace2Show::setMaterialParameters(CWnd* pViewer, bool bAll)
{
	if(bAll){

	}else{
		CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		if(pDD){
			//return pDD->setMaterialParameters(pViewer);
		}
	}

	return 1;
}

int CDigitTrackFace2Show::setDigitDataPoints(CWnd* pViewer, bool bAll)
{
	if(bAll){

	}else{
		//CDigitDataxj* pDD = this->getCurrentDataset(-1,false);
		//if(pDD){
		//	return pDD->setDigitDataPoints(pViewer);
		//}
	}

	return 1;
}

int CDigitTrackFace2Show::setShowAllDigitTrackRecord(bool bShow)
{
	if(this->m_ptrADigitDataxj.IsEmpty()) return false;

	int nTotal = this->m_ptrADigitDataxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CDigitDataxj* pDD = (CDigitDataxj* )this->m_ptrADigitDataxj.GetAt(i);
		if(pDD){
			pDD->setDataShow(bShow);
		}
	}
	return true;
}
