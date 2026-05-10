#include "stdafx.h"
#include "MarkerData09File.h"

CMarkerData09File::CMarkerData09File(void)
{
}

CMarkerData09File::~CMarkerData09File(void)
{
}

int CMarkerData09File::serializexj(CArchive &ar)
{
	//DWORD   version = 20030320;
	//DWORD   version = 20080104;
	//DWORD   version = 20120618;
	//DWORD   version = 20130421;
	//DWORD   version = 20140516;
	//DWORD   version = 20160320;
	//DWORD   version = 20170701;
	DWORD   version = 20191030;

	CString magcod = _T("MDTRIGMARK");
	if (ar.IsStoring()){
		//magcod.Serialize(ar);
		ar << magcod;
		ar << version;
		if (this->serialize20191030(ar)) {
			ar.Flush();
			return true;
		}else{
			return false;
		}
/*			
if (this->serialize20170701(ar)){
			ar.Flush();
			return true;
		}else{
			return false;
		}		if (this->serialize20160320(ar)){
			ar.Flush();
			return true;
		}else{
			return false;
		}	if(this->serialize20140516(ar)){
			ar.Flush();
			return true;
		}else{
			return false;
		}*/		
		//if(this->serialize20130421(ar)){
		//	ar.Flush();
		//	return true;
		//}else{
		//	return false;
		//}		//if(this->serialize20120618(ar)){
		//	ar.Flush();
		//	return true;
		//}else{
		//	return false;
		//}
		//if(this->serialize20080104(ar)){
		//	ar.Flush();
		//	return true;
		//}else{
		//	return false;
		//}
		
		//this->serialize_2003_03_20(ar);	ar.Flush();
 	}else{
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if(0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not trigger or marker file or corrupted!"));
			return false;
		}

		ar >> version;
		switch(version){
			case 20191030:
				return serialize20191030(ar);
				break;
		case 20170701:
			return this->serialize20170701(ar);
			break;
		case 20160320:
			return this->serialize20160320(ar);
			break;
		case 20140516:
			return this->serialize20140516(ar);
			break;
		case 20130421:
			return this->serialize20130421(ar);
			break;
		case  20120618:
			return this->serialize20120618(ar);
			break;
		case 20080104:
			return this->serialize20080104(ar);
			break;
		case 20030309:
			this->serialize_2003_3_9(ar);
			break;
		case 20030320:
			this->serialize_2003_03_20(ar);
			break;
		default:
			::AfxMessageBox(_T("Wrong file format!!?"));
			return false;
		}
	}

	return true;
}

int CMarkerData09File::serialize_2003_3_9(CArchive &ar)
{
	if (ar.IsStoring()){
		ar << this->m_sName;
		ar << this->m_nValue;
		ar << this->m_nValueRange;
		ar << this->m_nListID;
		ar << this->m_uMainClass;
		ar << this->m_nPrePts;
		ar << this->m_nPrePtsRange ;
		ar << this->m_nPostPts;
		ar << this->m_nPostPtsRange;
		ar << this->m_sComment;
		ar << this->m_sPolarity;
		ar << this->m_sSource;
		ar << this->m_sThreshold;
		ar << this->m_color;
	}else{
		ar >> this->m_sName;
		ar >> this->m_nValue;
		ar >> this->m_nValueRange;
		ar >> this->m_nListID;
		ar >> this->m_uMainClass;
		ar >> this->m_nPrePts;
		ar >> this->m_nPrePtsRange ;
		ar >> this->m_nPostPts;
		ar >> this->m_nPostPtsRange;
		ar >> this->m_sComment;
		ar >> this->m_sPolarity;
		ar >> this->m_sSource;
		ar >> this->m_sThreshold;
		ar >> this->m_color;
	}
	return true;
}

