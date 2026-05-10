// TrigParm.cpp: implementation of the CMarkerData class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MarkerData.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMarkerData::CMarkerData()
: m_bSetTrigNameVlum(false)
//, m_fTimeFromSyncPoint(0)
//, m_uPointsFromTrialBegin(0)
, m_nSrtKey(0)
{
	this->reset();
	this->m_sRawName = "Non";
	this->m_nRawValue = 0;
	this->m_bSetTrigNameVlum = false;
	this->m_sComment = "Non";
}

CMarkerData::~CMarkerData()
{
	this->cleanMarkedPts();
}

int CMarkerData::reset()
{
	this->m_sName = "Non";
	this->m_nValue = 0;
	this->m_nValueRange = 0;
	this->m_nListID = 0;
 	this->m_nPrePts = 0;
	this->m_nPrePtsRange = 0;
	this->m_nPostPts = 0;
	this->m_nPostPtsRange = 0;
	this->m_sPolarity = "Non";
	this->m_sSource = "Non";
	this->m_sThreshold = "Non";
	this->m_color = 0x00000000;

	m_nUidW2D = -1;
	m_sDiagnoses = "Non";
	m_sDiseaseInfo = "Non";
	m_dRthresholdAb = 0.5;

	return true;
}

int CMarkerData::updatePrePtRange(int nPrePt, int nValue)
{
	if((this->m_nValue - nValue) > this->m_nValueRange) return false;

	int nRang = _abs64(nPrePt-m_nPrePts);//abs(nPrePt-m_nPrePts);
	if(this->m_nPrePtsRange < nRang){
		this->m_nPrePtsRange = nRang;
	}

	return true;

	/*
	int min = m_nPrePts-m_nPrePtsRange/2;
	int max = m_nPrePts+m_nPrePtsRange/2;

	if(min > nPrePt) min = nPrePt;
	if(max < nPrePt) max = nPrePt;

	this->m_nPrePts = (max + min)/2;
	*/

}

int CMarkerData::updatePostPtRange(int nPostPt, int nValue)
{
	if((this->m_nValue - nValue) > this->m_nValueRange) return false;

	int min = m_nPostPts-m_nPostPtsRange/2;
	int max = m_nPostPts+m_nPostPtsRange/2;

	if(min > nPostPt) min = nPostPt;
	if(max < nPostPt) max = nPostPt;

	this->m_nPostPts = (max + min)/2;
	this->m_nPostPtsRange = (max-min);

	return true;
}

bool CMarkerData::isSameTrigValue(int nValue, int nRange)
{
	if(_abs64(this->m_nValue - nValue) > nRange) return false;
	this->m_nValueRange = nRange*2;

	return true;
}

int CMarkerData::getTrigV(void)
{
	return this->m_nValue;
}

CString CMarkerData::getName(void)
{
	return this->m_sName;
}

int CMarkerData::cleanMarkedPts(void)
{

	INT_PTR nSize = this->m_aMk.GetSize();
	if(nSize > 0){
		for(INT_PTR i=0; i < nSize; i++){
			MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
			if(pTM) delete pTM;
		}
		this->m_aMk.RemoveAll();
	}

	nSize = this->m_aBkMk.GetSize();
	if(nSize > 0){
		for(INT_PTR i=0; i < nSize; i++){
			MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aBkMk.GetAt(i);
			if(pTM) delete pTM;
		}
		this->m_aBkMk.RemoveAll();
	}

	return true;
}

int CMarkerData::reloadBkMarkPts(void)
{
	const int  nTotal =  this->m_aBkMk.GetSize(); 
	if(nTotal <= 0){
		::AfxMessageBox(_T("No backup Trig/Mark/segment data to reload"));
		return false;
	}

	INT_PTR nSize = this->m_aMk.GetSize();
	if(nSize > 0){
		for(INT_PTR i=0; i < nSize; i++){
			MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
			if(pTM) delete pTM;
		}
		this->m_aMk.RemoveAll();
	}

 	for(INT_PTR tm=0; tm < nTotal; tm++){
		MarkTrigClass* pOld = (MarkTrigClass* )m_aBkMk.GetAt(tm);
		if(!pOld) continue;
		MarkTrigClass* pTM = new MarkTrigClass();
		if(!pTM){
			::AfxMessageBox(_T("Is Memory enough?!"));
			return  false;
		}
		*pTM =  (*pOld);
		this-m_aMk.Add(pTM);
	}

	return true;
}

