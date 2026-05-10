#include "stdafx.h"
#include "SeegProbexj.h"


CSeegProbexj::CSeegProbexj()
{
}


CSeegProbexj::~CSeegProbexj()
{
}


CSeegProbexj& CSeegProbexj::operator=(const CSeegProbexj& sep)
{
	this->cleanContacts();

	this->m_dMadeDiameter = sep.m_dMadeDiameter;
	this->m_dMadeInterConnect = sep.m_dMadeInterConnect;
	this->m_dMadeContactSz = sep.m_dMadeContactSz;
	this->m_dMadeLengthWork = sep.m_dMadeLengthWork;
	this->m_dMadeLengthImplant = sep.m_dMadeLengthImplant;
	this->m_dMadeLengthTotal = sep.m_dMadeLengthTotal;

	for (int i = 0; i < 4; i++){
		this->m_pdBase4[i] = sep.m_pdBase4[i];	//x, y,z and w (size);
		this->m_pdTip4[i] = sep.m_pdTip4[i];	//x, y,z and w (size); 
		this->m_pdExt4[i] = sep.m_pdExt4[i];	//x, y,z and w (size); 
		this->m_pdDir4[i] = sep.m_pdDir4[i];	//direction or orientation 
	}

	this->m_dExtendPcnt = sep.m_dExtendPcnt;  //the extension from the tip for estimation (%);

	this->m_nContactCrnt = sep.m_nContactCrnt;

	__int64 t = m_paContacts.GetSize();
	for (__int64 i = 0; i < t; i++){
		SEEG_CONTACT* pE = (SEEG_CONTACT*)m_paContacts.GetAt(i);
		if (pE){
			SEEG_CONTACT* pEn = new SEEG_CONTACT();
			if (pEn){
				(*pEn) = (*pE);
				m_paContacts.Add(pEn);
			}
		}
	}
 
	this->m_nSeegProbeMode = sep.m_nSeegProbeMode;
	this->m_bSetSeegProbeBase = sep.m_bSetSeegProbeBase;
	this->m_bSetSeegProbeTip = sep.m_bSetSeegProbeTip;
	this->m_bCalculateSeegProbeContacts = sep.m_bCalculateSeegProbeContacts;

	this->m_bShowProbe = sep.m_bShowProbe;
	this->m_nShowProbeSize2D = sep.m_nShowContactSize2D;
	this->m_cProbeColor = sep.m_cProbeColor;

	this->m_bShowContact = sep.m_bShowContact;
	this->m_cContactColor = sep.m_cContactColor;
	this->m_dShowContactSize3D = sep.m_dShowContactSize3D;
	this->m_nShowContactSize2D = sep.m_nShowContactSize2D;
	this->m_nContactPenSize = sep.m_nContactPenSize;

	this->m_sName = sep.m_sName;
	this->m_sNote = sep.m_sNote;
 
	this->m_nListID = sep.m_nListID;
 
	return *this;
}
