#include "stdafx.h"
#include "MeAcqTrial03Montage.h"


CMeAcqTrial03Montage::CMeAcqTrial03Montage()
{
}


CMeAcqTrial03Montage::~CMeAcqTrial03Montage()
{
	this->cleanMontageCrInfo();

}


int CMeAcqTrial03Montage::cleanMontageCrInfo()
{
	if (m_pMtgUnit4CommonRefxj) {
		delete m_pMtgUnit4CommonRefxj;
		m_pMtgUnit4CommonRefxj = NULL;
	}
	return true;
}

int CMeAcqTrial03Montage::cleanMontageIrInfo()
{
	int n = m_paMtgUnit4IndividualRefxj.GetSize();
	for (int i = 0; i < n; i++) {
		CMtgUnit4IndividualRefxj* mu = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(i);
		if (mu) {
			delete mu;
		}
	}

	this->m_paMtgUnit4IndividualRefxj.RemoveAll();

	return true;
}

int CMeAcqTrial03Montage::reverseMontageCrWB()
{
	if (!m_pMtgUnit4CommonRefxj) return false;
	if (!m_pMtgUnit4CommonRefxj->m_bMtgWorkBackup) {
		this->reverseMontageCrW();
	}

	CMtgUnit4CommonRefxj* pMcr = m_pMtgUnit4CommonRefxj;

	//prepare the common references;
	int r = pMcr->m_paInput2ChnlAryOperator.GetSize();
	if (r <= 0) {
		AfxMessageBox(_T("No reference channel has been setup or reversed"));
		return false;
	}
	CMeAcgChannelxj **ppChnl = this->m_ppMDChannelxj; if (!ppChnl) return false;
	int nTc = this->getTotalChannel();	if (nTc <= 0) return false;

	__int64 nCrMaxSample = 0;
	__int64 nCrMaxBk = 0;
	int nTotalRef = 0;
	for (int rr = 0; rr < r; rr++) {
		CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)pMcr->m_paInput2ChnlAryOperator.GetAt(rr);
		if (pRco) {
			__int64 s = this->getTotalSample(pRco->m_nChnlID); if (s > nCrMaxSample) nCrMaxSample = s;
			__int64 b = this->getChnlBkDataSz(pRco->m_nChnlID); if (b > nCrMaxBk)	  nCrMaxBk = b;
			nTotalRef++;
		}
	}
	if (nTotalRef <= 0) return false;
	if (nCrMaxSample <= 0) return false;
	if (nCrMaxBk <= 0) return false;


	//find channel;
	double* pCrData = NULL, *pCrBk = NULL;
	if (r > 1) {	 //prepare all;
		pCrData = new double[nCrMaxSample]; if (!pCrData) return false;
		pCrBk = new double[nCrMaxBk];   if (!pCrBk) return false;
		ZeroMemory(pCrData, nCrMaxSample*sizeof(double));
		ZeroMemory(pCrBk, nCrMaxBk*sizeof(double));

		nTotalRef = 0;
		for (int rr = 0; rr < r; rr++) {
			CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)pMcr->m_paInput2ChnlAryOperator.GetAt(rr);
			if (pRco) {
				__int64 s = this->getTotalSample(pRco->m_nChnlID); ASSERT(s <= nCrMaxSample);
				double* pS = this->getChannMEGData(pRco->m_nChnlID); ASSERT(pS);
				for (__int64 ss = 0; ss < s; ss++) {
					pCrData[ss] += (pS[ss] * pRco->m_dOperator);
				}

				__int64 b = this->getChnlBkDataSz(pRco->m_nChnlID); ASSERT(b <= nCrMaxBk);
				double* pB = this->getChnlBkData(pRco->m_nChnlID); ASSERT(pB);

				for (__int64 bb = 0; bb < b; bb++) {
					pCrBk[bb] += (pB[bb] * pRco->m_dOperator);
				}

				nTotalRef++;
			}
		}

		if (pMcr->m_dDivid > 0) {
			for (__int64 s = 0; s < nCrMaxSample; s++) {
				pCrData[s] /= pMcr->m_dDivid;
			}

			for (__int64 b = 0; b < nCrMaxBk; b++) {
				pCrBk[b] /= pMcr->m_dDivid;
			}

		}

	} else if (1 == r) {
		CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)pMcr->m_paInput2ChnlAryOperator.GetAt(0);
		if (pRco) {
			pCrData = this->getChannMEGData(pRco->m_nChnlID);
			pCrBk = this->getChnlBkData(pRco->m_nChnlID);
		}
	}
	if ((!pCrData) && (!pCrBk)) return false;

	//now the reference data are ready for substracting from all channels;
	int nChnl = pMcr->m_paInput1ChnlIdName.GetSize();
	for (int i = 0; i < nChnl; i++) {
		CMtgChnlIdNamexj* pIdName = (CMtgChnlIdNamexj*)pMcr->m_paInput1ChnlIdName.GetAt(i);
		if (!pIdName) continue;
		if (pIdName->m_nChnlID < 0) continue;
		if (pIdName->m_nChnlID >= nTc)	continue;

		//do it;
		double* pChlData = this->getChannMEGData(pIdName->m_nChnlID); if (!pChlData) continue;
		__int64 nDataSz = this->getTotalSample(pIdName->m_nChnlID); if (nDataSz <= 0) continue;
		if ((pCrData) && (pChlData)) {
			__int64 nDataSzMin = (nDataSz < nCrMaxSample) ? nDataSz : nCrMaxSample;
			for (__int64 i = 0; i < nDataSzMin; i++) {
				pChlData[i] += pCrData[i];

			}
		}

		double* pChlBk = this->getChnlBkData(pIdName->m_nChnlID); if (!pChlBk) continue;
		__int64 nChlBkSz = this->getChnlBkDataSz(pIdName->m_nChnlID); if (nChlBkSz <= 0) continue;
		if ((pCrBk) && (pChlBk)) {
			__int64 nBkSzMin = (nChlBkSz < nCrMaxBk) ? nChlBkSz : nCrMaxBk;
			for (__int64 i = 0; i < nBkSzMin; i++) {
				pChlBk[i] += pCrBk[i];
			}
		}


	}

	//data is done, change show;


	//clean up
	if (r > 1) {
		if (pCrData) delete pCrData; pCrData = NULL;
		if (pCrBk) delete pCrBk; pCrBk = NULL;
	}

	return true;
}


