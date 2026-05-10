#include "stdafx.h"
#include "HeadLocalization09File.h"

CHeadLocalization09File::CHeadLocalization09File(void)
{
}

CHeadLocalization09File::~CHeadLocalization09File(void)
{
}

int CHeadLocalization09File::_01serializeFiducialPts(CArchive& ar)
{
	
	BOOL bHasData = false;
	if (ar.IsStoring()){
		ar << this->m_nHeadLocalDataType;
		ar << this->m_nHeadLocalRecordType;
		ar << this->m_nFidWorkMode;
		ar << this->m_nFidRealTimeWorkID;
		ar << this->m_bIsCurntAvrg;
		ar << this->m_dSensorAlign;
		ar << this->m_sHeadLocalNote;
 

		INT_PTR size = m_paFidRealTimeR2Std.GetSize();
		ar << size;
		for(INT_PTR p=0; p<size;p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeWork.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
		//dewar;
	   	size = this->m_paFidRealTimeR2Dewar.GetSize();
 		ar << size;
		for(INT_PTR p=0; p<size;p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Dewar.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
 		//head;
	   	size = this->m_paFidRealTimeR2Head.GetSize();
 		ar << size;
		for(INT_PTR p=0; p<size;p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Head.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}

		//work;
		size = this->m_paFidRealTimeWork.GetSize();
 		ar << size;
		for(INT_PTR p=0; p<size;p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeWork.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
				
		size = this->m_sAChnlRawName.GetSize();
 		ar << size;
		for(INT_PTR p=0; p<size;p++){
			CString sName =  m_sAChnlRawName.GetAt(p);
			ar << sName;
 		}
 
	}else{
		this->cleanFiducialPt(); //clean all fiducial points;

 		ar >> this->m_nHeadLocalDataType;
		ar >> this->m_nHeadLocalRecordType;
		ar >> this->m_nFidWorkMode;
		ar >> this->m_nFidRealTimeWorkID;
		ar >> this->m_bIsCurntAvrg;
		ar >> this->m_dSensorAlign;
		ar >> this->m_sHeadLocalNote;
 

		INT_PTR size = 0;
		ar >> size;
		for(INT_PTR p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeR2Std.Add(pFDP);
				}else{
					return false;
				}

			}
		}
		//dewar;
	   	size = 0;
 		ar >> size;
		for(INT_PTR p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeR2Dewar.Add(pFDP);
				}else{
					return false;
				}
			}			
		}
 		//head;
	   	size = 0;
 		ar >> size;
		for(INT_PTR p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeR2Head.Add(pFDP);
				}else{
					return false;
				}
			}			

		}

		//work;
		size = 0;
 		ar >> size;
		for(INT_PTR p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeWork.Add(pFDP);
				}else{
					return false;
				}
			}			

		}
				
		size = 0;
 		ar >> size;
		for(INT_PTR p=0; p<size;p++){
			CString sName; 
			ar >> sName;
			m_sAChnlRawName.Add(sName);
 		}
	}

	if(!this->m_fidSnsTran.serialize(ar)) return false;
	if(!this->m_fidSnsRota.serialize(ar)) return false;
  	if(!this->m_stdFidsDewar.serialize(ar)) return false;
	if(!this->m_msrFidsDewar.serialize(ar)) return false;
	if(!this->m_msrFidsHead.serialize(ar)) return false;
	if(!this->m_wkFidsHead.serialize(ar)) return false;

	return true;
}