int CMarkerData::setMarkPts2Bk(void)
{
	const int  nTotal =  this->m_aMk.GetSize(); 
	if(nTotal <= 0){
		::AfxMessageBox(_T("No Trig/Mark/segment data for back up"));
		return false;
	}

	 //clean old backup;
	int nSize = this->m_aBkMk.GetSize();
	if(nSize > 0){
		for(INT_PTR i=0; i < nSize; i++){
			MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aBkMk.GetAt(i);
			if(pTM) delete pTM;
		}
		this->m_aBkMk.RemoveAll();
	}

	//copy current trig/mark to backup;
	for(INT_PTR tm=0; tm < nTotal; tm++){
		MarkTrigClass* pOld = (MarkTrigClass* )m_aMk.GetAt(tm);
		if(!pOld) continue;
		MarkTrigClass* pTM = new MarkTrigClass();
		if(!pTM){
			::AfxMessageBox(_T("Is Memory enough?!"));
			return  false;
		}
		*pTM =  (*pOld);
		this-m_aBkMk.Add(pTM);
	}

	return true;
}

int CMarkerData::getTrgMrkTrial(int indx)
{
	if(this->m_aMk.GetSize() <= 0){
		return -1;
	}
	int nMax = this->m_aMk.GetUpperBound();
	if(nMax < 0) return -1;

	if(indx == -1){
		indx = this->m_nCrntMk;
	}
	if(indx > nMax) return -1;
	if(indx < 0) return -1;
	MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(indx);
	if(pTM){
		return pTM->nTrial;
	}

	return -1;
}

INT_PTR CMarkerData::getTotalTrgMrkPts4Trial(int nTrial)
{
	if (nTrial < 0) {
		return 0;
	}
	if (this->m_aMk.GetSize() <= 0) {
		return 0;
	}
	INT_PTR nMax = this->m_aMk.GetSize();// GetUpperBound();
	if (nMax < 0) return 0;

	__int64 nMk4Trl = 0;
	for (INT_PTR t = 0; t < nMax; t++) {
		MarkTrigClass* pTM = (MarkTrigClass*)this->m_aMk.GetAt(t);
		if (pTM) {
			if (pTM->nTrial == nTrial) {
				nMk4Trl++;
			}
		}
	}

	return nMk4Trl;
}

INT_PTR CMarkerData::getTotalTrgMrkPts()
{
	return this->m_aMk.GetSize();
}

MarkTrigClass* CMarkerData::getMarkPt(int nIndex)
{
	if(nIndex == -1){
		nIndex = this->m_nCrntMk;
	}
	if(this->m_aMk.GetSize() <= 0){
		return NULL;
	}
	int nMax = this->m_aMk.GetUpperBound();
	if(nMax < 0) return NULL;

	if(nIndex > nMax) nIndex = nMax;
	if(nIndex < 0) nIndex = 0;
	MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(nIndex);

	return pTM;	 
}

MarkTrigClass* CMarkerData::getMarkPt4Trl(int nTrial)
{
	if(nTrial < 0){
		return NULL;
	}
	if(this->m_aMk.GetSize() <= 0){
		return NULL;
	}
	INT_PTR nMax = this->m_aMk.GetUpperBound();
	if(nMax < 0) return NULL;

	for(INT_PTR t=0; t < nMax; t++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(t);
		if(pTM){
			if(pTM->nTrial == nTrial){
				return pTM;
			}
		}
	}

	return NULL;
	 
}

