#pragma once

constexpr auto SETTINGS_DEFAULT_SECTIONS = 11;

class CAct65Opcode;
class CAstNode;

class CSection : public CBin
{
public:
	//--------------------------------------
	// Enumerators for CSection Class
	//--------------------------------------
	enum class SectionKinds {
		NONE,
		STACK,
		CONST,
		STRINGS,
		PAGE_ZERO,
		VECTOR,
		GLOBALS,
		PARAMS,
		LOCALS,
		CODE,
		VREG,
		END
	};
	enum class SectionType {
		TYPE_ABSOLUTE,
		TYPE_RELOCATALE
	};
	enum class SectionMode {
		MODE_READ_ONLY,
		MODE_READ_WRITE
	};
	enum class SectionAddressSize {
		ADDRESSSIZE_WORD,
		ADDRESSSIZE_ZEROPAGE
	};
public:
	struct SectionTypeNameItem
	{
		SectionKinds m_Type;
		const char* m_pName;
		SectionTypeNameItem() {
			m_Type = SectionKinds::NONE;
			m_pName = 0;
		}
		SectionTypeNameItem(SectionKinds T, const char* pN) {
			m_Type = T;
			m_pName = pN;
		}
	};
private:
	inline static SectionTypeNameItem SectionTypeNameLUT[] = {
		{SectionKinds::NONE,"NONE"},
		{SectionKinds::STACK,"STACK"},
		{SectionKinds::CONST,"CONST"},
		{SectionKinds::STRINGS,"STRINGS"},
		{SectionKinds::PAGE_ZERO,"PAGEZERO"},
		{SectionKinds::VECTOR,"VECTOR"},
		{SectionKinds::GLOBALS,"GLOBALS"},
		{SectionKinds::PARAMS,"PARAMS"},
		{SectionKinds::LOCALS,"LOCALS"},
		{SectionKinds::CODE,"CODE"},
		{SectionKinds::VREG,"VREG"},
		{SectionKinds::END,0}
	};
public:
	inline static const char* TypeLUT[2] = {
		"ABSOLUTE",
		"RELOCATALE"
	};
	inline static const char* ModeLUT[2] = {
		"MODE_READ_ONLY",
		"MODE_READ_WRITE"
	};
	inline static const char* AddressSizeLUT[2] = {
		"FALSE",
		"TRUE"
	};