int CMarkerData09File::serialize_2003_03_20(CArchive& ar)
{
	//if (ar.IsStoring()){
	//	ar << this->m_uMainClass;
	//	ar << this->m_sName;
	//	ar << this->m_sComment;
	//	ar << this->m_color;
	//	ar << this->m_bEditable;
	//	ar << this->m_nClassID;
	//	ar << this->m_nCurrentMark;
	//	ar << this->m_nRawValue;
	//	ar << this->m_nValue;
	//	ar << this->m_nValueRange;
	//	ar << this->m_nPrePts;
	//	ar << this->m_nPrePtsRange ;
	//	ar << this->m_nPostPts;
	//	ar << this->m_nPostPtsRange;
	//	ar << this->m_sPolarity;
	//	ar << this->m_sSource;
	//	ar << this->m_sThreshold;
	//	ar << this->m_sRawName;
	//	ar << this->m_bSetTrigNameVlum;
	//	ar << this->m_nListID;
	//	int nTotal = m_aTrgMrk.GetSize();
	//	ar << nTotal;
	//	if(nTotal > 0){
	//		BOOL bHasData= true;
	//		for(int tm=0; tm < nTotal; tm++){
	//			MarkTrigClass* pTM = (MarkTrigClass* )this->m_aTrgMrk.GetAt(tm);
	//			if(pTM){
	//				bHasData=true;
	//				ar << bHasData;
	//				ar << pTM->uPoint2TrialBegin;
	//				ar << pTM->nTrial;
	//				ar << pTM->fTime2SyncPnt;
	//			}else{
	//				bHasData= false;
	//				ar << bHasData;
	//			}
	//		}
	//	}
	//}else{
	//	ar >> this->m_uMainClass;
	//	ar >> this->m_sName;
	//	ar >> this->m_sComment;
	//	ar >> this->m_color;
	//	ar >> this->m_bEditable;
	//	ar >> this->m_nClassID;
	//	ar >> this->m_nCurrentMark;
	//	ar >> this->m_nRawValue;
	//	ar >> this->m_nValue;
	//	ar >> this->m_nValueRange;
	//	ar >> this->m_nPrePts;
	//	ar >> this->m_nPrePtsRange ;
	//	ar >> this->m_nPostPts;
	//	ar >> this->m_nPostPtsRange;
	//	ar >> this->m_sPolarity;
	//	ar >> this->m_sSource;
	//	ar >> this->m_sThreshold;
	//	ar >> this->m_sRawName;
	//	ar >> this->m_bSetTrigNameVlum;
	//	ar >> this->m_nListID;
	//	this->cleanMarkedPts();
	//	int nTotal = 0;//m_aTrgMrk.GetSize();
	//	ar >> nTotal;
	//	if(nTotal > 0){
	//		BOOL bHasData= true;
	//		for(int tm=0; tm < nTotal; tm++){
	//			ar >> bHasData;
	//			if(bHasData){
	//				MarkTrigClass* pTM = new MarkTrigClass;
	//				if(pTM){
	//					ar >> bHasData;
	//					ar >> pTM->uPoint2TrialBegin;
	//					ar >> pTM->nTrial;
	//					ar >> pTM->fTime2SyncPnt;
	//					this->m_aTrgMrk.Add(pTM);
	//				}else{
	//					::AfxMessageBox(_T("Memory problem?!"));
	//					return false;
	//				}
	//			}
	//		}
	//	}
	//}
	return true;
}

int CMarkerData09File::serialize20080104(CArchive& ar)
{
	BOOL bHasData= false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;
		ar << m_sName;
		ar << m_sComment;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID; //index in the list;
		ar << m_nTotalTrlRead; //index in the list;


		INT_PTR nTotal = m_aMk.GetSize();
		ar << nTotal;
		if(nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}
	}else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;
		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID; //index in the list;
		ar >> m_nTotalTrlRead; //index in the list;


		INT_PTR nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotal; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					this-m_aMk.Add(pTM);
				} 
			}
		}
	}
	return true;
}

