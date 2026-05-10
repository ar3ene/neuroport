#include "stdafx.h"
#include "MeAcqData06Classify.h"
#include "../CommonUIDll/Progressxj.h" //


CMeAcqData06Classify::CMeAcqData06Classify()
{
}


CMeAcqData06Classify::~CMeAcqData06Classify()
{
}

int CMeAcqData06Classify::checkTrig_bk01(bool bForceCheck)
{
	//const int tt = this->getTotalTrial();
	//if(tt <= 1){
	//	::AfxMessageBox(_T("Can't average because less than trial!"));
	//	TRACE(_T(" less or equal to one  trial!"));
	//	return 0;
	//}
	//if(this->m_MEGRecordInfoxj.m_nAvgdTrials > 0){
	//	if(IDNO == ::AfxMessageBox(_T("Data are averaged, do you would like to continue?"), MB_YESNO)){
	//		return 0;
	//	}
	//}
	//if(!bForceCheck){
	//	if(this->m_nTrigTotal > 0){//maybe already checked, to see if we needs;
	//		return this->m_nTrigTotal;
	//	}
	//}
	//reset triggers;
	//CMarkerManagerxj mlm;
	//	const int nttOld = m_mlmDataSetTrigsRaw.getTotalMarkxj();

	//***********indicator;
	//CProgressxj pg;
	//pg.showProgress(_T("Checking triggers..."));
	//pg.setRange(0,tt);
	//int nTotalFoundTrig = 0;
	//for(int t=0; t < tt; t++){
	//	pg.setPosition(t);
	//	if(!this->openTrialRecord(t)) continue;

	//	CMeAcqTrialxj* pTrial = this->m_ppTrialRecord[t];
	//	nTotalFoundTrig = pTrial->getTrialTriggers(mlm);//the trigger find in this one;
	//	
	//	for(int i=0; i < nTotalFoundTrig; i++){
	//		TRACE(_T("%d (%d) %d %s (%d) \n"), nTotalTrig,i, nTrigVA[i],sTrigNA[i],nPreTrigPtsA[i]);
	//		bool bFound = false;
	//		CMarkerDataxj* pNewMegMarkerxj = mlm.getMarker(i);
	//		if(this->m_trigger.addNewTrigType(pNewMegMarkerxj)){
	//			name is change according to hardware or file import;
	//			CMarkerDataxj* pAdded = this->m_trigger.getMarkerRoundIndx();//default;
	//			if(!pAdded) continue;
	//			bool bFindSetName = false;
	//				for(int no=0; no < nttOld; no++){
	//					CMarkerDataxj* pOld = m_mlmDataSetTrigsRaw.getMarkerRoundIndx(no);
	//					if(!pOld) continue;
	//					if(pOld->m_nValue == pAdded->m_nValue){
	//						pAdded->m_nRawValue = pOld->m_nValue;
	//						pAdded->m_sRawName = pOld->m_sName;
	//						pAdded->m_sName = pOld->m_sName;
	//						bFindSetName = true;
	//					}
	//				}
	//			if(!bFindSetName){
	//				switch(this->m_MEGRecordInfoxj.m_nAcqHwID){
	//				case ACQ_HARDWARE_CTF:
	//					{
	//						double x = pAdded->m_nValue;
	//						int n = 0;
	//						double y = ::frexp(x,&n);
	//						pAdded->m_uMainClass = n;//CTF uses bits in trigger;
	//						TRACE(_T("exp%d log%d ->%d \n"), (int)exp(x),(int)log(x),n);
	//						pAdded->m_sName.Format(_T("Trig%d"),n); 
	//					}
	//					break;
	//				default:
	//					pAdded->m_sName.Format(_T("Trig%d"),pAdded->m_nValue); 
	//				}
	//			}
	//			TRACE(_T("new trig:%d %s \n"), m_trigParmxjA[m_nTrigTotal].m_nRawValue,m_trigParmxjA[m_nTrigTotal].m_sRawName);
	//			this->m_nTrigCurnt = m_nTrigTotal;
	//			m_nTrigTotal++;
	//			CDlgTrigSetup ts;
	//			ts.m_pTrigparmxj = pAdded;
	//			if(IDOK == ts.DoModal()){
	//				
	//			}
	//		}
	//	}
	//}
	//this->m_nTrigTotal = this->m_mlmDataSetTrigs.getTotalMarkxj();
	//this->m_nTrigCurnt = 0;
	return true;//m_nTrigTotal;
}