int CMeAcqTrial03Montage::addCopyMcrChnl(CMtgChnlIdNamexj* pChnlIdName)
{
	if (!pChnlIdName) return false;
	if (!m_pMtgUnit4CommonRefxj) {
		m_pMtgUnit4CommonRefxj = new CMtgUnit4CommonRefxj();
		if (!m_pMtgUnit4CommonRefxj) return false;
	}

	CMtgChnlIdNamexj* pNew = new CMtgChnlIdNamexj();
	(*pNew) = (*pChnlIdName);

	m_pMtgUnit4CommonRefxj->m_paInput1ChnlIdName.Add(pNew);

	return true;
}


int CMeAcqTrial03Montage::addCopyMuIr(CMtgUnit4IndividualRefxj* pMuIv)
{
	if (!pMuIv) return false;
	CMtgUnit4IndividualRefxj* pNew = new CMtgUnit4IndividualRefxj();
	if (!pNew) return false;

	(*pNew) = (*pMuIv);

	m_paMtgUnit4IndividualRefxj.Add(pNew);



	return true;
}


int CMeAcqTrial03Montage::reverseMontageCrW()
{
	if (!m_pMtgUnit4CommonRefxj) return false;
	if (m_pMtgUnit4CommonRefxj->m_bMtgWorkBackup) {
		this->reverseMontageCrWB();
	}
	CMtgUnit4CommonRefxj* pMcr = m_pMtgUnit4CommonRefxj;

	//prepare the common references;
	int r = pMcr->m_paInput2ChnlAryOperator.GetSize();
	if (r <= 0) {
		AfxMessageBox(_T("No reference channel has been setup or reversed"));
		return false;
	}
	CMeAcgChannelxj **ppChnl = this->m_ppMDChannelxj; if (!ppChnl) return false;
	int nTc = this->getTotalChannel();	if (nTc <= 0) return false;

	__int64 nCrMaxSample = 0;
	int nTotalRef = 0;
	for (int rr = 0; rr < r; rr++) {
		CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)pMcr->m_paInput2ChnlAryOperator.GetAt(rr);
		if (pRco) {
			__int64 s = this->getTotalSample(pRco->m_nChnlID); if (s > nCrMaxSample) nCrMaxSample = s;
			nTotalRef++;
		}
	}
	if (nTotalRef <= 0) return false;
	if (nCrMaxSample <= 0) return false;


	//find channel;
	double* pCrData = NULL, *pCrBk = NULL;
	if (r > 1) {	 //prepare all;
		pCrData = new double[nCrMaxSample]; if (!pCrData) return false;
		ZeroMemory(pCrData, nCrMaxSample*sizeof(double));

		nTotalRef = 0;
		for (int rr = 0; rr < r; rr++) {
			CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)pMcr->m_paInput2ChnlAryOperator.GetAt(rr);
			if (pRco) {
				__int64 s = this->getTotalSample(pRco->m_nChnlID); ASSERT(s <= nCrMaxSample);
				double* pS = this->getChannMEGData(pRco->m_nChnlID); ASSERT(pS);
				for (__int64 ss = 0; ss < s; ss++) {
					pCrData[ss] += (pS[ss] * pRco->m_dOperator);
				}

				nTotalRef++;
			}
		}

		if (pMcr->m_dDivid > 0) {
			for (__int64 s = 0; s < nCrMaxSample; s++) {
				pCrData[s] /= pMcr->m_dDivid;
			}

		}

	} else if (1 == r) {
		CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)pMcr->m_paInput2ChnlAryOperator.GetAt(0);
		if (pRco) {
			pCrData = this->getChannMEGData(pRco->m_nChnlID);
			pCrBk = this->getChnlBkData(pRco->m_nChnlID);
		}
	}
	if ((!pCrData) && (!pCrBk)) return false;

	//now the reference data are ready for substracting from all channels;
	int nChnl = pMcr->m_paInput1ChnlIdName.GetSize();
	for (int i = 0; i < nChnl; i++) {
		CMtgChnlIdNamexj* pIdName = (CMtgChnlIdNamexj*)pMcr->m_paInput1ChnlIdName.GetAt(i);
		if (!pIdName) continue;
		if (pIdName->m_nChnlID < 0) continue;
		if (pIdName->m_nChnlID >= nTc)	continue;

		//do it;
		double* pChlData = this->getChannMEGData(pIdName->m_nChnlID); if (!pChlData) continue;
		__int64 nDataSz = this->getTotalSample(pIdName->m_nChnlID); if (nDataSz <= 0) continue;
		if ((pCrData) && (pChlData)) {
			__int64 nDataSzMin = (nDataSz < nCrMaxSample) ? nDataSz : nCrMaxSample;
			for (__int64 i = 0; i < nDataSzMin; i++) {
				pChlData[i] += pCrData[i];

			}
		}

	}

	//data is done, change show;


	//clean up
	if (r > 1) {
		if (pCrData) delete pCrData; pCrData = NULL;
	}

	m_bHasDoneMtgCrW = false;

	return true;
}