int CMarkerData09File::serialize20120618(CArchive& ar)
{
	BOOL bHasData= false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;

		ar << m_nTotalTrlRead;

		ar << m_sName;
		ar << m_sComment;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID;             //index in the list;

		//time and de-smaple related;
		ar << m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nCrntMk;

		INT_PTR nTotal = m_aMk.GetSize();
		ar << nTotal;
		if(nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}

		//backup;
		ar << m_nBKPrePts;
		ar << m_nBKPrePtsRange;
		ar << m_nBKPostPts;
		ar << m_nBKPostPtsRange;//

		INT_PTR nTotalK = m_aBkMk.GetSize();
		ar << nTotalK;
		if(nTotalK > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotalK; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aBkMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}
	}else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;

		ar >> m_nTotalTrlRead;

		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID;             //index in the list;

		//time and de-smaple related;
		ar >> m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nCrntMk;


		INT_PTR nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotal; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					this->m_aMk.Add(pTM);
				} 
			}
		}
  
		//backup;
		ar >> m_nBKPrePts;
		ar >> m_nBKPrePtsRange;
		ar >> m_nBKPostPts;
		ar >> m_nBKPostPtsRange;//

		INT_PTR nTotalBk = 0;// m_aMk.GetSize();
		ar >> nTotalBk;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotalBk; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					this->m_aBkMk.Add(pTM);
				} 
			}
		}

	}
	return true;
}

int CMarkerData09File::_Zold_01Basic(CArchive& ar)
{
	BOOL bHasData= false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;

		ar << m_nTotalTrlRead;

		ar << m_sName;
		ar << m_sComment;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID;             //index in the list;

		//time and de-smaple related;
		ar << m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nCrntMk;

		INT_PTR nTotal = m_aMk.GetSize();
		ar << nTotal;
		if(nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}

		//backup;
		ar << m_nBKPrePts;
		ar << m_nBKPrePtsRange;
		ar << m_nBKPostPts;
		ar << m_nBKPostPtsRange;//

		INT_PTR nTotalK = m_aBkMk.GetSize();
		ar << nTotalK;
		if(nTotalK > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotalK; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aBkMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}
	}else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;

		ar >> m_nTotalTrlRead;

		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID;             //index in the list;

		//time and de-smaple related;
		ar >> m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nCrntMk;


		INT_PTR nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotal; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					this->m_aMk.Add(pTM);
				} 
			}
		}
  
		//backup;
		ar >> m_nBKPrePts;
		ar >> m_nBKPrePtsRange;
		ar >> m_nBKPostPts;
		ar >> m_nBKPostPtsRange;//

		INT_PTR nTotalBk = 0;// m_aMk.GetSize();
		ar >> nTotalBk;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotalBk; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					this->m_aBkMk.Add(pTM);
				} 
			}
		}

	}
	return true;
}

int CMarkerData09File::_01BasicOld(CArchive& ar)
{
	BOOL bHasData= false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;

		ar << m_nTotalTrlRead;

		ar << m_sName;
		ar << m_sComment;
		ar << m_sComputeNote;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID;             //index in the list;

		//time and de-smaple related;
		ar << m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nCrntMk;

		INT_PTR nTotal = m_aMk.GetSize();
		ar << nTotal;
		if(nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}

		//backup;
		ar << m_nBKPrePts;
		ar << m_nBKPrePtsRange;
		ar << m_nBKPostPts;
		ar << m_nBKPostPtsRange;//

		INT_PTR nTotalK = m_aBkMk.GetSize();
		ar << nTotalK;
		if(nTotalK > 0){
			bHasData = true;
			ar << bHasData;
			for(INT_PTR tm=0; tm < nTotalK; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aBkMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}
	}else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;

		ar >> m_nTotalTrlRead;

		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_sComputeNote;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID;             //index in the list;

		//time and de-smaple related;
		ar >> m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nCrntMk;


		INT_PTR nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotal; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;
					this->m_aMk.Add(pTM);
				} 
			}
		}
  
		//backup;
		ar >> m_nBKPrePts;
		ar >> m_nBKPrePtsRange;
		ar >> m_nBKPostPts;
		ar >> m_nBKPostPtsRange;//

		INT_PTR nTotalBk = 0;// m_aMk.GetSize();
		ar >> nTotalBk;
		ar >> bHasData;
		if(bHasData){
			for(INT_PTR tm=0; tm < nTotalBk; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;
					this->m_aBkMk.Add(pTM);
				} 
			}
		}

	}
	return true;
}

