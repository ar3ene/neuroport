// DigitData9File.cpp: implementation of the CDigitData9File class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DigitData9File.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CDigitData9File::CDigitData9File()
{

}

CDigitData9File::~CDigitData9File()
{

}
int CDigitData9File::exportHsBchFile()
{
	/*
	TCHAR pFilex[] ="All Files(*.*)|*.*|head shape Files(*.bch)|*.hs||");
	CFileDialog fd(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, pFilex );
	
	if( fd.DoModal() == IDOK ){
		//init CFile;
		CString PathName = fd.GetPathName();
		CFile myFile;
		CFileException fileException;

		if ( !myFile.Open( PathName, CFile::modeCreate | CFile::modeWrite, &fileException ))
		{
			TRACE( "Can't open file %s, error = %u\n"),PathName, fileException.m_cause );
		}
		
		//init CArchive;
		CArchive ar( &myFile, CArchive::store);
		CString temp;
		for(int i=0; i<this->m_MExyz.nXyzF; i++){
			temp.Format(_T("%6f %6f %6f \n",this->m_MExyz.aXyzF[i].m_fLX,m_MExyz.aXyzF[i].m_fLY,m_MExyz.aXyzF[i].m_fLZ);
			ar.WriteString(temp);
		}
	}
	*/
	return true;
}

int CDigitData9File::exportPhLogFile()
{
	/*
	TCHAR pFilex[] ="All Files(*.*)|*.*|Polhemus log Files(*.log)|*.log||");
	CFileDialog fd(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, pFilex );
	
	if( fd.DoModal() == IDOK ){
		//init CFile;
		CString PathName = fd.GetPathName();
		CFile myFile;
		CFileException fileException;

		if ( !myFile.Open( PathName, CFile::modeCreate | CFile::modeWrite, &fileException ))
		{
			TRACE( "Can't open file %s, error = %u\n"),PathName, fileException.m_cause );
		}
		
		//init CArchive;
		CArchive ar( &myFile, CArchive::store);
		CString temp;
		for(int i=0; i< this->m_nPhRxxStrSet; i++){
			temp.Format(_T("%s\n"), this->m_aPhRxxStrSet[i].m_strStylus);//just for add \n ?
			ar.WriteString(temp);
			temp.Format(_T("%s\n"), this->m_aPhRxxStrSet[i].m_strFixed);//just for add \n ?
			ar.WriteString(temp);
		}
		
	}*/
		return true;

}

int CDigitData9File::importMeHsFile()
{
	/*
	TCHAR pFilex[] ="All Files(*.*)|*.*|MEG&EEG head shap file(*.hs)|*.hs||");
	CFileDialog fd(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, pFilex );
	
	if( fd.DoModal() == IDOK ){
		this->initDataMember();
		//init CFile;
		CString PathName = fd.GetPathName();
		CFile myFile;
		CFileException fileException;

		if ( !myFile.Open( PathName, CFile::modeReadWrite, &fileException ))
		{
			TRACE( "Can't open file %s, error = %u\n"),PathName, fileException.m_cause );
		}
		
		//init CArchive;
		CArchive ar( &myFile, CArchive::load);
		
		//scan headshap file into MEG and EEG float data set;
		this->m_nPhRxxStrRaw = 0;//this make the size small than size;
		BOOL rr = FALSE;

		do{
			
			rr = readANSI(ar,this->m_aPhRxxStrRaw[m_nPhRxxStrRaw]);
			if(rr) m_nPhRxxStrRaw++;
			else {
				TRACE(_T("read string err\n");
				break;
			}

		}while(rr);

		TRACE(_T("Readed in data sets:%d \n"), m_nPhRxxStrRaw);

		//scan MExyzString2Mexyz;
		this->m_MExyz.nXyzF = 0;
		float x,y,z;
		for(int i=0; i<= m_nPhRxxStrRaw; i++){
			int sr = ::swscanf(m_aPhRxxStrRaw[i], "%f %f %f"), &x, &y, &z);
			if(3 == sr){
				m_MExyz.aXyzF[i].m_fLX = x;
				m_MExyz.aXyzF[i].m_fLY = y;
				m_MExyz.aXyzF[i].m_fLZ = z;
				m_MExyz.nXyzF++;
			}else{
				TRACE(_T("swscanf err\n");
			}
		}

		//Convert from brain center pt to Rectangle pt for draw;
//		this->convertBcMExyz2RcF();
		TRACE(_T("importMeHsFile:%d \n"), m_MExyz.nXyzF);
	}
	*/
		return true;

}



