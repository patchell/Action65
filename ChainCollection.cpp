#include "pch.h"

CChainCollection::CChainCollection()
{
	m_pHead = 0;
	m_pTail = 0;
	m_nChains = 0;
}

CChainCollection::~CChainCollection()
{
}

bool CChainCollection::Create()
{
	return false;
}

void CChainCollection::AddToTail(CChain* pC)
{
	//------------------------------------------------
	// Add a Chain to the end of the collection
	//------------------------------------------------

	if (pC)
	{
		if (GetHead())
		{
			GetTail()->SetNext(pC);
			pC->SetPrev(GetTail());
			SetTail(pC);
		}
		else
		{
			SetTail(pC);
			SetHead(pC);
		}
		m_nChains++;
	}
}

void CChainCollection::AddToHead(CChain * pC)
{
	//------------------------------------------------
	// Add a Chain to the beginning of the collection
	//------------------------------------------------

	if (pC)
	{
		if (GetHead())
		{
			GetHead()->SetPrev(pC);
			pC->SetNext(GetHead());
			SetHead(pC);
		}
		else
		{
			SetTail(pC);
			SetHead(pC);
		}
		m_nChains++;
	}
}
