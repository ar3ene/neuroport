#include "stdafx.h"
#include "SeegProbe.h"


CSeegProbe::CSeegProbe()
	: m_nListID(0)
	, m_nSeegProbeMode(SEEGPROBE_USER_DEFINED_1)
	, m_bSetSeegProbeBase(0)
	, m_bSetSeegProbeTip(0)
	, m_bCalculateSeegProbeContacts(0)
	, m_bShowContact(true)
	, m_nShowProbeSize2D(2)
	, m_nContactPenSize(2)
{
	this->m_dMadeDiameter = 0.8;
	this->m_dMadeInterConnect = 3.5;
	this->m_dMadeContactSz = 2.0;
	this->m_dMadeLengthWork = 33.5;
	this->m_dMadeLengthImplant = 45.5;
	m_dMadeLengthTotal = m_dMadeLengthImplant + 40;

	for (int i = 0; i < 3; i++){
		this->m_pdBase4[i] = 80;
		this->m_pdTip4[i] = 0;
		this->m_pdExt4[i] = 0;
		this->m_pdDir4[i] = 0;
	}
	this->m_pdBase4[3] = 3;
	this->m_pdTip4[3] = 2;
	this->m_dExtendPcnt = 1;

	this->computeExtend();

 	this->m_nContactCrnt = 0;
	
	this->m_dShowContactSize3D = 4;
	this->m_nShowContactSize2D = 2;
	this->m_bShowProbe = true;
	this->m_cProbeColor = RGB(0, 0, 250);
	this->m_bShowContact = true;
	this->m_cContactColor = RGB(250, 0, 250);

	this->m_sName = "SEEG Probe";
	this->m_sNote = "SEEG depth electrodes";

	setProbeMode(SEEGPROBE_USER_DEFINED_1);

}


CSeegProbe::~CSeegProbe()
{

	this->cleanContacts();

}


int CSeegProbe::setupProbeColor()
{
	CColorDialog dlg;
	dlg.m_cc.Flags |= CC_FULLOPEN | CC_RGBINIT;
	dlg.m_cc.rgbResult = m_cProbeColor;// m_cShowColor;
	if (IDOK == dlg.DoModal()){
		m_cProbeColor = dlg.GetColor();
		return true;
	}

	return false;
}
int CSeegProbe::setupContactColor()
{
	CColorDialog dlg;
	dlg.m_cc.Flags |= CC_FULLOPEN | CC_RGBINIT;
	dlg.m_cc.rgbResult = m_cContactColor;// m_cShowColor;
	if (IDOK == dlg.DoModal()){
		m_cContactColor = dlg.GetColor();
		return true;
	}

	return false;
}