int CDigitData9File::serializePhStrSet(CArchive &ar)
{
	CString sMW = _T("DIGDATAXJ");
	//DWORD version = 20010709;
	//DWORD version = 20060606;
	//DWORD version = 20060606;
	//DWORD version = 20060626;
	DWORD version = 20070426;
	if (ar.IsStoring()){
		ar << sMW;
		ar << version;
		this->serializePhStrSet20070426(ar);ar.Flush();
		//this->serializePhStrSet20060626(ar);ar.Flush();
		//this->serializePhStrSet20060606(ar);ar.Flush();
		//this->serializePhStrSet20010709(ar);
	}else{
		ar >> sMW;
		if(0 != sMW.Compare(_T("DIGDATAXJ"))){
			::AfxMessageBox(_T("CDigitData9File:Wrong file format!"));
			return false;
		}
		ar >> version;
		switch(version){
			case 20070426:
				this->serializePhStrSet20070426(ar);
				break;
			case 20060626:
				this->serializePhStrSet20060626(ar);
				break;
			case 20060606:
				this->serializePhStrSet20060606(ar);
				break;
			case 20010709:
				this->serializePhStrSet20010709(ar);
				break;
			default:
				this->serializePhStrSet20010101(ar,version);
		}
	}
	return true;
}

int CDigitData9File::importPolhemusTerminalLogFile()
{
	TCHAR pFilex[] = _T("All Files(*.*)|*.*|Polhemus log file(*.log)|*.log||");
	CFileDialog fd(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, pFilex );
	
	if(fd.DoModal() != IDOK ) return false;
	
//	this->initDataMember();
	//init CFile;
	CString PathName = fd.GetPathName();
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

	this->m_nShapePt= 0;
	CString sR1, sR2;
	int n1, n2, p=0;
	CPhRxxFloatSet rxxSetF;
	CLxyzRxyz sty_fix;
	do{
		if(!readANSI(ar,sR1)){//read
			break;
		}else if(0 != sR1.Find(_T("01"))){ //not first set 01;
			continue;
		}
		if(!readANSI(ar,sR2)){
			break;
		}else if(0 != sR2.Find(_T("02"))){//not first set 01;
			continue;
		}
		if((-1 != sR1.Find(_T("E"))) && (-1 !=  sR2.Find(_T("E"))) &&
			(-1 !=  sR1.Find(_T("F"))) && (-1 !=  sR2.Find(_T("F"))) &&
			(-1 !=  sR1.Find(_T("D"))) && (-1 !=  sR2.Find(_T("D")))){//find error, experience;
			continue;
		}
			
		n1 = swscanf(sR1, _T("%d %f %f %f %f %f %f"),//scan data 1;
			&rxxSetF.m_Rstylus.m_nRxID,
			&rxxSetF.m_Rstylus.m_fLX, 
			&rxxSetF.m_Rstylus.m_fLY,
			&rxxSetF.m_Rstylus.m_fLZ,
			&rxxSetF.m_Rstylus.m_fA,
			&rxxSetF.m_Rstylus.m_fE,
			&rxxSetF.m_Rstylus.m_fR);//stylus receiver;			
		//scan fixed raw data;
		n2 = swscanf(sR2, _T("%d %f %f %f %f %f %f"),//scan data 2;
			&rxxSetF.m_Rfixed.m_nRxID,
			&rxxSetF.m_Rfixed.m_fLX, 
			&rxxSetF.m_Rfixed.m_fLY,
			&rxxSetF.m_Rfixed.m_fLZ,
			&rxxSetF.m_Rfixed.m_fA,
			&rxxSetF.m_Rfixed.m_fE,
			&rxxSetF.m_Rfixed.m_fR);//fixed receiver;
		
		if((7 == n1) && (1 == rxxSetF.m_Rstylus.m_nRxID) &&
			(7 == n2) && (2 == rxxSetF.m_Rfixed.m_nRxID)){ 
			if(p < MAX_SHAPE_PTS){//substract two;
				m_shapePts[p].m_ptA.m_fLX = rxxSetF.m_Rstylus.m_fLX - rxxSetF.m_Rfixed.m_fLX;
				m_shapePts[p].m_ptA.m_fLY = rxxSetF.m_Rstylus.m_fLY - rxxSetF.m_Rfixed.m_fLY;
				m_shapePts[p].m_ptA.m_fLZ = rxxSetF.m_Rstylus.m_fLZ - rxxSetF.m_Rfixed.m_fLZ;
				p++;
			}else{
				::AfxMessageBox(_T("This system can't hold any more points"));
				ar.Abort();
				break;
			}
		}
	}while(true);
	//always clean;
	ar.Close();
	myFile.Close();
	
	//check data size;
	if(p <= 6){
		::AfxMessageBox(_T("Not enough for defining fiducial points"));
		return false;
	}else{//check fiducial points;
		this->m_nShapePt = p;
	}
	//first 3 as fiducial;
	for(int i=0; i < 3; i++){
		this->m_fiducialPts[i].m_ptA.m_fLX = this->m_shapePts[i].m_ptA.m_fLX;
		this->m_fiducialPts[i].m_ptA.m_fLY = this->m_shapePts[i].m_ptA.m_fLY;
		this->m_fiducialPts[i].m_ptA.m_fLZ = this->m_shapePts[i].m_ptA.m_fLZ;
	}
	this->m_nFiducialPt = 3;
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

	return true;
	
}


