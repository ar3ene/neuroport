#include "stdafx.h"
#include "SeegProbe09File.h"


CSeegProbe09File::CSeegProbe09File()
{
}


CSeegProbe09File::~CSeegProbe09File()
{
}


int CSeegProbe09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20160216;
	DWORD   version = 20170923;
	CString magcod = _T("SEEGPROBE");
	if (ar.IsStoring()){
		ar << magcod;
		ar << version;
		
		if (this->serialize20170923(ar)){
			/*		if(this->serialize20151013(ar)){*/			//ar.Flush();
			return true;
		} else{
			return false;
		}
	} else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)){
			::AfxMessageBox(_T("The opened file is not SEEG Probe file or corrupted!"));
			return false;
		}
		ar >> version;

		switch (version){
		case 20170923:
			return this->serialize20170923(ar);
			break;
		case   20160216:
			return this->serialize20160216(ar);
			break;
		default:
			::AfxMessageBox(_T("Wrong file SEEG Probe format!!?"));
			return false;
		}
	}

	return true;
}


int CSeegProbe09File::serialize20160216(CArchive& ar)
{
	int m_nContactTotal = 0;
	CDWordArray m_pwCrntSeegContactChnlID;
	if (ar.IsStoring()){
	 
		for (int i = 0; i < 4; i++){
			ar << this->m_pdBase4[i];
			ar << this->m_pdTip4[i];
			ar << this->m_pdExt4[i];
			ar << this->m_pdDir4[i];
		}
		ar << this->m_dExtendPcnt;

		ar <<  m_nContactTotal;
		ar << this->m_nContactCrnt;

		int n = m_pwCrntSeegContactChnlID.GetSize();
		ar << n;
		for (int i = 0; i < n; i++){
			DWORD cId =  m_pwCrntSeegContactChnlID.GetAt(i);
			ar << cId;
		}

		ar << this->m_cProbeColor;// m_cShowColor;
		ar << this->m_sName;
		ar << this->m_sNote;

		ar << m_bShowProbe;

	} else{
		//clean old;
		m_pwCrntSeegContactChnlID.RemoveAll();

		//read new;
 		for (int i = 0; i < 4; i++){
			ar >> this->m_pdBase4[i];
			ar >> this->m_pdTip4[i];
			ar >> this->m_pdExt4[i];
			ar >> this->m_pdDir4[i];
		}
		ar >> this->m_dExtendPcnt;

		ar >>  m_nContactTotal;
		ar >> this->m_nContactCrnt;

		int n = 0;
		ar >> n;
		for (int i = 0; i < n; i++){
			DWORD cId = 0;
			ar >> cId;
			m_pwCrntSeegContactChnlID.Add(cId);
		}

		ar >> this->m_cProbeColor;
		ar >> this->m_sName;
		ar >> this->m_sNote;
 
		ar >> m_bShowProbe;

	}
	return true;
}


int CSeegProbe09File::serialize20170923(CArchive& ar)
{
	BOOL bHasData = false;
	__int64 nContactTotal = 0;
 	if (ar.IsStoring()){
		ar << m_dMadeDiameter;
		ar << m_dMadeInterConnect;
		ar << m_dMadeContactSz;
		ar << m_dMadeLengthWork;
		ar << m_dMadeLengthImplant;
		ar << m_dMadeLengthTotal;


		for (int i = 0; i < 4; i++){
			ar << this->m_pdBase4[i];
			ar << this->m_pdTip4[i];
			ar << this->m_pdExt4[i];
			ar << this->m_pdDir4[i];
		}
		ar << this->m_dExtendPcnt;

		ar << this->m_nContactCrnt;
		nContactTotal = m_paContacts.GetSize();
		ar << nContactTotal;
 		for (__int64 i = 0; i < nContactTotal; i++){
			SEEG_CONTACT* pSc = (SEEG_CONTACT* )m_paContacts.GetAt(i);
			if (pSc){
				bHasData = true;
				ar << bHasData;

				ar << pSc->nProbID;
				ar << pSc->nChnlID;
				for (int c = 0; c < 4; c++){
					ar << pSc->dPos4[c];
				}
				ar << pSc->sCntctName;
				ar << pSc->sChnlName;
			} else{
				bHasData = false;
				ar << bHasData;
 			}
 		}

		//
		ar << m_nSeegProbeMode;
		ar << m_bSetSeegProbeBase;
		ar << m_bSetSeegProbeTip;
		ar << m_bCalculateSeegProbeContacts;


		ar << m_bShowProbe;
		ar << m_nShowProbeSize2D;
		ar << m_cProbeColor;

		ar << m_bShowContact;
		ar << m_cContactColor;
		ar << m_dShowContactSize3D;
		ar << m_nShowContactSize2D;
		ar << m_nContactPenSize;

		ar << this->m_sName;
		ar << this->m_sNote;


	} else{
		//clean old;
		cleanContacts();

		ar >> m_dMadeDiameter;
		ar >> m_dMadeInterConnect;
		ar >> m_dMadeContactSz;
		ar >> m_dMadeLengthWork;
		ar >> m_dMadeLengthImplant;
		ar >> m_dMadeLengthTotal;

		//read new;
		for (int i = 0; i < 4; i++){
			ar >> this->m_pdBase4[i];
			ar >> this->m_pdTip4[i];
			ar >> this->m_pdExt4[i];
			ar >> this->m_pdDir4[i];
		}
		ar >> this->m_dExtendPcnt;

		ar >> this->m_nContactCrnt;
 		ar >> nContactTotal;
		for (__int64 i = 0; i < nContactTotal; i++){
			ar >> bHasData;
			if (bHasData){
				SEEG_CONTACT* pSc = new SEEG_CONTACT();
 				if (!pSc) return false;

				ar >> pSc->nProbID;
				ar >> pSc->nChnlID;
				for (int c = 0; c < 4; c++){
					ar >> pSc->dPos4[c];
				}
				ar >> pSc->sCntctName;
				ar >> pSc->sChnlName;

				m_paContacts.Add(pSc);
			}
 		}

		ar >> m_nSeegProbeMode;
		ar >> m_bSetSeegProbeBase;
		ar >> m_bSetSeegProbeTip;
		ar >> m_bCalculateSeegProbeContacts;

		ar >> m_bShowProbe;
		ar >> m_nShowProbeSize2D;
		ar >> m_cProbeColor;

		ar >> m_bShowContact;
		ar >> m_cContactColor;
		ar >> m_dShowContactSize3D;
		ar >> m_nShowContactSize2D;
		ar >> m_nContactPenSize;

 		ar >> this->m_sName;
		ar >> this->m_sNote;

	}

	return true;
}