int CMeAcqTrial03Montage::setMontageCr(CString sRefName, CPtrArray* ppARefs, double dDivid, int bWkBk)
{
	if (!m_pMtgUnit4CommonRefxj) {
		m_pMtgUnit4CommonRefxj = new CMtgUnit4CommonRefxj();
		if (!m_pMtgUnit4CommonRefxj) return false;
	}
	m_pMtgUnit4CommonRefxj->m_sInput2ChnlAryName = sRefName;
	int nAdd = 0;
	if (ppARefs) {
		__int64 n = ppARefs->GetSize();
		for (int i = 0; i < n; i++) {
			CMtgChnlOperatorxj* pMo = (CMtgChnlOperatorxj*)ppARefs->GetAt(i);
			if (pMo) {
				CMtgChnlOperatorxj* pNew = new CMtgChnlOperatorxj();
				if (pNew) {
					(*pNew) = (*pMo);
					m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.Add(pNew);
					nAdd++;
				}
			}
		}
	}
	m_pMtgUnit4CommonRefxj->m_dDivid = dDivid;
	m_pMtgUnit4CommonRefxj->m_bMtgWorkBackup = bWkBk;

	return nAdd;
}


int CMeAcqTrial03Montage::setMontageIr(CPtrArray* pMtgIr)
{
	this->cleanMontageIrInfo();
	if (!pMtgIr) return false;

	__int64 n = pMtgIr->GetSize();
	int nAdd = 0;
	for (int i = 0; i < n; i++) {
		CMtgUnit4IndividualRefxj* pIr = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(i);
		if (pIr) {
			CMtgUnit4IndividualRefxj* pNew = new CMtgUnit4IndividualRefxj();
			if (pNew) {
				m_paMtgUnit4IndividualRefxj.Add(pNew);
				nAdd++;
			}
		}
	}

	return nAdd;
}