int CDigitData9File::serializePhStrSet20010101(CArchive &ar, const int nFP)
{
	if (ar.IsStoring()){
		ar << this->m_nFiducialPt;
		for(int i=0; i <= this->m_nFiducialPt; i++){
			ar << this->m_fiducialPts[i].m_ptA.m_fLX;
			ar << this->m_fiducialPts[i].m_ptA.m_fLY;
			ar << this->m_fiducialPts[i].m_ptA.m_fLZ;
		}

		ar << this->m_nShapePt;
		for(int i=0; i < this->m_nShapePt; i++){
			ar << this->m_shapePts[i].m_ptA.m_fLX;
			ar << this->m_shapePts[i].m_ptA.m_fLY;
			ar << this->m_shapePts[i].m_ptA.m_fLZ;
		}

		ar << this->m_nSensorPt;
		for(int i=0; i < this->m_nSensorPt; i++){
			ar << this->m_sensorPts[i].m_ptA.m_fLX;//this->m_sensorPts[i].m_ptA.m_fLX;
			ar << this->m_sensorPts[i].m_ptA.m_fLY;
			ar << this->m_sensorPts[i].m_ptA.m_fLZ;
		}
	}else{
		//ar >> this->m_nFiducialPt;//read by parent methods;
		this->m_nFiducialPt = nFP;
		for(int i=0; i <= this->m_nFiducialPt; i++){
			ar >> this->m_fiducialPts[i].m_ptA.m_fLX;
			ar >> this->m_fiducialPts[i].m_ptA.m_fLY;
			ar >> this->m_fiducialPts[i].m_ptA.m_fLZ;
		}

		ar >> this->m_nShapePt;
		for(int i=0; i < this->m_nShapePt; i++){
			ar >> this->m_shapePts[i].m_ptA.m_fLX;
			ar >> this->m_shapePts[i].m_ptA.m_fLY;
			ar >> this->m_shapePts[i].m_ptA.m_fLZ;
		}

		ar >> this->m_nSensorPt;
		for(int i=0; i < this->m_nSensorPt; i++){
			ar >> this->m_sensorPts[i].m_ptA.m_fLX;
			ar >> this->m_sensorPts[i].m_ptA.m_fLY;
			ar >> this->m_sensorPts[i].m_ptA.m_fLZ;
		}
		this->updateAllDigitDataMaxRange();//must call this
	}
		return true;

}

