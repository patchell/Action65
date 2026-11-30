#pragma once

class CChain;

class CBin
{
	int m_ID;
	inline static int m_IDcount = 0;
public:
	enum class SubList {
		PARAMETERS,
		LOCALS,
		TYPEDEF
	};
	enum class IdentType {
		ERROR = -1,
		NONE,
		NEW_SYMBOL,
		LABEL_GLOBAL,
		LABEL_PRIVATE,
		LABEL,
		PROC,
		FUNC,
		IRQPROC,
		PARAMETER,
		SECTION,
		TYPE_DEF,
		TYPE_FIELD,
		VARIABLE
	};
	enum class IdentScope {
		NONE,
		GLOBAL,
		LOCAL,
		PARAMETER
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
	class CIdentTypeItem {
		IdentType m_Type;
		const char* m_pName;
	public:
		CIdentTypeItem() {
			m_Type = IdentType(0);
			m_pName = 0;
		}
		CIdentTypeItem(IdentType IT, const char* pN) {
			m_Type = IT;
			m_pName = pN;
		}
		bool Is(IdentType IT) const {
			bool rV = false;
			if (m_Type == IT)
				rV = true;
			return rV;
		}
		static const char* LookupIdentType(IdentType IT);
	};
	inline static CIdentTypeItem IdentTypeLUT[] = {
		{IdentType::NONE , "NONE"},
		{IdentType::NEW_SYMBOL , "NEW SYMBOL"},
		{IdentType::LABEL_GLOBAL , "Global LABEL"},
		{IdentType::LABEL_PRIVATE , "Private LABEL"},
		{IdentType::LABEL , "Unresolved LABEL"},
		{IdentType::PROC , "PROC"},
		{IdentType::FUNC , "FUNC"},
		{IdentType::SECTION , "SECTION"},
		{IdentType::TYPE_DEF , "TYPE DEF"},
		{IdentType::PARAMETER , "PARAMETER"},
		{IdentType::IRQPROC , "IRQPROC"},
		{IdentType::PARAMETER , "PARAMETER"},
		{IdentType::SECTION , "SECTION"},
		{IdentType::TYPE_DEF,"TYPE DEF"},
		{IdentType::TYPE_FIELD , "TYPE FIELD" },
		{IdentType::VARIABLE , "VARIABLE"},
		{IdentType::ERROR, 0}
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
	struct BinScopeItem
	{
		IdentScope m_Scope;
		const char* m_pName;
		BinScopeItem() {
			m_Scope = IdentScope::NONE;
			m_pName = 0;
		}
		BinScopeItem(IdentScope S, const char* pName) {
			m_Scope = S;
			m_pName = pName;
		}
	};
	inline static BinScopeItem BinScopeLUT[] = {
		{IdentScope::NONE,"ANY"},
		{IdentScope::GLOBAL,"GLOBAL"},
		{IdentScope::LOCAL,"LOCAL"},
		{IdentScope::PARAMETER,"PARAMETER"},
		{IdentScope(-1),0}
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
	// Sub List Chain
	//-------------------------------
	SubListHeadTail m_SubLists[3];
	//-------------------------------
	// Symbol Properties
	//-------------------------------
	char* m_pName;
	IdentScope m_Scope;
	BinType m_Type;
	Token m_Token;
	IdentType m_IdentType;
public:
	CBin() {
		m_Scope = IdentScope::NONE;
		m_Type = BinType::NONE;
		m_Token = Token(0);
		m_IdentType = IdentType::NEW_SYMBOL;
		m_pNext = 0;
		m_pPrev = 0;
		m_pName = 0;
		m_ID = ++m_IDcount;
	}
	CBin(BinType type) {
		m_Scope = IdentScope::NONE;
		m_Type = type;
		m_Token = Token::NONE;
		m_IdentType = IdentType::NEW_SYMBOL;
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
	void SetNext(CBin* pB) { m_pNext = pB; }
	CBin* GetPrev() { return m_pPrev; }
	void SetPrev(CBin* pB) { m_pPrev = pB; }
	virtual void SetIdentType(IdentType IT) { m_IdentType = IT; }
	virtual IdentType GetIdentType() { return m_IdentType; }
	virtual bool IsNewSymbol() {
		bool rV = false;

		if (m_IdentType == IdentType::NEW_SYMBOL)
			rV = true;
		return rV;
	}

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
	virtual bool Compare(const char* name, BinType Type = BinType::ANY, CBin::IdentScope scope = CBin::IdentScope::NONE) = 0;
	//---------------------------------------
	BinType GetType() const { return m_Type; }
	virtual unsigned GetAddress() const { return 0; }
	virtual void SetAddress(unsigned A) {}
	void SetToken(Token t) { m_Token = t; }
	Token GetToken() const { return m_Token; }
	IdentScope GetScope() const { return m_Scope; }
	void SetScope(IdentScope S) { m_Scope = S; }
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
	const char* GetIdentTypeString(IdentType IT) const; 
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