int CMarkerData09File::_01BasicNew(CArchive& ar)
{
	BOOL bHasData= false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;

		ar << m_nTotalTrlRead;

		ar << m_sName;
		ar << m_sComment;
		ar << m_sComputeNote;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID;             //index in the list;

		//time and de-smaple related;
		ar << m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nCrntMk;

		__int64 nTotal = m_aMk.GetSize();
		ar << nTotal;
		if(nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for(__int64 tm=0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}

		//backup;
		ar << m_nBKPrePts;
		ar << m_nBKPrePtsRange;
		ar << m_nBKPostPts;
		ar << m_nBKPostPtsRange;//

		__int64 nTotalK = m_aBkMk.GetSize();
		ar << nTotalK;
		if(nTotalK > 0){
			bHasData = true;
			ar << bHasData;
			for(__int64 tm=0; tm < nTotalK; tm++){
				MarkTrigClass* pTM = (MarkTrigClass* )this->m_aBkMk.GetAt(tm);
				if(pTM){
					bHasData=true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;
				}else{
					bHasData= false;
					ar << bHasData;
				}
			}
		}else{
			bHasData = false;
			ar << bHasData;
		}
	}else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;

		ar >> m_nTotalTrlRead;

		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_sComputeNote;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID;             //index in the list;

		//time and de-smaple related;
		ar >> m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nCrntMk;


		__int64 nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if(bHasData){
			for(__int64 tm=0; tm < nTotal; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;
					this->m_aMk.Add(pTM);
				} 
			}
		}
  
		//backup;
		ar >> m_nBKPrePts;
		ar >> m_nBKPrePtsRange;
		ar >> m_nBKPostPts;
		ar >> m_nBKPostPtsRange;//

		__int64 nTotalBk = 0;// m_aMk.GetSize();
		ar >> nTotalBk;
		ar >> bHasData;
		if(bHasData){
			for(__int64 tm=0; tm < nTotalBk; tm++){
				bHasData=true;
				ar >> bHasData;
				if(bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if(!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;
					this->m_aBkMk.Add(pTM);
				} 
			}
		}

	}
	return true;
}

int CMarkerData09File::serialize20130421(CArchive& ar)
{
	if(!this->_Zold_01Basic(ar)) return false;

	BOOL bHasData= false;
 	if (ar.IsStoring()){
		ar << this->m_sComputeNote;
	}else{
		ar >> this->m_sComputeNote;
	}

	return true;
}

int CMarkerData09File::serialize20140516(CArchive& ar)
{
	if (!this->_01BasicOld(ar)) return false;

	return true;
}

int CMarkerData09File::serialize20160320(CArchive& ar)
{
	if (!this->_01BasicNew(ar)) return false;

	return true;
}