int CDigitData9File::serializePhStrSet20010709(CArchive &ar)
{
	if (ar.IsStoring()){
		ar << this->m_nFiducialPt;
		for(int i=0; i <= this->m_nFiducialPt; i++){
			ar << this->m_fiducialPts[i].m_ptA.m_fLX;
			ar << this->m_fiducialPts[i].m_ptA.m_fLY;
			ar << this->m_fiducialPts[i].m_ptA.m_fLZ;
		}

		ar << this->m_nShapePt;
		for(int i=0; i < this->m_nShapePt; i++){
			ar << this->m_shapePts[i].m_ptA.m_fLX;
			ar << this->m_shapePts[i].m_ptA.m_fLY;
			ar << this->m_shapePts[i].m_ptA.m_fLZ;
		}

		ar << this->m_nSensorPt;
		for(int i=0; i < this->m_nSensorPt; i++){
			ar << this->m_sensorPts[i].m_ptA.m_fLX;
			ar << this->m_sensorPts[i].m_ptA.m_fLY;
			ar << this->m_sensorPts[i].m_ptA.m_fLZ;
		}

		//
		ar << this->m_nDisplayMode;
		ar << this->m_bShowAllDigitizedData;
		ar << this->m_dAlignRatio;
		ar << this->m_alignCenter.m_fLX;
		ar << this->m_alignCenter.m_fLY;
		ar << this->m_alignCenter.m_fLZ;
		//this->m_glMaterialxjFace.Serialize(ar);
	}else{
		ar >> this->m_nFiducialPt;
		for(int i=0; i <= this->m_nFiducialPt; i++){
			ar >> this->m_fiducialPts[i].m_ptA.m_fLX;
			ar >> this->m_fiducialPts[i].m_ptA.m_fLY;
			ar >> this->m_fiducialPts[i].m_ptA.m_fLZ;
		}

		ar >> this->m_nShapePt;
		for(int i=0; i < this->m_nShapePt; i++){
			ar >> this->m_shapePts[i].m_ptA.m_fLX;
			ar >> this->m_shapePts[i].m_ptA.m_fLY;
			ar >> this->m_shapePts[i].m_ptA.m_fLZ;
		}

		ar >> this->m_nSensorPt;
		for(int i=0; i < this->m_nSensorPt; i++){
			ar >> this->m_sensorPts[i].m_ptA.m_fLX;
			ar >> this->m_sensorPts[i].m_ptA.m_fLY;
			ar >> this->m_sensorPts[i].m_ptA.m_fLZ;
		}

		//more new ;
		ar >> this->m_nDisplayMode;
		ar >> this->m_bShowAllDigitizedData;
		ar >> this->m_dAlignRatio;
		ar >> this->m_alignCenter.m_fLX;
		ar >> this->m_alignCenter.m_fLY;
		ar >> this->m_alignCenter.m_fLZ;
		//this->m_glMaterialxjFace.Serialize(ar);

		this->updateAllDigitDataMaxRange();//must call this
	}
		return true;

}

