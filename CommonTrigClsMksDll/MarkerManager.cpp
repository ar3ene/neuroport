#include "stdafx.h"
#include "MarkerManager.h"

CMarkerManager::CMarkerManager(void)
	: m_dAiPmThreshold(0)
	, m_nAiPmType(0)
{
	this->m_nCurntMarkxj = 0;
	this->m_nAiPmType = AI_PATTERN_MATCH_Rr;
	this->m_dAiPmThreshold = 0.5;
 }

CMarkerManager::~CMarkerManager(void)
{
	this->cleanMarks();
}

int CMarkerManager::newMegMarkerxj(CString sName, COLORREF color, CMarkerDataxj *pMegMarkerxj)
{
	if(!pMegMarkerxj){
		pMegMarkerxj = new CMarkerDataxj();
		if(!pMegMarkerxj){
			::AfxMessageBox(_T("Add new Marker error!"));
			return false;
		}
	}
	ASSERT(pMegMarkerxj);
	pMegMarkerxj->m_color = color;
	pMegMarkerxj->m_sName = sName;
	this->m_nCurntMarkxj = this->m_paTrigMarkxj.Add(pMegMarkerxj);

	return this->m_nCurntMarkxj;
}

int CMarkerManager::getTotalMarkxj()
{
	return this->m_paTrigMarkxj.GetSize();
}

int CMarkerManager::deleteMegMarkerxj(int nIndex)
{
	if(this->m_paTrigMarkxj.GetSize() <= 0){
		return false;
	}
	int nMax = this->m_paTrigMarkxj.GetUpperBound();
	if(nMax < 0) return false;

	if(nIndex == -1){
		nIndex = this->m_nCurntMarkxj;
	}
	if(nIndex > nMax) nIndex = nMax;// return false;
	if(nIndex < 0) nIndex = 0;//return false;
	this->m_paTrigMarkxj.RemoveAt(nIndex);
	this->m_paTrigMarkxj.FreeExtra();

	//new size;
	int ns = this->m_paTrigMarkxj.GetSize();
	if( ns <= 0){
		this->m_nCurntMarkxj = -1;
	}
	if(this->m_nCurntMarkxj >= ns){
		this->m_nCurntMarkxj = ns -1;
	}

	return m_nCurntMarkxj;
}

int CMarkerManager::cleanMarks(void)
{
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			delete pMM;
		}
	}
	this->m_paTrigMarkxj.RemoveAll();
	this->m_nCurntMarkxj = -1;
	return true;
}

int CMarkerManager::addTrigger(int nValue, int nValueDiffRng, unsigned int uPt2TrlBgn,unsigned int uTotalSample)
{
	CMarkerDataxj* pTrig = new CMarkerDataxj();
	if(!pTrig) return false;
	pTrig->m_nValue = nValue;
	pTrig->m_nValueRange = nValueDiffRng;
	pTrig->m_nPrePts = uPt2TrlBgn;
	pTrig->m_nPrePtsRange = 0;//new;
	pTrig->m_nPostPts = uTotalSample-uPt2TrlBgn;
	pTrig->m_nPostPtsRange = 0;

	this->m_paTrigMarkxj.Add(pTrig);
	this->m_nCurntMarkxj = this->m_paTrigMarkxj.GetSize()-1;

	return m_nCurntMarkxj;	 
	//MarkTrigClass* pTM = new MarkTrigClass;
	//if(pTM){
	//	pTM->uPoint2TrialBegin =	uPt2TrlBgn;
	//	pTM->nTrial=0;
	//	pTM->fTime2SyncPnt = 0;
	//	pTrig->m_aTrgMrk.Add(pTM);
	//}else{
	//	return -1;
	//}
}