MarkTrigClass* CMarkerData::getMarkPt4TrlMid(int nTrial, __int64 nID)
{
	if(nTrial < 0){
		return NULL;
	}
	if(this->m_aMk.GetSize() <= 0){
		return NULL;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return NULL;

	__int64 nMkId = 0;
	for (INT_PTR t = 0; t < nMax; t++) {
		MarkTrigClass* pTM = (MarkTrigClass*)this->m_aMk.GetAt(t);
		if (pTM) {
			if (pTM->nTrial == nTrial) {
				if (nID == nMkId) {
					return pTM;
				}
				nMkId++;   //number of mark to return;
			}
		}
	}

	return NULL;
	 
}

MarkTrigClass* CMarkerData::findMarkPt4PtListID(int nListID)
{
	if (nListID < 0){
		return NULL;
	}
	if(this->m_aMk.GetSize() <= 0){
		return NULL;
	}
	INT_PTR nMax = this->m_aMk.GetUpperBound();
	if(nMax < 0) return NULL;

	for(INT_PTR t=0; t < nMax; t++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(t);
		if(pTM){
			if (pTM->nID == nListID){
				return pTM;
			}
		}
	}

	return NULL;
	 
}

//int CMarkerData::addMarkPt(int nTrial, const UINT uSample)
//{
//	MarkTrigClass* pTM = new MarkTrigClass;
//	if(pTM){
//		pTM->nTrial = nTrial;
//		pTM->uIndexBC = uSample;
//		pTM->dTime2SyncPntBC = 0;
//		return this->m_nCrntMk = this->m_aMk.Add(pTM);
//	}else{
//		return -1;
//	}
//
//	//return this->m_nCrntMk;
//}
int CMarkerData::addClassifyTrial(int nTrial,int Chnl, __int64 i64BC, __int64 i64E, double dSr, double dPreTrgTime)
{
	if(dSr <= 0){
		dSr = this->m_dWorkSampleRate;
	}else{
		this->m_dWorkSampleRate = dSr;	
		if (m_aMk.GetSize() > 1){
			if ((m_dWorkSampleRate - dSr) > MINI_SR_DIFFERENCE){
				CString s;
				s.Format(_T("Sampling rate has been changed %f->%f"), m_dWorkSampleRate, dSr);
				AfxMessageBox(s);
			}
		}
	}
	if(dSr <= 0){
		dSr = 1.0;
	}

	MarkTrigClass* pTM = new MarkTrigClass;
	if(pTM){
		pTM->nTrial = nTrial;
		pTM->nChnl = Chnl;
		pTM->uIndexBC = i64BC;
		pTM->uIndexE = i64E;
		pTM->dTime2SyncPntBC = (pTM->uIndexBC*1000)/dSr-dPreTrgTime; //
		pTM->dTime2SyncPntE = (pTM->uIndexE*1000)/dSr-dPreTrgTime;
		return this->m_nCrntMk = this->m_aMk.Add(pTM);
	}else{
		return -1;
	}
}

INT_PTR CMarkerData::deleteMarker(INT_PTR nIndex)
{

	if(this->m_aMk.GetSize() <= 0){
		return false;
	}
	INT_PTR nMax = this->m_aMk.GetUpperBound();
	if(nMax < 0) return false;

	if(nIndex == -1){
		nIndex = this->m_nCrntMk;
	}
	if(nIndex > nMax) nIndex = nMax;// return false;
	if(nIndex < 0) nIndex = 0;//return false;
	MarkTrigClass* pMD = (MarkTrigClass*  )this->m_aMk.GetAt(nIndex);
	if(pMD){
		delete pMD;
	}
	this->m_aMk.RemoveAt(nIndex);
	this->m_aMk.FreeExtra();

	//delete the backup too;
	INT_PTR nMaxB = this->m_aBkMk.GetUpperBound();
	if(nMax == nMaxB){	//synchronized;
		MarkTrigClass* pMD = (MarkTrigClass*  )this->m_aBkMk.GetAt(nIndex);
		if(pMD){
			delete pMD;
		}
		this->m_aBkMk.RemoveAt(nIndex);
		this->m_aBkMk.FreeExtra();
	}

	//new size;
	INT_PTR ns = this->m_aMk.GetSize();
	if( ns <= 0){
		this->m_nCrntMk = -1;
	}
	if(this->m_nCrntMk >= ns){
		this->m_nCrntMk = ns -1;
	}

	return m_nCrntMk;
}


INT_PTR CMarkerData::deleteMarker4TrgPtRng(const __int64 nTSPmin, const __int64 nTSPmax)
{

	INT_PTR nMax = this->m_aMk.GetUpperBound();
	if(nMax < 0) return false;
	INT_PTR nMaxBk = this->m_aBkMk.GetUpperBound();
 
	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			if((pTM->uIndexBC >= nTSPmin) &&  (pTM->uIndexBC <= nTSPmax)){//in the range;
				delete pTM;
				this->m_aMk.RemoveAt(i);
				this->m_aMk.FreeExtra();	
				nMax = this->m_aMk.GetSize();
				if(nMax <= 0){
					break;
				}else{
					i--;
				}
			}
		}
		if(nMax == nMaxBk){//syncrhonize, because re-sample needs those information;
			MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aBkMk.GetAt(i);
			if(pTM){
				if((pTM->uIndexBC >= nTSPmin) &&  (pTM->uIndexBC <= nTSPmax)){//in the range;
					delete pTM;
					this->m_aBkMk.RemoveAt(i);
					this->m_aBkMk.FreeExtra();	
 				}
			}
 		}
	}

	//new size;
	INT_PTR ns = this->m_aMk.GetSize();
	if( ns <= 0){
		this->m_nCrntMk = -1;
	}
	if(this->m_nCrntMk >= ns){
		this->m_nCrntMk = ns -1;
	}

	return m_nCrntMk;
}