int CDigitData9File::checkInportData()
{
	
	//reset head center;
	this->autoFitData4Rnd();//m_cfAutoFitData4Rnd();//autoFitDigitalDataIn3DScence(NULL, FALSE);
	//left, right, nasion, inion, top,bottom;

	//Find X, swap x with y or z if necessary;
	//Clues, distance between left ear and right ear is largest in x direction;
	double nx = abs(this->m_fiducialPts[1].m_ptA.m_fLX - this->m_fiducialPts[0].m_ptA.m_fLX);
	double ny = abs(this->m_fiducialPts[1].m_ptA.m_fLY - this->m_fiducialPts[0].m_ptA.m_fLY);
	double nz = abs(this->m_fiducialPts[1].m_ptA.m_fLZ - this->m_fiducialPts[0].m_ptA.m_fLZ);

	if(ny > nz){
		if(ny > nx){//y is probably x;
			flipX2Yall();
			this->autoFitData4Rnd();//autoFitDigitalDataIn3DScence(NULL, FALSE);
		}
	}else if(nz > ny){
		if(nz > nx){//z is probably x;
			flipX2Yall();
			this->autoFitData4Rnd();//autoFitDigitalDataIn3DScence(NULL, FALSE);
		}
	}

	//check the direction;left should be larger than right
	//according to OpenGL, x from right to left;
	if(this->m_fiducialPts[1].m_ptA.m_fLX <this->m_fiducialPts[0].m_ptA.m_fLX){
		this->reverseXall();
		this->autoFitData4Rnd();//this->autoFitDigitalDataIn3DScence(NULL, FALSE);
	}

	//Find Z, 
	//Clue, nasion should be pointer to frontal; so distance between middle
	//point of left and right ears and nasion should be largest at Z;
	double mx = (this->m_fiducialPts[1].m_ptA.m_fLX + this->m_fiducialPts[0].m_ptA.m_fLX)/2;
	double my = (this->m_fiducialPts[1].m_ptA.m_fLY + this->m_fiducialPts[0].m_ptA.m_fLY)/2;
	double mz = (this->m_fiducialPts[1].m_ptA.m_fLZ + this->m_fiducialPts[0].m_ptA.m_fLZ)/2;
	
	//assuming X already find;
	double dy = abs(my - this->m_fiducialPts[2].m_ptA.m_fLY);
	double dz = abs(mz - this->m_fiducialPts[2].m_ptA.m_fLZ);
	if(dy > dz){//swap y and z;
		this->flipY2Zall();
		this->autoFitData4Rnd();//autoFitDigitalDataIn3DScence(NULL, FALSE);
	}

	//check the direction, nation should be pointing to front;
	if(this->m_fiducialPts[2].m_ptA.m_fLZ < 0){
		this->reverseZall();
		this->autoFitData4Rnd();//autoFitDigitalDataIn3DScence(NULL, FALSE);
	}


	return this->updateLinkWnd();

}

int CDigitData9File::addDHSxj()
{
	
	TCHAR pFilex[] = _T("Digital file(*.dhs)|*.dhs|All Files(*.*)|*.*||");
	CFileDialog fd(TRUE, NULL, NULL, OFN_FILEMUSTEXIST, pFilex );
	
	if( fd.DoModal() == IDOK ){
		//this->initDataMember();
		//init CFile;
		CString PathName = fd.GetPathName();
		CFile myFile;
		CFileException fileException;

		if ( !myFile.Open( PathName, CFile::modeReadWrite, &fileException )){
			TRACE(_T("Can't open file %s, error = %u\n"),PathName, fileException.m_cause );
			return false;
		}
		
		//init CArchive;
		CArchive ar( &myFile, CArchive::load);

		this->serializePhStrSet(ar);

		ar.Close();
		myFile.Close();
	}
}

int CDigitData9File::saveAsDHSxj()
{
	TCHAR pFilex[] = _T("Digital file(*.dhs)|*.dhs|All Files(*.*)|*.*||");
	CFileDialog fd(FALSE, NULL, NULL, OFN_OVERWRITEPROMPT, pFilex );
	
	if( fd.DoModal() == IDOK ){
		//init CFile;
		CString PathName = fd.GetPathName();
		CString tmp = PathName;
		tmp.MakeLower();
		if(-1 == tmp.Find(_T(".dhs"))){
			PathName += _T(".dhs");//add extension;
		}

		CFile myFile;
		CFileException fileException;

		if (!myFile.Open( PathName, CFile::modeCreate | CFile::modeWrite, &fileException )){
			TRACE(_T("Can't open file %s, error = %u\n"),PathName, fileException.m_cause );
			return false;
		}
		
		//init CArchive;
		CArchive ar( &myFile, CArchive::store);
		this->serializePhStrSet(ar);

		ar.Flush();
		ar.Close();
		myFile.Close();
	}
}

