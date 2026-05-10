#pragma once
#include <unordered_map>

#include "EEGelectrodexj.h"
struct MeStringHasher {
	size_t operator()(const CString& key) const
	{
		unsigned int result = 0;
		const unsigned int length = key.GetLength();
		for (unsigned int i = 0; i<length; ++i) {
			result = (result << 4) + key[i];
			const unsigned int g = result & 0xf0000000L;
			if (g != 0)
				result ^= g >> 24;
			result &= ~g;
		}

		return result;
	}
};

class AFX_EXT_CLASS CManageEelectrodes {
public:
	CManageEelectrodes();
	~CManageEelectrodes();
public:
	CPtrArray m_paElectrodes;
	std::unordered_map<CString, CEEGelectrodexj*, MeStringHasher> mElectrodesHashmap;

public:
	void Init();
	inline unsigned int GetNumElectrodes() const { return m_paElectrodes.GetSize(); }
	inline CEEGelectrodexj* GetElectrode(unsigned int index) const { return (CEEGelectrodexj*)m_paElectrodes.GetAt(index); } // mElectrodes[index];
 
 	bool IsValidElectrodeID(const CString& electrodeID) const;

	CEEGelectrodexj*  GetElectrodeByID(const CString& electrodeID) const;

};