int CMarkerData09File::serialize20170701(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;

		ar << m_nTotalTrlRead;

		ar << m_sName;
		ar << m_sComment;
		ar << m_sComputeNote;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID;             //index in the list;

		//time and de-smaple related;
		ar << m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar << m_nUidW2D;
		ar << m_sDiagnoses;
		ar << m_sDiseaseInfo;
		ar << m_dRthresholdAb;

		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nCrntMk;

		__int64 nTotal = m_aMk.GetSize();
		ar << nTotal;
		if (nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for (__int64 tm = 0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass*)this->m_aMk.GetAt(tm);
				if (pTM){
					bHasData = true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;

					ar << pTM->dR;
					ar << pTM->dRr;
					ar << pTM->dMag;
					ar << pTM->dDeviat;
				} else{
					bHasData = false;
					ar << bHasData;
				}
			}
		} else{
			bHasData = false;
			ar << bHasData;
		}

		//backup;
		ar << m_nBKPrePts;
		ar << m_nBKPrePtsRange;
		ar << m_nBKPostPts;
		ar << m_nBKPostPtsRange;//

		__int64 nTotalK = m_aBkMk.GetSize();
		ar << nTotalK;
		if (nTotalK > 0){
			bHasData = true;
			ar << bHasData;
			for (__int64 tm = 0; tm < nTotalK; tm++){
				MarkTrigClass* pTM = (MarkTrigClass*)this->m_aBkMk.GetAt(tm);
				if (pTM){
					bHasData = true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;

					ar << pTM->dR;
					ar << pTM->dRr;
					ar << pTM->dMag;
					ar << pTM->dDeviat;
				} else{
					bHasData = false;
					ar << bHasData;
				}
			}
		} else{
			bHasData = false;
			ar << bHasData;
		}
	} else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;

		ar >> m_nTotalTrlRead;

		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_sComputeNote;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID;             //index in the list;

		//time and de-smaple related;
		ar >> m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar >> m_nUidW2D;
		ar >> m_sDiagnoses;
		ar >> m_sDiseaseInfo;
		ar >> m_dRthresholdAb;

		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nCrntMk;


		__int64 nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if (bHasData){
			for (__int64 tm = 0; tm < nTotal; tm++){
				bHasData = true;
				ar >> bHasData;
				if (bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if (!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;
 
					ar >> pTM->dR;
					ar >> pTM->dRr;
					ar >> pTM->dMag;
					ar >> pTM->dDeviat;

					this->m_aMk.Add(pTM);
				}
			}
		}

		//backup;
		ar >> m_nBKPrePts;
		ar >> m_nBKPrePtsRange;
		ar >> m_nBKPostPts;
		ar >> m_nBKPostPtsRange;//

		__int64 nTotalBk = 0;// m_aMk.GetSize();
		ar >> nTotalBk;
		ar >> bHasData;
		if (bHasData){
			for (__int64 tm = 0; tm < nTotalBk; tm++){
				bHasData = true;
				ar >> bHasData;
				if (bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if (!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;


					ar >> pTM->dR;
					ar >> pTM->dRr;
					ar >> pTM->dMag;
					ar >> pTM->dDeviat;
					this->m_aBkMk.Add(pTM);
				}
			}
		}

	}
	return true;
}