int CMeAcqData06Classify::checkTrig(bool bForceCheck)
{
	const int tt = this->getTotalTrial();
	if (tt <= 0) {
		//::AfxMessageBox(_T("Can't average because less than trial!"));
		TRACE(_T(" less or equal to one  trial!"));
		return 0;
	}
	if (this->m_MEGRecordInfoxj.m_nAvgdTrials > 0) {
		if (IDNO == ::AfxMessageBox(_T("Data may be averaged, would you  like to continue?"), MB_YESNO)) {
			return 0;
		}
	}
	if (!bForceCheck) {
		if (this->m_trigger.getTotalMarkxj()  > 0) {//maybe already checked, to see if we needs;
			return this->m_trigger.getTotalMarkxj();
		}
	}

	double dSr = this->m_MEGRecordInfoxj.m_dSampleRate;
	if (dSr < SAMPLING_RATE_MIN) dSr = SAMPLING_RATE_MIN;
	//reset triggers;
	CMarkerManagerxj oneMkoneTrg;
	const int nttOld = m_trigger.getTotalMarkxj();
	if (IDYES == ::AfxMessageBox(_T("Would you like to delete the old triggers?"), MB_YESNO)) {
		this->m_trigger.cleanMarks();
	}
	TrigScanParam* pTrgSP = &m_trigger.m_trgScnParam;
	{
		CMarkerDataxj trigB;
		trigB.m_sName = "ScanTrig";
		trigB.m_nValue = 1;
		CMarkerManagerxj::setupTrgClsMks(trigB, pTrgSP);
		//CDlgTrigSetup dlgScanParam;
		//dlgScanParam.m_pTrigparmxj = &trigB;//new CMarkerDataxj();
		//dlgScanParam.m_pTrigSP = pTrgSP;//new CMarkerDataxj();
		//if(IDOK == dlgScanParam.DoModal()){

		//}else{
		//	return false;
		//}
	}

	int nTotalFoundTrig = 0, nTrigType = 1;
	//***********indicator;
	CProgressxj pg;
	pg.showProgress(_T("Checking triggers..."));
	pg.setRange(0, tt);
	for (int t = 0; t < tt; t++) {
		pg.setPosition(t);
		if (!this->openTrialRecord(t)) continue;
		CMeAcqTrialxj* pTrial = this->m_ppTrialRecord[t];
		oneMkoneTrg.cleanMarks();
		nTotalFoundTrig = this->getTrialTrigPro(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;

		for (int i = 0; i < nTotalFoundTrig; i++) {
			//TRACE(_T("%d (%d) %d %s (%d) \n"), nTotalTrig,i, nTrigVA[i],sTrigNA[i],nPreTrigPtsA[i]);
			bool bFound = false;
			CMarkerDataxj* pFoundMarker = oneMkoneTrg.getMarker(i, false); if (!pFoundMarker) continue;
			CMarkerDataxj* pExistMarker = this->m_trigger.findMatchMarkerData(pFoundMarker);//default;
			if (pExistMarker) {
				ASSERT(pFoundMarker->m_aMk.GetSize() >= 1);
				ASSERT(pExistMarker->m_aMk.GetSize() >= 1);
				MarkTrigClass* p = (MarkTrigClass*)pFoundMarker->m_aMk.GetAt(0);//getMarkPt(0); ASSERT(p);//only has one;
				p->nTrial = t;
				pExistMarker->m_aMk.Add(p);
				pExistMarker->m_nTotalTrlRead++;

				pFoundMarker->m_aMk.RemoveAt(0);
			} else {
				//name is change according to hardware or file import;
				CMarkerDataxj* pNewMarker = new CMarkerDataxj();
				(*pNewMarker) = (*pFoundMarker);

				switch (this->m_MEGRecordInfoxj.m_nAcqHwID) {
					case ACQ_HARDWARE_CTF:
						{
							double x = pFoundMarker->m_nValue;
							int n = 0;
							double y = ::frexp(x, &n);
							pNewMarker->m_uMainClass = n;//CTF uses bits in trigger;
							//TRACE(_T("exp%d log%d ->%d \n"), (int)exp(x),(int)log(x),n);
							pNewMarker->m_sName.Format(_T("%s%d"), pTrgSP->sNameBasic, n);
						}
						break;
					default:
						pNewMarker->m_uMainClass = TRIGMRK_GRPID_TRIG;//CTF uses bits in trigger;
						pNewMarker->m_sName.Format(_T("%s%d"), pTrgSP->sNameBasic, pNewMarker->m_nValue);
				}
				pNewMarker->m_sRawName = pFoundMarker->m_sName;
				pNewMarker->m_uSubType = nTrigType++;
				pNewMarker->m_nRawValue = pFoundMarker->m_nValue;
				pNewMarker->m_nTotalTrlRead = 1;
				pNewMarker->m_sComment = oneMkoneTrg.m_sName;
				ASSERT(pNewMarker->m_aMk.GetSize() >= 1);

				CMarkerManagerxj::setupTrgClsMks1(pNewMarker);

				//	CDlgTrigSetup ts;
				//ts.m_pTrigparmxj = pNewMarker;
				//if(IDOK == ts.DoModal()){

				//}
				this->m_trigger.addMarker(pNewMarker);
			}
			//TRACE(_T("new trig:%d %s \n"), m_trigParmxjA[m_nTrigTotal].m_nRawValue,m_trigParmxjA[m_nTrigTotal].m_sRawName);
			//this->m_nTrigCurnt = m_nTrigTotal;
		}
	}
	return true;//m_nTrigTotal;

	//this->m_nTrigTotal = this->m_mlmDataSetTrigs.getTotalMarkxj();
	//this->m_nTrigCurnt = 0;
}

int CMeAcqData06Classify::checkTrigAbsDc(bool bForceCheck)
{
	const int tt = this->getTotalTrial();
	if (tt <= 0) {
		//::AfxMessageBox(_T("Can't average because less than trial!"));
		TRACE(_T(" less or equal to one  trial!"));
		return 0;
	}
	if (this->m_MEGRecordInfoxj.m_nAvgdTrials > 0) {
		if (IDNO == ::AfxMessageBox(_T("Data may be averaged!   Would you  like to continue?"), MB_YESNO)) {
			return 0;
		}
	}
	if (!bForceCheck) {
		if (this->m_trigger.getTotalMarkxj()  > 0) {//maybe already checked, to see if we needs;
			return this->m_trigger.getTotalMarkxj();
		}
	}
	double dSr = this->m_MEGRecordInfoxj.m_dSampleRate;	if (dSr < SAMPLING_RATE_MIN) dSr = SAMPLING_RATE_MIN;
	//reset triggers;
	CMarkerManagerxj oneMkoneTrg;
	const int nttOld = m_trigger.getTotalMarkxj();
	if (IDYES == ::AfxMessageBox(_T("Would you like to delete the old triggers?"), MB_YESNO)) {
		this->m_trigger.cleanMarks();
	}
	TrigScanParam* pTrgSP = &m_trigger.m_trgScnParam;
	{
		CMarkerDataxj trigB;
		trigB.m_sName = "ScanTrig";
		trigB.m_nValue = 1;
		CMarkerManagerxj::setupTrgClsMks(trigB, pTrgSP);
		//CDlgTrigSetup dlgScanParam;
		//dlgScanParam.m_pTrigparmxj = &trigB;//new CMarkerDataxj();
		//if(IDOK == dlgScanParam.DoModal()){

		//}else{
		//	return false;
		//}
	}

	int nTotalFoundTrig = 0, nTrigType = 1;
	//***********indicator;
	CProgressxj pg;
	pg.showProgress(_T("Checking triggers..."));
	pg.setRange(0, tt);
	for (int t = 0; t < tt; t++) {
		pg.setPosition(t);
		if (!this->openTrialRecord(t)) continue;

		CMeAcqTrialxj* pTrial = this->m_ppTrialRecord[t];
		oneMkoneTrg.cleanMarks();
		this->getTrialTrigAbsDc(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;
		nTotalFoundTrig = oneMkoneTrg.getTotalMarkxj();
		for (int i = 0; i < nTotalFoundTrig; i++) {
			//TRACE(_T("%d (%d) %d %s (%d) \n"), nTotalTrig,i, nTrigVA[i],sTrigNA[i],nPreTrigPtsA[i]);
			bool bFound = false;
			CMarkerDataxj* pFoundMarker = oneMkoneTrg.getMarker(i, false); if (!pFoundMarker) continue;
			CMarkerDataxj* pExistMarker = this->m_trigger.findMatchMarkerData(pFoundMarker);//default;
			if (pExistMarker) { //just add one 
				MarkTrigClass* p = (MarkTrigClass*)pFoundMarker->m_aMk.GetAt(0);//getMarkPt(0); ASSERT(p);//only has one;
				p->nTrial = t;
				pExistMarker->m_aMk.Add(p);
				pExistMarker->m_nTotalTrlRead++;

				pFoundMarker->m_aMk.RemoveAt(0);
			} else {
				//name is change according to hardware or file import;
				CMarkerDataxj* pNewMarker = new CMarkerDataxj();
				(*pNewMarker) = (*pFoundMarker);

				switch (this->m_MEGRecordInfoxj.m_nAcqHwID) {
					case ACQ_HARDWARE_CTF:
						{
							double x = pNewMarker->m_nValue;
							int n = 0;
							double y = ::frexp(x, &n);
							pNewMarker->m_uMainClass = n;//CTF uses bits in trigger;
							//TRACE(_T("exp%d log%d ->%d \n"), (int)exp(x),(int)log(x),n);
							pNewMarker->m_sName.Format(_T("ScnTrig%d"), n);
						}
						break;
					default:
						pNewMarker->m_uMainClass = TRIGMRK_GRPID_TRIG;//CTF uses bits in trigger;
						pNewMarker->m_sName.Format(_T("ScnTrig%d"), pNewMarker->m_nValue);
				}
				pNewMarker->m_sRawName = pNewMarker->m_sName;
				pNewMarker->m_uSubType = nTrigType++;
				pNewMarker->m_nRawValue = pNewMarker->m_nValue;
				pNewMarker->m_nTotalTrlRead = 1;

				CMarkerManagerxj::setupTrgClsMks1(pNewMarker);

				//	CDlgTrigSetup ts;
				//ts.m_pTrigparmxj = pNewMarker;
				//if(IDOK == ts.DoModal()){

				//}
				this->m_trigger.addMarker(pNewMarker);
			}
			//TRACE(_T("new trig:%d %s \n"), m_trigParmxjA[m_nTrigTotal].m_nRawValue,m_trigParmxjA[m_nTrigTotal].m_sRawName);
			//this->m_nTrigCurnt = m_nTrigTotal;
		}
	}

	return true;
}

int CMeAcqData06Classify::checkTrigAbsDcM(bool bForceCheck)
{
	const int tt = this->getTotalTrial();
	if (tt <= 0) {
		//::AfxMessageBox(_T("Can't average because less than trial!"));
		TRACE(_T(" less or equal to one  trial!"));
		return 0;
	}
	if (this->m_MEGRecordInfoxj.m_nAvgdTrials > 0) {
		if (IDNO == ::AfxMessageBox(_T("Data are averaged, Would you like to continue?"), MB_YESNO)) {
			return 0;
		}
	}
	if (!bForceCheck) {
		if (this->m_trigger.getTotalMarkxj()  > 0) {//maybe already checked, to see if we needs;
			return this->m_trigger.getTotalMarkxj();
		}
	}
	double dSr = this->m_MEGRecordInfoxj.m_dSampleRate;	if (dSr < SAMPLING_RATE_MIN) dSr = SAMPLING_RATE_MIN;
	//reset triggers;
	CMarkerManagerxj oneMkoneTrg;
	const int nttOld = m_trigger.getTotalMarkxj();
	if (IDYES == ::AfxMessageBox(_T("Would you like to delete the old triggers?"), MB_YESNO)) {
		this->m_trigger.cleanMarks();
	}
	TrigScanParam* pTrgSP = &m_trigger.m_trgScnParam;
	{
		CMarkerDataxj trigB;
		trigB.m_sName = "ScanTrig";
		trigB.m_nValue = 1;
		CMarkerManagerxj::setupTrgClsMks1(&trigB);

		//CDlgTrigSetup dlgScanParam;
		//dlgScanParam.m_pTrigparmxj = &trigB;//new CMarkerDataxj();
		//if(IDOK == dlgScanParam.DoModal()){

		//}else{
		//	return false;
		//}
	}

	int nTotalFoundTrig = 0, nTrigType = 1;
	//***********indicator;
	CProgressxj pg;
	pg.showProgress(_T("Checking triggers AbsDCM..."));
	pg.setRange(0, tt);
	for (int t = 0; t < tt; t++) {
		pg.setPosition(t);
		if (!this->openTrialRecord(t)) continue;

		CMeAcqTrialxj* pTrial = this->m_ppTrialRecord[t];

		oneMkoneTrg.cleanMarks();
		this->getTrialTrigAbsDcM(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;
		nTotalFoundTrig = oneMkoneTrg.getTotalMarkxj();

		for (int i = 0; i < nTotalFoundTrig; i++) {
			//TRACE(_T("%d (%d) %d %s (%d) \n"), nTotalTrig,i, nTrigVA[i],sTrigNA[i],nPreTrigPtsA[i]);
			bool bFound = false;
			CMarkerDataxj* pFoundMarker = oneMkoneTrg.getMarker(i, false); if (!pFoundMarker) continue;
			CMarkerDataxj* pExistMarker = this->m_trigger.findMatchMarkerData(pFoundMarker);//default;
			if (pExistMarker) { //just add one 
				MarkTrigClass* p = (MarkTrigClass*)pFoundMarker->m_aMk.GetAt(0);//getMarkPt(0); ASSERT(p);//only has one;
				p->nTrial = t;
				pExistMarker->m_aMk.Add(p);
				pExistMarker->m_nTotalTrlRead++;

				pFoundMarker->m_aMk.RemoveAt(0);
			} else {
				//name is change according to hardware or file import;
				CMarkerDataxj* pNewMarker = new CMarkerDataxj();
				(*pNewMarker) = (*pFoundMarker);

				switch (this->m_MEGRecordInfoxj.m_nAcqHwID) {
					case ACQ_HARDWARE_CTF:
						{
							double x = pNewMarker->m_nValue;
							int n = 0;
							double y = ::frexp(x, &n);
							pNewMarker->m_uMainClass = n;//CTF uses bits in trigger;
							//TRACE(_T("exp%d log%d ->%d \n"), (int)exp(x),(int)log(x),n);
							pNewMarker->m_sName.Format(_T("ScnTrig%d"), n);
						}
						break;
					default:
						pNewMarker->m_uMainClass = TRIGMRK_GRPID_TRIG;//CTF uses bits in trigger;
						pNewMarker->m_sName.Format(_T("ScnTrig%d"), pNewMarker->m_nValue);
				}
				pNewMarker->m_sRawName = pNewMarker->m_sName;
				pNewMarker->m_uSubType = nTrigType++;
				pNewMarker->m_nRawValue = pNewMarker->m_nValue;
				pNewMarker->m_nTotalTrlRead = 1;
				CMarkerManagerxj::setupTrgClsMks1(pNewMarker);

				//	CDlgTrigSetup ts;
				//ts.m_pTrigparmxj = pNewMarker;
				//if(IDOK == ts.DoModal()){

				//}
				this->m_trigger.addMarker(pNewMarker);
			}
			//TRACE(_T("new trig:%d %s \n"), m_trigParmxjA[m_nTrigTotal].m_nRawValue,m_trigParmxjA[m_nTrigTotal].m_sRawName);
			//this->m_nTrigCurnt = m_nTrigTotal;
		}
	}

	return true;
}

int CMeAcqData06Classify::checkTrigPro(bool bForceCheck)
{
	const int tt = this->getTotalTrial();
	if (tt <= 0) {
		//::AfxMessageBox(_T("Can't average because less than trial!"));
		TRACE(_T(" less or equal to one  trial!"));
		return 0;
	}
	if (this->m_MEGRecordInfoxj.m_nAvgdTrials > 0) {
		if (IDNO == ::AfxMessageBox(_T("Data may be averaged, Would you like to continue?"), MB_YESNO)) {
			return 0;
		}
	}
	if (!bForceCheck) {
		if (this->m_trigger.getTotalMarkxj()  > 0) {//maybe already checked, to see if we needs;
			return this->m_trigger.getTotalMarkxj();
		}
	}
	double dSr = this->m_MEGRecordInfoxj.m_dSampleRate;	if (dSr < SAMPLING_RATE_MIN) dSr = SAMPLING_RATE_MIN;
	//reset triggers;
	CMarkerManagerxj oneMkoneTrg;
	const int nttOld = m_trigger.getTotalMarkxj();
	if (IDYES == ::AfxMessageBox(_T("Would you like to delete the old triggers?"), MB_YESNO)) {
		this->m_trigger.cleanMarks();
	}
	TrigScanParam* pTrgSP = &m_trigger.m_trgScnParam;
	{
		CMarkerDataxj trigB;
		trigB.m_sName = "ScanTrig";
		trigB.m_nValue = 1;

		CMarkerManagerxj::setupTrgClsMks(trigB, pTrgSP);

		//CDlgTrigSetup dlgScanParam;
		//dlgScanParam.m_pTrigparmxj = &trigB;//new CMarkerDataxj();
		//dlgScanParam.m_pTrigSP = pTrgSP;//new CMarkerDataxj();
		//if(IDOK == dlgScanParam.DoModal()){

		//}else{
		//	return false;
		//}
	}


	int nTotalFoundTrig = 0, nTrigType = 1;
	//***********indicator;
	CProgressxj pg;
	pg.showProgress(_T("Checking triggers AbsDCM..."));
	pg.setRange(0, tt);
	for (int t = 0; t < tt; t++) {
		pg.setPosition(t);
		if (!this->openTrialRecord(t)) continue;
		CMeAcqTrialxj* pTrial = this->m_ppTrialRecord[t];

		oneMkoneTrg.cleanMarks();
		switch (pTrgSP->nScanType) {
			case TRIG_SCAN_BASIC:
				this->getTrialTriggers(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;
				break;
			case TRIG_SCAN_DC_OFF:
				this->getTrialTrigPro(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;
				break;
			case  TRIG_SCAN_ABS_MINI:
				this->getTrialTrigAbsDc(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;
				break;
			case TRIG_SCAN_ABS_MEAN:
				this->getTrialTrigAbsDcM(oneMkoneTrg, pTrial, pTrgSP);//the trigger find in this one;
				break;
			default:
				ASSERT(false);
		}

		nTotalFoundTrig = oneMkoneTrg.getTotalMarkxj();

		for (int i = 0; i < nTotalFoundTrig; i++) {
			//TRACE(_T("%d (%d) %d %s (%d) \n"), nTotalTrig,i, nTrigVA[i],sTrigNA[i],nPreTrigPtsA[i]);
			bool bFound = false;
			CMarkerDataxj* pFoundMarker = oneMkoneTrg.getMarker(i, false); if (!pFoundMarker) continue;
			CMarkerDataxj* pExistMarker = this->m_trigger.findMatchMarkerData(pFoundMarker);//default;
			if (pExistMarker) { //just add one 
				MarkTrigClass* p = (MarkTrigClass*)pFoundMarker->m_aMk.GetAt(0);//getMarkPt(0); ASSERT(p);//only has one;
				p->nTrial = t;
				pExistMarker->m_aMk.Add(p);
				pExistMarker->m_nTotalTrlRead++;

				pFoundMarker->m_aMk.RemoveAt(0);
			} else {
				//name is change according to hardware or file import;
				CMarkerDataxj* pNewMarker = new CMarkerDataxj();
				(*pNewMarker) = (*pFoundMarker);

				switch (this->m_MEGRecordInfoxj.m_nAcqHwID) {
					case ACQ_HARDWARE_CTF:
						{
							double x = pNewMarker->m_nValue;
							int n = 0;
							double y = ::frexp(x, &n);
							pNewMarker->m_uMainClass = n;//CTF uses bits in trigger;
							//TRACE(_T("exp%d log%d ->%d \n"), (int)exp(x),(int)log(x),n);
							pNewMarker->m_sName.Format(_T("%s%d"), pTrgSP->sNameBasic, n);
						}
						break;
					default:
						pNewMarker->m_uMainClass = TRIGMRK_GRPID_TRIG;//CTF uses bits in trigger;
						pNewMarker->m_sName.Format(_T("%s%d"), pTrgSP->sNameBasic, pNewMarker->m_nValue);
				}
				pNewMarker->m_sRawName = pNewMarker->m_sName;
				pNewMarker->m_uSubType = nTrigType++;
				pNewMarker->m_nRawValue = pNewMarker->m_nValue;
				pNewMarker->m_nTotalTrlRead = 1;
				pNewMarker->m_sComment = oneMkoneTrg.m_sName;

				CMarkerManagerxj::setupTrgClsMks((*pNewMarker), pTrgSP);

				//	CDlgTrigSetup ts;
				//ts.m_pTrigparmxj = pNewMarker;
				//	ts.m_pTrigSP = pTrgSP;
				//if(IDOK == ts.DoModal()){

				//}
				this->m_trigger.addMarker(pNewMarker);
			}
			//TRACE(_T("new trig:%d %s \n"), m_trigParmxjA[m_nTrigTotal].m_nRawValue,m_trigParmxjA[m_nTrigTotal].m_sRawName);
			//this->m_nTrigCurnt = m_nTrigTotal;
		}
	}

	return true;
}

int CMeAcqData06Classify::addTrialBadSegment(double dStartTime, double dEndTime)
{

	MarkTrigClass* pTBS = new MarkTrigClass();
	if (!pTBS) return false;
	pTBS->nTrial = this->m_nCurntTrial;
	pTBS->dTime2SyncPntBC = dStartTime; //
	pTBS->dTime2SyncPntE = dEndTime;
	pTBS->uIndexBC = (dStartTime*m_MEGRecordInfoxj.m_dSampleRate) / 1000;//ms->s;
	pTBS->uIndexE = (dEndTime*m_MEGRecordInfoxj.m_dSampleRate) / 1000;

	CMarkerDataxj* pSg = NULL;
	if (this->m_segment.m_paTrigMarkxj.GetSize() < 1) {
		pSg = new CMarkerDataxj();  /*CMarkerData* */
		if (!pSg) {
			delete pTBS;
			return false;
		}
		this->m_segment.m_sName = "Bad_segment";
		pSg->m_uSubType = TRIGMRK_GRPID_SEGMENT_BAD;
		m_segment.m_paTrigMarkxj.Add(pSg);
	} else {
		pSg = (CMarkerDataxj*)this->m_segment.m_paTrigMarkxj.GetAt(0);
		ASSERT(pSg);
	}
	ASSERT(pSg);
	pSg->m_aMk.Add(pTBS);

	return true;
}

int CMeAcqData06Classify::addTrialBadSegment(int nTrial, double dStartTime, double dEndTime)
{
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if (nTrial < 0) this->m_nCurntTrial = 0;
	if (nTrial >= this->m_nTotalTrial) nTrial = this->m_nTotalTrial - 1;
	if (!this->openTrialRecord(nTrial)) {
		return false;
	}

	return this->addTrialBadSegment(dStartTime, dEndTime);
}

int CMeAcqData06Classify::getTrialTriggers(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP)
{
	if (NULL == pTrl) {
		if (!this->m_ppTrialRecord)return false;
		if (!this->m_ppTrialRecord[this->m_nCurntTrial]) return false;
		pTrl = m_ppTrialRecord[this->m_nCurntTrial];
	}
	if (!pTrl) return false;


	if (pTrl->m_nTotalChannel <= 0) return false;
	if (!pTrl->m_ppMDChannelxj) return false;
	if (!pTrl->m_ppMDChannelxj[0]) return false;
	const __int64 uTotalSample = pTrl->getTotalSample();//m_ppMDChannelxj[0]->getTotalSample();//m_i64TotalSamples;
	const double  dMinTrigAmp = trigListMarks.m_trgScnParam.dThreshold;
	const double dSR = this->m_MEGRecordInfoxj.m_dSampleRate;	ASSERT(dSR > 0);

	//currently,  support multiple trigger for one trial;
	CMarkerDataxj* pLastTrigger = NULL;
	MarkTrigClass* p = NULL;
	trigListMarks.m_sName = pTrl->m_sTrialName;	 trigListMarks.m_sName += "\n";
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		CMeAcgChannelxj* pChnl = pTrl->m_ppMDChannelxj[c];
		if (!pChnl) continue;
		if (!pChnl->isTriggerChannel()) continue;//if(CHNL_TYPE_STIM != pTrl->m_ppMDChannelxj[c]->m_nChannelType) continue;
		//now it is trigger channel; assuming it is pulse, --^---V---not necessary zero baseline; 
		pChnl->computeDataRange();
		trigListMarks.m_sName += pChnl->traceDataInfo();

		int n = false;
		int nTrig = 0, nLastTime = 0, nLastValue = 0; //two pulse close is one trigger;
		for (__int64 s = 0; s < uTotalSample; s++) {
			if (fabs(pChnl->m_pData[s] - pChnl->m_dMean) > dMinTrigAmp) { //pulse?
				if (nTrig <= 0) {//first meet;
					nLastTime = s;
					nLastValue = (int)pChnl->m_pData[s];
					trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
					pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
					pLastTrigger->m_nListID = c;
					pLastTrigger->m_nPostPtsRange = 1;

					p = new MarkTrigClass();	 ASSERT(p);
					p->nTrial = 0;
					p->nChnl = c;
					p->uIndexBC = s;
					p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
					p->nBeforValue = nLastValue;
					p->nPostValue = nLastValue;
					pLastTrigger->m_aMk.Add(p);
					ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

					nTrig++;
					continue;
				} else { //second meet, maybe same one, maybe new;
					if (((s - nLastTime) <= 1) && (NULL != pLastTrigger)) {//close points, belons to same pulse;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						if (int(pChnl->m_pData[s]) > nLastValue) {//find the peak of the pulse as the trigger point;
							pLastTrigger->m_nValue = int(pChnl->m_pData[s]);
							pLastTrigger->m_nPrePts = s;
							pLastTrigger->m_nPostPts = uTotalSample - s;
							pLastTrigger->m_nPostPtsRange++;

							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = nLastValue;
							if (pTrgSP) {
								switch (pTrgSP->nTrigPulseType) {
									case TRIG_PULSE_PEAK:
									case TRIG_PULSE_END:
										p->uIndexBC = p->uIndexE = s;
										p->dTime2SyncPntE = s / dSR;
										p->nPostValue = nLastValue;
										p->nPostValue = (int)pChnl->m_pData[s];
										break;
								}
							}
						} else {
							ASSERT(p);
							p->uIndexBC = p->uIndexE = s;
							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = (int)pChnl->m_pData[s];
						}
					} else {//not continue, shall be new;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
						pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
						pLastTrigger->m_nListID = c;
						pLastTrigger->m_nPostPtsRange = 1;

						p = new MarkTrigClass();	 ASSERT(p);
						p->nTrial = 0;
						p->nChnl = c;
						p->uIndexBC = s;
						p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
						p->nBeforValue = nLastValue;
						p->nPostValue = nLastValue;
						pLastTrigger->m_aMk.Add(p);
						ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

						nTrig++;
						continue;
					}
					//TRACE(_T("in a new trigger:%d (value:%d pre-trig:%d) \n"),nTotalTrig,nTrigVA[nTotalTrig],nPreTrigPtsA[nTotalTrig]);
				}
			} else {
				//nTrig = false;//
			}//one data sample;
		}//one channel, all data sample; 
	}//one trial, all channel;

	//TRACE(_T("Find trigger:%d 
	return trigListMarks.getTotalMarkxj();//return how many triggers in this trial;
}

int CMeAcqData06Classify::getTrialTrigAbsDc(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP)
{
	if (NULL == pTrl) {
		if (!this->m_ppTrialRecord)return false;
		if (!this->m_ppTrialRecord[this->m_nCurntTrial]) return false;
		pTrl = m_ppTrialRecord[this->m_nCurntTrial];
	}
	if (!pTrl) return false;


	if (pTrl->m_nTotalChannel <= 0) return false;
	if (!pTrl->m_ppMDChannelxj) return false;
	if (!pTrl->m_ppMDChannelxj[0]) return false;
	const __int64 uTotalSample = pTrl->getTotalSample();//m_ppMDChannelxj[0]->getTotalSample();//m_i64TotalSamples;
	const double  dMinTrigAmp = trigListMarks.m_trgScnParam.dThreshold;
	const double dSR = this->m_MEGRecordInfoxj.m_dSampleRate;	ASSERT(dSR > 0);

	//currently,  support multiple trigger for one trial;
	CMarkerDataxj* pLastTrigger = NULL;
	MarkTrigClass* p = NULL;
	trigListMarks.m_sName = pTrl->m_sTrialName;	 trigListMarks.m_sName += "\n";
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		CMeAcgChannelxj* pChnl = pTrl->m_ppMDChannelxj[c];
		if (!pChnl) continue;
		if (!pChnl->isTriggerChannel()) continue;//if(CHNL_TYPE_STIM != pTrl->m_ppMDChannelxj[c]->m_nChannelType) continue;
		//now it is trigger channel; assuming it is pulse, --^---V---not necessary zero baseline; 
		pChnl->stimTrigChnl_AbsDc(true, false); //now all values are above zero;
		trigListMarks.m_sName += pChnl->traceDataInfo();

		//int n = false;
		__int64 nTrig = 0, nLastTime = 0, nLastValue = 0; //two pulse close is one trigger;
		for (__int64 s = 0; s < uTotalSample; s++) {
			if (pChnl->m_pData[s] > dMinTrigAmp) { //pulse?
				if (nTrig <= 0) {//first meet;
					nLastTime = s;
					nLastValue = (int)pChnl->m_pData[s];
					trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
					pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
					pLastTrigger->m_nListID = c;
					pLastTrigger->m_nPostPtsRange = 1;

					p = new MarkTrigClass();	 ASSERT(p);
					p->nTrial = 0;
					p->nChnl = c;
					p->uIndexBC = s;
					p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
					p->nBeforValue = nLastValue;
					p->nPostValue = nLastValue;
					pLastTrigger->m_aMk.Add(p);
					ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

					nTrig++;
					continue;
				} else { //not new,  maybe same one, maybe new;
					if (((s - nLastTime) > 1) && (NULL != pLastTrigger)) {//close points, belons to same pulse;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						if (int(pChnl->m_pData[s]) > nLastValue) {//find the peak of the pulse as the trigger point;
							pLastTrigger->m_nValue = int(pChnl->m_pData[s]);
							pLastTrigger->m_nPrePts = s;
							pLastTrigger->m_nPostPts = uTotalSample - s;
							pLastTrigger->m_nPostPtsRange++;

							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = nLastValue;
							if (pTrgSP) {
								switch (pTrgSP->nTrigPulseType) {
									case TRIG_PULSE_PEAK:
									case TRIG_PULSE_END:
										p->uIndexBC = p->uIndexE = s;
										p->dTime2SyncPntE = s / dSR;
										p->nPostValue = nLastValue;
										p->nPostValue = (int)pChnl->m_pData[s];
										break;
								}
							}
						} else {
							ASSERT(p);
							p->uIndexBC = p->uIndexE = s;
							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = (int)pChnl->m_pData[s];
						}
					} else {//not continue ?, shall be new;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
						pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
						pLastTrigger->m_nListID = c;
						pLastTrigger->m_nPostPtsRange = 1;

						p = new MarkTrigClass();	 ASSERT(p);
						p->nTrial = 0;
						p->nChnl = c;
						p->uIndexBC = s;
						p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
						p->nBeforValue = nLastValue;
						p->nPostValue = nLastValue;
						pLastTrigger->m_aMk.Add(p);
						ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

						nTrig++;
						continue;
					}
					//TRACE(_T("in a new trigger:%d (value:%d pre-trig:%d) \n"),nTotalTrig,nTrigVA[nTotalTrig],nPreTrigPtsA[nTotalTrig]);
				}
			} else {
				//skip...
				//nTrig = false;//
			}//one data sample;
		}//one channel, all data sample; 
	}//one trial, all channel;

	//TRACE(_T("Find trigger:%d 
	return trigListMarks.getTotalMarkxj();//return how many triggers in this trial;

}

int CMeAcqData06Classify::getTrialTrigAbsDcM(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP)
{

	if (NULL == pTrl) {
		if (!this->m_ppTrialRecord)return false;
		if (!this->m_ppTrialRecord[this->m_nCurntTrial]) return false;
		pTrl = m_ppTrialRecord[this->m_nCurntTrial];
	}
	if (!pTrl) return false;

	if (pTrl->m_nTotalChannel <= 0) return false;
	if (!pTrl->m_ppMDChannelxj) return false;
	if (!pTrl->m_ppMDChannelxj[0]) return false;
	const __int64 uTotalSample = pTrl->getTotalSample();//m_ppMDChannelxj[0]->getTotalSample();//m_i64TotalSamples;
	const double  dMinTrigAmp = trigListMarks.m_trgScnParam.dThreshold;
	const double dSR = this->m_MEGRecordInfoxj.m_dSampleRate;	ASSERT(dSR > 0);

	//currently,  support multiple trigger for one trial;
	CMarkerDataxj* pLastTrigger = NULL;
	MarkTrigClass* p = NULL;
	trigListMarks.m_sName = pTrl->m_sTrialName;	 trigListMarks.m_sName += "\n";

	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		CMeAcgChannelxj* pChnl = pTrl->m_ppMDChannelxj[c];
		if (!pChnl) continue;
		if (!pChnl->isTriggerChannel()) continue;//if(CHNL_TYPE_STIM != pTrl->m_ppMDChannelxj[c]->m_nChannelType) continue;
		//now it is trigger channel; assuming it is pulse, --^---V---not necessary zero baseline; 
		pChnl->stimTrigChnl_AbsDcM(true, false); //now all values are above zero;
		trigListMarks.m_sName += pChnl->traceDataInfo();

		//int n = false;
		__int64 nTrig = 0, nLastTime = 0, nLastValue = 0; //two pulse close is one trigger;
		for (__int64 s = 0; s < uTotalSample; s++) {
			if (pChnl->m_pData[s] > dMinTrigAmp) { //pulse?
				if (nTrig <= 0) {//first meet;
					nLastTime = s;
					nLastValue = (int)pChnl->m_pData[s];
					trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
					pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
					pLastTrigger->m_nListID = c;
					pLastTrigger->m_nPostPtsRange = 1;

					p = new MarkTrigClass();	 ASSERT(p);
					p->nTrial = 0;
					p->nChnl = c;
					p->uIndexBC = s;
					p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
					p->nBeforValue = nLastValue;
					p->nPostValue = nLastValue;
					pLastTrigger->m_aMk.Add(p);
					ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

					nTrig++;
					continue;
				} else { //not new,  maybe same one, maybe new;
					if (((s - nLastTime) > 1) && (NULL != pLastTrigger)) {//close points, belons to same pulse;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						if (int(pChnl->m_pData[s]) > nLastValue) {//find the peak of the pulse as the trigger point;
							pLastTrigger->m_nValue = int(pChnl->m_pData[s]);
							pLastTrigger->m_nPrePts = s;
							pLastTrigger->m_nPostPts = uTotalSample - s;
							pLastTrigger->m_nPostPtsRange++;

							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = nLastValue;
							if (pTrgSP) {
								switch (pTrgSP->nTrigPulseType) {
									case TRIG_PULSE_PEAK:
									case TRIG_PULSE_END:
										p->uIndexBC = p->uIndexE = s;
										p->dTime2SyncPntE = s / dSR;
										p->nPostValue = nLastValue;
										p->nPostValue = (int)pChnl->m_pData[s];
										break;
								}
							}
						} else {
							ASSERT(p);
							p->uIndexBC = p->uIndexE = s;
							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = (int)pChnl->m_pData[s];
						}
					} else {//not continue ?, shall be new;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
						pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
						pLastTrigger->m_nListID = c;
						pLastTrigger->m_nPostPtsRange = 1;

						p = new MarkTrigClass();	 ASSERT(p);
						p->nTrial = 0;
						p->nChnl = c;
						p->uIndexBC = s;
						p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
						p->nBeforValue = nLastValue;
						p->nPostValue = nLastValue;
						pLastTrigger->m_aMk.Add(p);
						ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

						nTrig++;
						continue;
					}
					//TRACE(_T("in a new trigger:%d (value:%d pre-trig:%d) \n"),nTotalTrig,nTrigVA[nTotalTrig],nPreTrigPtsA[nTotalTrig]);
				}
			} else {
				//skip...
				//nTrig = false;//
			}//one data sample;
		}//one channel, all data sample; 
	}//one trial, all channel;

	//TRACE(_T("Find trigger:%d 
	return trigListMarks.getTotalMarkxj();//return how many triggers in this trial;
}