int CMeAcqTrial03Montage::reverseMontageIr()
{

	//prepare the common references;
	const int r = m_paMtgUnit4IndividualRefxj.GetSize();
	if (r <= 0) {
		AfxMessageBox(_T("No reference channel has been setup"));
		return false;
	}
	CMeAcgChannelxj **ppChnl = this->m_ppMDChannelxj; if (!ppChnl) return false;
	int nTc = this->getTotalChannel();	if (nTc <= 0) return false;


	__int64 nCrMaxRefSz = 0;
	int nIrMaxRef = 0;
	for (int rr = 0; rr < r; rr++) {
		CMtgUnit4IndividualRefxj* pRiv = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(rr);
		if (!pRiv) continue;

		int nK = pRiv->m_paInput2ChnlAryOperator.GetSize();
		int nTotalRef = 0;
		for (int k = 0; k < nK; k++) {
			CMtgChnlOperatorxj* pRk = (CMtgChnlOperatorxj*)pRiv->m_paInput2ChnlAryOperator.GetAt(k);
			if (pRk) {
				int ck = pRk->m_nChnlID;
				__int64 b = this->getChnlBkDataSz(ck); if (b > nCrMaxRefSz)	  nCrMaxRefSz = b;
			}
			nTotalRef++;
		}

		if (nIrMaxRef < nTotalRef) nIrMaxRef = nTotalRef;

	}
	if (nIrMaxRef <= 0) return false;
	if (nCrMaxRefSz <= 0) return false;


	//find channel;
	double *pIrRef = NULL;
	if (nIrMaxRef > 1) {	 //prepare all;
		pIrRef = new double[nCrMaxRefSz];   if (!pIrRef) return false;
	}
	if (!pIrRef) return false;

	//now the reference data are ready for substracting from all channels;

	for (int ir = 0; ir < r; ir++) {
		CMtgUnit4IndividualRefxj* pRiv = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(ir); if (!pRiv) continue;

		//compute the references 
		double* pIrC = NULL;
		int nIrC = 0;
		int nK = pRiv->m_paInput2ChnlAryOperator.GetSize();
		if (nK > 1) {
			ASSERT(pIrRef);
			ZeroMemory(pIrRef, sizeof(double)*nCrMaxRefSz);

			for (int k = 0; k < nK; k++) {
				CMtgChnlOperatorxj* pRk = (CMtgChnlOperatorxj*)pRiv->m_paInput2ChnlAryOperator.GetAt(k);
				if (!pRk) continue;

				int ck = pRk->m_nChnlID;
				if ((ck <= -1) || (ck >= nTc)) {
					continue;
				}
				__int64 b = this->getChnlBkDataSz(ck); if (b <= 0) continue;
				double* pB = this->getChnlBkData(ck); if (!pB) continue;
				ASSERT(b <= nCrMaxRefSz);
				for (__int64 bb = 0; bb < b; bb++) {
					pIrRef[bb] += (pB[bb] * pRk->m_dOperator);
				}
			}
			if (pRiv->m_dDivid > 0) {
				for (__int64 bb = 0; bb < nCrMaxRefSz; bb++) {
					pIrRef[bb] /= pRiv->m_dDivid;
				}
			}
			pIrC = pIrRef;
			nIrC = nCrMaxRefSz;
		} else {
			CMtgChnlOperatorxj* pRk = (CMtgChnlOperatorxj*)pRiv->m_paInput2ChnlAryOperator.GetAt(0);//only 1, use 0;
			if (!pRk) continue;
			int ck = pRk->m_nChnlID;
			if ((ck <= -1) || (ck >= nTc)) {
				continue;
			}
			nIrC = this->getChnlBkDataSz(ck); if (nIrC <= 0) continue;
			pIrC = this->getChnlBkData(ck);   if (!pIrC) continue;
		}

		//prepare the main channels;
		int ci = pRiv->m_nInput1ChnlID;	 //individual reference may not have the channel ID
		if ((ci <= -1) || (ci >= nTc)) {
			continue;
		}

		//using the back up to produce the montage;
		ppChnl[ci]->reverseRawData();
		__int64 s = this->getTotalSample(ci);  if (s <= 0) continue;
		double* pData = ppChnl[ci]->getDataWave(); if (!pData) continue;

		//reverse it;
		__int64 nDataSzMin = (s < nIrC) ? s : nIrC;
		for (__int64 i = 0; i < nDataSzMin; i++) {
			pData[i] += pIrC[i];
		}

		//keep it in the trial 
	}

	//data is done, change show;
	this->cleanMontageIrInfo();

	//clean up
	if (r > 1) {
		if (pIrRef) delete pIrRef; pIrRef = NULL;
	}

	return true;
}