CMarkerDataxj* CMarkerManager::getMarker(int nID, bool bSetCrntID)
{
	INT_PTR nTotal = this->m_paTrigMarkxj.GetSize();
	if(nTotal <= 0) return NULL;

	if(nID == -1){
		nID = this->m_nCurntMarkxj;
	}
	//THERE IS NO ROUND INDEX;
	if(nID < 0) return NULL;// nID = 0;
	if(nID >= nTotal) return NULL;// nID = nTotal-1;

	if(bSetCrntID){
		this->m_nCurntMarkxj = nID;
	}
	return (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(nID);

}
 
CMarkerDataxj* CMarkerManager::getMarkerRoundIndx(int nID, bool bSetCrntID)
{
	if(this->m_paTrigMarkxj.GetSize() <= 0){
		return NULL;
	}
	int nMax = this->m_paTrigMarkxj.GetUpperBound();
	if(nMax < 0) return NULL;

	if(nID == -1){
		nID = this->m_nCurntMarkxj;
	}
	if(nID > nMax) nID = nMax;
	if(nID < 0) nID = 0;

	if(bSetCrntID){
		this->m_nCurntMarkxj = nID;
	}
	CMarkerDataxj* pMMkxj = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(nID);

	return pMMkxj;

}



int CMarkerManager::addTrigger2(int nID, int nVlume, CString sName, bool bRaw)
{
	CMarkerDataxj* pTrig = new CMarkerDataxj();
	if(pTrig) return false;

	pTrig->m_uMainClass = nID;
	pTrig->m_nValue = nVlume;
	pTrig->m_sName = sName;
	pTrig->m_bSetTrigNameVlum = true;
	if(bRaw){
		pTrig->m_nRawValue = nVlume;
		pTrig->m_sRawName = sName;
		pTrig->m_sComment.Format(_T("%d->%s"),nVlume,sName);
	}
	this->m_paTrigMarkxj.Add(pTrig);
	
	return this->m_nCurntMarkxj = this->m_paTrigMarkxj.GetSize()-1;
}

int CMarkerManager::copyNewTrigType(CMarkerDataxj* pNewMegMarkerxj, bool bCheckAddNew)
{
	if(bCheckAddNew){
		INT_PTR n = this->m_paTrigMarkxj.GetSize();
		for(INT_PTR i=0; i < n; i++){
			CMarkerDataxj* pOld = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
			if(pOld){
				if(pOld->isSameTrigValue(pNewMegMarkerxj->m_nValue,0)){//same, can't add as new;
					pOld->updatePrePtRange(pNewMegMarkerxj->m_nPrePts,pNewMegMarkerxj->m_nValue);//update range;
					return false;
				}
			}
		}
		//sounds like a new one;
		CMarkerDataxj* pNew = new CMarkerDataxj();
		if(!pNew) return false;
		*pNew = *pNewMegMarkerxj;
		//pNew->m_nCurrentMark = 0;
		this->m_paTrigMarkxj.Add(pNew);
		this->m_nCurntMarkxj = this->m_paTrigMarkxj.GetSize()-1;

		return this->m_paTrigMarkxj.GetSize();
	}else{
		if(pNewMegMarkerxj){
			CMarkerDataxj* pNew = new CMarkerDataxj();
			if(!pNew) return false;
			*pNew = *pNewMegMarkerxj;
			this->m_paTrigMarkxj.Add(pNew);
			this->m_nCurntMarkxj = this->m_paTrigMarkxj.GetSize()-1;
		}
		return m_paTrigMarkxj.GetSize();
	}
}
 

int CMarkerManager::getCurrentMark(void)
{
	return this->m_nCurntMarkxj;
}

int CMarkerManager::addMarker(CMarkerDataxj* pMarkerDataxj)
{
	if(!pMarkerDataxj) return -1;
	return m_paTrigMarkxj.Add(pMarkerDataxj);
 
}
int CMarkerManager::addFindMatchMarker(CMarkerDataxj* pMarkerDataxj)
{
	if(!pMarkerDataxj) return 0;

	INT_PTR n = this->m_paTrigMarkxj.GetSize();
	for (INT_PTR i = 0; i < n; i++){
		CMarkerDataxj* pOld = (CMarkerDataxj*)this->m_paTrigMarkxj.GetAt(i);
		if (pOld){
			if (0 == pOld->m_sRawName.Compare(pMarkerDataxj->m_sRawName)){//same, just add the points;
				
				//get the last one;
				int large = pMarkerDataxj->m_aMk.GetUpperBound();
				pOld->m_aMk.Add(pMarkerDataxj->m_aMk.GetAt(large));
				pMarkerDataxj->m_aMk.RemoveAt(large);

				return 1;
 			}
		}
	}

	//not match;
	m_paTrigMarkxj.Add(pMarkerDataxj);


	return 2; 
 
}

int CMarkerManager::getTrialTrigID(const int nTrial)
{
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			if(pMM->findTrial(nTrial)) return i;
		}
	}
 	return -1;
}

CString CMarkerManager::getTrialTriggerName(const int nTrial)
{
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			if(pMM->findTrial(nTrial)){
				return pMM->m_sName;
			}
		}
	}
	return _T("Trigger?");
}

CString CMarkerManager::getTrialAllTrigInfoPro(const int nTrial, __int64& nTotalTrig)
{
	nTotalTrig = 0;
	CString sTrlMks, st;
	sTrlMks.Format(_T("Trial %d "), nTrial);

	int nFindMarkMarked = 0;
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			INT_PTR nMax = pMM->m_aMk.GetSize();
			if (nMax < 0) continue;
			int nFind1stMk = 0;
			int nMkRepeat = 0;
			for (INT_PTR i = 0; i < nMax; i++){
				MarkTrigClass* pTM = (MarkTrigClass*)pMM->m_aMk.GetAt(i);
				if (pTM){
					if (pTM->nTrial == nTrial){//this trial has this marker
						if (nFind1stMk){
							st.Format(_T("name:%s Time2SpBC:%f Time2SpE:%f Pt2SpBC:%I64d Pt2SpE:%I64d   "), pMM->m_sName, pTM->dTime2SyncPntBC, pTM->dTime2SyncPntE, pTM->uIndexBC, pTM->uIndexE);
							nFindMarkMarked++;
							nFind1stMk = false;
						} else{
							st.Format(_T(" Time2SpBC:%f Time2SpE:%f Pt2SpBC:%I64d Pt2SpE:%I64d   "), pTM->dTime2SyncPntBC, pTM->dTime2SyncPntE, pTM->uIndexBC, pTM->uIndexE);
						}
						sTrlMks += st;
 						nMkRepeat++;
					} 
				}
			}

			//repeat;
			st.Format(_T("*Repeat:%d  "), nMkRepeat);
			sTrlMks += st;
 		}
	}

	//repeat;
	st.Format(_T("*TotalMark:%d  \n"), nFindMarkMarked);
	sTrlMks += st;
	nTotalTrig = nFindMarkMarked;

	return sTrlMks;
}