int CMeAcqData06Classify::getTrialTrigPro(CMarkerManagerxj& trigListMarks, CMeAcqTrialxj* pTrl, TrigScanParam* pTrgSP)
{

	if (NULL == pTrl) {
		if (!this->m_ppTrialRecord)return false;
		if (!this->m_ppTrialRecord[this->m_nCurntTrial]) return false;
		pTrl = m_ppTrialRecord[this->m_nCurntTrial];
	}
	if (!pTrl) return false;

	if (pTrl->m_nTotalChannel <= 0) return false;
	if (!pTrl->m_ppMDChannelxj) return false;
	if (!pTrl->m_ppMDChannelxj[0]) return false;
	const __int64 uTotalSample = pTrl->getTotalSample();//m_ppMDChannelxj[0]->getTotalSample();//m_i64TotalSamples;
	const double  dMinTrigAmp = trigListMarks.m_trgScnParam.dThreshold;
	const double dSR = this->m_MEGRecordInfoxj.m_dSampleRate;	ASSERT(dSR > 0);

	//currently,  support multiple trigger for one trial;
	CMarkerDataxj* pLastTrigger = NULL;
	MarkTrigClass* p = NULL;
	trigListMarks.m_sName = pTrl->m_sTrialName;	 trigListMarks.m_sName += "\n";

	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		CMeAcgChannelxj* pChnl = pTrl->m_ppMDChannelxj[c];
		if (!pChnl) continue;
		if (!pChnl->isTriggerChannel()) continue;//if(CHNL_TYPE_STIM != pTrl->m_ppMDChannelxj[c]->m_nChannelType) continue;
		//now it is trigger channel; assuming it is pulse, --^---V---not necessary zero baseline; 
		pChnl->stimTrigChnl_AbsDcM(true, false); //now all values are above zero;
		trigListMarks.m_sName += pChnl->traceDataInfo();

		//int n = false;
		__int64 nTrig = 0, nLastTime = 0, nLastValue = 0; //two pulse close is one trigger;
		for (__int64 s = 0; s < uTotalSample; s++) {
			if (pChnl->m_pData[s] > dMinTrigAmp) { //pulse?
				if (nTrig <= 0) {//first meet;
					nLastTime = s;
					nLastValue = (int)pChnl->m_pData[s];
					trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
					pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
					pLastTrigger->m_nListID = c;
					pLastTrigger->m_nPostPtsRange = 1;

					p = new MarkTrigClass();	 ASSERT(p);
					p->nTrial = 0;
					p->nChnl = c;
					p->uIndexBC = s;
					p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
					p->nBeforValue = nLastValue;
					p->nPostValue = nLastValue;
					pLastTrigger->m_aMk.Add(p);
					ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

					nTrig++;
					continue;
				} else { //not new,  maybe same one, maybe new;
					if (((s - nLastTime) > 1) && (NULL != pLastTrigger)) {//close points, belons to same pulse;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						if (int(pChnl->m_pData[s]) > nLastValue) {//find the peak of the pulse as the trigger point;
							pLastTrigger->m_nValue = int(pChnl->m_pData[s]);
							pLastTrigger->m_nPrePts = s;
							pLastTrigger->m_nPostPts = uTotalSample - s;
							pLastTrigger->m_nPostPtsRange++;

							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = nLastValue;
							if (pTrgSP) {
								switch (pTrgSP->nTrigPulseType) {
									case TRIG_PULSE_PEAK:
									case TRIG_PULSE_END:
										p->uIndexBC = p->uIndexE = s;
										p->dTime2SyncPntE = s / dSR;
										p->nPostValue = nLastValue;
										p->nPostValue = (int)pChnl->m_pData[s];
										break;
								}
							}
						} else {
							ASSERT(p);
							p->uIndexBC = p->uIndexE = s;
							p->uIndexE = s;
							p->dTime2SyncPntE = s / dSR;
							p->nPostValue = (int)pChnl->m_pData[s];
						}
					} else {//not continue ?, shall be new;
						nLastTime = s;
						nLastValue = (int)pChnl->m_pData[s];
						trigListMarks.addTrigger(nLastValue, 1, s, uTotalSample);
						pLastTrigger = trigListMarks.getMarker(-1, false);	ASSERT(pLastTrigger);
						pLastTrigger->m_nListID = c;
						pLastTrigger->m_nPostPtsRange = 1;

						p = new MarkTrigClass();	 ASSERT(p);
						p->nTrial = 0;
						p->nChnl = c;
						p->uIndexBC = s;
						p->dTime2SyncPntBC = (p->uIndexBC / dSR) * 1000;// change to millisecond;time4b - epochTime*nTrial;
						p->nBeforValue = nLastValue;
						p->nPostValue = nLastValue;
						pLastTrigger->m_aMk.Add(p);
						ASSERT(pLastTrigger->m_aMk.GetSize() >= 1);

						nTrig++;
						continue;
					}
					//TRACE(_T("in a new trigger:%d (value:%d pre-trig:%d) \n"),nTotalTrig,nTrigVA[nTotalTrig],nPreTrigPtsA[nTotalTrig]);
				}
			} else {
				//skip...
				//nTrig = false;//
			}//one data sample;
		}//one channel, all data sample; 
	}//one trial, all channel;
	//TRACE(_T("Find trigger:%d 
	return trigListMarks.getTotalMarkxj();//return how many triggers in this trial;

}