	//--------------------------------------
	// Section Settings Parser Class
	//--------------------------------------
	class Parser
	{
	public:
		//------------------------------------
		// Lexer for CSection Settings File
		//------------------------------------
		class Lexer {
		public:
			enum class SecLexToken {
				ENDOFFILE = -1,
				NUMBER = 256,
				STRING,
				IDENT,
				SECTION,
				NAME,
				START,
				SIZE,
				MODE,
				ADRSIZE,
				READONLY,
				READWRITE,
				EIGHTBITS,
				SIXTEENBITS,
				TYPE,
				ABSOLUTE,
				RELOCATABLE,
				//--------------------------------
				KIND,
				CODE,
				STACK,
				CONST,
				STRINGS,
				PAGE_ZERO,
				VECTOR,
				GLOBALS,
				PARAMS,
				LOCALS,
				VREG,
				NONE,
				END
			};
			struct KeyWord {
				SecLexToken m_Token;
				const char* m_pName;
			public:
				KeyWord() {
					m_Token = SecLexToken::NONE;
					m_pName = 0;
				}
				KeyWord(SecLexToken TokenVal, const char* pName) {
					m_Token = TokenVal;
					m_pName = pName;
				}
				bool IsKeyword(const char* pName) const;
			};
			inline static Lexer::KeyWord KeyWordLUT[] = {
				{Lexer::SecLexToken::ADRSIZE, "ADRSIZE"},
				{Lexer::SecLexToken::EIGHTBITS, "EIGHTBITS"},
				{Lexer::SecLexToken::MODE, "MODE"},
				{Lexer::SecLexToken::NAME, "NAME"},
				{Lexer::SecLexToken::READONLY, "READONLY"},
				{Lexer::SecLexToken::READWRITE, "READWRITE"},
				{Lexer::SecLexToken::SECTION, "SECTION"},
				{Lexer::SecLexToken::SIXTEENBITS, "SIXTEENBITS"},
				{Lexer::SecLexToken::SIZE, "SIZE"},
				{Lexer::SecLexToken::START, "START"},
				{Lexer::SecLexToken::TYPE, "TYPE"},
				{Lexer::SecLexToken::ABSOLUTE, "ABSOLUTE"},
				{Lexer::SecLexToken::RELOCATABLE, "RELOCATABLE"},
				//--------------------------------
				{Lexer::SecLexToken::KIND, "KIND"},
				{Lexer::SecLexToken::CODE, "CODE"},
				{Lexer::SecLexToken::STACK, "STACK"},
				{Lexer::SecLexToken::CONST, "CONST"},
				{Lexer::SecLexToken::STRINGS, "STRINGS"},
				{Lexer::SecLexToken::PAGE_ZERO, "PAGEZERO"},
				{Lexer::SecLexToken::VECTOR, "VECTOR"},
				{Lexer::SecLexToken::GLOBALS, "GLOBALS"},
				{Lexer::SecLexToken::PARAMS, "PARAMS"},
				{Lexer::SecLexToken::LOCALS, "LOCALS"},
				{Lexer::SecLexToken::VREG, "VREG"},
				{Lexer::SecLexToken::NONE, "NONE"},
				{Lexer::SecLexToken::END, 0}
			};
		private:
			CSettings* m_pSettings;
			CSymTab m_SymbolTabel;
			int m_UngetBuffer;
			char m_aLexBuff[256];	// Buffer for the current token string
			int m_LexBuffIndex;		// index into ^
			int m_Line;
			int m_Col;
			int m_LexValue;
			CSymbol* m_pLexSymbol;
			char* m_pFileBuffeer;	// Buffer the source file is stored in
			int m_InFileSize;	// Size of the buffer
			int m_FileIndex;	// Current index into file buffer
		public:
			Lexer();
			virtual ~Lexer();
			bool Create(CSettings* pSettings);
			CSection::Parser::Lexer::SecLexToken Lex();
			int LexGet();
			int LexLook(int index);
			void LexUnGet(int c);
			bool IsValidHexNumber(int c);
			bool IsValidNumber(int c);
			bool IsValidNameFirstChar(int c);
			bool IsValidNameChar(int c);
			bool IsWhiteSpace(int c);
			char* GetLexBuffer() { return m_aLexBuff; }
			int GetLexValue() { return m_LexValue; }
			FILE* LogFile();
			Lexer::SecLexToken LookupKeyWord(const char* pKeyWord);
			int GetLineNumber() const { return m_Line; }
			int GetCollum() const { return m_Col; }
			//------------------------------------------
			// Symbol Table Methods
			//------------------------------------------
			CBin* LookupSymbol(const char* pName);
			CSymTab* GetSymTab() { 
				return &m_SymbolTabel; 
			}
		};	// end of Lexer class
	private:
		Lexer m_SectionSettingsLexer;
		CSection* m_pSection;	// section being created
	public:
		Lexer::SecLexToken LookaHeadToken;
	public:
		Parser();
		virtual ~Parser();
		bool Create(CSettings* pSettings, CSection* pThisInstance);
		FILE* LogFile();
		bool Run();
		Lexer* GetLexer() { return &m_SectionSettingsLexer; }
		CSection* GetSection() { return m_pSection; }
		//----------------------------------------
	private:
		bool Accept(Lexer::SecLexToken T);
		void Expect(Lexer::SecLexToken T);
		void Section();
		void SectionKind();
		void SectionKindType();
		void SectionName();
		void ParamBlock();
		void SectionParams();
		void Param();
		void Mode();
		void PageZero();
		void Type();
	};
	//----------------------------------------
	// Default Section Settings Struct
	//----------------------------------------
public:
	struct SectionSettings {
		char* m_pName;
		int m_StartAddress;
		int m_Section_Size;
		SectionMode m_Section_READWRITE;
		SectionAddressSize m_Section_PageZero;
		SectionKinds m_Section_Kind;
		SectionSettings()
		{
			m_pName = 0;
			m_StartAddress = 0;
			m_Section_Size = 0;
			m_Section_READWRITE = SectionMode::MODE_READ_WRITE;
			m_Section_PageZero = SectionAddressSize::ADDRESSSIZE_WORD;
			m_Section_Kind = SectionKinds::NONE;
		}
		//----------------------------------------
		// Default Section Settings Methods
		//----------------------------------------
		SectionSettings(
			const char* Name,
			int Start,
			int Size,
			SectionMode ReadWrite,
			SectionAddressSize PageZero,
			SectionKinds Kind
		) {
			m_pName = (char*)Name;
			m_StartAddress = Start;
			m_Section_Size = Size;
			m_Section_READWRITE = ReadWrite;
			m_Section_PageZero = PageZero;
			m_Section_Kind = Kind;
		}
		void SetName(const char* pName) { m_pName = (char*)pName; }
		char* GetName() const { return m_pName; }
		void SetStart(int S) { m_StartAddress = S; }
		int GetStart()const { return m_StartAddress; }
		void SetSize(int S) { m_Section_Size = S; }
		int GetSize() const { return m_Section_Size; }
		void SetMode(SectionMode M) { m_Section_READWRITE = M; }
		SectionMode GetMode() const { return m_Section_READWRITE; }
		void SetAddressSize(SectionAddressSize AS) { m_Section_PageZero = AS; }
		SectionAddressSize GetAddressSize() { return m_Section_PageZero; }
		void SetKind(SectionKinds K) { m_Section_Kind = K; }
		SectionKinds GetKind() const { return m_Section_Kind; }
		CSection* CopyToSection(CSection* pSec);
		static SectionSettings* GetDefaultSecSettings(int index);
	};
private:
	//----------------------------------------
	// Default Section Settings Data
	//----------------------------------------
	inline static SectionSettings DefaultLUT[SETTINGS_DEFAULT_SECTIONS] = {
		{"CONST", 0, 0x100, SectionMode::MODE_READ_ONLY, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::CONST},
		{"STRINGS", 0, 0x100, SectionMode::MODE_READ_ONLY, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::STRINGS},
		{"GLOBALS", 0, 0x100, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::GLOBALS},
		{"PAGEZERO", 0, 0x00F0, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_ZEROPAGE, SectionKinds::PAGE_ZERO},
		{"STACK", 0, 0x0100, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::STACK},
		{"LOCAL", 0, 0x100, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::LOCALS},
		{ "PARAMS", 0, 0x20, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::PARAMS },
		{"VECTOR", 0, 6, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::VECTOR},
		{"VREG", 0, 0x0010, SectionMode::MODE_READ_WRITE, SectionAddressSize::ADDRESSSIZE_ZEROPAGE, SectionKinds::VREG},
		{ "NONE", 0, 0, SectionMode::MODE_READ_ONLY, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::NONE },
		{"CODE", 0, 0x100, SectionMode::MODE_READ_ONLY, SectionAddressSize::ADDRESSSIZE_WORD, SectionKinds::CODE},
	};
	Parser m_Parser;
	//--------------------------------------
	//  CSection data members and methods
	//--------------------------------------
private:
	//---------- data members ---------------
	int m_StartAddress;	//where section starts in memory
	int m_Size;		//max size of the memory block
	int m_LocationCounter;	//current location to store data
	char* m_pSectionData;	//where the data is
	SectionMode m_AccessMode;	//read only or read write
	SectionAddressSize m_ZeroPageAddressSize;
	SectionKinds m_SectionKind;
	SectionType m_Type;
	CChainValue m_Values;
	CChainSectionData m_ChainSectionData;
	//---------- Section List --------------
	CSection* m_pNextSection;
	CSection* m_pPrevSection;
public:
	CSection();
	virtual ~CSection();
	bool Create(CSettings* pSettings);
	virtual bool Compare(const char* name, BinType Type, CBin::IdentScope scope);
	CSection* GetNextSection() { return m_pNextSection; }
	void SetNextSection(CSection* pN) { m_pNextSection = pN; }
	CSection* GetPrevSection() { return m_pPrevSection; }
	void SetPrevSection(CSection* pP) { m_pPrevSection = pP; }
	SectionType GetSectionType() const { return m_Type; }
	void SetSectionType(SectionType ST) { m_Type = ST; }
	int GetStartAddress() const { return m_StartAddress; }
	void SetStartAddress(int SA);
	int GetSectionSize() const { return m_Size; }
	void SetSectionSize(int S);
	int GetLocationCounter() const { 
		return m_LocationCounter; 
	}
	int IncrementLocationCounterBy(int v) {
		m_LocationCounter += v;
		return m_LocationCounter;
	}
	void SetLocationCounter(int NewAddress);
	void SetAccessMode(SectionMode Am) { m_AccessMode = Am; }
	SectionMode GetAccessMode() const { return m_AccessMode; }
	void SetZeroPageFlag(SectionAddressSize SizeFlag) { m_ZeroPageAddressSize = SizeFlag; }
	SectionAddressSize GetZeroPageFlag() const { return m_ZeroPageAddressSize; }
	int Relocate(int NewBaseAddress);
	//----- Adding Data --------
	int AddInstruction(CInstruction* pINS);
	int AddData(int ObjectSize, int Value, CValue* pLabelValue = 0);
	int AddData(int ObjSize, const char* pData, CValue* pLabelValue = 0);
	void AddDataAt(unsigned Adr, unsigned ObjectSize, int valu);
	int AllocateDataBlock(int size, CValue* pLabelValue = 0);	//define Storage000000000000000000000000rR0000000000000000w
	void AddLabelValue(CValue* pLabelSym);
	bool EmitToSection(CAstNode* pNode, int ObjectSize, CSymbol* pLabel);
	//------ Debug/Diagnosis -----------------
	virtual int Print(char* pSO, int l, int Indent, const char* s = 0);
	void Dump(FILE* pOut, const char* s = 0);
	void Info();
	bool IsPageZero() const {
		bool rV = false;

		if (m_ZeroPageAddressSize == SectionAddressSize::ADDRESSSIZE_ZEROPAGE)
			rV = true;
		return rV;
	}
	CChain* GetSectionDataChain() {
		return &m_ChainSectionData;
	}
	CChain* GetValuesChain() {
		return &m_Values;
	}
	void EmitListing();
	void EmitBinary();
	static const char* GetSectionTypeNameStr(int idx) {
		return SectionTypeNameLUT[idx].m_pName;
	}
	SectionKinds GetSectionKind() const {
		return m_SectionKind;
	}
	void SetSectionKind(SectionKinds SK) {
		m_SectionKind = SK;
	}
	static CSection::SectionSettings* GetDefaultSecSettings(int index);
	static bool Setup();
	static SectionSettings* GetDefaultSettings() {
		return DefaultLUT;
	}
	bool SectionSettingsParser(const char* pLexBuff);
};

