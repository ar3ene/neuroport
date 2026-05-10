// MEMC9Parms.h: interface for the CMEMC9Parms class.
//1.this class define 9 parameters for MEG, EEG and MEG data;
//  which include the  minimum, maximum and range x, y, z 
//  position parameters.
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MEMC9PARMS_H__66E50500_084F_11D3_967A_AD189A7D496F__INCLUDED_)
#define AFX_MEMC9PARMS_H__66E50500_084F_11D3_967A_AD189A7D496F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMEMC9Parms : public CObject  
{
public:
	CMEMC9Parms();
	virtual ~CMEMC9Parms();

public:
	float getMaxRange() const;
	int updateRange(float x, float y, float z);
	int updateRange();
	int trace(CString info);
	int reset();
	float minX, minY, minZ, maxX, maxY, maxZ, ranX, ranY, ranZ;

	int serialize(CArchive& ar);
};

#endif // !defined(AFX_MEMC9PARMS_H__66E50500_084F_11D3_967A_AD189A7D496F__INCLUDED_)
