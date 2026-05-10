#include "stdafx.h"
#include "AcqDraw09File.h"


CAcqDraw09File::CAcqDraw09File()
{
}


CAcqDraw09File::~CAcqDraw09File()
{
}

int CAcqDraw09File::serializexj(CArchive& ar)
{

	DWORD version = 20170619;
	CString magcod = _T("MEGSHOWDRAW");
	if (ar.IsStoring()) {
		ar << magcod;
		ar << version;
		this->serialize20170619(ar); ar.Flush();

		//this->serialize20130330(ar);	ar.Flush();
		//this->serialize20091007(ar);	ar.Flush();

	} else {
		//read the flag and decide where to go;
		CString code;
		ar >> code;
		if (0 != code.Compare(magcod)) {
			::AfxMessageBox(_T("MEG draw file is corrupted!"));
			return false;
		}
		ar >> version;
		switch (version) {
			case 20170619:
				return serialize20170619(ar);
				break;

			default:
				::AfxMessageBox(_T("Wrong draw wave file format!!?"));
				return false;
		}
	}

	return true;
}

int CAcqDraw09File::_01BaseSerialPen(CArchive& ar, CPen& pen)
{

	if (ar.IsStoring()) {
		LOGPEN lp;
		pen.GetLogPen(&lp);
		ar << lp.lopnColor;
		ar << lp.lopnStyle;
		ar << lp.lopnWidth;

	} else {

		LOGPEN lp;
		ar >> lp.lopnColor;
		ar >> lp.lopnStyle;
		ar >> lp.lopnWidth;

		pen.DeleteObject();
		pen.CreatePenIndirect(&lp);

	}


	return true;
}

int CAcqDraw09File::_02serializeFont(CArchive& ar, CFont& f)
{

	BOOL bHasData = true;
	if (ar.IsStoring()) {
		LOGFONT lf;
		if (f.GetLogFont(&lf)) {
			bHasData = true;
			ar << bHasData;
			ar << lf.lfHeight;
			ar << lf.lfWidth;
			ar << lf.lfEscapement;
			ar << lf.lfOrientation;
			ar << lf.lfWeight;
			ar << lf.lfItalic;
			ar << lf.lfUnderline;
			ar << lf.lfStrikeOut;
			ar << lf.lfCharSet;
			ar << lf.lfOutPrecision;
			ar << lf.lfClipPrecision;
			ar << lf.lfQuality;
			ar << lf.lfPitchAndFamily;
			for (int i = 0; i < LF_FACESIZE; i++) {
				ar << lf.lfFaceName[i];
			}
		} else {
			bHasData = false;
			ar << bHasData;
		}
	} else {
		ar >> bHasData;
		if (bHasData) {
			LOGFONT lf;
			ar >> lf.lfHeight;
			ar >> lf.lfWidth;
			ar >> lf.lfEscapement;
			ar >> lf.lfOrientation;
			ar >> lf.lfWeight;
			ar >> lf.lfItalic;
			ar >> lf.lfUnderline;
			ar >> lf.lfStrikeOut;
			ar >> lf.lfCharSet;
			ar >> lf.lfOutPrecision;
			ar >> lf.lfClipPrecision;
			ar >> lf.lfQuality;
			ar >> lf.lfPitchAndFamily;
			for (int i = 0; i < LF_FACESIZE; i++) {
				ar >> lf.lfFaceName[i];
			}
			f.DeleteObject();
			f.CreateFontIndirect(&lf);
		}
	}
	return bHasData;
}