CMarkerManagerxj* CMeAcqData06Classify::getTrigManager(void)
{
	return &this->m_trigger;
}

CMarkerManagerxj* CMeAcqData06Classify::getClassManager(void)
{
	return &this->m_classify;
}

CMarkerManagerxj* CMeAcqData06Classify::getSegmentManager(void)
{
	return &this->m_segment;
}

CMarkerManagerxj* CMeAcqData06Classify::getThreshodMkManager(void)
{
	return &this->m_threshodMkPD;
}

CMarkerManagerxj* CMeAcqData06Classify::getPatternMkManager(void)
{
	return &this->m_patternMkCrl;
}
CMarkerManagerxj* CMeAcqData06Classify::getAiMarkWave2Disease(void)
{
	return &this->m_aiMarkWave2Disease;
}
CMarkerManagerxj* CMeAcqData06Classify::getMarkerManager(void)
{
	return &this->m_marker;
}
CMarkerManagerxj* CMeAcqData06Classify::getMkManagerSelect4Move(void)
{
	return &this->m_MkMg4Remove;
}

int CMeAcqData06Classify::showAllBadChannels(bool bShow)
{
	CMeAcqTrialxj* pTrl = this->getTrialRecord(); if (!pTrl) return false;
	this->checkInitChnlParam(pTrl);

	if (!pTrl->m_ppMDChannelxj) return false;
	if (pTrl->m_nTotalChannel <= 1) return false;
	int nChl = pTrl->m_nTotalChannel;
	CMeAcgChannelxj **ppChl = pTrl->m_ppMDChannelxj;
	for (int c = 0; c < nChl; c++) {//project;
		if (!ppChl[c]) continue;
		if (!this->isGoodChnl4Alltrials(c)) {//ppChl[c]->m_bGoodChannel){
			this->setShowChnl4Alltrials(c, bShow);//ppChl[c]->m_bShow = bShow;
		}
	}

	return true;
}