int CSeegProbe::setProbeMode(int nMode)
{
	if (m_paContacts.GetSize() > 1){
		if (IDYES == AfxMessageBox(_T("Delete the existing contacts and set new?!"), MB_YESNO)){
			cleanContacts();
		} else{
			return false;
		}
	}



	switch (nMode){
	case  SEEGPROBE_HUAKEHENSHEN_8:
	{
		for (int i = 0; i < 8; i++){
			SEEG_CONTACT* sc = new SEEG_CONTACT();
			sc->dPos4[0] = i*3.5;
			sc->sCntctName.Format(_T("Contact%d"), 1 + i);// = m_sName;
			m_paContacts.Add(sc);
		}

		m_dMadeDiameter = 0.8;
		m_dMadeInterConnect = 3.5;
		m_dMadeContactSz = 2.0;
		m_dMadeLengthWork = 26.5;
		m_dMadeLengthImplant = 36.5;
		m_dMadeLengthTotal = m_dMadeLengthImplant+40;


	}
	break;
	case  SEEGPROBE_HUAKEHENSHEN_10:
   	{
		for (int i = 0; i < 10; i++){
			SEEG_CONTACT* sc = new SEEG_CONTACT();
			sc->dPos4[0] = i*3.5;
			sc->sCntctName.Format(_T("Contact%d"), 1 + i);// = m_sName;
			m_paContacts.Add(sc);
		}
		m_dMadeDiameter = 0.8;
		m_dMadeInterConnect = 3.5;
		m_dMadeContactSz = 2.0;
		m_dMadeLengthWork = 33.5;
		m_dMadeLengthImplant = 43.5;
		m_dMadeLengthTotal = m_dMadeLengthImplant+40;

	}
	break;
	case SEEGPROBE_HUAKEHENSHEN_12:
   	{
		for (int i = 0; i < 12; i++){
			SEEG_CONTACT* sc = new SEEG_CONTACT();
			sc->dPos4[0] = i*3.5;
			sc->sCntctName.Format(_T("Contact%d"), 1 + i);// = m_sName;
			m_paContacts.Add(sc);
		}
		m_dMadeDiameter = 0.8;
		m_dMadeInterConnect = 3.5;
		m_dMadeContactSz = 2.0;
		m_dMadeLengthWork = 40.5;
		m_dMadeLengthImplant = 50.5;
		m_dMadeLengthTotal = m_dMadeLengthImplant + 40;
	}
	break;
 	case SEEGPROBE_HUAKEHENSHEN_16:
   	{
		for (int i = 0; i < 16; i++){
			SEEG_CONTACT* sc = new SEEG_CONTACT();
			sc->dPos4[0] = i*3.5;
			sc->sCntctName.Format(_T("Contact%d"), 1 + i);// = m_sName;
			m_paContacts.Add(sc);
		}
		m_dMadeDiameter = 0.8;
		m_dMadeInterConnect = 3.5;
		m_dMadeContactSz = 2.0;
		m_dMadeLengthWork = 54.5;
		m_dMadeLengthImplant = 64.5;
		m_dMadeLengthTotal = m_dMadeLengthImplant + 40;

	}
	break;
	default:  //SEEGPROBE_USER_DEFINED_1

		for (int i = 0; i < 2; i++){
			SEEG_CONTACT* sc = new SEEG_CONTACT();
			sc->dPos4[0] = m_pdTip4[0] + i*m_dMadeInterConnect;
			sc->dPos4[1] = m_pdTip4[1];
			sc->dPos4[2] = m_pdTip4[2];
			sc->sCntctName.Format(_T("Contact%d"), 1 + i);// = m_sName;
			m_paContacts.Add(sc);
		}
		m_dMadeDiameter = 0.8;
		m_dMadeInterConnect = 3.5;
		m_dMadeContactSz = 2.0;
		m_dMadeLengthWork = 33.5;
		m_dMadeLengthImplant = 43.5;
		m_dMadeLengthTotal = m_dMadeLengthImplant + 40;
	}

	return true;
}


int CSeegProbe::cleanContacts()
{
	__int64 nContactTotal = m_paContacts.GetSize();
	for (__int64 i = 0; i < nContactTotal; i++){
		SEEG_CONTACT* pSc = (SEEG_CONTACT*)m_paContacts.GetAt(i);
		if (pSc){
			delete pSc;
		}
	}

	m_paContacts.RemoveAll();
	m_nContactCrnt = -1;

	return true;
}


int CSeegProbe::computeContactPos()
{
	if (!m_bSetSeegProbeBase){
		if (IDYES != AfxMessageBox(_T("SEEG Probe base position has not been set! Continue?"), MB_YESNO)){
			return false;
		}
	}
	if (!m_bSetSeegProbeTip){
		if (IDYES != AfxMessageBox(_T("SEEG Probe tip position has not been set! Continue?"), MB_YESNO)){
			return false;
		}
	}

	int nTotalContact = m_paContacts.GetSize();
	for (int i = 0; i < nTotalContact; i++){
		SEEG_CONTACT* sc =  (SEEG_CONTACT* )m_paContacts.GetAt(i);
		if (!sc) {
			AfxMessageBox(_T("Wrong contact in SEEG Probe!?"));
			continue;
		}
		if (0 == i){ //special case, at the tip;
			sc->dPos4[0] = m_pdTip4[0];
			sc->dPos4[1] = m_pdTip4[1];
			sc->dPos4[2] = m_pdTip4[2];
		} else{	//move from the tip to the base;
			if (!lerpByDistance(m_pdTip4, m_pdBase4, i*m_dMadeInterConnect, sc->dPos4)){
				AfxMessageBox(_T("Calculate SEEG Probe error!"));
			}
		}
 	}
 
	return true;
}