int CMeAcqTrial03Montage::doIndividualRefSubstract()
{
	if (m_bHasDoneMtgCrW) {
		reverseMontageIr();
	}

	//prepare the common references;
	const int r = m_paMtgUnit4IndividualRefxj.GetSize();
	if (r <= 0) {
		AfxMessageBox(_T("No reference channel has been setup"));
		return false;
	}
	CMeAcgChannelxj **ppChnl = this->m_ppMDChannelxj; if (!ppChnl) return false;
	int nTc = this->getTotalChannel();	if (nTc <= 0) return false;


	__int64 nCrMaxRefSz = 0;
	int nIrMaxRef = 0;
	for (int rr = 0; rr < r; rr++) {
		CMtgUnit4IndividualRefxj* pRiv = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(rr);
		if (!pRiv) continue;

		int nK = pRiv->m_paInput2ChnlAryOperator.GetSize();
		int nTotalRef = 0;
		for (int k = 0; k < nK; k++) {
			CMtgChnlOperatorxj* pRk = (CMtgChnlOperatorxj*)pRiv->m_paInput2ChnlAryOperator.GetAt(k);
			if (pRk) {
				int ck = pRk->m_nChnlID;
				if ((ck <= -1) || (ck >= nTc)) {
					ck = findChnlID4NameS(pRk->m_sName);
					if (ck <= -1) continue;
					pRk->m_nChnlID = ck;//set the references;
				}
				__int64 b = this->getChnlBkDataSz(ck); if (b > nCrMaxRefSz)	  nCrMaxRefSz = b;
			}
			nTotalRef++;
		}

		if (nIrMaxRef < nTotalRef) nIrMaxRef = nTotalRef;

	}
	if (nIrMaxRef <= 0) return false;
	if (nCrMaxRefSz <= 0) return false;


	//find channel;
	double *pIrRef = NULL;
	if (nIrMaxRef > 1) {	 //prepare all;
		pIrRef = new double[nCrMaxRefSz];   if (!pIrRef) return false;
	}
	if (!pIrRef) return false;

	//now the reference data are ready for substracting from all channels;
	//pTrial->cleanMontageIrInfo();

	for (int ir = 0; ir < r; ir++) {
		CMtgUnit4IndividualRefxj* pRiv = (CMtgUnit4IndividualRefxj*)m_paMtgUnit4IndividualRefxj.GetAt(ir); if (!pRiv) continue;

		//compute the references 
		double* pIrC = NULL;
		int nIrC = 0;
		int nK = pRiv->m_paInput2ChnlAryOperator.GetSize();
		if (nK > 1) {
			ASSERT(pIrRef);
			ZeroMemory(pIrRef, sizeof(double)*nCrMaxRefSz);

			for (int k = 0; k < nK; k++) {
				CMtgChnlOperatorxj* pRk = (CMtgChnlOperatorxj*)pRiv->m_paInput2ChnlAryOperator.GetAt(k);
				if (!pRk) continue;

				int ck = pRk->m_nChnlID;
				if ((ck <= -1) || (ck >= nTc)) {
					ck = findChnlID4NameS(pRk->m_sName);
					if (ck <= -1) continue;
				}
				__int64 b = this->getChnlBkDataSz(ck); if (b <= 0) continue;
				double* pB = this->getChnlBkData(ck); if (!pB) continue;
				ASSERT(b <= nCrMaxRefSz);
				for (__int64 bb = 0; bb < b; bb++) {
					pIrRef[bb] += (pB[bb] * pRk->m_dOperator);
				}
			}
			if (pRiv->m_dDivid > 0) {
				for (__int64 bb = 0; bb < nCrMaxRefSz; bb++) {
					pIrRef[bb] /= pRiv->m_dDivid;
				}
			}
			pIrC = pIrRef;
			nIrC = nCrMaxRefSz;
		} else {
			CMtgChnlOperatorxj* pRk = (CMtgChnlOperatorxj*)pRiv->m_paInput2ChnlAryOperator.GetAt(0);//only 1, use 0;
			if (!pRk) continue;
			int ck = pRk->m_nChnlID;
			if ((ck <= -1) || (ck >= nTc)) {
				ck = findChnlID4NameS(pRk->m_sName);
				if (ck <= -1) continue;
			}
			nIrC = this->getChnlBkDataSz(ck); if (nIrC <= 0) continue;
			pIrC = this->getChnlBkData(ck);   if (!pIrC) continue;
		}

		//prepare the main channels;
		int ci = pRiv->m_nInput1ChnlID;	 //individual reference may not have the channel ID
		if ((ci <= -1) || (ci >= nTc)) {
			ci = findChnlID4NameS(pRiv->m_sInput1ChnlName);
			if (ci <= -1) continue;
		}

		//using the back up to produce the montage;
		ppChnl[ci]->reverseRawData();
		__int64 s = this->getTotalSample(ci);  if (s <= 0) continue;
		double* pData = ppChnl[ci]->getDataWave(); if (!pData) continue;

		//do it;
		__int64 nDataSzMin = (s < nIrC) ? s : nIrC;
		for (__int64 i = 0; i < nDataSzMin; i++) {
			pData[i] -= pIrC[i];
		}

	}

	//data is done, change show;

	//clean up
	if (r > 1) {
		if (pIrRef) delete pIrRef; pIrRef = NULL;
	}
	this->m_bHasDoneMtgIr = true;

	return true;

}


