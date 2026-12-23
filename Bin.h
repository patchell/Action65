#pragma once

class CChain;
class CSymTab;

class CBin
{
	int m_ID;
	inline static int m_IDcount = 0;
	CSymTab* m_pParentSymTab;	// This is the parent symbol table

public:
	enum class SubList {
		PARAMETERS,
		LOCALS,
		TYPEDEF
	};
private:
	struct SubListHeadTail {
		CBin* m_pHead;
		CBin* m_pTail;
		int m_nSymbols;
		SubListHeadTail() {
			m_pHead = 0;
			m_pTail = 0;
			m_nSymbols = 0;
		}
	};
public:
	enum BinType {
		NONE,
		ANY,
		SYMBOL,
		SECTION,
		MACRO
	};
	struct BinTypeItem
	{
		BinType m_Type;
		const char* m_pName;
		BinTypeItem() {
			m_Type = BinType::NONE;
			m_pName = 0;
		}
		BinTypeItem(BinType Type, const char* pName) {
			m_Type = Type;
			m_pName = pName;
		}
	};
private:
	inline static BinTypeItem BinTypeLUT[] = {
		{BinType::NONE,"NONE"},
		{BinType::ANY,"ANY"},
		{BinType::SYMBOL,"SYMBOL"},
		{BinType::SECTION,"SECTION"},
		{BinType::MACRO,"MACRO"},
		{BinType(-1),0}
	};
private:
	//-------------------------------
	// SymTab Chain Links
	//-------------------------------
	CBin* m_pNext;
	CBin* m_pPrev;
	//-------------------------------
	// Sub List Chains
	//-------------------------------
	SubListHeadTail m_SubLists[3];
	//-------------------------------
	// Symbol Properties
	//-------------------------------
	char* m_pName;
	BinType m_Type;
	Token m_Token;
	bool m_bIsNewSymbol;
public:
	CBin() {
		m_pParentSymTab = 0;
		m_Type = BinType::NONE;
		m_Token = Token(0);
		m_bIsNewSymbol = true;
		m_pNext = 0;
		m_pPrev = 0;
		m_pName = 0;
		m_ID = ++m_IDcount;
	}
	CBin(BinType type) {
		m_pParentSymTab = 0;
		m_Type = type;
		m_Token = Token::NONE;
		m_bIsNewSymbol = true;
		m_pNext = 0;
		m_pPrev = 0;
		m_pName = 0;
		m_ID = ++m_IDcount;		//unique ID for this symbol
	}
	virtual ~CBin() {
		if (m_pName)
			delete[]m_pName;
	};
	bool Create() { return true; }
	CBin* GetNext() { return m_pNext; }
	virtual bool IsNewSymbol() const { return m_bIsNewSymbol; }	
	void SetIsNewSymbol(bool b) { m_bIsNewSymbol = b; }
	void SetNext(CBin* pB) { m_pNext = pB; }
	CBin* GetPrev() { return m_pPrev; }
	void SetPrev(CBin* pB) { m_pPrev = pB; }
	virtual char* GetName(void) { 
//		printf("CBin::GetName()%s\n", m_pName);
		return m_pName; 
	}
	virtual void SetName(const char* pName) {
		int l = (int)strlen(pName) + 1;
		if (m_pName)
			delete[] m_pName;
		m_pName = new char[l];
		strcpy_s(m_pName, l, pName);
	}
	//----------- Compare Method -------------
	// Used in searching table
	//----------------------------------------
	virtual bool Compare(const char* name, BinType Type = BinType::ANY, TypeSpec scope = TypeSpec::NONE) = 0;
	//---------------------------------------
	BinType GetType() const { return m_Type; }
	virtual unsigned GetAddress() const { return 0; }
	virtual void SetAddress(unsigned A) {}
	void SetToken(Token t) { m_Token = t; }
	Token GetToken() const { return m_Token; }
	CSymTab* GetParentSymTab() { return m_pParentSymTab; }
	void SetParentSymTab(CSymTab* pST) { m_pParentSymTab = pST; }
	//------------------------------------------
	virtual int Print(char* pSO, int l, int Indent, const char* s) = 0;
	//------------------------------------------
	// SubList Methods
	//------------------------------------------
	void AddToTail(CBin* pSym, SubList slList);
	void AddToHead(CBin* pSym, SubList slList);
	CBin* Find(const char* pName, CBin::BinType Type, SubList slList);
	void Delete(CBin* pSym, SubList slList);
	void Unlink(CBin* pSym, SubList slList);
	void SetHead(CBin* pH, SubList slList) { m_SubLists[int(slList)].m_pHead = pH; }
	CBin* GetHead(SubList slList) { return m_SubLists[(int)slList].m_pHead; }
	void SetTail(CBin* pT, SubList slList) { m_SubLists[(int)slList].m_pTail = pT; }
	CBin* GetTail(SubList slList) { return m_SubLists[(int)slList].m_pTail; }
	//----------------------------------------------------------------
	int GetID() const { return m_ID; }
	static const char* GetBinTypeString(BinType T) {
		const char* prStr = 0;

		for (int i = 0; BinTypeLUT[i].m_pName && !prStr; ++i)
		{
			if (BinTypeLUT[i].m_Type == T)
				prStr = BinTypeLUT[i].m_pName;
		}
		return prStr;
	}
};