int CDigitData9File::_00serializeTransformParm(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << m_bDigitFirstFiducial;
		ar << m_bReverseX;
		ar << m_bReverseY;
		ar << m_bReverseZ;
		ar << m_bX2Y;
		ar << m_bX2Z;
		ar << m_bY2Z;
		ar << m_bAlignCenterRaw;
		ar << m_bAlignCenterResults;
		ar << m_bRotateResults;
		ar << m_dAlignRatio;
	}else{
		ar >> m_bDigitFirstFiducial;
		ar >> m_bReverseX;
		ar >> m_bReverseY;
		ar >> m_bReverseZ;
		ar >> m_bX2Y;
		ar >> m_bX2Z;
		ar >> m_bY2Z;
		ar >> m_bAlignCenterRaw;
		ar >> m_bAlignCenterResults;
		ar >> m_bRotateResults;
		ar >> m_dAlignRatio;
	}
	m_rotateURdn.serialize(ar);
	m_alignCenterRaw.serialize(ar);
	m_alignCenter.serialize(ar);
	m_allDigitDataParm.serialize(ar);
	return true;
}
int CDigitData9File::_01serializeFiducialPts(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_nFiducialPt;
		int ta = this->m_saFiducialInput.GetSize();
		ar << ta;
		for(int i=0; i < ta; i++){
			ar << this->m_saFiducialInput.GetAt(i);
		}
	}else{
		ar >> this->m_nFiducialPt;
		int ta=0;
		ar >> ta;
		for(int i=0; i < ta; i++){
			CString s;
			ar >> s;
			this->m_saFiducialInput.Add(s);
		}
	}
	for(int i=0; i < m_nFiducialPt; i++){
		this->m_fiducialPts[i].serialize(ar);
	}
	this->m_fiducialParms.serialize(ar);

	return true;
}


int CDigitData9File::_02serializeSensorPts(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_nSensorPt;
	}else{
		ar >> this->m_nSensorPt;
	}
	for(int i=0; i < m_nSensorPt; i++){
		this->m_sensorPts[i].serialize(ar);
	}
	this->m_sensorParms.serialize(ar);
	return true;
}
int CDigitData9File::_03serializeShapePts(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_nShapePt;
	}else{
		ar >> this->m_nShapePt;
	}
	for(int i=0; i < m_nShapePt; i++){
		this->m_shapePts[i].serialize(ar);
	}
	this->m_shapeParms.serialize(ar);
	return true;
}

int CDigitData9File::_04serializeTrackPts(CArchive& ar)
{
	if (ar.IsStoring()){
		ar << this->m_nTrackPtFull;
		ar << this->m_nTrackPoints;
	}else{
		ar >> this->m_nTrackPtFull;
		ar >> this->m_nTrackPoints;
	}
	for(int i=0; i < MAX_TRACK_PTS00; i++){
		this->m_trackPts[i].serialize(ar);
	}
	this->m_trackPts[m_nTrackPoints].m_ptA.serialize(ar);
	return true;
}