int CMarkerData09File::serialize20191030(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()){
		ar << m_uMainClass;// group in the class;
		ar << m_uSubType;
		ar << m_nValue;      //the value of the triger or mark;
		ar << m_nRawValue;   //it is usually changed;
		ar << m_nValueRange; //trigger differential range;

		ar << m_nTotalTrlRead;

		ar << m_sName;
		ar << m_sComment;
		ar << m_sComputeNote;
		ar << m_color;
		ar << m_sPolarity;
		ar << m_sSource;
		ar << m_sThreshold;
		ar << m_sRawName;
		ar << m_bEditable;
		ar << m_bSetTrigNameVlum;
		ar << m_nListID;             //index in the list;

		//time and de-smaple related;
		ar << m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar << m_nUidW2D;
		ar << m_sDiagnoses;
		ar << m_sDiseaseInfo;
		ar << m_dRthresholdAb;

		ar << m_nPrePts;
		ar << m_nPrePtsRange;
		ar << m_nPostPts;
		ar << m_nPostPtsRange;//
		ar << m_nCrntMk;

		__int64 nTotal = m_aMk.GetSize();
		ar << nTotal;
		if (nTotal > 0){
			bHasData = true;
			ar << bHasData;
			for (__int64 tm = 0; tm < nTotal; tm++){
				MarkTrigClass* pTM = (MarkTrigClass*)this->m_aMk.GetAt(tm);
				if (pTM){
					bHasData = true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->sName;//2019
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;

					ar << pTM->dR;
					ar << pTM->dRr;
					ar << pTM->dMag;
					ar << pTM->dDeviat;
				} else{
					bHasData = false;
					ar << bHasData;
				}
			}
		} else{
			bHasData = false;
			ar << bHasData;
		}

		//backup;
		ar << m_nBKPrePts;
		ar << m_nBKPrePtsRange;
		ar << m_nBKPostPts;
		ar << m_nBKPostPtsRange;//

		__int64 nTotalK = m_aBkMk.GetSize();
		ar << nTotalK;
		if (nTotalK > 0){
			bHasData = true;
			ar << bHasData;
			for (__int64 tm = 0; tm < nTotalK; tm++){
				MarkTrigClass* pTM = (MarkTrigClass*)this->m_aBkMk.GetAt(tm);
				if (pTM){
					bHasData = true;
					ar << bHasData;
					//true data;
					ar << pTM->nID;
					ar << pTM->sName;//2019
					ar << pTM->nTrial;
					ar << pTM->nChnl;
					ar << pTM->dTime2SyncPntBC;
					ar << pTM->dTime2SyncPntE;
					ar << pTM->uIndexBC;
					ar << pTM->uIndexE;
					ar << pTM->nBeforValue;
					ar << pTM->nPostValue;

					ar << pTM->dR;
					ar << pTM->dRr;
					ar << pTM->dMag;
					ar << pTM->dDeviat;
				} else{
					bHasData = false;
					ar << bHasData;
				}
			}
		} else{
			bHasData = false;
			ar << bHasData;
		}
	} else{
		this->cleanMarkedPts();

		ar >> m_uMainClass;// group in the class;
		ar >> m_uSubType;
		ar >> m_nValue;      //the value of the triger or mark;
		ar >> m_nRawValue;   //it is usually changed;
		ar >> m_nValueRange; //trigger differential range;

		ar >> m_nTotalTrlRead;

		ar >> m_sName;
		ar >> m_sComment;
		ar >> m_sComputeNote;
		ar >> m_color;
		ar >> m_sPolarity;
		ar >> m_sSource;
		ar >> m_sThreshold;
		ar >> m_sRawName;
		ar >> m_bEditable;
		ar >> m_bSetTrigNameVlum;
		ar >> m_nListID;             //index in the list;

		//time and de-smaple related;
		ar >> m_dWorkSampleRate;             //working sampling rate, if this changed, all the following points will be invalidated;

		ar >> m_nUidW2D;
		ar >> m_sDiagnoses;
		ar >> m_sDiseaseInfo;
		ar >> m_dRthresholdAb;

		ar >> m_nPrePts;
		ar >> m_nPrePtsRange;
		ar >> m_nPostPts;
		ar >> m_nPostPtsRange;//
		ar >> m_nCrntMk;


		__int64 nTotal = 0;// m_aMk.GetSize();
		ar >> nTotal;
		ar >> bHasData;
		if (bHasData){
			for (__int64 tm = 0; tm < nTotal; tm++){
				bHasData = true;
				ar >> bHasData;
				if (bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if (!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->sName;//2019
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;
 
					ar >> pTM->dR;
					ar >> pTM->dRr;
					ar >> pTM->dMag;
					ar >> pTM->dDeviat;

					this->m_aMk.Add(pTM);
				}
			}
		}

		//backup;
		ar >> m_nBKPrePts;
		ar >> m_nBKPrePtsRange;
		ar >> m_nBKPostPts;
		ar >> m_nBKPostPtsRange;//

		__int64 nTotalBk = 0;// m_aMk.GetSize();
		ar >> nTotalBk;
		ar >> bHasData;
		if (bHasData){
			for (__int64 tm = 0; tm < nTotalBk; tm++){
				bHasData = true;
				ar >> bHasData;
				if (bHasData){
					MarkTrigClass* pTM = new MarkTrigClass();
					if (!pTM){
						::AfxMessageBox(_T("Is Memory enough?!"));
						return false;
					}
					//true data;
					ar >> pTM->nID;
					ar >> pTM->sName;
					ar >> pTM->nTrial;
					ar >> pTM->nChnl;
					ar >> pTM->dTime2SyncPntBC;
					ar >> pTM->dTime2SyncPntE;
					ar >> pTM->uIndexBC;
					ar >> pTM->uIndexE;
					ar >> pTM->nBeforValue;
					ar >> pTM->nPostValue;


					ar >> pTM->dR;
					ar >> pTM->dRr;
					ar >> pTM->dMag;
					ar >> pTM->dDeviat;
					this->m_aBkMk.Add(pTM);
				}
			}
		}

	}
	return true;
}
