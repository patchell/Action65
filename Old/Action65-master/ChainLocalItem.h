#pragma once

class CValue;
class CSymbol;

class CChainLocalItem : public CChainItem
{
	CValue* m_pValue;
public:
	CChainLocalItem();
	virtual ~CChainLocalItem();
	virtual bool Create(CSymbol* pSym);
	virtual bool Is(const char* pName);
	virtual bool Compare(const char* pName);
	CSymbol* GetSymbol();
	char* GetName();
	CValue* GetValue() { return m_pValue; }
	virtual int Print(char* pSO, int l, int Indent = 0, const char* s = 0);
	virtual void Emit(CSection* pSec);
	virtual void EmitListing(CSection* pSec);
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChainItem* Copy();
	virtual void Copy(CChainItem* pI);
};

