#pragma once

class CChainValue : public CChain
{
public:
	CChainValue();
	virtual ~CChainValue() {}
	bool Create();
	int Print(char* pSO, int l, int Indent = 0, const char* s = 0);
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChain* Copy();
	virtual void Copy(CChain* pC);
};

