#include "stdafx.h"
#include "MeAcqTrial06SEEGIeeg.h"


CMeAcqTrial06SEEGIeeg::CMeAcqTrial06SEEGIeeg()
{
}


CMeAcqTrial06SEEGIeeg::~CMeAcqTrial06SEEGIeeg()
{
}

CSeegProbexj* CMeAcqTrial06SEEGIeeg::getSeegProbe(int nId)
{
	if (-1 == nId) {
		nId = m_nCrntSeegProbe;
	}
	int n = m_paSeegProbe.GetSize();
	if (n <= 0) return NULL;
	if (nId < 0) nId = 0;
	if (nId >= n) nId = n - 1;

	return (CSeegProbexj*)m_paSeegProbe.GetAt(nId);

}

int CMeAcqTrial06SEEGIeeg::cleanSeegProbe()
{

	__int64 n = m_paSeegProbe.GetSize();

	for (__int64 i = 0; i < n; i++) {
		CSeegProbexj* pSe = (CSeegProbexj*)m_paSeegProbe.GetAt(i);
		if (pSe) {
			delete pSe;
		}
	}
	m_paSeegProbe.RemoveAll();
	m_nCrntSeegProbe = n - 1;

	return n;
}

int CMeAcqTrial06SEEGIeeg::deleteSeegProbe(int nId)
{
	if (-1 == nId) {
		nId = m_nCrntSeegProbe;
	}
	int n = m_paSeegProbe.GetSize();
	if (n <= 0) return NULL;
	if (nId < 0) nId = 0;
	if (nId >= n) nId = n - 1;

	CSeegProbexj* pSe = (CSeegProbexj*)m_paSeegProbe.GetAt(nId);
	if (pSe) {
		delete pSe;
		m_paSeegProbe.RemoveAt(nId);
	}

	//correct current selection;
	n = m_paSeegProbe.GetSize();
	if (n <= 0) m_nCrntSeegProbe = -1;// NULL;
	if (m_nCrntSeegProbe < 0) m_nCrntSeegProbe = 0;
	if (m_nCrntSeegProbe >= n) m_nCrntSeegProbe = n - 1;

	return n;
}

int CMeAcqTrial06SEEGIeeg::getSeegProbeCrntID()
{

	int nId = m_nCrntSeegProbe;

	int n = m_paSeegProbe.GetSize();
	if (n <= 0) return NULL;
	if (nId < 0) nId = 0;
	if (nId >= n) nId = n - 1;

	m_nCrntSeegProbe = nId;

	return nId;
}

int CMeAcqTrial06SEEGIeeg::addSeegProbe(CSeegProbexj* pSeegProbe)
{
	if (!pSeegProbe) return false;
	m_paSeegProbe.Add(pSeegProbe);
	m_nCrntSeegProbe = m_paSeegProbe.GetUpperBound();

	return m_nCrntSeegProbe;
}