int CHeadLocalization09File::_01serializeFiducialPts20160320(CArchive& ar)
{
	
	BOOL bHasData = false;
	if (ar.IsStoring()){
		ar << this->m_nHeadLocalDataType;
		ar << this->m_nHeadLocalRecordType;
		ar << this->m_nFidWorkMode;
		ar << this->m_nFidRealTimeWorkID;
		ar << this->m_bIsCurntAvrg;
		ar << this->m_dSensorAlign;
		ar << this->m_sHeadLocalNote;
 

		__int64 size = m_paFidRealTimeR2Std.GetSize();
		ar << size;
		for (__int64 p = 0; p<size; p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeWork.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
		//dewar;
	   	size = this->m_paFidRealTimeR2Dewar.GetSize();
 		ar << size;
		for (__int64 p = 0; p<size; p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Dewar.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
 		//head;
	   	size = this->m_paFidRealTimeR2Head.GetSize();
 		ar << size;
		for (__int64 p = 0; p<size; p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeR2Head.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}

		//work;
		size = this->m_paFidRealTimeWork.GetSize();
 		ar << size;
		for (__int64 p = 0; p<size; p++){
			HEADLOCALDATA_CONTINU* pFDP = (HEADLOCALDATA_CONTINU* )m_paFidRealTimeWork.GetAt(p);
			if(pFDP){
				bHasData = true;
				ar << bHasData;

				ar << pFDP->dTimeB;
				ar << pFDP->dTimeE;
				ar << pFDP->nID;
				ar << pFDP->uType;
				pFDP->fids.serialize(ar);
			}else{
				bHasData = false;
				ar << bHasData;
			}
		}
				
		size = this->m_sAChnlRawName.GetSize();
 		ar << size;
		for(__int64 p=0; p<size;p++){
			CString sName =  m_sAChnlRawName.GetAt(p);
			ar << sName;
 		}
 
	}else{
		this->cleanFiducialPt(); //clean all fiducial points;

 		ar >> this->m_nHeadLocalDataType;
		ar >> this->m_nHeadLocalRecordType;
		ar >> this->m_nFidWorkMode;
		ar >> this->m_nFidRealTimeWorkID;
		ar >> this->m_bIsCurntAvrg;
		ar >> this->m_dSensorAlign;
		ar >> this->m_sHeadLocalNote;
 

		__int64 size = 0;
		ar >> size;
		for(__int64 p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeR2Std.Add(pFDP);
				}else{
					return false;
				}

			}
		}
		//dewar;
	   	size = 0;
 		ar >> size;
		for(__int64 p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeR2Dewar.Add(pFDP);
				}else{
					return false;
				}
			}			
		}
 		//head;
	   	size = 0;
 		ar >> size;
		for(__int64 p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeR2Head.Add(pFDP);
				}else{
					return false;
				}
			}			

		}

		//work;
		size = 0;
 		ar >> size;
		for(__int64 p=0; p<size;p++){
			ar >> bHasData;
			if(bHasData){
				HEADLOCALDATA_CONTINU* pFDP = new HEADLOCALDATA_CONTINU();
				if(pFDP){
					ar >> pFDP->dTimeB;
					ar >> pFDP->dTimeE;
					ar >> pFDP->nID;
					ar >> pFDP->uType;
					pFDP->fids.serialize(ar);
				   m_paFidRealTimeWork.Add(pFDP);
				}else{
					return false;
				}
			}			

		}
				
		size = 0;
 		ar >> size;
		for(__int64 p=0; p<size;p++){
			CString sName; 
			ar >> sName;
			m_sAChnlRawName.Add(sName);
 		}
	}

	if(!this->m_fidSnsTran.serialize(ar)) return false;
	if(!this->m_fidSnsRota.serialize(ar)) return false;
  	if(!this->m_stdFidsDewar.serialize(ar)) return false;
	if(!this->m_msrFidsDewar.serialize(ar)) return false;
	if(!this->m_msrFidsHead.serialize(ar)) return false;
	if(!this->m_wkFidsHead.serialize(ar)) return false;

	return true;
}

int CHeadLocalization09File::serializexj(CArchive& ar)
{
	//DWORD   version = 20090606;
	//DWORD   version = 20110217;
	DWORD   version = 20160320;
	CString magcod = _T("HEADLOCATIONTRIAL");
	if (ar.IsStoring()){
		ar << magcod;
		ar << version;
		if (this->_01serializeFiducialPts20160320(ar)){
/*		if(this->_01serializeFiducialPts(ar)){*/			//ar.Flush();
			return true;
		}else{
			return false;
		}
	}else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if(0 != code.Compare(magcod)){
			::AfxMessageBox(_T("The opened file is not trial head localization!"));
			return false;
		}
		ar >> version;
		switch(version){
		case 20160320:
			return _01serializeFiducialPts20160320(ar);
			break;
			case 20110217:
				return this->_01serializeFiducialPts(ar);
				break;
			case 20090606:
				return this->_01serializeFiducialPts(ar);
				break;
 			default:
				::AfxMessageBox(_T("Wrong file format int CHeadLocalization09File!!?"));
				return false;
		}
	}
	return true;
}
