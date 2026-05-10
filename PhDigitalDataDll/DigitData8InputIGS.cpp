#include "stdafx.h"
#include "digitdata8inputigs.h"


CDigitData8Mimport::CDigitData8Mimport(void)
{
}

CDigitData8Mimport::~CDigitData8Mimport(void)
{

}

int CDigitData8Mimport::coordinateMEG2xj_float(float& x, float& y, float& z)
{
	double nx = x;
	double ny = y;
	double nz = z;
	//
	//x->z, y->x, z->y;
	x = ny;
	y = nz;
	z = nx;
	return true;
}

int CDigitData8Mimport::import4DMSIHeadshapeFile(CString& sPath)
{
	
	//init CFile;
	CString PathName = sPath;
	CFile myFile;
	CFileException fileException;
	
	if ( !myFile.Open( PathName, CFile::modeRead, &fileException )){
		CString s;
		s.Format(_T("Can't open file %s, error = %u\n"),PathName, fileException.m_cause );
		::AfxMessageBox(s);
		return false;
	}
	//init CArchive;
	CArchive ar( &myFile, CArchive::load);
	CString sd, tmp;
	float x,y,z;
	this->m_nShapePt= 0;
	bool bOk = true;
	while(bOk){
		if(!readANSI(ar,sd)) break;
		if(sd.IsEmpty()) continue;
		if(!sd.CompareNoCase(_T(" "))) continue;
		//patient name;
		tmp = _T("Patient:");
		if(-1 != sd.Find(tmp)){
			int n = tmp.GetLength();
			sd.Delete(0,n);
			this->m_sNotes = sd;
			continue;
		}
		tmp = _T("Scan:");
		if(-1 != sd.Find(tmp)){
			int n = tmp.GetLength();
			sd.Delete(0,n);
			this->m_sOperator = sd;bOk=true;
			continue;
		}
		tmp = _T("Session");
		if(-1 != sd.Find(tmp)){
			int n = tmp.GetLength();
			sd.Delete(0,n);
			this->m_sDate = sd;bOk=true;
			continue;
		}
		if(!sd.CompareNoCase(_T("Index Points:"))){
			this->m_nFiducialPt = 0;
			for(int i=0; i < 5; i++){
				if(!readANSI(ar,sd)) break;
				int n = ::swscanf(sd,_T("%f %f %f"),&x,&y,&z);
				if(n == 3){
					this->coordinateMEG2xj_float(x,y,z);
					this->m_fiducialPts[m_nFiducialPt].m_ptA.m_fLX = x*1000;
					this->m_fiducialPts[m_nFiducialPt].m_ptA.m_fLY = y*1000;
					this->m_fiducialPts[m_nFiducialPt].m_ptA.m_fLZ = z*1000;					
					this->m_fiducialPts[m_nFiducialPt].m_ptARaw	=	this->m_fiducialPts[m_nFiducialPt].m_ptA;
					this->m_nFiducialPt++;
				}
			}
			bOk=true;
			continue;
		}

		if(!sd.CompareNoCase(_T("Digitization Points:"))){
			if(this->m_nShapePt > 0){
				if(IDYES == ::AfxMessageBox(_T("would like to delete the old shape points?"), MB_YESNO)){
					this->m_nShapePt = 0;
				}
			}
			do{
				if(!readANSI(ar,sd)) break;
				int n = ::swscanf(sd,_T("%f %f %f"),&x,&y,&z);
				if(n == 3){
					this->coordinateMEG2xj_float(x,y,z);
					this->m_shapePts[m_nShapePt].m_ptA.m_fLX = x*1000;
					this->m_shapePts[m_nShapePt].m_ptA.m_fLY = y*1000;
					this->m_shapePts[m_nShapePt].m_ptA.m_fLZ = z*1000;
					this->m_shapePts[m_nShapePt].m_ptARaw = this->m_shapePts[m_nShapePt].m_ptA;
					this->m_nShapePt++;
				}
			}while(this->m_nTrackShape < MAX_SHAPE_PTS);
			bOk =  false;//stop
			break;
		}
	};
	//always clean;
	ar.Close();
	myFile.Close();
	this->set4DHeadshapTransform();
	/*
	//check range;
	this->updateAllDigitDataMaxRange();
	TRACE(_T("Readed in data sets:%d \n"), m_nShapePt);
	//TRACE(_T("Head shape range:%f %f %f \n"), m_fiducialParms.ranX,m_fiducialParms.ranY,m_fiducialParms.ranZ);
	//check if we need to change unit from cm to mm;
	float max = m_fiducialParms.ranX;
	if(max < this->m_fiducialParms.ranY) max = this->m_fiducialParms.ranY;
	if(max < this->m_fiducialParms.ranZ) max = this->m_fiducialParms.ranZ;

	if(max < 100){
		if(IDYES == ::AfxMessageBox(_T("It seems the digital data need to change to mm unit!"),MB_YESNO)){
			this->setAlignRatio(10);
		}
	}

	//this->m_nDigitStage = DIGIT_STAGE_REST;

	//support
	if(IDYES == ::AfxMessageBox(_T("Would you like to autofit 3D points by assuming first 3D points were left ear, right ear and nasion?"),MB_YESNO)){
		this->checkInportData();
	}
	*/
	return true;
}