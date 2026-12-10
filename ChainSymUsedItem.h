#pragma once

class CInstruction;

class CChainSymUsedItem : public CChainItem
{
	CChainItem* m_pUsedHere;
public:
	CChainSymUsedItem();
	virtual ~CChainSymUsedItem();
	bool Create();
	bool Is(const char* pName) {
		bool rV = false;

		return rV;
	}
	virtual bool Compare(const char* pName){
		return Is(pName);
	}
	virtual int Print(char* pSO, int l, int Indent, const char* s = 0);
	CChainItem* GetWhereUsed() { return m_pUsedHere; }
	void SetWhereUsed(CChainItem* pI) { m_pUsedHere = pI; }
	virtual void Emit(CSection* pSec) {}
	virtual void EmitListing(CSection* pSec) {}
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChainItem* Copy();
	virtual void Copy(CChainItem* pI);
};