int CSeegProbe::computeExtend()
{
	//m_dExtendPcnt -= 100.0;                             // what to ADD
	//m_dExtendPcnt /= 100.0;                             // make multiplier
	double dExtendPctn = m_dExtendPcnt;// *(-1.0);
	dExtendPctn /= 100.0;

	m_pdExt4[0] = m_pdTip4[0] + dExtendPctn * (m_pdTip4[0] - m_pdBase4[0]); // scale each point
	m_pdExt4[1] = m_pdTip4[1] + dExtendPctn * (m_pdTip4[1] - m_pdBase4[1]); // scale each point
	m_pdExt4[2] = m_pdTip4[2] + dExtendPctn * (m_pdTip4[2] - m_pdBase4[2]); // scale each point

	return true;

	/*
	Vector3 Lerp(Vector3 start, Vector3 end, float percent)
	{
	return (start + percent*(end - start));
	}
	*/
}

int CSeegProbe::extendTip2Dist(double dDist, double* pPt4)
{
	ASSERT(m_pdTip4);
	ASSERT(m_pdBase4);
	ASSERT(pPt4);

	if (dDist <= 0) {
		pPt4[0] = m_pdTip4[0];
		pPt4[1] = m_pdTip4[1];
		pPt4[2] = m_pdTip4[2];
		return false;
	}


	//1.substract
	double b_a[3];
	b_a[0] = m_pdTip4[0] - m_pdBase4[0];
	b_a[1] = m_pdTip4[1] - m_pdBase4[1];
	b_a[2] = m_pdTip4[2] - m_pdBase4[2];

	//2.normalize;
	double dl = sqrt(b_a[0] * b_a[0] + b_a[1] * b_a[1] + b_a[2] * b_a[2]);
	if (dl <= 0) return false;

	double nBa[3];
	nBa[0] = b_a[0] / dl;
	nBa[1] = b_a[1] / dl;
	nBa[2] = b_a[2] / dl;

	//3. find a vector of length dX in the same direction
	double a2b[3];
	a2b[0] = dDist*nBa[0];
	a2b[1] = dDist*nBa[1];
	a2b[2] = dDist*nBa[2];


	//3.calculate point position
	pPt4[0] = m_pdTip4[0] + a2b[0];
	pPt4[1] = m_pdTip4[1] + a2b[1];
	pPt4[2] = m_pdTip4[2] + a2b[2];


	return true;
}

int CSeegProbe::extendBas2Dist(double dDist, double* pPt4)
{
	ASSERT(m_pdTip4);
	ASSERT(m_pdBase4);
	ASSERT(pPt4);
	//from the contact closest to the base;
	int nTotalContact = m_paContacts.GetSize();

	double dExtBase = (nTotalContact - 1)*m_dMadeInterConnect + dDist;

	if (dExtBase <= 0) {
		pPt4[0] = m_pdBase4[0];
		pPt4[1] = m_pdBase4[1];
		pPt4[2] = m_pdBase4[2];
		return false;
	}

	if (!lerpByDistance(m_pdTip4, m_pdBase4, dExtBase, pPt4)) {
		AfxMessageBox(_T("Calculate SEEG Probe error!"));
		return false;
	}

	return true;

	/*
	
	
	//1.substract
	double b_a[3];
	b_a[0] = m_pdBase4[0] - m_pdTip4[0];
	b_a[1] = m_pdBase4[1] - m_pdTip4[1];
	b_a[2] = m_pdBase4[2] - m_pdTip4[2];

	//2.normalize;
	double dl = sqrt(b_a[0] * b_a[0] + b_a[1] * b_a[1] + b_a[2] * b_a[2]);
	if (dl <= 0) return false;

	double nBa[3];
	nBa[0] = b_a[0] / dl;
	nBa[1] = b_a[1] / dl;
	nBa[2] = b_a[2] / dl;

	//3. find a vector of length dX in the same direction
	double a2b[3];
	a2b[0] = dDist*nBa[0];
	a2b[1] = dDist*nBa[1];
	a2b[2] = dDist*nBa[2];


	//3.calculate point position
	pPt4[0] = m_pdTip4[0] + a2b[0];
	pPt4[1] = m_pdTip4[1] + a2b[1];
	pPt4[2] = m_pdTip4[2] + a2b[2];

	*/
}