int CAcqDraw09File::serialize20170619(CArchive& ar)
{
	//BOOL bHasData = false;
	if (ar.IsStoring()) {
		ar << m_bAutoFitView;
		ar << m_uDisplayMode;
		ar << m_uDisplayModeSpctm;

		//drawing pen and colors;
		_01BaseSerialPen(ar, m_penWvFmSlct);  //high light channel;	    (red)
		_01BaseSerialPen(ar, m_penWvFmGood);  //non-highlight channel;	(black);
		_01BaseSerialPen(ar, m_penWvFmBad);    //non-highlight channel;	(violetred)
		_01BaseSerialPen(ar, m_penBsln);       //base line;
		_01BaseSerialPen(ar, m_penGridLineSmall);
		_01BaseSerialPen(ar, m_penGridLineLarge);
		_01BaseSerialPen(ar, m_penSelectLine);
		_01BaseSerialPen(ar, m_penXYbar);
		ar << m_cBackGround;

		ar << m_cTextBk;
		ar << m_cText;
		_02serializeFont(ar, m_fontTxt);

		//the show channel can be physical channel or virtual channel;
		ar << m_nTotalShowChnl;
		ar << m_nCrntShowChnl;

		ar << m_rShowRect;		  //equal to the viewer rect;
		ar << m_rDrawRect;        //equal to the view rect - (offset + end);
		ar << m_bFirstOverlapView;

		//backgroud;
		ar << m_bDrawTimeDmnScaleBarX;
		ar << m_bDrawTimeDmnScaleBarY;
		ar << m_nGridLineSmall;
		ar << m_nGridLineLarge;

		ar << m_bDrawBaseLine;
		ar << m_bShowColumnChnlName;
		ar << m_bShowColumnValue;
		ar << m_bShowTrialInfo;

		ar << m_bShowMarkLine;

		ar << m_nDrwBgnSmpXTime;//64 bits integer;
		ar << m_nDrwEndSmpXTime;//
		ar << m_nSelectB;
		ar << m_nSelectE;
		ar << m_nEndOffX;
		ar << m_nEndOffY;

		ar << m_nColumnOffSetX;
		ar << m_nColumnOffSetY;
		ar << m_nBaseLineY;

		ar << m_fTimeScaleX;
		ar << m_szColumnChnlName;
		ar << m_rOverlayTimeBarX;

		//show columns;
		ar << m_nDrawColumnNo;
		ar << m_nDrawColumnOffY;
		ar << m_nColumnBlockC;
		ar << m_nColumnBlockW;
		ar << m_nColumnBlockH;
		ar << m_szColumnValue.cx;

		//overlay sub-type;
		ar << m_nOverlayType;

		//channel group;
		ar << m_nChnlGroup;

		// "L" style scale note;
		_01BaseSerialPen(ar, m_penScaleNote);
		ar << m_bShowScaleNote;
		ar << m_nScalNoteX;
		ar << m_nScaleNoteY;

		ar << m_bShowSelectTimeWndPeaks;

	} else {
		ar >> m_bAutoFitView;
		ar >> m_uDisplayMode;
		ar >> m_uDisplayModeSpctm;

		//drawing pen and colors;
		_01BaseSerialPen(ar, m_penWvFmSlct);  //high light channel;	    (red)
		_01BaseSerialPen(ar, m_penWvFmGood);  //non-highlight channel;	(black);
		_01BaseSerialPen(ar, m_penWvFmBad);    //non-highlight channel;	(violetred)
		_01BaseSerialPen(ar, m_penBsln);       //base line;
		_01BaseSerialPen(ar, m_penGridLineSmall);
		_01BaseSerialPen(ar, m_penGridLineLarge);
		_01BaseSerialPen(ar, m_penSelectLine);
		_01BaseSerialPen(ar, m_penXYbar);
		ar >> m_cBackGround;

		ar >> m_cTextBk;
		ar >> m_cText;
		_02serializeFont(ar, m_fontTxt);

		//the show channel can be physical channel or virtual channel;
		ar >> m_nTotalShowChnl;
		ar >> m_nCrntShowChnl;

		ar >> m_rShowRect;		  //equal to the viewer rect;
		ar >> m_rDrawRect;        //equal to the view rect - (offset + end);
		ar >> m_bFirstOverlapView;

		//backgroud;
		ar >> m_bDrawTimeDmnScaleBarX;
		ar >> m_bDrawTimeDmnScaleBarY;
		ar >> m_nGridLineSmall;
		ar >> m_nGridLineLarge;

		ar >> m_bDrawBaseLine;
		ar >> m_bShowColumnChnlName;
		ar >> m_bShowColumnValue;
		ar >> m_bShowTrialInfo;

		ar >> m_bShowMarkLine;

		ar >> m_nDrwBgnSmpXTime;//64 bits integer;
		ar >> m_nDrwEndSmpXTime;//
		ar >> m_nSelectB;
		ar >> m_nSelectE;
		ar >> m_nEndOffX;
		ar >> m_nEndOffY;

		ar >> m_nColumnOffSetX;
		ar >> m_nColumnOffSetY;
		ar >> m_nBaseLineY;

		ar >> m_fTimeScaleX;
		ar >> m_szColumnChnlName;
		ar >> m_rOverlayTimeBarX;

		//show columns;
		ar >> m_nDrawColumnNo;
		ar >> m_nDrawColumnOffY;
		ar >> m_nColumnBlockC;
		ar >> m_nColumnBlockW;
		ar >> m_nColumnBlockH;
		ar >> m_szColumnValue.cx;

		//overlay sub-type;
		ar >> m_nOverlayType;

		//channel group;
		ar >> m_nChnlGroup;

		// "L" style scale note;
		_01BaseSerialPen(ar, m_penScaleNote);
		ar >> m_bShowScaleNote;
		ar >> m_nScalNoteX;
		ar >> m_nScaleNoteY;

		ar >> m_bShowSelectTimeWndPeaks;
	}

	return true;
}
