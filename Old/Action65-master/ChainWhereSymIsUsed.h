#pragma once

class CChainWhereSymIsUsed : public CChain
{
public:
	CChainWhereSymIsUsed();
	virtual ~CChainWhereSymIsUsed() {}
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChain* Copy();
	virtual void Copy(CChain* pC);
};

