#include "pch.h"

SettingsException SettingException;

//----------------------------------------
// Lexer Class
//----------------------------------------

CSettings::Parser::Lexer::Lexer()
{
	m_Line = 0;
	m_Col = 0;
	m_pFileBuffeer = 0;	// Buffer the source file is stored in
	m_InFileSize = 0;	// Size of the buffer
	m_FileIndex = 0;	// Current index into file buffer
	m_pSymbolTable = nullptr;
	m_pThisInstance = nullptr;
	memset(m_aLexBuff, 0, 256);	// Buffer for the current token string
	m_LexBuffIndex = 0;		// index into ^
}

CSettings::Parser::Lexer::~Lexer()
{
}

bool CSettings::Parser::Lexer::Create()
{
	struct _stat32 FileStats;
	unsigned BytesRead = 0;
	bool rV = false;

	//---------------------------------
	// Open Input File
	//---------------------------------
	;
	if (CActionApp::Act()->GetSettingsFileName())
	{
		if (_stat32(CActionApp::Act()->GetSettingsFileName(), &FileStats) == 0)
		{
			m_InFileSize = FileStats.st_size;
			if (CActionApp::Act()->OpenSettings())
			{
				m_pFileBuffeer = new char[m_InFileSize + 1];
				if (m_pFileBuffeer && CActionApp::Act()->GetSettingsFile())
					BytesRead = (int)fread(m_pFileBuffeer, 1, m_InFileSize, CActionApp::Act()->GetSettingsFile());
				CActionApp::Act()->CloseSettings();
				if (BytesRead)
					m_InFileSize = BytesRead;
				//----------------------------
				// Create Symbol Table
				//----------------------------
				m_pSymbolTable = new CSymTab();
				if (m_pSymbolTable)
					m_pSymbolTable->Create(11, "SETTINGS Sym Table");
				if (CActionApp::Act()->LogFile())
					fprintf(CActionApp::Act()->LogFile(), "File:%s has %d Bytes\n", 
						CActionApp::Act()->GetSettingsFileName(), 
						m_InFileSize
					);
				rV = true;
			}
		}
	}
	return rV;
}

int CSettings::Parser::Lexer::LexGet()
{
	int c = EOF;
	if (m_pFileBuffeer && (m_FileIndex < m_InFileSize))
		c = m_pFileBuffeer[m_FileIndex++];
	else if (m_FileIndex == m_InFileSize)
	{
		c = EOF;
	}
	if('\n' == c)
	{
		m_Col = 0;
		m_Line++;
	}
	else
		m_Col++;
	return c;
}

bool CSettings::Parser::Lexer::LexUnGet(int c)
{
	bool rV = true;
	bool Loop = true;

	if ((m_FileIndex > 0) && (c != EOF))
	{
		--m_FileIndex;
		if (m_Col > 0)
			m_Col--;
		rV = true;
	}
	return rV;
}
CSettings::Parser::Lexer::SettingsToken CSettings::Parser::Lexer::Lex()
{
	SettingsToken TokenValue = SettingsToken(0);
	bool Loop = true;
	bool auxLoop = true;
	int c;

	while (Loop)
	{
		c = LexGet();
		switch (c)
		{
		case EOF:
			TokenValue = SettingsToken::ENDOFFILE;
			Loop = false;
			break;
		case '\n':	//white space
			m_Col = 0;
			m_Line++;
			break;
		case '\r':	//more white space
		case '\t':
		case ' ':
			break;
		default:
			//---------------------------------
			// Check for Keywords
			//---------------------------------
			m_aLexBuff[0] = (char)c;
			while (auxLoop)
			{
				c = LexLook(0);
				if (IsValidSymbolChar(c))
				{
					m_aLexBuff[++m_LexBuffIndex] = (char)LexGet();
				}
				else
				{
					m_aLexBuff[++m_LexBuffIndex] = 0;
					auxLoop = false;
				}
			}
			//-------------------------------
			// Lookup Keyword
			//-------------------------------
			TokenValue = LookupKeyWord(m_aLexBuff);
			Loop = false;
			break;
		}
	}
	return TokenValue;
}

