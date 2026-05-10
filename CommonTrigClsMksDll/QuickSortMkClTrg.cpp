#include "stdafx.h"
#include "QuickSortMkClTrg.h"

int g_nSrtKey = SRT_MCT_KV_RR;

/* This function takes last element as pivot, places
the pivot element at its correct position in sorted
array, and places all smaller (smaller than pivot)
to left of pivot and all greater elements to right
of pivot */
int partitionMct(MarkTrigClass **pVs, int low, int high)
{
	double  dPivot = pVs[high]->getMctKey(g_nSrtKey);// dKurtosis; // pivot  
	MarkTrigClass *t = NULL;
	int i = (low - 1); // Index of smaller element  
	for (int j = low; j <= high - 1; j++) {
		// If current element is smaller than or  
		// equal to pivot  
		if (pVs[j]->getMctKey(g_nSrtKey) <= dPivot) {
			i++; // increment index of smaller element  
			//swap(&arr[i], &arr[j]);
			t = pVs[i];
			pVs[i] = pVs[j];
			pVs[j] = t;
		}
	}
	//swap(&arr[i + 1], &arr[high]);
	t = pVs[i + 1];
	pVs[i + 1] = pVs[high];
	pVs[high] = t;

	return (i + 1);
}
/* The main function that implements QuickSort
arr[] --> Array to be sorted,
low --> Starting index,
high --> Ending index */
void quickSortMct(MarkTrigClass **pVs, int low, int high)
{
	if (low < high) {
		/* pi is partitioning index, arr[p] is now at right place */
		int pi = partitionMct(pVs, low, high);

		// Separately sort elements before partition and after partition  
		quickSortMct(pVs, low, pi - 1);
		quickSortMct(pVs, pi + 1, high);
	}
}


CQuickSortMkClTrg::CQuickSortMkClTrg()
{
}


CQuickSortMkClTrg::~CQuickSortMkClTrg()
{
}


int CQuickSortMkClTrg::sort(CMarkerData* pMkData, int nSrtKey)
{
	if (-1 == nSrtKey) {
		nSrtKey = pMkData->m_nSrtKey;
	} else {
		pMkData->m_nSrtKey = nSrtKey;
	}

	int nSz = pMkData->m_aMk.GetSize(); if (nSz <= 1) return false;
	MarkTrigClass **pVs = new  MarkTrigClass *[nSz];   if (!pVs) return false;
	int nT = 0;
	for (int i = 0; i < nSz; i++) {
		MarkTrigClass *pV = (MarkTrigClass *)pMkData->m_aMk.GetAt(i);
		if (pV) {
			pVs[i] = pV;
			nT++;
		}
	}
	g_nSrtKey = nSrtKey;

	quickSortMct(pVs, 0, nT - 1);

	//re-order from large to small  
	pMkData->m_aMk.RemoveAll();
	for (int k = nT - 1; k >= 0; k--) {
		pMkData->m_aMk.Add(pVs[k]);
	}


	return true;
 }