int CMarkerData::findTrial(const int nTrial)
{
	if(this->m_aMk.GetSize() <= 0){
		return false;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return false;
	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			if(pTM->nTrial == nTrial) return true;
		}
	}
	
	return false;
}

int CMarkerData::getTrgPtsShft2Syn(__int64& nTSPmin, __int64& nTSPmax, __int64& nTSPmean)
{
	nTSPmin=nTSPmax=nTSPmean=0;

	const INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return false;

	double dTmp = 0;
	__int64 nFind=0;
	BOOL bFirst = true;
	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			if(bFirst){
				nTSPmin = nTSPmax = pTM->uIndexBC;
				bFirst = false;
			}else{
				if(pTM->uIndexBC < nTSPmin) nTSPmin = pTM->uIndexBC; 
				if(pTM->uIndexBC > nTSPmax) nTSPmax = pTM->uIndexBC;
			}
			dTmp += pTM->uIndexBC;
			nFind++;
		}
	}
	if(nFind > 0){
		nTSPmean = dTmp/nFind;
	}

	return false;
}

int CMarkerData::getTrgPtsShft2SynTims(double& dTSPmin, double& dTSPmax, double& dTSPmean)
{
	dTSPmin=dTSPmax=dTSPmean=0;
	if(this->m_aMk.GetSize() <= 0){
		return false;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return false;

	double dTmp = 0;
	__int64 nFind=0;
	BOOL bFirst = true;

	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			if(bFirst){
				dTSPmin=dTSPmax=pTM->dTime2SyncPntBC;
				dTmp = pTM->dTime2SyncPntBC;
				bFirst = false;
			}else{
				if(pTM->dTime2SyncPntBC < dTSPmin) dTSPmin = pTM->dTime2SyncPntBC; 
				if(pTM->dTime2SyncPntBC > dTSPmax) dTSPmax = pTM->dTime2SyncPntBC; 
				dTmp += pTM->dTime2SyncPntBC;
			}
			nFind++;
		}
	}
	if(nFind > 0){
		dTSPmean = dTmp/double(nFind);
	}

	return false;
}

CString CMarkerData::getTrgPtsShiftTimeInfoPro(double& dTSPmin, double& dTSPmax, double& dTSPmean, __int64& nTSPmin, __int64& nTSPmax, __int64& nTSPmean)
{
	dTSPmin=dTSPmax=dTSPmean=0;
	nTSPmin = nTSPmax = nTSPmean = 0;

	CString s("None"), st;
	if(this->m_aMk.GetSize() <= 0){
		return s;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return s;
	st.Format(_T("Name:%s comments:%s Others:%s \n"), m_sName, m_sComment,m_sComputeNote);
	s = st;
	st.Format(_T("Trl:%I64d MainClass:%d,SubType:%d Value:%I64d Threshold:%s \n"),  m_nTotalTrlRead, m_uMainClass, m_uSubType, m_nValue, m_sThreshold);
	//st.Format(_T("Trl:%I64d MainClass:%d,SubType:%d \n"),  m_nTotalTrlRead, m_uMainClass, m_uSubType);
	s += st;

	double dTotalTime = 0, dTotalPts=0;
	__int64 nFind=0;
	BOOL bFirst = true;

	st.Format(_T("Trial ID    Time to Synch Trigger (ms) Points to Sync Trigger\n") );
	s += st;
	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			st.Format(_T("Trl:%d Chnl:%d Time2SpBC:%f Time2SpE:%f Pt2SpBC:%I64d,Pt2SpE:%I64d VpreSp:%I64d \n"),
				pTM->nTrial, pTM->nChnl, pTM->dTime2SyncPntBC, pTM->dTime2SyncPntE, pTM->uIndexBC, pTM->uIndexE, pTM->nBeforValue);
 			s += st;

			if(bFirst){
				dTSPmin=dTSPmax=pTM->dTime2SyncPntBC;
				nTSPmin = nTSPmax = pTM->uIndexBC;
 
				bFirst = false;
			} else{
				if (pTM->dTime2SyncPntBC < dTSPmin) dTSPmin = pTM->dTime2SyncPntBC;
				if (pTM->dTime2SyncPntBC > dTSPmax) dTSPmax = pTM->dTime2SyncPntBC;
				if (pTM->uIndexBC < nTSPmin) nTSPmin = pTM->uIndexBC;
				if (pTM->uIndexBC > nTSPmax) nTSPmax = pTM->uIndexBC;
			}
			dTotalTime += pTM->dTime2SyncPntBC;
			dTotalPts += pTM->uIndexBC;
			nFind++;
		}
	}
	if(nFind > 0){
		dTSPmean = dTotalTime / double(nFind);
		nTSPmean = dTotalPts / nFind;

	}

	return s;
}