int CSettings::Parser::Lexer::LexLook(int index)
{
	//--------------------------------------
	// Looks at characters in the future
	// from the current character pointed
	// by the code buffer pointer 
	// ( m_FileIndex )
	// 0 is the current next character
	// 1 is the one following that
	// ... ext.
	//--------------------------------------
	int c = EOF;

	if (m_FileIndex + index < m_InFileSize)
		c = m_pFileBuffeer[m_FileIndex + index];
	else
		c = EOF;
	return c;
}

CSettings::Parser::Lexer::SettingsToken CSettings::Parser::Lexer::LookupKeyWord(const char* pKeyWord)
{
	return KeyWordItem::LookupKeyWord(pKeyWord);
}

bool CSettings::Parser::Lexer::IsValidSymbolChar(int c)
{
	bool rV = false;
	if (isalnum(c) || (c == '_'))
		rV = true;
	return rV;
}

//----------------------------------------
// KeyWordItem Methods
//----------------------------------------

CSettings::Parser::Lexer::SettingsToken CSettings::Parser::Lexer::KeyWordItem::LookupKeyWord(const char* pKeyWord)
{
	int i = 0;
	SettingsToken TokenValue = SettingsToken::NONE;
	bool Loop = true;

	for (i = 0; KeyWordLUT[i].m_pName && Loop; ++i)
	{
		if (strcmp(pKeyWord, KeyWordLUT[i].m_pName) == 0)
		{
			TokenValue = KeyWordLUT[i].m_Token;
			Loop = false;
		}
	}
	return TokenValue;
}

//----------------------------------------
// Parser Class
//----------------------------------------

CSettings::Parser::Parser()
{
	m_LookAheadToken = CSettings::Parser::Lexer::SettingsToken::NONE;	
	m_pThisInstance = nullptr;
}

CSettings::Parser::~Parser()
{
}

bool CSettings::Parser::Create(CSettings* pSettings)
{
	bool rV = false;
	m_pThisInstance = pSettings;
	if (m_Lexer.Create())
	{
		rV = true;
	}
	return rV;
}

bool CSettings::Parser::RunParser()
{
	bool rV = false;

	try {
		m_LookAheadToken = Lex();
		Parse();
		rV = true;
	}
	catch (...) {
		// Handle Error
		fprintf(stderr, "Catch 4\n");
	}
	return rV;
}

void CSettings::Parser::Expect(Lexer::SettingsToken Token)
{
	if(Accept(Token))
	{
		m_LookAheadToken = Lex();
		Parse();
	}
	else
	{
		// Handle Error
	}
}

bool CSettings::Parser::Accept(Lexer::SettingsToken Token)
{
	bool rV = false;

	if(Token == m_LookAheadToken)
	{
		rV = true;
	}
	return rV;
}

void CSettings::Parser::Parse()
{
	bool Loop = true;
	CSection* pSection = nullptr;

	while (Loop)
	{
		switch (LookaHead())
		{
		case Lexer::SettingsToken::ENDOFFILE:
			Loop = false;
			break;
		case Lexer::SettingsToken::SECTION:
			if (Accept(Lexer::SettingsToken::SECTION))
			{
				pSection = new CSection;
				pSection->Create(m_pThisInstance);
				if (pSection->SectionSettingsParser(0))
				{
					CActionApp::Act()->GetParser()->AddSection(pSection);
					m_LookAheadToken = Lex();
				}
				else
				{
					// Handle Error
				}
			}
			else
			{
				// Handle Error
			}
			break;
		default:
			break;
		}
	}
}

//----------------------------------------
// Settings Class
//----------------------------------------

CSettings::CSettings() 
{
}

CSettings::~CSettings()
{
}

bool CSettings::Create()
{
	m_Parser.Create(this);

	return true;
}

bool CSettings::Run()
{
	return m_Parser.RunParser();
}

int CSettings::LexGet()
{
	return m_Parser.GetLexer()->LexGet();
}

bool CSettings::LexUnGet(int c)
{
	return m_Parser.GetLexer()->LexUnGet(c);
}

int CSettings::LexLook(int index)
{
	return m_Parser.GetLexer()->LexLook(index);
}
