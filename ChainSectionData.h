#pragma once

class CChainSectionData : public CChain
{
public:
	CChainSectionData();
	virtual ~CChainSectionData() {}
	bool Create();
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChain* Copy();
	virtual void Copy(CChain* pC);
};

