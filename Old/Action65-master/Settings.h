#pragma once

constexpr auto MAX_SETTINGS_EXCEPTION_STRING_LEN512 = 512;

//----------------------------------------
// Settings Exception Class
//----------------------------------------

class SettingsException
{
public:
	enum class ExceptionType {
		NONE,
		UNKNOWN
	};
	struct ExceptionTypeStrings {
		ExceptionType m_Type;
		const char* m_Name;
		ExceptionTypeStrings() {
			m_Type = ExceptionType::UNKNOWN;
			m_Name = 0;
		}
		ExceptionTypeStrings(ExceptionType Type, const char* pName) {
			m_Type = Type;
			m_Name = pName;
		}
		static const char* FindExceptionTypeString(ExceptionType Type);
	};
	static inline ExceptionTypeStrings ExceptionTypesLUT[] = {
		{ExceptionType::UNKNOWN, "UNKNOWN Exception" },
		{ ExceptionType::NONE, 0}
	};
	enum class ExceptionSubType {
		NONE,
		WHOKNOWS
	};
private:
	ExceptionType m_Type;
	ExceptionSubType m_SubType;
	const char* m_Name;
	char ErrorString[MAX_SETTINGS_EXCEPTION_STRING_LEN512];
	inline static int MaxStringLen = MAX_SETTINGS_EXCEPTION_STRING_LEN512;
	//------------------------------------------------
	struct ExceptionSubTypeStrings {
		ExceptionSubType m_Type;
		const char* m_Name;
		ExceptionSubTypeStrings() {
			m_Type = ExceptionSubType::WHOKNOWS;
			m_Name = 0;
		}
		ExceptionSubTypeStrings(ExceptionSubType Type, const char* pName) {
			m_Type = Type;
			m_Name = pName;
		}
		const char* FindSubTypeString(ExceptionSubType Type);
	};
	//------------------------------------------------
	//--------------------------------------------------
	inline static ExceptionSubTypeStrings XcepSubTypesLUT[] =
	{
		{ExceptionSubType::WHOKNOWS,"Does that beat all"},
		{ExceptionSubType::NONE,0}
	};
public:
	SettingsException() {
		int i;

		m_Name = 0;
		m_Type = ExceptionType::NONE;
		m_SubType = ExceptionSubType::NONE;
		for (i = 0; i < MAX_SETTINGS_EXCEPTION_STRING_LEN512; ++i)
			ErrorString[i] = 0;
	}
	const char* GetExceptionTypeString(ExceptionType xType);
	ExceptionType GetXCeptType() { return m_Type; }
	void SetXCeptType(ExceptionType Type) { m_Type = Type; }
	ExceptionSubType GetExceptionSubType() { return m_SubType; }
	void SetExceptionSubType(ExceptionSubType SubType) { m_SubType = SubType; }
	char* GetErrorString() { return ErrorString; }
	int GetMaxStringLen() {
		return MaxStringLen;
	}
	static const char* FindExceptionSubTypeString(ExceptionSubType Type) {
		return XcepSubTypesLUT->FindSubTypeString(Type);
	}
	static const char* FindExceptionTypeString(ExceptionType Type) {
		return ExceptionTypesLUT->FindExceptionTypeString(Type);
	}
};

//----------------------------------------
// CSettings Class
//----------------------------------------

class CSettings
{
public:
	class Parser
	{
	public:
		class Lexer
		{
		public:
			enum class SettingsToken {
				ENDOFFILE = -1,
				NONE = 0,
				SECTION = 512,
			};
			struct KeyWordItem {
				SettingsToken m_Token;
				const char* m_pName;
				static SettingsToken LookupKeyWord(const char* pKeyWord);
			};
		private:
			inline static KeyWordItem KeyWordLUT[] = {
				{SettingsToken::SECTION, "SECTION"},
				{SettingsToken::NONE, "NONE"},
				//--------------------------------
				{SettingsToken::ENDOFFILE, 0}
			};
			CSettings* m_pThisInstance;
			int m_Line;
			int m_Col;
			char* m_pFileBuffeer;	// Buffer the source file is stored in
			int m_InFileSize;	// Size of the buffer
			int m_FileIndex;	// Current index into file buffer
			char m_aLexBuff[256];	// Buffer for the current token string
			int m_LexBuffIndex;		// index into ^
			CSymTab* m_pSymbolTable;
		public:
			Lexer();
			virtual ~Lexer();
			bool Create();
			int LexGet();
			bool LexUnGet(int c);
			SettingsToken Lex();
			int LexLook(int index);
			SettingsToken LookupKeyWord(const char* pKeyWord);
			bool IsValidSymbolChar(int c);
		} m_Lexer;
		Lexer::SettingsToken m_LookAheadToken;
		CSettings* m_pThisInstance;
	public:
		Parser();
		virtual ~Parser();
		bool Create(CSettings* pSettings);
		Lexer* GetLexer() { return &m_Lexer; }
		bool RunParser();
	private:
		void Expect(Lexer::SettingsToken Token);
		bool Accept(Lexer::SettingsToken Token);
		Lexer::SettingsToken LookaHead()
		{
			return m_LookAheadToken;
		}
		Lexer::SettingsToken Lex()
		{
			return m_Lexer.Lex();
		}
		void Parse();
	}m_Parser;
	//------------------------------------
	// CSettings Class
	//------------------------------------
public:
	CSettings();
	virtual ~CSettings();
	bool Create();
	bool Run();
	int LexGet();
	bool LexUnGet(int c);
	int LexLook(int index);
	//create default settings
};


extern SettingsException SettingException;
