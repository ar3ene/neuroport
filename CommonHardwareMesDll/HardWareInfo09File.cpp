#include "stdafx.h"
#include "HardWareInfo09File.h"


CHardWareInfo09File::CHardWareInfo09File()
{
}


CHardWareInfo09File::~CHardWareInfo09File()
{
}


int CHardWareInfo09File::serializexj(CArchive& ar)
{
	DWORD   version = 20200210;
	CString magcod = _T("RECORD_PROTOCOL_HARDWARE");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		if (serialize20200210(ar)) return true;
   
	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("The opened file is not EEG electrodes file or corrupted!"));
			return false;
		}
		ar >> version;

		switch (version) {
			case 20200210:
				return this->serialize20200210(ar);
				break;
 			default:
				::AfxMessageBox(_T("Wrong ACQ Protocol file format!!?"));
				return false;
		}
	}

	return false;
}


int CHardWareInfo09File::serialize20200210(CArchive& ar)
{
	BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_uDeviceType;
		ar << m_sHdwChnlModuleName;
 
		int nTotal = m_chnlGeomAry.Size();//   m_pChnlGeom.GetSize();
		ar << m_nChnlCrnt;
		ar << nTotal;
		for (int i = 0; i < nTotal; i++) {
			CAcqChnlGeomxj* pAcg = m_chnlGeomAry[i];// (CAcqChnlGeomxj*)m_pChnlGeom.GetAt(i);
			if (pAcg) {
				bHasData = true;
				ar << bHasData;

				ar << pAcg->nVersion;
				ar << pAcg->nGeoType;
				ar << pAcg->bEnable;
				ar << pAcg->bBad;
				ar << pAcg->bShow;

				switch (pAcg->nGeoType) {
					case GEOM_MEG_SNSR:
						if (pAcg->geom.pMsns) {
							bHasData = true;
							ar << bHasData;
							if (!pAcg->geom.pMsns->serializexj(ar)) return false;
						} else {
							bHasData = false;
							ar << bHasData;
						}
						break;
					case GEOM_EEG_ELTD:
						if (pAcg->geom.pEetd) {
							bHasData = true;
							ar << bHasData;
							if (!pAcg->geom.pEetd->serializexj(ar)) return false;
						} else {
							bHasData = false;
							ar << bHasData;
						}
						break;
					case GEOM_STIM_TRIG:
						if (pAcg->geom.pStimTrig) {
							bHasData = true;
							ar << bHasData;
							if (!pAcg->geom.pStimTrig->serializexj(ar)) return false;
						} else {
							bHasData = false;
							ar << bHasData;
						}
						break;
					case   GEOM_MSC_INFO:
						if (pAcg->geom.pMisc) {
							bHasData = true;
							ar << bHasData;
							if (!pAcg->geom.pMisc->serializexj(ar)) return false;
						} else {
							bHasData = false;
							ar << bHasData;
						}
						break;
					default:
						bHasData = false;
						ar << bHasData;
				}
			} else {
				bHasData = false;
				ar << bHasData;
			}
		}
	} else {
		cleanGeom();
		int device=0;
		ar >> device;  m_uDeviceType = (DEVICE_LINK_TYPE)device;
		ar >> m_sHdwChnlModuleName;

		int nTotal = 0;
 		ar >> m_nChnlCrnt;
		ar >> nTotal;
		for (int i = 0; i < nTotal; i++) {
			ar >> bHasData;
			if (bHasData) {
				CAcqChnlGeomxj* pAcg = new CAcqChnlGeomxj();// .GetAt(i);
				if (!pAcg) return false;
				m_chnlGeomAry.Add(pAcg);//	m_pChnlGeom.Add(pAcg);

				ar >> pAcg->nVersion;
				ar >> pAcg->nGeoType;
				ar >> pAcg->bEnable;
				ar >> pAcg->bBad;
				ar >> pAcg->bShow;

				switch (pAcg->nGeoType) {
					case GEOM_MEG_SNSR:
						ar >> bHasData;
						if (bHasData) {
							pAcg->geom.pMsns = new  CMEGSensorxj();
							if (!pAcg->geom.pMsns)	return false;
							if (!pAcg->geom.pMsns->serializexj(ar)) return false;
						}
						break;
					case GEOM_EEG_ELTD:
						ar >> bHasData;
						if (bHasData) {
							pAcg->geom.pEetd = new  CEEGelectrodexj();
							if (!pAcg->geom.pEetd)	return false;
							if (!pAcg->geom.pEetd->serializexj(ar)) return false;
						}
						break;
					case GEOM_STIM_TRIG:
						ar >> bHasData;
						if (bHasData) {
							pAcg->geom.pStimTrig = new  CStimTrigxj();
							if (!pAcg->geom.pStimTrig)	return false;
							if (!pAcg->geom.pStimTrig->serializexj(ar)) return false;
						}
						break;
					case   GEOM_MSC_INFO:
						ar >> bHasData;
						if (bHasData) {
							pAcg->geom.pMisc = new  CMisceSnsrxj();
							if (!pAcg->geom.pMisc)	return false;
							if (!pAcg->geom.pMisc->serializexj(ar)) return false;
						}
						break;
					default:
						ar >> bHasData;
				}

			}
		}

	}
	return true;
}


int CHardWareInfo09File::openChnlDataStd()
{
	CWaitCursor wc;
	static TCHAR szFilter[] = _T("Record Procotol Channels(*.rpc)|*.rpc|All Files(*.*)|*.*||");
	static int nIndex = 1;
	CFileDialog FileDlg(TRUE, NULL, NULL, OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return false;
	CString sPath = FileDlg.GetPathName();

	CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	if (!file.Open(sPath, CFile::modeRead)) {
		return false;
	}
	CArchive ar(&file, CArchive::load);

	this->serializexj(ar);

	//ar.Close();
	file.Close();


	return true;
}


int CHardWareInfo09File::saveChnlDataStd()
{
	static TCHAR szFilter[] = _T("Record Procotol Channels(*.rpc)|*.rpc|All Files(*.*)|*.*||");
	static int nIndex = 1;
	if (m_sHdwChnlModuleName.IsEmpty()) m_sHdwChnlModuleName = _T("HdwChannelModule.rpc");
	CFileDialog FileDlg(FALSE, NULL, m_sHdwChnlModuleName, OFN_OVERWRITEPROMPT, szFilter);
	FileDlg.m_ofn.nFilterIndex = (DWORD)nIndex;
	if (FileDlg.DoModal() != IDOK) return false;
	//check path, in case not file extension;
	CString path = FileDlg.GetPathName();
	if (-1 == path.Find(_T(".rpc"))) {
		path += _T(".rpc");
	}
	CFile file;//(path, CFile::modeCreate | CFile::modeWrite );
	if (!file.Open(path, CFile::modeCreate | CFile::modeWrite)) {
		return false;
	}
	CArchive ar(&file, CArchive::store);

	this->serializexj(ar);

	ar.Flush();
	file.Flush();
	file.Close();

	return true;
}