int CMeAcqData06Classify::getTotalMEGChannel(bool bExcludeBad, bool bVisible)
{
	CMeAcqTrialxj *pTrl = this->getTrialRecord(); if (!pTrl) return false;

	if (pTrl->m_nTotalChannel <= 0) return 0;
	if (!pTrl->m_ppMDChannelxj) return 0;

	//this is compatible to: bool CMDChannel0SensorInfo::isMEGChannel(void)
	int tmc = 0;
	for (int i = 0; i < pTrl->m_nTotalChannel; i++) {
		if (bExcludeBad) {
			if (!this->isGoodChnl4Alltrials(i)) continue;
		}
		if (pTrl->m_ppMDChannelxj[i]->isMEGChannel()) {
			if (this->isShowChnl4Alltrials(i)) {//if(m_ppMDChannelxj[i]->getChnlShow()){
				tmc++;
			}
		}
	}

	return tmc;

}

int CMeAcqData06Classify::getTotalMEGChannelMeasure(bool bExcludeBad)
{
	CMeAcqTrialxj *pTrl = this->getTrialRecord(); if (!pTrl) return false;
	if (pTrl->m_nTotalChannel <= 0) return 0;
	if (!pTrl->m_ppMDChannelxj) return 0;

	//this is compatible to: bool CMDChannel0SensorInfo::isMEGChannel(void)
	int tmc = 0;
	for (int i = 0; i < pTrl->m_nTotalChannel; i++) {
		if (bExcludeBad) {
			if (!this->isGoodChnl4Alltrials(i)) continue;
		}

		if (pTrl->m_ppMDChannelxj[i]->isMEGMeasureChannel()) {
			tmc++;
		}
	}

	return tmc;
}
int CMeAcqData06Classify::getTotalChnlMonit(bool bVisibleOnly)
{
	//CMeAcqTrialxj *pTrl = this->getTrialRecord(); if (!pTrl) return false;
	CMeAcqTrialxj *pTrl = m_pTrialAcq; if (!pTrl) return false;

	int drawC = 0;
	if (bVisibleOnly) {
		//physcal sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			for (int c = 0; c< pTrl->m_nTotalChannel; c++) {//draw all channels;
				if (!pTrl->m_ppMDChannelxj[c]) continue;
				if (this->isShowChnl4Alltrials(c)) {//if(pTrl->m_ppMDChannelxj[c]->m_bShow){
					drawC++;
				}
			}
		}
	} else {
		//physcal sensor;
		if ((pTrl->m_nTotalChannel > 0) && (pTrl->m_ppMDChannelxj)) {
			drawC = pTrl->m_nTotalChannel;
		}
	}
	return drawC;
}