int CDigitData9File::serializePhStrSet20060606(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << this->m_nDisplayMode;
		ar << this->m_bShowAllDigitizedData;
		ar << this->m_bInputFiducialOk;
		ar << this->m_nDisplayMode;
		ar << this->m_dTrackSize;
		ar << this->m_dTrackLineSize;
		ar << this->m_dFiducialSize;
		ar << this->m_dSensorSize;
		ar << this->m_dShapeSize;
		ar << this->m_nTrackShape;
		ar << this->m_nDigitStage;
	}else{
		ar >> this->m_nDisplayMode;
		ar >> this->m_bShowAllDigitizedData;
		ar >> this->m_bInputFiducialOk;
		ar >> this->m_nDisplayMode;
		ar >> this->m_dTrackSize;
		ar >> this->m_dTrackLineSize;
		ar >> this->m_dFiducialSize;
		ar >> this->m_dSensorSize;
		ar >> this->m_dShapeSize;
		ar >> this->m_nTrackShape;
		ar >> this->m_nDigitStage;
	}
	this->_00serializeTransformParm(ar);
	this->_01serializeFiducialPts(ar);
	this->_02serializeSensorPts(ar);
	this->_03serializeShapePts(ar);
	this->_04serializeTrackPts(ar);
	return true;
}


int CDigitData9File::_06serializeDisplay3D(CArchive& ar)
{
	if(ar.IsStoring()){
		ar << m_bShowAllDigitizedData;
		ar << m_nDisplayMode;
		ar << m_nTrackShape;
		ar << m_dTrackArrowLength;
		ar << m_dTrackArrowSize;
		ar << m_dTrackSize;
		ar << m_dTrackLineSize;
		ar << m_dFiducialSize;
		ar << m_dSensorSize;
		ar << m_dShapeSize;
	}else{
		ar >> m_bShowAllDigitizedData;
		ar >> m_nDisplayMode;
		ar >> m_nTrackShape;
		ar >> m_dTrackArrowLength;
		ar >> m_dTrackArrowSize;
		ar >> m_dTrackSize;
		ar >> m_dTrackLineSize;
		ar >> m_dFiducialSize;
		ar >> m_dSensorSize;
		ar >> m_dShapeSize;
	}
	//this->m_glPointxj.serialize(ar);
	//this->m_glMaterialxjFace.Serialize(ar);
	return true;
}

int CDigitData9File::serializePhStrSet20060626(CArchive& ar)
{
	this->_00serializeTransformParm(ar);
	this->_01serializeFiducialPts(ar);
	this->_02serializeSensorPts(ar);
	this->_03serializeShapePts(ar);
	this->_04serializeTrackPts(ar);
	this->_06serializeDisplay3D(ar);
	if(ar.IsStoring()){
		ar << m_nDigitStage;
		ar << m_bInputFiducialOk;
		ar << m_nListID;
		ar << m_bSelected;
		ar << m_bReadingData;
		ar << m_uDigitTrackType;
		ar << m_sDate;
		ar << m_sOperator;
		ar << m_sNotes;
	}else{
		ar >> m_nDigitStage;
		ar >> m_bInputFiducialOk;
		ar >> m_nListID;
		ar >> m_bSelected;
		ar >> m_bReadingData;
		ar >> m_uDigitTrackType;
		ar >> m_sDate;
		ar >> m_sOperator;
		ar >> m_sNotes;
	}
	return true;
}

int CDigitData9File::serializePhStrSet20070426(CArchive& ar)
{
	this->_00serializeTransformParm(ar);
	this->_01serializeFiducialPts(ar);
	this->_02serializeSensorPts(ar);
	this->_03serializeShapePts(ar);
	this->_04serializeTrackPts(ar);
	this->_06serializeDisplay3D(ar);
	//this->m_glMaterialxjFaceTracker.Serialize(ar);//new
	if(ar.IsStoring()){
		ar << m_nDigitStage;
		ar << m_bInputFiducialOk;
		ar << m_nListID;
		ar << m_bSelected;
		ar << m_bReadingData;
		ar << m_uDigitTrackType;
		ar << m_sDate;
		ar << m_sOperator;
		ar << m_sNotes;
		ar << m_nProbeOption;//new
	}else{
		ar >> m_nDigitStage;
		ar >> m_bInputFiducialOk;
		ar >> m_nListID;
		ar >> m_bSelected;
		ar >> m_bReadingData;
		ar >> m_uDigitTrackType;
		ar >> m_sDate;
		ar >> m_sOperator;
		ar >> m_sNotes;
		ar >> m_nProbeOption;
	}
	return true;
}