CString CMarkerManager::getTrialAllTrigInfoStd(const int nTrial, __int64& nTotalTrig)
{
	nTotalTrig = 0;
	CString sTrlMks, st;
	sTrlMks.Format(_T("%d "), nTrial);

	int nFindMarkMarked = 0;
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			INT_PTR nMax = pMM->m_aMk.GetSize();
			if (nMax < 0) continue;

			int nFind1stMk = true;
			int nMkRepeat = 0;
			for (INT_PTR i = 0; i < nMax; i++){
				MarkTrigClass* pTM = (MarkTrigClass*)pMM->m_aMk.GetAt(i);
				if (pTM){
					if (pTM->nTrial == nTrial){//this trial has this marker
						if (nFind1stMk){
							st.Format(_T(" %s  %f   %I64d "), pMM->m_sName, pTM->dTime2SyncPntBC,  pTM->uIndexBC );
							nFindMarkMarked++;
							nFind1stMk = false;
						} else{
							st.Format(_T(" %f  %I64d "), pTM->dTime2SyncPntBC,  pTM->uIndexBC );
						}
						sTrlMks += st;
 						nMkRepeat++;
					} 
				}
			}

			//repeat;
			if (nMkRepeat > 0){
				st.Format(_T("  %d  "), nMkRepeat);
				sTrlMks += st;
			}

 		}
	}

	//repeat;
	if (nFindMarkMarked > 0){
		st.Format(_T(" %d  \n"), nFindMarkMarked);
		sTrlMks += st;
		nTotalTrig = nFindMarkMarked;
	} else{
 		sTrlMks += " \n";
	}


	return sTrlMks;
}

int CMarkerManager::setCurrentMark(int nID)
{
	if(this->m_paTrigMarkxj.GetSize() <= 0){
		return NULL;
	}
	int nMax = this->m_paTrigMarkxj.GetUpperBound();
	if(nMax < 0) return NULL;

 	if(nID > nMax) nID = nMax;
	if(nID < 0) nID = 0;
	this->m_nCurntMarkxj = nID;
	CMarkerDataxj* pMMkxj = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(nID);
	if(pMMkxj) return true;
	return false;
 
}


CMarkerDataxj* CMarkerManager::findMatchMarkerData(CMarkerDataxj* pNewMark)
{
	if(!pNewMark) return false;

	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			if(pMM->m_nValue == pNewMark->m_nValue){
				return 	pMM;
			}
		}
	}

	return NULL;
}


CMarkerDataxj* CMarkerManager::findMatchMarkerDataV(__int64 nValue)
{
 
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			if(pMM->m_nValue == nValue){
				return 	pMM;
			}
		}
	}

	return NULL;
}

CMarkerDataxj* CMarkerManager::findMatchMarkerVlmNam(__int64 nValue, CString sName, BOOL bMakeNew, BOOL bBoth)
{
 
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for (int i = 0; i < nTotal; i++) {
		CMarkerDataxj* pMM = (CMarkerDataxj*)this->m_paTrigMarkxj.GetAt(i);
		if (pMM) {
			if (bBoth) {
				if ((pMM->m_nValue == nValue) && (0 == pMM->m_sName.Compare(sName))) {//match?
					return 	pMM;
				}
			} else {
				if ((pMM->m_nValue == nValue) || (0 == pMM->m_sName.Compare(sName))) {//match?
					return 	pMM;
				}
			}

		}
	}

	if (bMakeNew) {
		CMarkerDataxj* pNew = new CMarkerDataxj();
		if (!pNew) return NULL;
		pNew->m_nValue = nValue;
		pNew->m_sName = sName;
		m_paTrigMarkxj.Add(pNew);
		return pNew;
	}

	return NULL;
}

int CMarkerManager::reloadAllBackup(void)
{
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			pMM->reloadBkMarkPts();
 		}
	}

	return nTotal;
}


int CMarkerManager::setAllBackup(void)
{
	int nTotal = this->m_paTrigMarkxj.GetSize();
	for(int i=0; i < nTotal; i++){
		CMarkerDataxj* pMM = (CMarkerDataxj* )this->m_paTrigMarkxj.GetAt(i);
		if(pMM){
			pMM->setMarkPts2Bk();
 		}
	}

	return nTotal;
}
