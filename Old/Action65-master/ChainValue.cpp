#include "pch.h"

CChainValue::CChainValue() :CChain(CChain::ChainType::CHAINVALUES)
{
}

bool CChainValue::Create()
{
	return CChain::Create();
}

CChain* CChainValue::Copy()
{
    return nullptr;
}

void CChainValue::Copy(CChain* pC)
{
	
}	

int CChainValue::Print(char* pSO, int l, int Indent, const char* s)
{
	return CChain::Print(pSO, l, Indent, s);
}	
