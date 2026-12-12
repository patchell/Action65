#pragma once


constexpr auto SYMBOL_SCOPE_ANY = 0;
constexpr auto SYMBOL_SCOPE_GLOBAL = 1;
constexpr auto SYMBOL_SCOPE_LOCAKL = 2;

class CSection;
class CSymTab;

class CSymbol: public CBin
{
	unsigned m_Address;		//physical address the symbol represents
	CSection* m_pSection;	//Memory Section where symbol is defined
	bool m_UnResolved;	//Unresolved/Not Defined
	bool m_bDefined;	//The address has been defined has been defined
	int m_Size;		//Size of the symbol, if it is a data object
	CSymbol* m_pProceedure;	//If this symbol is a local variable, this is the procedure it belongs to
	CSymTab* m_pSymTab; // These are the symbols that belong to this symbol, if it is a PROC or a TYPE
	//-------------------------------
	// Chain List for where symbol
	// is used
	//-------------------------------
	CChainWhereSymIsUsed m_WhereUsed;
	//---------------------------
	// Type Chain
	//---------------------------
	CChainTypeSpec m_TypeChain;	//Defines the Type of the Symbol
public:
	CSymbol();
	virtual ~CSymbol() {}
	bool Create();
	virtual bool Compare(const char* name, BinType Type = BinType::ANY, CBin::IdentScope scope = CBin::IdentScope::NONE);
	virtual void Print(FILE* pOut, const char* s);
	virtual int Print(char* pSO,int l, int Indent, const char* s = 0);
	//-----------------------------
	// Accessor Methods
	//-----------------------------
	int SizeOf();
	void SetSize(int s) { m_Size = s; }
	virtual unsigned GetAddress() const { 
		return m_Address; 
	}
	virtual void SetAddress(unsigned A);
	CSection* GetSection() { return m_pSection; }
	void SetSection(CSection* pS) { 
		m_pSection = pS; 
	}
	bool IsDefined() const { return m_bDefined && !m_UnResolved; }
	bool IsUnResolved() const {
		return m_UnResolved;
	}
	bool IsResolved() const {
		return !m_UnResolved;
	}
	bool SetDefined() {
		bool rV = false;
		if(IsResolved())
		{
			m_bDefined = true; 
			rV = true;
		}
		return rV;
	}
	void SetResolved() { m_UnResolved = false; }
	void SetUnResolved() { m_UnResolved = true; }
	CChainWhereSymIsUsed* GetWhereUsed() { return &m_WhereUsed; }
	//-------------------------------------------------
	// Backfill unresolved references
	//-------------------------------------------------
	void BackFillUnresolved();
	//-----------------------------------
	// Type chain methods
	//-----------------------------------
	CChainTypeSpec* GetTypeChain() { return &m_TypeChain; }
	//-----------------------------------
	CSymTab* GetPrivateSymTab() { return m_pSymTab; }
	bool CreatePrivateSymTab(int Size = 7);
	void SetParentProc(CSymbol* pProc) { m_pProceedure = pProc; }
	CSymbol* GetParentProc() { return m_pProceedure; }
};