CString CMeAcqData06Classify::findPeakChnl_RN(__int64 nSelectB, __int64 nSelectE, bool bSelect, bool bVisibleChnl)
{
	CMeAcqTrialxj *pTrl = this->getTrialRecord(); if (!pTrl) return _T("Unknown Trial");
	//this call from huge data format;
	CString s = _T("Unknown");
	if (pTrl->m_nTotalChannel <= 0) return s;
	if (!pTrl->m_ppMDChannelxj) return s;
	if (!pTrl->m_ppMDChannelxj[0]) return s;
	const __int64 nTotalPts = pTrl->m_ppMDChannelxj[0]->m_i64TotalSamples;
	if (-1 == nSelectB) {
		nSelectB = this->m_nSelectPtB;
	}
	if (-1 == nSelectE) {
		nSelectE = this->m_nSelectPtE;
	}

	if (nSelectB < 0) nSelectB = 0;
	if (nSelectB >= nTotalPts) nSelectB = nTotalPts - 1;
	if (nSelectE < 0) nSelectE = 0;
	if (nSelectE >= nTotalPts) nSelectE = nTotalPts - 1;

	double dMax = 0;
	bool bFirst = true;
	int nSelect = 0;
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		if (bVisibleChnl) {
			if (!this->isShowChnl4Alltrials(c)) continue;//this->m_ppMDChannelxj[c]->m_bShow) continue;
		}

		for (__int64 s = nSelectB; s < nSelectE; s++) {
			if (bFirst) {
				dMax = fabs(pTrl->m_ppMDChannelxj[c]->m_pData[s]);
				nSelect = c;
				bFirst = false;
			} else {
				if (dMax < fabs(pTrl->m_ppMDChannelxj[c]->m_pData[s])) {
					dMax = fabs(pTrl->m_ppMDChannelxj[c]->m_pData[s]);
					nSelect = c;
				}
			}
		}
	}
	if (bSelect) {
		pTrl->m_nCurntChannel = nSelect;
	}
	//TRACE(_T("Find trigger:%d 
	return pTrl->m_ppMDChannelxj[nSelect]->getSensorTypeName();
}