int CMeAcqTrial03Montage::doCommonRefSubstractW()
{
	if (!m_pMtgUnit4CommonRefxj) return false;
	if (m_bHasDoneMtgCrW) {
		reverseMontageCrW();
	}

	//prepare the common references;
	const int r = m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.GetSize();
	if (r <= 0) {
		AfxMessageBox(_T("No reference channel has been setup"));
		return false;
	}
	CMeAcgChannelxj **ppChnl = this->m_ppMDChannelxj; if (!ppChnl) return false;
	int nTc = this->getTotalChannel();	if (nTc <= 0) return false;


	__int64 nCrMaxSample = 0;
	int nTotalRef = 0;
	for (int rr = 0; rr < r; rr++) {
		CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.GetAt(rr);
		if (pRco) {
			__int64 s = this->getTotalSample(pRco->m_nChnlID); if (s > nCrMaxSample) nCrMaxSample = s;
			nTotalRef++;
		}
	}
	if (nTotalRef <= 0) return false;
	if (nCrMaxSample <= 0) return false;


	//find channel;
	double* pCrData = NULL;
	if (r > 1) {	 //prepare all;
		pCrData = new double[nCrMaxSample]; if (!pCrData) return false;
		ZeroMemory(pCrData, nCrMaxSample*sizeof(double));

		nTotalRef = 0;
		for (int rr = 0; rr < r; rr++) {
			CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.GetAt(rr);
			if (pRco) {

				__int64 s = this->getTotalSample(pRco->m_nChnlID); ASSERT(s <= nCrMaxSample);
				double* pS = this->getChannMEGData(pRco->m_nChnlID); ASSERT(pS);
				for (__int64 ss = 0; ss < s; ss++) {
					pCrData[ss] += (pS[ss] * pRco->m_dOperator);
				}

				nTotalRef++;
			}
		}

		if (m_pMtgUnit4CommonRefxj->m_dDivid > 0) {
			for (__int64 s = 0; s < nCrMaxSample; s++) {
				pCrData[s] /= m_pMtgUnit4CommonRefxj->m_dDivid;
			}
		}

	} else if (1 == r) {
		CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.GetAt(0);
		if (pRco) {
			pCrData = this->getChannMEGData(pRco->m_nChnlID);
		}
	}
	if (!pCrData) return false;

	//now the reference data are ready for substracting from all channels;

	int nChnl = m_pMtgUnit4CommonRefxj->m_paInput1ChnlIdName.GetSize();
	for (int i = 0; i < nChnl; i++) {
		CMtgChnlIdNamexj* pIdName = (CMtgChnlIdNamexj*)m_pMtgUnit4CommonRefxj->m_paInput1ChnlIdName.GetAt(i);
		if (!pIdName) continue;
		if (pIdName->m_nChnlID < 0) continue;
		if (pIdName->m_nChnlID >= nTc)	continue;

		//reference should not be touched; 
		int r = m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.GetSize();
		for (int rr = 0; rr < r; rr++) {
			CMtgChnlOperatorxj* pRco = (CMtgChnlOperatorxj*)m_pMtgUnit4CommonRefxj->m_paInput2ChnlAryOperator.GetAt(rr);
			if (pRco) {
				if (pRco->m_nChnlID == pIdName->m_nChnlID) {
					//CString si;
					//si.Format(_T("Channel %s(%d) and references %s(%d) are same?!"), pIdName->m_sChnlName, pIdName->m_nChnlID, pRco->m_sName, pRco->m_nChnlID);
					//AfxMessageBox(si);
					continue;
				}
			}
		}


		//do it;
		double* pChlData = this->getChannMEGData(pIdName->m_nChnlID); if (!pChlData) continue;
		__int64 nDataSz = this->getTotalSample(pIdName->m_nChnlID); if (nDataSz <= 0) continue;
		__int64 nDataSzMin = (nDataSz < nCrMaxSample) ? nDataSz : nCrMaxSample;
		for (__int64 i = 0; i < nDataSzMin; i++) {
			pChlData[i] -= pCrData[i];
		}
	}

	//data is done, change show;

	//clean up
	if (r > 1) {
		if (pCrData) delete pCrData; pCrData = NULL;
	}
	m_bHasDoneMtgCrW = true;

	return true;
}


int CMeAcqTrial03Montage::cleanMontageBsc()
{
	if (m_pMontgAvrgChnlMeg) {
		delete m_pMontgAvrgChnlMeg;
		m_pMontgAvrgChnlMeg = NULL;
		return true;
	}
	return false;
}


int CMeAcqTrial03Montage::cleanMontageStd()
{
	if (m_pMontgAvrgChnlMeg) {
		delete m_pMontgAvrgChnlMeg;
		m_pMontgAvrgChnlMeg = NULL;
	}
	return 0;
}