CString CMarkerData::getTrgPtsShiftTimeInfoStd(double& dTSPmin, double& dTSPmax, double& dTSPmean, __int64& nTSPmin, __int64& nTSPmax, __int64& nTSPmean)
{
	dTSPmin=dTSPmax=dTSPmean=0;
	nTSPmin = nTSPmax = nTSPmean = 0;

	CString s("None"), st;
	if(this->m_aMk.GetSize() <= 0){
		return s;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return s;
	st.Format(_T("Name:%s comments:%s Others:%s \n"), m_sName, m_sComment,m_sComputeNote);
	s = st;
	//st.Format(_T("Trl:%I64d MainClass:%d,SubType:%d Value:%I64d Threshold:%s \n"),  m_nTotalTrlRead, m_uMainClass, m_uSubType, m_nValue, m_sThreshold);
	st.Format(_T("Trl:%I64d MainClass:%d,SubType:%d \n"),  m_nTotalTrlRead, m_uMainClass, m_uSubType);
	s += st;

	double dTotalTime = 0, dTotalPts=0;
	__int64 nFind=0;
	BOOL bFirst = true;

	st.Format(_T("Trial ID    Time to Synch Trigger (ms) Points to Sync Trigger\n") );
	s += st;
	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			//st.Format(_T("Trl:%d Chnl:%d Time2SpBC:%f Time2SpE:%f Pt2SpBC:%I64d,Pt2SpE:%I64d VpreSp:%I64d \n"),
			//	pTM->nTrial, pTM->nChnl, pTM->dTime2SyncPntBC, pTM->dTime2SyncPntE, pTM->uIndexBC, pTM->uIndexE, pTM->nBeforValue);
			st.Format(_T(" %d    %f   %I64d \n"), pTM->nTrial,  pTM->dTime2SyncPntBC, pTM->uIndexBC);
			s += st;

			if(bFirst){
				dTSPmin=dTSPmax=pTM->dTime2SyncPntBC;
				nTSPmin = nTSPmax = pTM->uIndexBC;
 
				bFirst = false;
			} else{
				if (pTM->dTime2SyncPntBC < dTSPmin) dTSPmin = pTM->dTime2SyncPntBC;
				if (pTM->dTime2SyncPntBC > dTSPmax) dTSPmax = pTM->dTime2SyncPntBC;
				if (pTM->uIndexBC < nTSPmin) nTSPmin = pTM->uIndexBC;
				if (pTM->uIndexBC > nTSPmax) nTSPmax = pTM->uIndexBC;
			}
			dTotalTime += pTM->dTime2SyncPntBC;
			dTotalPts += pTM->uIndexBC;
			nFind++;
		}
	}
	if(nFind > 0){
		dTSPmean = dTotalTime / double(nFind);
		nTSPmean = dTotalPts / nFind;

	}

	return s;
}

__int64 CMarkerData::getMeanTrgShft2Syn(void)
{
	__int64 dMean =0;
	if(this->m_aMk.GetSize() <= 0){
		return dMean;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return dMean;

	__int64 nTmp = 0, nFind=0;
	for(INT_PTR i=0; i < nMax; i++){
		MarkTrigClass* pTM = (MarkTrigClass*  )this->m_aMk.GetAt(i);
		if(pTM){
			nTmp += pTM->uIndexBC;
			nFind++;
		}
	}
	if(nFind > 0){
		dMean = nTmp/nFind;
	}

	return dMean;
}

int CMarkerData::setCurrentTrig(int i)
{
	this->m_nCrntMk = -1;
 	if(this->m_aMk.GetSize() <= 0){
		return false;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if(nMax < 0) return false; 
	if(i < 0) i = 0;
	if(i >= nMax) i = nMax-1;
	this->m_nCrntMk = i;

	return true;
}


int CMarkerData::correctIndexE()
{
	if (this->m_aMk.GetSize() <= 0) {
		return false;
	}
	INT_PTR nMax = this->m_aMk.GetSize();
	if (nMax < 0) return false;
 
	for (INT_PTR i = 0; i < nMax; i++) {
		MarkTrigClass* pTM = (MarkTrigClass*)this->m_aMk.GetAt(i);
		if (pTM) {
 			if (pTM->uIndexE < pTM->uIndexBC) pTM->uIndexE = pTM->uIndexBC + 1;
 		}
	} 

	return true;
}