int CMeAcqData06Classify::findPeakChnl_RID(__int64 nSelectB, __int64 nSelectE, bool bSelect, bool bVisibleChnl)
{
	CMeAcqTrialxj *pTrl = this->getTrialRecord(); if (!pTrl) return false;
	//this call from huge data format;
	if (pTrl->m_nTotalChannel <= 0) return -1;
	if (!pTrl->m_ppMDChannelxj) return -1;
	if (!pTrl->m_ppMDChannelxj[0]) return -1;
	const __int64 nTotalPts = pTrl->m_ppMDChannelxj[0]->m_i64TotalSamples;
	if (-1 == nSelectB) {
		nSelectB = this->m_nSelectPtB;
	}
	if (-1 == nSelectE) {
		nSelectE = this->m_nSelectPtE;
	}

	if (nSelectB < 0) nSelectB = 0;
	if (nSelectB >= nTotalPts) nSelectB = nTotalPts - 1;
	if (nSelectE < 0) nSelectE = 0;
	if (nSelectE >= nTotalPts) nSelectE = nTotalPts - 1;

	double dMax = 0;
	bool bFirst = true;
	int nSelectChnl = -1;
	for (int c = 0; c < pTrl->m_nTotalChannel; c++) {
		if (bVisibleChnl) {
			if (!this->isShowChnl4Alltrials(c)) continue;//this->m_ppMDChannelxj[c]->m_bShow) continue;
		}

		for (int s = nSelectB; s <= nSelectE; s++) {
			if (bFirst) {
				dMax = fabs(pTrl->m_ppMDChannelxj[c]->m_pData[s]);
				nSelectChnl = c;
				bFirst = false;
			} else {
				if (dMax < fabs(pTrl->m_ppMDChannelxj[c]->m_pData[s])) {
					dMax = fabs(pTrl->m_ppMDChannelxj[c]->m_pData[s]);
					nSelectChnl = c;
				}
			}
		}
	}
	if (nSelectChnl >= 0) {
		pTrl->m_nCurntChannel = nSelectChnl;
	}
	//TRACE(_T("Find trigger:%d 
	return nSelectChnl;
}

int CMeAcqData06Classify::getChannelType(UINT& uType, bool& bShow, int nChannel, int nTrial)
{
	if (-1 == nTrial) {
		nTrial = this->m_nCurntTrial;
	}
	if ((nTrial < 0) || (nTrial >= this->m_nTotalTrial)) {
		return false;
	}
	CMeAcqTrialxj *pTrl = this->getTrialRecord(nTrial); if (!pTrl) return false;

	return this->getChannelTypeX(uType, bShow, nChannel);

	//if(!this->m_ppTrialRecord[nTrial]) return false;
	//
	//this->m_ppTrialRecord[nTrial]->getChannelTypeX(uType,bShow,nChannel);

	//return true;
}

int CMeAcqData06Classify::isMarkTrig2TrlMatch(CMarkerDataxj* pMkTrg, CMeAcqTrialxj* pTrl)
{
	if (!pMkTrg) return false;
	if (!pTrl) return false;
	if (0 == pMkTrg->m_sRawName.CompareNoCase(pTrl->m_nTrigName)) {//find it;
		return true;
	}
	return false;
}


CMarkerManagerxj* CMeAcqData06Classify::getShowMarkLineManager(int nMarkLineType)
{
	if (-1 == nMarkLineType) {
		nMarkLineType = m_nShowMarkLineType;
	} else {
		m_nShowMarkLineType = nMarkLineType;
	}

	switch (nMarkLineType) {
		case MK_LINE_TYPE_TRIG:
			return &m_trigger;
			break;
		case MK_LINE_TYPE_USERMK:
			return &m_marker;
			break;
		case MK_LINE_TYPE_SGMENT:
			return &m_segment;
			break;
		case MK_LINE_TYPE_CLASIFY:
			return &m_classify;
			break;
		case MK_LINE_TYPE_THRESHOLD:
			return &m_threshodMkPD;
			break;
		case MK_LINE_TYPE_PATTERNTM:
			return &m_patternMkCrl;
			break;
		case MK_LINE_TYPE_SELECT4MOVE:
			return &m_MkMg4Remove;
			break;
		case  MK_LINE_TYPE_AIMARKER:
			return &m_aiMarkWave2Disease;
			break;
		default:
			::AfxMessageBox(_T("Wrong Mark Line type!?"));
			return NULL;
	}

	return NULL;
}


