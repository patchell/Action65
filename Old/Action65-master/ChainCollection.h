#pragma once

class CChainCollection
{
	CChain* m_pHead;
	CChain* m_pTail;
	int m_nChains;
public:
	CChainCollection();
	virtual ~CChainCollection();
	bool Create();
	int GetNumChains() { return m_nChains; }
	//------------------------------------------
	// Linked List Methods
	//------------------------------------------
	void AddToTail(CChain* pC);
	void AddToHead(CChain* pC);
	CChain* GetHead() { return m_pHead; }
	CChain* GetTail() { return m_pTail; }
	void SetHead(CChain* pH) { m_pHead = pH; }
	void SetTail(CChain* pT) { m_pTail = pT; }

};