int CSeegProbe::lerpByDistance(double* pA, double* pB, double dX, double* pC)
{
	ASSERT(pA);
	ASSERT(pB);
	ASSERT(pC);

	if (dX <= 0){
		pC[0] = pA[0];
		pC[1] = pA[1];
		pC[2] = pA[2];
		return false;
	}



	//1.substract
	double b_a[3];
	b_a[0] = pB[0] - pA[0];
	b_a[1] = pB[1] - pA[1];
	b_a[2] = pB[2] - pA[2];

   //2.normalize;
	double dl = sqrt(b_a[0] * b_a[0] + b_a[1] * b_a[1] + b_a[2] * b_a[2]);
	if (dl <= 0) return false;

	double nBa[3];
	nBa[0] = b_a[0] / dl;
	nBa[1] = b_a[1] / dl;
	nBa[2] = b_a[2] / dl;

	//3. find a vector of length dX in the same direction
	double a2b[3];
	a2b[0] = dX*nBa[0];
 	a2b[1] = dX*nBa[1];
 	a2b[2] = dX*nBa[2];


	//3.calculate point position
	pC[0] = pA[0] + a2b[0];
	pC[1] = pA[1] + a2b[1];
	pC[2] = pA[2] + a2b[2];


	return true;
	/*
	If x=0 then this method returns A, and if x=(A-B).Length() then it returns B,
	and if x is some positive distance between 0 and (A-B).Length() then the method
	returns a vector that is in between A and B at the given distance from point A.
	P = x * (B - A) / |B - A| + A
	public Vector3 LerpByDistance(Vector3 A, Vector3 B, float x)
	{
	Vector3 P = x * Vector3.Normalize(B - A) + A;
	return P;
	}

	*/
}


SEEG_CONTACT* CSeegProbe::getContact(int nID)
{
	if (-1 == nID){
		nID = m_nContactCrnt;
	}
	int nContact = m_paContacts.GetSize();
	if (nContact <= 0) return NULL;

	if (nID < 0) return NULL;
	if (nID >= nContact) return NULL;

	SEEG_CONTACT* pContact = (SEEG_CONTACT*)m_paContacts.GetAt(nID);

	return pContact;

}


int CSeegProbe::setUserContact(int nContacts, double dInterContactDist)
{

	if (nContacts <= 0) return false;
	if (dInterContactDist <= 0) return false;
 	if (m_paContacts.GetSize() > 1){
		if (IDYES == AfxMessageBox(_T("Delete the existing contacts and set new?!"), MB_YESNO)){
			cleanContacts();
		} else{
			return false;
		}
	}
	if (!m_bSetSeegProbeTip) {
		if (IDYES != AfxMessageBox(_T("SEEG Probe tip position should be obtained before adding contacts, Continue?"), MB_YESNO)) {
			return false;
		}
	}

	m_dMadeInterConnect = dInterContactDist;

	for (int i = 0; i < nContacts; i++){
		SEEG_CONTACT* sc = new SEEG_CONTACT();
		if (!sc) {
			AfxMessageBox(_T("Wrong contact in SEEG Probe!?"));
			continue;
		}
		if (0 == i) { //special case, at the tip;
			sc->dPos4[0] = m_pdTip4[0];
			sc->dPos4[1] = m_pdTip4[1];
			sc->dPos4[2] = m_pdTip4[2];
		} else {	//move from the tip to the base;
			sc->dPos4[0] = m_pdTip4[0] + i*dInterContactDist;
			sc->dPos4[1] = m_pdTip4[1];
			sc->dPos4[2] = m_pdTip4[2];
			if (!lerpByDistance(m_pdTip4, m_pdBase4, i*m_dMadeInterConnect, sc->dPos4)) {
				AfxMessageBox(_T("Calculate SEEG Probe error!"));
			}
		}
		sc->sCntctName.Format(_T("UserCntct%d"), 1 + i);// = m_sName;
		m_paContacts.Add(sc);
	}
 
	return m_paContacts.GetSize();

}