int CMeAcqData06Classify::getTRIGMRK_GRPID2MK_LINE_TYPE(int nTrigMkGrpID)
{
	switch (nTrigMkGrpID) {
		case TRIGMRK_GRPID_TRIG:
			return MK_LINE_TYPE_TRIG;
			break;
		case TRIGMRK_GRPID_MARK:
			return MK_LINE_TYPE_USERMK;
			break;
		case TRIGMRK_GRPID_SEGMENT:
			return MK_LINE_TYPE_SGMENT;
			break;
		case TRIGMRK_GRPID_CLASS:
			return MK_LINE_TYPE_CLASIFY;
			break;
		case TRIGMRK_GRPID_THRESHOLD_MK:
			return MK_LINE_TYPE_THRESHOLD;
			break;
		case TRIGMRK_GRPID_PATTERN_MK:
			return MK_LINE_TYPE_PATTERNTM;
			break;
		case TRIGMRK_GRPID_SELECT4MOVE:
			return MK_LINE_TYPE_SELECT4MOVE;
			break;
		default:
			::AfxMessageBox(_T("Wrong Trigger Mark Group ID!?"));
			return -1;
	}

	return -1;
}


int CMeAcqData06Classify::reloadTrigRecord(void)
{
	int n = this->m_trigRecord.getTotalMarkxj();

	if (n <= 0) {
		::AfxMessageBox(_T("No recorded triggers can be found!"));
		return false;
	}

	this->m_trigger = this->m_trigRecord;

	return true;
}


int CMeAcqData06Classify::setTrig2Record(void)
{
	int n = this->m_trigger.getTotalMarkxj();

	if (n <= 0) {
		//::AfxMessageBox(_T("No triggers can be found!"));
		TRACE(_T("No triggers can be found!"));
		return false;
	}

	this->m_trigRecord = this->m_trigger;

	return true;
}


int CMeAcqData06Classify::trigChannelDcoff(int bIncludeBackup)
{
	const int tt = this->getTotalTrial();
	if (tt <= 0) {
		//::AfxMessageBox(_T("Can't average because less than trial!"));
		TRACE(_T(" less or equal to one  trial!"));
		return 0;
	}
	if (this->m_MEGRecordInfoxj.m_nAvgdTrials > 0) {
		if (IDNO == ::AfxMessageBox(_T("Data may be averaged, Would you like to continue?"), MB_YESNO)) {
			return 0;
		}
	}

	//***********indicator;
	CProgressxj pg;
	pg.showProgress(_T("Trigger channel Dc off-set..."));
	pg.setRange(0, tt);
	for (int t = 0; t < tt; t++) {
		pg.setPosition(t);
		if (!this->openTrialRecord(t)) continue;

		CMeAcqTrialxj* pTrial = this->m_ppTrialRecord[t];
		for (int c = 0; c < pTrial->m_nTotalChannel; c++) {
			CMeAcgChannelxj* pChnl = pTrial->m_ppMDChannelxj[c];
			if (!pChnl) continue;
			if (!pChnl->isTriggerChannel()) continue;

			if (!pChnl->stimTrgChnl_Dc(bIncludeBackup)) continue;

		}
	}

	return true;//m_nTrigTotal;
}

CString CMeAcqData06Classify::getTrialTrigInfoPro()
{
	if (m_nTrialRecord <= 0) {
		::AfxMessageBox(_T("No Trials"));
		return _T("No Trial");
	}
	CString sTrial, sDataset;
	__int64 nTrialTrig = 0, nTotalTrig = 0;
	for (int t = 0; t < m_nTrialRecord; t++) {
		sTrial = m_trigger.getTrialAllTrigInfoPro(t, nTrialTrig);
		sDataset += sTrial;
		nTotalTrig += nTrialTrig;
	}

	CString title;
	title.Format(_T("%s (Trials:%I64d Triggers:%I64d"), m_sSesionName, sTrial, nTotalTrig);
	//info = sp + st;
	//CRichInfoxj ri;
	//ri.showRichInfo(sDataset, title);

	return sDataset;
}

CString CMeAcqData06Classify::getTrialTrigInfoStd()
{
	if (m_nTrialRecord <= 0) {
		::AfxMessageBox(_T("No Trials"));
		return _T("No Trial");
	}
	CString sTrial, sDataset, sColumnTitle, sDataClmnTitl;

	__int64 nTrialTrig = 0, nTotalTrig = 0, nTrigMax = 0;
	for (int t = 0; t < m_nTrialRecord; t++) {
		sTrial = m_trigger.getTrialAllTrigInfoStd(t, nTrialTrig);
		sDataset += sTrial;
		nTotalTrig += nTrialTrig;

		if (nTrigMax < nTrialTrig) nTrigMax = nTrialTrig;
	}

	//data column title;
	sColumnTitle = "TrlID  ";
	for (int i = 0; i < nTrigMax; i++) {
		sColumnTitle += "TrigName  Time2SyncTrig(ms) Point2SyncTrig Repetition ";
	}
	sColumnTitle += " TotalTrig \n";

	//combine all;
	sDataClmnTitl = sColumnTitle + sDataset;

	//dialog titile;
	CString title;
	title.Format(_T("%s (Trials:%I64d Triggers:%I64d"), m_sSesionName, m_nTrialRecord, nTotalTrig);


	//CRichInfoxj ri;
	//ri.showRichInfo(sDataClmnTitl, title);

	return sDataset;
}

int CMeAcqData06Classify::changeChannelOrderID(int nOld, int nNew, int nChangeMode, BOOL bAllTrials)
{


	if (bAllTrials) {

		for (int t = 0; t < m_nTotalTrial; t++) {
			CMeAcqTrialxj* pTrl = this->getTrialRecord(t);
			if (!pTrl) continue;
			if (pTrl->m_nTotalChannel <= 0)continue;
			if (nOld < 0) continue;
			if (nOld >= pTrl->m_nTotalChannel)continue;
			if (nNew < 0) nNew = 0;
			if (nNew >= pTrl->m_nTotalChannel) nNew = pTrl->m_nTotalChannel;

			if (nOld == nNew) return true; //no need to do anything;

			switch (nChangeMode) {
				case ACQCHNL_RE_ORDER_EXCHANGE:
					{
						CMeAcgChannelxj* pTmp = pTrl->m_ppMDChannelxj[nOld];
						pTrl->m_ppMDChannelxj[nOld] = pTrl->m_ppMDChannelxj[nNew];
						pTrl->m_ppMDChannelxj[nNew] = pTmp;
					}
					break;
				default:
					CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(pTrl->m_nTotalChannel*sizeof(CMeAcgChannelxj *));
					if (!pNC) {
						return false;
					}
					for (int i = 0, ii = 0; ii < pTrl->m_nTotalChannel; ii++) {
						if (nNew == ii) {
							pNC[ii] = pTrl->m_ppMDChannelxj[nOld];
							continue;
						}
						if (nOld == i) {
							i++;	//skip one;
						}
						pNC[ii] = pTrl->m_ppMDChannelxj[i];
						i++;
					}

					free(pTrl->m_ppMDChannelxj);
					pTrl->m_ppMDChannelxj = pNC;
			}

			pTrl->m_nCurntChannel = nNew;
		}
	} else {

		CMeAcqTrialxj* pTrl = this->getTrialRecord();
		if (!pTrl) return false;
		if (pTrl->m_nTotalChannel <= 0) return false;
		if (nOld < 0) return false;
		if (nOld >= pTrl->m_nTotalChannel)return false;
		if (nNew < 0) nNew = 0;
		if (nNew >= pTrl->m_nTotalChannel) nNew = pTrl->m_nTotalChannel;

		if (nOld == nNew) return true; //no need to do anything;

		switch (nChangeMode) {
			case ACQCHNL_RE_ORDER_EXCHANGE:
				{
					CMeAcgChannelxj* pTmp = pTrl->m_ppMDChannelxj[nOld];
					pTrl->m_ppMDChannelxj[nOld] = pTrl->m_ppMDChannelxj[nNew];
					pTrl->m_ppMDChannelxj[nNew] = pTmp;
				}
				break;
			default:
				CMeAcgChannelxj** pNC = (CMeAcgChannelxj **)::malloc(pTrl->m_nTotalChannel*sizeof(CMeAcgChannelxj *));
				if (!pNC) {
					return false;
				}
				for (int i = 0, ii = 0; ii < pTrl->m_nTotalChannel; ii++) {
					if (nNew == ii) {
						pNC[ii] = pTrl->m_ppMDChannelxj[nOld];
						continue;
					}
					if (nOld == i) {
						i++;	//skip one;
					}
					pNC[ii] = pTrl->m_ppMDChannelxj[i];
					i++;
				}

				free(pTrl->m_ppMDChannelxj);
				pTrl->m_ppMDChannelxj = pNC;
		}

		pTrl->m_nCurntChannel = nNew;

	}


	return true;
}
