#include "pch.h"

//-------------------------------------
// Lexer Methods and PreProcessor Methods
//-------------------------------------

CParser::CLexer::CLexer()
{
	int i;

	memset(m_aLexBuff, 0, sizeof(m_aLexBuff));
	m_UngetBuffer = 0;
	m_LexBuffIndex = 0;
	m_Line = 1;
	m_Col = 0;
	m_LexValue = 0;
	m_pLexSymbol = 0;
	m_bAsmMode = false;
	m_pCurrentLine = 0;
	m_pCurrentComment = 0;
	m_FileIndex = 0;
	m_InFileSize = 0;
	m_pFileBuffeer = 0;
	m_pCompilerParser = 0;
}

CParser::CLexer::~CLexer()
{
}

bool CParser::CLexer::Create(CParser* pParse)
{
	struct _stat32 FileStats;
	unsigned BytesRead = 0;
	bool rV = true;
	int LineCount = 0;
	//----------------------------
	// Create Symbol Table
	//----------------------------
	m_SymbolTable.Create(101, "GLOBAL Sym Table");
	//----------------------------
	//---------------------------------
	// Open Input File
	//---------------------------------
	_stat32(CActionApp::Act()->GetSourceFileName(), &FileStats);
	m_InFileSize = FileStats.st_size;
	CActionApp::Act()->OpenSource();
	m_pFileBuffeer = new char[m_InFileSize + 1];
	if (m_pFileBuffeer && CActionApp::Act()->SrcFile())
		BytesRead = (int)fread(m_pFileBuffeer, 1, m_InFileSize, CActionApp::Act()->SrcFile());
	CActionApp::Act()->CloseSource();
	if (BytesRead)
		m_InFileSize = BytesRead;
	m_pCompilerParser = pParse;
	//----------------------------
	LineCount = CountLines();
	m_ppLineStart = new char* [LineCount + 100];
	memset(m_ppLineStart, 0, sizeof(char*) * (LineCount + 100));
	MarkStartOfLines();
	return rV;
}

void CParser::CLexer::MarkStartOfLines()
{
	int i = 0;		// Line Start index/
	int j = 1;		// File Buffer index

	m_ppLineStart[0] = m_pFileBuffeer;
	while (j < m_InFileSize)
	{
		if (m_pFileBuffeer[j] == '\n')
		{
			m_ppLineStart[i++] = &m_pFileBuffeer[j + 1];
		}
		j++;
	}
}

int CParser::CLexer::CountLines()
{
	int LineCount = 0;
	int i = 0;
	while (i < m_InFileSize)
	{
		if (m_pFileBuffeer[i] == '\n')
			LineCount++;
		i++;
	}
	m_LineCount = LineCount;
	return LineCount;
}

CSymbol* CParser::CLexer::CheckForLocalVariable(const char* pName)
{
	CSymbol* pSym = nullptr;

	if (strcmp(pName, "la") == 0)
	{
		int bp = 0;
	}
	if (GetMainParser()->GetCurrentProc())
	{
		if (GetMainParser()->GetCurrentProc()->GetPrivateSymTab())
		{
			pSym = (CSymbol*)GetMainParser()->GetCurrentProc()->GetPrivateSymTab()->FindSymbol(pName, CBin::BinType::ANY, TypeSpec::LOCAL_SCOPE);
		}
	}
	return pSym;
}

CSymbol* CParser::CLexer::CheckForParameterVariable(const char* pName)
{
	CSymbol* pSym = nullptr;
	if (GetMainParser()->GetCurrentProc())
	{
		if (GetMainParser()->GetCurrentProc()->GetHead(CBin::SubList::PARAMETERS))
		{
			pSym = (CSymbol*)GetMainParser()->GetCurrentProc()->Find(
				pName, 
				CBin::BinType::ANY, 
				CBin::SubList::PARAMETERS
			);
		}
	}
	return pSym;
}

int CParser::CLexer::LexGet()
{
	int c = EOF;

	if (m_FileIndex < m_InFileSize)
	{
		c = m_pFileBuffeer[m_FileIndex++];
		if (c == '\n')
		{
			m_Line++;
			m_Col = 0;
			fprintf(CActionApp::Act()->LogFile(), "Lexer: Line %d\n", m_Line);
			if(m_Line == 163)
			{
				int bp = 0;
			}
		}
		else
			m_Col++;
	}
	else
	{
		c = EOF;
	}
	return c;
}

int CParser::CLexer::LexLook(int index)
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

void CParser::CLexer::LexUnGet(int c)
{
	if (m_FileIndex > 0)
	{
		if (m_pFileBuffeer[m_FileIndex - 1] == '\n')
		{
			m_Line--;
			//m_Col = ???
		}
		else
			m_Col--;
		m_FileIndex--;
	}
}

bool CParser::CLexer::IsValidHexNumber(int c)
{
	bool IsValid = false;

	switch (c)
	{
	case '0': case '1': case '2': case '3': case '4':
	case '5': case '6': case '7': case '8': case '9':
	case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
	case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
		IsValid = true;
		break;
	}
	return IsValid;
}

bool CParser::CLexer::IsValidNumber(int c)
{
	bool IsValid = false;

	switch (c)
	{
	case '0': case '1': case '2': case '3': case '4':
	case '5': case '6': case '7': case '8': case '9':
		IsValid = true;
		break;
	}
	return IsValid;
}

bool CParser::CLexer::IsValidNameFirstChar(int c)
{
	bool IsValid = false;

	if (isalpha(c) || c == '_')
		IsValid = true;
	return IsValid;;
}

bool CParser::CLexer::IsValidNameChar(int c)
{
	bool IsValid = false;

	if (isalnum(c) || c == '_')
		IsValid = true;
	return IsValid;;
}

bool CParser::CLexer::IsWhiteSpace(int c)
{
	bool IsValid = false;

	switch (c)
	{
	case '\n':
	case '\r':
	case '\t':
	case ' ':
		IsValid = true;
		break;;
	}
	return IsValid;
}

bool CParser::CLexer::IsValidAssignmentOperator(int c)
{
	bool IsValid = false;

	switch (c)
	{
	case '+':
	case '-':
	case '*':
	case '/':
	case 'M':
	case '&':
	case '%':
	case '!':
	case 'X':
	case 'L':
	case 'R':
		IsValid = true;
	}
	return IsValid;
}

Token CParser::CLexer::Lex()
{
	bool Loop = true;
	bool auxLoop = true;
	int c = 0, c1 = 0, c2 = 0;
	Token TokenValue = Token(0);
	CBin* pSym = 0;
	const char* pLookaheadTokenString = 0;
	static Token PreviousSymbolType = Token::NONE;

	m_LexBuffIndex = 0;
	m_pLexSymbol = 0;
	while (Loop)
	{
		c = LexGet();
		switch (c)
		{
		case EOF:
			TokenValue = Token::ENDOFFILE;
			Loop = false;
			break;
		case '\n':	//white space
		case '\r':	//more white space
		case '\t':
			[[fallthrough]];
		case ' ':
			break;
		case '0': case '1': case '2': case '3': case '4':
		case '5': case '6': case '7': case '8':
			[[fallthrough]];
		case '9':
			//Decimal Number
			m_aLexBuff[m_LexBuffIndex++] = c;
			auxLoop = true;
			while (auxLoop)
			{
				c = LexGet();
				if (IsValidNumber(c))
					m_aLexBuff[m_LexBuffIndex++] = c;
				else
					auxLoop = false;
			}
			m_aLexBuff[m_LexBuffIndex] = 0;
			m_LexValue = atoi(m_aLexBuff);
			LexUnGet(c);
			Loop = false;
			TokenValue = Token::NUMBER;
			break;
		case '$':	//Hexadecimal Number
			auxLoop = true;
			while (auxLoop)
			{
				c = LexGet();
				if (IsValidHexNumber(c))
					m_aLexBuff[m_LexBuffIndex++] = c;
				else
					auxLoop = false;
			}
			m_aLexBuff[m_LexBuffIndex] = 0;
			m_LexValue = strtol(m_aLexBuff, NULL, 16);
			LexUnGet(c);
			Loop = false;
			TokenValue = Token::NUMBER;
			break;
		case '=':	//assignment operators
			c = LexGet();
			if (IsWhiteSpace(c) || c != '=')
			{
				TokenValue = Token('=');
				Loop = false;
				LexUnGet(c);
			}
			else
			{
				c = LexGet();
				if (IsValidAssignmentOperator(c))
				{
					switch (c)
					{
					case '+':
						TokenValue = Token::ASSIGN_ADD;
						break;
					case '-':
						TokenValue = Token::ASSIGN_SUB;
						break;
					case '*':
						TokenValue = Token::ASSIGN_SUB;
						break;
					case '/':
						TokenValue = Token::ASSIGN_DIV;
						break;
					case 'M':
						//throw away next two characters
						LexGet();
						LexGet();
						TokenValue = Token::ASSIGN_MOD;
						break;
					case '&':
						TokenValue = Token::ASSIGN_AND;;
						break;
					case '%':
						TokenValue = Token::ASSIGN_OR;
						break;
					case '!':
						TokenValue = Token::ASSIGN_XOR;
						break;
					case 'X':
						TokenValue = Token::ASSIGN_XOR;;
						//throw away next two characters
						LexGet();
						LexGet();
						break;
					case 'L':
						//throw away next two characters
						LexGet();
						LexGet();
						TokenValue = Token::ASSIGN_LSH;
						break;
					case 'R':
						//throw away next two characters
						LexGet();
						LexGet();
						TokenValue = Token::ASSIGN_RSH;
						break;
					}
				}
			}
			Loop = false;
			break;
		case ':':	// Label
		case '[':
		case ']':
		case '(':
		case ')':
		case'{':	// begin ASM block
		case '}':	// end ASM block
		case '+':	//add
		case '-':	//sub
		case '*':	//mul
		case '!':	//XOR
		case '&':	//Bitwise AND
		case '%':	//Bitwise OR
		case '#':	//Not Equal/Immediate Data
		case '@':	//Address of
		case '^':	//Pointer dereference - PL65 'NOT'
			[[fallthrough]];
		case ',':
			TokenValue = Token(c);
			Loop = false;
			break;
		case '"':	// STRING
			auxLoop = true;
			while (auxLoop)
			{
				c = LexGet();
				if (c == '"')
					auxLoop = false;
				else
				{
					m_aLexBuff[m_LexBuffIndex++] = c;
				}
			}
			m_aLexBuff[m_LexBuffIndex++] = 0;
			Loop = false;
			TokenValue = Token::STRING;
			break;
		case '>':	//Greader Than
			c = LexGet();
			if (c == '=')
				TokenValue = Token::GTEQ;
			else
			{
				TokenValue = Token('>');
				LexUnGet(c);
			}
			Loop = false;
			break;
		case '<':	//Less Than
			c = LexGet();
			if (c == '>')
				TokenValue = Token('#');
			else if (c == '=')
				TokenValue = Token::LTEQ;
			else
			{
				TokenValue = Token('<');
				LexUnGet(c);
			}
			Loop = false;
			break;
		case '.':
			if (PreviousSymbolType == Token::RECORDTYPE)
			{
				TokenValue = Token('.');
				Loop = false;
			}
			else
			{
				//-------------------------------
				// Look ahead just a tiny bit
				//-------------------------------
				c1 = LexLook(0);
				c2 = LexLook(1);
				if (!IsValidNameChar(c2))
				{
					switch (c1)
					{
					case 'A':	//accumulator
						TokenValue = Token::AREG;
						IncFileIndex(1);
						break;
					case 'P':	//proecssor status
						TokenValue = Token::PSREG;
						IncFileIndex(1);
						break;
					case 'S':	// stack pointer
						TokenValue = Token::SPREG;
						IncFileIndex(1);
						break;
					case 'X':	// X index register
						TokenValue = Token::XREG;
						IncFileIndex(1);
						break;
					case 'Y':	// Y index register
						TokenValue = Token::YREG;
						IncFileIndex(1);
						break;
					case 'C':	// carry flag
						TokenValue = Token::CARRY;
						IncFileIndex(1);
						break;
					case 'D':
						TokenValue = Token::DECIMAL_MODE;
						IncFileIndex(1);
						break;
					case 'I':	// interrupt flag
						TokenValue = Token::IRQENABLE;
						IncFileIndex(1);
						break;
					case 'N':	// negative flag
						TokenValue = Token::NEG;
						IncFileIndex(1);
						break;
					case 'O':
						TokenValue = Token::OVERFLOW;
						IncFileIndex(1);
						break;
					case 'Z':
						TokenValue = Token::ZERO;
						IncFileIndex(1);
						break;
					case '*':
						//-------------------------------------
						// 	Unfortunately, this has a conflict with the meaning
						// of Multiply, so I had to make the current location
						//	Symbol be '.*' : (
						//-------------------------------------
						TokenValue = Token::CUR_LOC;
						IncFileIndex(1);
						break;
					default:
						TokenValue = Token('.');
						break;
					}
					Loop = false;
				}
				else
				{
					TokenValue = Token('.');
				}
			}
			Loop = false;
			break;
		case '/':
			if (LexLook(0) == '/')	//comment?
			{
				auxLoop = true;
				while (auxLoop)
				{
					c = LexLook(0);
					if (c == '\n')
					{
						auxLoop = false;
					}
					c = LexGet();
				}
			}
			else
			{
				TokenValue = Token(c);
				Loop = false;
			}
			break;
		case ';':	// Comment
			auxLoop = true;
			while (auxLoop)
			{
				c = LexGet();
				if (c == '\n')
				{
					auxLoop = false;
				}
			}	// No need for Loop = false here
			break;
		case '\'':
			m_LexValue = LexGet();
			if (LexLook(0) == '\'')
				c = LexGet();
			TokenValue = Token::CHAR_CONSTANT;
			Loop = false;
			break;
		default:	//Keywords and Identifiers
			m_aLexBuff[m_LexBuffIndex++] = c;
			auxLoop = true;
			while (auxLoop)
			{
				c = LexGet();
				if (IsValidNameChar(c))
				{
					m_aLexBuff[m_LexBuffIndex++] = c;
				}
				else
				{
					auxLoop = false;
					m_aLexBuff[m_LexBuffIndex] = 0;
					LexUnGet(c);
				}
			}	//END OF collecting characters for word
			//---------------------------------
			// First check to see if it is a
			// Keyword
			//---------------------------------
			TokenValue = LookupKeyword(m_aLexBuff);
			if (int(TokenValue))
			{
				//--------------------------
				// Keyword has matched
				// 
				// We need to check to see
				// if it is a compiler
				// directive
				//--------------------------
				KeyWord* pKW = FindKeyword(TokenValue);
				// Found a matching keyword
				// Check if it's a compiler directive
				if (pKW->m_KeyWordType == KeyWord::KeyWordType::COMPILER_DIRECTIVE)
				{
					bool bDirectiveLoop = true;

					while (bDirectiveLoop)
					{
						switch (TokenValue)
						{
						case Token::INCLUDE:
							// Handle include directive
							GetSubParse()->Parse(TokenValue);
							TokenValue = m_LookAheadToken;
							break;
						case Token::DEFINE:
							// Handle define directive
							GetSubParse()->Parse(TokenValue);
							TokenValue = m_LookAheadToken;
							break;
						case Token::SET:
							// Handle set directive
							GetSubParse()->Parse(TokenValue);
							TokenValue = m_LookAheadToken;
							break;
						default:
							bDirectiveLoop = false;
							break;
						}
					}	// end of while(bDirectiveLoop)

					//--------------------------
					// All Done
					//--------------------------
					Loop = false;
				}
				else
				{
					//--------------------------
					// Not a compiler directive,
					// just a normal keyword
					//--------------------------
					Loop = false;
				}
			}
			else
			{
				//-------------------------------------
				// NOT a keyword.
				// Is it an Identifier?
				// 
				// If the parser is working on a 
				// proceedure/interrupt/function,
				// then we need to check if the
				// Identifier is a local variable, or
				// a passed parameter.
				//-------------------------------------
				if (GetMainParser()->GetCurrentProc())
				{
					//-----------------------------
					// We are working on a 
					// proceedure/interrupt/function
					// Check Local Variables first,
					// they have priority over
					// global symbols
					//-----------------------------
					if (strcmp("la", m_aLexBuff) == 0)
					{
						int bp = 0;
					}
					if(m_pLexSymbol = CheckForLocalVariable(m_aLexBuff))
					{
						TokenValue = m_pLexSymbol->GetToken();
						PreviousSymbolType = TokenValue;
					}
					else if (m_pLexSymbol = CheckForParameterVariable(m_aLexBuff))
					{
						TokenValue = m_pLexSymbol->GetToken();
						PreviousSymbolType = TokenValue;
					}
				}
				//-----------------------------
				// If the symbol is not a
				// local variable or parameter,
				// check the global symbol
				// table
				//-----------------------------
				if (!m_pLexSymbol)
				{
					m_pLexSymbol = (CSymbol*)LookupSymbol(m_aLexBuff);
					if (m_pLexSymbol)
					{
						TokenValue = m_pLexSymbol->GetToken();
						PreviousSymbolType = TokenValue;
						Loop = false;
					}
					else
					{
						//-------------------------------------
						// Identifier is New/Undefined
						//-------------------------------------
						m_pLexSymbol = new CSymbol;
						m_pLexSymbol->Create();
						TokenValue = Token::IDENT;
						m_pLexSymbol->SetName(GetLexBuffer());
						Loop = false;
					}
				}
				else
				{
					Loop = false;
				}
			}
			break;	// end of default:
		}
	} //end of while(Loop)
	if (TokenValue == Token(0))
	{
		fprintf(CActionApp::Act()->LogFile(), "TokenValue = 0\n");
		fprintf(CActionApp::Act()->LogFile(), "Line:%d  Col:%d\n", GetLineNumber(), GetColumn());
		fprintf(CActionApp::Act()->LogFile(), "LexBuffer: %s\n", GetLexBuffer());
 		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);

	}
	return TokenValue;
}

CBin* CParser::CLexer::LookupSymbol(const char* pName)
{
	return GetSymTab()->FindSymbol(pName, CBin::BinType::ANY, TypeSpec::NONE);
}

Token CParser::CLexer::LookupKeyword(const char* pKeyword)
{
	Token Toke;

	Toke = KeyWordsLUT->LookupToToken(pKeyword);
	return Toke;
}

KeyWord* CParser::CLexer::FindKeyword(Token KeywordToken)
{
	int i = 0;
	bool Loop = true;
	KeyWord* pKW = 0;

	while (Loop)
	{
		if (KeyWordsLUT[i].m_TokenID == KeywordToken)
		{
			pKW = &KeyWordsLUT[i];
			Loop = 0;
		}
		else
		{
			++i;
			if (KeyWordsLUT[i].m_TokenID == Token::ENDOFTOKENS)
			{
				Loop = false;
			}
		}
	}
	return pKW;
}

Processor CParser::CLexer::LookupProcessor(Token KeywordToken)
{
	Processor AppropriateProcessor = Processor::ALL;
	int i = 0;
	bool Loop = true;

	while (Loop)
	{
		if (KeyWordsLUT[i].m_TokenID == KeywordToken)
		{
			AppropriateProcessor = KeyWordsLUT[i].m_Processor;
			Loop = 0;
		}
		else
		{
			++i;
			if (KeyWordsLUT[i].m_TokenID == Token::ENDOFTOKENS)
			{
				Loop = false;
			}
		}
	}
	return AppropriateProcessor;
}

int CParser::CLexer::LookupOpcode(Token OpcodeToken)
{
	int OpCode = 0;
	int i;
	bool Loop = true;

	for (i = 0; KeyWordsLUT[i].m_OpCode >= 0 && Loop; ++i)
	{
		if (KeyWordsLUT[i].m_TokenID == OpcodeToken)
		{
			Loop = false;
			OpCode = KeyWordsLUT[i].m_OpCode;
		}
	}
	return OpCode;
}

int CParser::CLexer::MakeOpcode(Token OpCodeToken, AdrModeType AddressMode)
{
	int OpCode;
	KeyWord* pK;

	pK = FindKeyword(OpCodeToken);
	OpCode = pK->m_OpCode;
	OpCode += pK->FindInc(AddressMode);
	return OpCode;
}

int CParser::CLexer::GetOpcode(Token OpCodeToken)
{
	int OpCode = -1;	//indicates error
	int i = 0;
	bool Loop = true;

	while (KeyWordsLUT[i].m_TokenID != Token::ENDOFTOKENS && Loop)
	{
		if (KeyWordsLUT[i].m_TokenID == OpCodeToken)
		{
			OpCode = KeyWordsLUT[i].m_OpCode;
			Loop = false;
		}
		else
			++i;
	}
	return OpCode;
}

//-------------------------------
// SubParse Methods
//-------------------------------

CParser::SubParse::SubParse()
{

}

CParser::SubParse::~SubParse()
{
}

bool CParser::SubParse::Create()
{
	bool rV = true;

	return rV;
}

bool CParser::SubParse::Parse(Token TokenVal)
{
	CParser::m_LookAheadToken = TokenVal;
	SubParser();
	return true;
}

//-------------------------------
// Sub Parsing Methods
//-------------------------------

void CParser::SubParse::SubParser()
{
	switch (CParser::m_LookAheadToken)
	{
	case Token::SET:
		Set();
		break;
	case Token::DEFINE:
		Define();
		break;
	case Token::INCLUDE:
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::UNEXPECTED_TOKEN);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::SubParser: Line %d: Expected Compiler Directive, Found %s\n",
			CParser::GetLexer()->GetLineNumber(),
			CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken)
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
}
//-------------------------------

void CParser::SubParse::Set()
{
	//----------------------------------------
	//	Set		->Section Set_1;
	//	Set_1	-> 'SET' SetObjects Section Set_1
	//			-> .
	//			;
	//----------------------------------------
	bool Loop = true;

	fprintf(CActionApp::Act()->LogFile(), "CParser::SubParser::Set: Line %d: Lookahead Token = %s\n",
		CParser::GetLexer()->GetLineNumber(),
		CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken));
	switch (CParser::m_LookAheadToken)
	{
	case Token::SET:
		CParser::GetParser()->Expect(Token::SET);
		SetObjects();
		break;
	default:
		Loop = false;
		break;
	}
	fprintf(CActionApp::Act()->LogFile(), "Exit CParser::SubParser::Set: Line %d: Lookahead Token = %s\n",
		CParser::GetLexer()->GetLineNumber(),
		CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken));
}

void CParser::SubParse::SetObjects()
{
	//--------------------------------------------
	//	SetObjects	-> .
	//				;	
	//--------------------------------------------
	char* pLookaheadTokenString = 0;
	CSection* pSection = 0;

	fprintf(CActionApp::Act()->LogFile(), "CParser::SubParser::SetObjects: Line %d: Lookahead Token = %s\n",
		CParser::GetLexer()->GetLineNumber(),
		CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken));
	pLookaheadTokenString = new char[256];
	switch (CParser::m_LookAheadToken)
	{
	case Token::PROCESSOR:
		Processor();
		break;
	case Token::SECTION:
		CParser::GetParser()->Expect(Token::SECTION);
		strcpy_s(pLookaheadTokenString, 256, CParser::GetLexer()->GetLexBuffer());
		CParser::GetParser()->Expect(Token::STRING);
		pSection = CParser::GetParser()->FindSection(pLookaheadTokenString);
		if (pSection)
		{
			CParser::GetParser()->SetCurrentSection(pSection);
		}
		else
		{
			fprintf(stderr, "CParser::SubParser::SetObjects: Line %d: Section %s not found\n",
				CParser::GetLexer()->GetLineNumber(),
				pLookaheadTokenString);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		}
		break;
	default:
		break;
	}
	delete[] pLookaheadTokenString;
}

//-------------------------------

void CParser::SubParse::Section()
{
	//----------------------------------------
	// Section			-> Define Section_1;
	// 
	// Section_1		-> 'SECTION' SectionName Define Section_1
	//					-> .
	//					;
	//----------------------------------------
	bool bLoop = true;

	fprintf(CActionApp::Act()->LogFile(), "CParser::SubParser::Section: Line %d: Lookahead Token = %s\n",
		CParser::GetLexer()->GetLineNumber(),
		CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken));
	switch (CParser::m_LookAheadToken)
	{
	case Token::SECTION:
		CParser::GetParser()->Expect(Token::SECTION);
		SectionName();
		break;
	default:
		bLoop = false;
		break;
	}
	fprintf(CActionApp::Act()->LogFile(), "Exit CParser::SubParser::Section: Line %d: Lookahead Token = %s\n",
		CParser::GetLexer()->GetLineNumber(),
		CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken));
}

void CParser::SubParse::SectionName()
{
	//--------------------------------------------
	// SectionName		->SectionDef SectionName_1;
	// SectionName_1	-> 'STRING' SectionDef
	//					-> .
	//					;
	//--------------------------------------------
	CParser::GetParser()->Expect(Token::STRING);
	SectionDef();
}

void CParser::SubParse::SectionDef()
{
	//--------------------------------------------
	// SectionDef		-> '[' SectionAtrbutesList
	//					-> .
	//					;
	//--------------------------------------------
	switch (CParser::m_LookAheadToken)
	{
	case Token('['):
		CParser::GetParser()->Expect(Token('['));
		SectionAtrbutesList();
		break;
	default:
		fprintf(stderr, "CParser::SubParser::SectionDef: Line %d: Expected '[', Found %s\n",
			CParser::GetLexer()->GetLineNumber(),
			CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken));
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	}
}

void CParser::SubParse::SectionAtrbutesList()
{

	//--------------------------------------------
	// SectionAtrbutesList	-> SectionAttributes SectionAtrbutesList_1;
	// SectionAtrbutesList_1	-> ']' 
	//							-> ',' SectionAttributes SectionAtrbutesList_1
	//							-> .
	//							;
	//--------------------------------------------
	bool bLoop = true;

	SectionAttributes();
	while (bLoop)
	{
		switch (CParser::m_LookAheadToken)
		{
		case Token(']'):
			//-------------------------------
			// Do not expect the ']' here,
			// it will be handled by the 
			// caller...sort of.
			// -------------------------------
			CParser::GetParser()->Expect(Token(']'));
			bLoop = false;
			break;
		case Token(','):
			CParser::GetParser()->Expect(Token(','));
			SectionAttributes();
			break;
		default:
			SectionAttributes();
			break;
		}
	}
}

void CParser::SubParse::SectionAttributes()
{
	//----------------------------------------
	// SectionAtributes	-> 'START' '=' 'NUMBER' 
	//					-> 'SIZE' '=' 'NUMBER' 
	//					-> 'MODE' '=' Modes 
	//					-> 'ZEROPAGE' '=' AddressSize 
	//					;
	//----------------------------------------
	switch (CParser::m_LookAheadToken)
	{
	case Token::START:
		CParser::GetParser()->Expect(Token::START);
		CParser::GetParser()->Expect(Token('='));
		CParser::GetParser()->Expect(Token::NUMBER);
		break;
	case Token::SIZE:
		CParser::GetParser()->Expect(Token::SIZE);
		CParser::GetParser()->Expect(Token('='));
		CParser::GetParser()->Expect(Token::NUMBER);
		break;
	case Token::MODE:
		CParser::GetParser()->Expect(Token::MODE);
		CParser::GetParser()->Expect(Token('='));
		Modes();
		break;
	case Token::PAGEZERO:
		CParser::GetParser()->Expect(Token::PAGEZERO);
		CParser::GetParser()->Expect(Token('='));
		AddressSize();
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::UNEXPECTED_TOKEN);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::SubParser::SectionAttributes: Line %d: Expected Section Attribute, Found %s\n",
			CParser::GetLexer()->GetLineNumber(),
			CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken)
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
}

void CParser::SubParse::AddressSize()
{
	//----------------------------------------
	// AddressSize		-> 'TRUE'
	//					-> 'FALSE'
	//					;
	//----------------------------------------
	switch (CParser::m_LookAheadToken)
	{
	case Token::TRUE:
		CParser::GetParser()->Expect(Token::TRUE);
		break;
	case Token::FALSE:
		CParser::GetParser()->Expect(Token::FALSE);
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::UNEXPECTED_TOKEN);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::SubParser::AddressSize: Line %d: Expected Address Size, Found %s\n",
			CParser::GetLexer()->GetLineNumber(),
			CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken)
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
}

void CParser::SubParse::Modes()
{
	//----------------------------------------
	// Modes			-> 'READ_ONLY'
	//					-> 'READ_WRITE'
	//					;
	//----------------------------------------
	switch (CParser::m_LookAheadToken)
	{
	case Token::READ_ONLY:
		CParser::GetParser()->Expect(Token::READ_ONLY);
		break;
	case Token::READ_WRITE:
		CParser::GetParser()->	Expect(Token::READ_WRITE);
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::UNEXPECTED_TOKEN);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::SubParser::Modes: Line %d: Expected Mode Type, Found %s\n",
			CParser::GetLexer()->GetLineNumber(),
			CParser::GetLexer()->LookupTokenToString(CParser::m_LookAheadToken)
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
}

//-------------------------------

void CParser::SubParse::Define()
{
	//----------------------------------------
	// Define	->Processor Define_1;
	// Define_1	-> 'DEFINE' DefList Processor Define_1
	//			-> .
	//			;
	//----------------------------------------

	switch (CParser::m_LookAheadToken)
	{
	case Token::DEFINE:
		CParser::GetParser()->Expect(Token::DEFINE);
		DefineObjects();
		break;
	default:
		break;
	}
}

void CParser::SubParse::DefineObjects()
{
	switch (CParser::m_LookAheadToken)
	{
	case Token::SECTION:
		CParser::GetParser()->Expect(Token::SECTION);
		SectionName();
		break;
	default:
		break;
	}
}

void CParser::SubParse::DefList()
{
	//----------------------------------------
	// DefList		->Def DefList_1;
	// DefList_1	-> ',' Def DefList_1
	//				-> .
	//				;
	//----------------------------------------
}

void CParser::SubParse::Def()
{
	//----------------------------------------
	// Def		-> Ident Def_1;
	// Def_1	-> '=' DefMacros
	//			-> .
	//			;
	//----------------------------------------
	Ident();
	switch (CParser::m_LookAheadToken)
	{
	case Token('='):
		CParser::GetParser()->Expect(Token('='));
		DefMacro();
		break;
	default:
		break;
	}
}

void CParser::SubParse::DefMacro()
{
	//----------------------------------------
	// DefMacros	-> 'IDENT'
	//				-> 'STRING'
	//				-> 'NUMBER'
	//				-> .
	//				;
	//----------------------------------------
	switch (CParser::m_LookAheadToken)
	{
	case Token::IDENT:
		CParser::GetParser()->Expect(Token::IDENT);
		break;
	case Token::STRING:
		CParser::GetParser()->Expect(Token::STRING);
		break;
	case Token::NUMBER:
		CParser::GetParser()->Expect(Token::NUMBER);
		break;
	default:
		break;
	}
}

void CParser::SubParse::Ident()
{
	//----------------------------------------
	// Ident		-> 'IDENT'
	//				-> .
	//				;
	//----------------------------------------
	CParser::GetParser()->Expect(Token::IDENT);
}


//-------------------------------

void CParser::SubParse::Processor()
{
	//----------------------------------------
	// Processor	-> 'W65C02'
	//				-> 'R6502'
	//				-> 'W65C816'
	//					;
	//----------------------------------------
	switch (CParser::m_LookAheadToken)
	{
	case Token::W65C02:
		CParser::GetParser()->Expect(Token::W65C02);
		break;
	case Token::R6502:
		CParser::GetParser()->Expect(Token::R6502);
		break;
	case Token::W65C816:
		CParser::GetParser()->Expect(Token::W65C816);
		break;
	default:
		break;
	}
}


//-------------------------------------
// Compiler Parser Methods
//-------------------------------------

CParser::CParser()
{
	m_Processor = Processor::R6502;
	m_Recursion = 0;
	m_Bump = 0;
	m_LookAheadToken = Token(0);
	m_pLinkerScript = 0;
	m_pCurrentSection = 0;
	m_pHead = 0;
	m_pTail = 0;
	m_pCurrentProceedure = 0;
	m_pParser = this;
	m_pLexer = &m_MainLexer;
	m_pSubParse = &m_SubParser;
	m_pCurrentTypeDef = 0;
}

CParser::~CParser()
{
}

bool CParser::Create()
{
	bool rV = true;
	CSection* pSec = 0;
	CSettings* pSettings = 0;
	FILE* pIn = 0;

	try 
	{
		m_MainLexer.Create(this);
		GetAstTree()->Create();
		//-----------------------------------
		// Initialize Default Sections
		//-----------------------------------
		pSettings = new CSettings;
		pSettings->Create();
		pSettings->Run();
		PrintSections();
		m_pCurrentSection = (CSection*)GetLexer()->GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		m_pLinkerScript = new CLinker;
		m_pLinkerScript->Create();
		//-----------------------------------
		// Create Code Generation Utillities
		//-----------------------------------
		CActionApp::Act()->GetCodeGen()->Create(16, FindSection("PAGEZERO"));
		if (LogFile())
			fprintf(LogFile(), "Parser Created\n");
	}
	catch (Exception& BooBoo)
	{
		fprintf(stderr, "Catch 1\n");
		fprintf(CActionApp::Act()->LogFile(),
			"CParser::Create Compiler ERROR: %s SubType:%s: %s\n",
			Exception::FindExceptionTypeString(BooBoo.GetXCeptType()),
			Exception::FindExceptionSubTypeString(BooBoo.GetExceptionSubType()),
			BooBoo.GetErrorString()
		);
		CActionApp::Act()->CloseAll();
		CActionApp::Act()->Exit(EXITCODE_EXCEPTION);
	}
	return true;
}

void CParser::SetCurrentSection(CSection* pSection)
{
	m_pCurrentSection = pSection;
	fprintf(CActionApp::Act()->LogFile(), "Switching to Section:%s\n", pSection->GetName());
}

FILE* CParser::LogFile()
{
	return CActionApp::Act()->LogFile();
}

CAstNode* CParser::Run()
{
	//-------------------------------------
	// Run
	// Run the parser and catch exceptions
	//-------------------------------------
	CAct65ROOT* pRoot = 0;
	CAstNode* pN = 0;
	FILE* ErrorDest = 0;

	if (LogFile())
		ErrorDest = LogFile();
	else
		ErrorDest = stderr;
	try {
		NextPass();	// Generate AST
		fprintf(stderr, "Generate Abstract Syntax Tree\n");
		pRoot = (CAct65ROOT*)GetAstTree()->GetRootNode();	//???????
		pRoot = new CAct65ROOT;
		pRoot->Create(0,0);
		GetAstTree()->SetRootNode(pRoot);
		m_LookAheadToken = GetLexer()->Lex();
		pN = Action65();
		pRoot->SetChild(pN);
		GetSymTab()->PrintTable(LogFile());
		GetAstTree()->Print(LogFile());
		//----------------------------------------------------------------
		NextPass();	// AST optimization
		fprintf(stderr, "Optimize Abstract Syntax Tree\n");
		fflush(CActionApp::Act()->LogFile());
//		GetAstTree()->Optimize();
//		GetAstTree()->Print(LogFile());
		NextPass();	// Generate Code
		fprintf(stderr, "Generate Code\n");
		GetAstTree()->Process(NULL);	//generate code
		//----------------------------------------------------------------
		NextPass();	//Generate Listing
		fprintf(stderr, "Generate Listing\n");
		ProgramEmitSections();
		fflush(CActionApp::Act()->LogFile());
		ProgramListing();
		CActionApp::Act()->Exit(EXITCODE_SUCCESS);
		NextPass();	//Create Output file
		GetLexer()->GetSymTab()->PrintTable(LogFile());
		fprintf(stderr, "Lines Compiled:%d\n", GetLexer()->GetLineNumber());
		fprintf(LogFile(), "Lines Compiled:%d\n", GetLexer()->GetLineNumber());
	}
	catch (Exception& BooBoo)
	{
		fprintf(stderr, "Catch 2\n");
		fprintf(CActionApp::Act()->LogFile(),
			"PARSER ERROR: %s SubType:%s: %s\n",
			Exception::FindExceptionTypeString(BooBoo.GetXCeptType()),
			Exception::FindExceptionSubTypeString(BooBoo.GetExceptionSubType()),
			BooBoo.GetErrorString()
		);
		CActionApp::Act()->CloseAll();
		CActionApp::Act()->Exit(EXITCODE_EXCEPTION);
	}
	return pRoot;
}


//**********************************************
// Expect
//
// This function is used to check that we get
// the token that we Expect.
//
// parameters:
//	Lookahead..Current lookahead token
//	token....this is the token we Expect
// return value:
//	reutns the next Lookahead token (>0)
//	reutnrs 0 or negative if we did not get what we Expected
//*********************************************

CSection* CParser::FindSection(const char* pSectionName)
{
	CSection* pSection = 0;
	CSection* pSec = GetSectionHead();
	bool Loop = true;

//	printf("\nCParser::FindSection: Looking for Section:%s\n", pSectionName);
	while (pSec && Loop)
	{
//		printf("CParser::FindSection: Checking Section:%s\n", pSec->GetName());
		if (strcmp(pSec->GetName(), pSectionName) == 0)
		{
			pSection = pSec;
			Loop = false;
		}
		else
			pSec = pSec->GetNextSection();
	}
	if (!pSection)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::SECTION_UNDEFINED);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::FindSection: Line %d: Undefined Section %s\n",
			GetLexer()->GetLineNumber(),
			pSectionName
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
	}
	return pSection;
}

void CParser::AddSection(CSection* pSection)
{
	//----------------------
	// Add section to Section
	// list and the symbol
	// table
	//----------------------
	if (GetSectionHead())
	{
		pSection->SetNextSection(GetSectionHead());
		GetSectionHead()->SetPrevSection(pSection);
		SetSectionHead(pSection);
	}
	else
	{
		SetSectionHead(pSection);
		SetSectionTail(pSection);
	}
	GetLexer()->GetSymTab()->AddSymbol(pSection, CBin::BinType::SECTION, TypeSpec::GLOBAL_SCOPE);
}

void CParser::PrintSections()
{
	CSection* pSec = 0;
	char* pSO = 0;
	int size = 0, ls = 0;

	size = 8192;
	pSO = new char[size];
	pSec = GetSectionHead();
	while (pSec)
	{
		pSec->Print(pSO, size, 2, 0);
		fprintf(LogFile(), "%s\n", pSO);
		pSec = (CSection * )pSec->GetNextSection();
	}
	delete[] pSO;
}

void CParser::Expect(Token Expected)
{
	char* pExpectedToken = 0;
	char* pLookaheadToken = 0;
	int number = 0;

	if (Accept(Expected))
		m_LookAheadToken = GetLexer()->Lex();
	else
	{
		pExpectedToken = (char*)GetLexer()->LookupTokenToString(Expected);
		pLookaheadToken = (char*)GetLexer()->LookupTokenToString(m_LookAheadToken);
		ThrownException.SetXCeptType(Exception::ExceptionType::UNEXPECTED_TOKEN);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::Expect: Line %d: Unexpected Token:Got %s Expected %s\n",
			GetLexer()->GetLineNumber(),
			pLookaheadToken,
			pExpectedToken
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
	}
}

//********************************************
// Accept
//
// This function compares the token you want
// versus the token that is current.  If they
// match, then we get another token.
// If not, then just return.
//
// parameter:
//	Lookahead..The current lookahead token
//	token.....this is the token we want
//
// return value:
//	returns the new token value (>0)
//	returns 0 or negative if we don't get the token we want
//**********************************************

bool CParser::Accept(Token Expected)
{
	bool rv = false;

	if (Expected == m_LookAheadToken)
		rv = true;
	return rv;
}


//---------------------------------
// Parsing Methods
//---------------------------------
// Program Structure
//---------------------------------

CAstNode* CParser::Action65()
{
	//--------------------------------------------
	//	Action65->Modules;
	//--------------------------------------------
	CAstNode* pNode;

	pNode = Modules();
	return pNode;
}

CAstNode* CParser::Modules()
{
	//--------------------------------------------
	//	Modules		->Set Modules_1;
	//	Modules_1	-> 'MODULE' Set Modules_1
	//				-> 'ASM' InlineAssBlock Set Modules_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = SysDecl();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::MODULE:
			Expect(Token::MODULE);
			pN = new CAct65Module;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*) GetSymTab()->FindSymbol(
					"NONE",
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = SysDecl();
			pChild = pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pChild);
			//---------------------------------------
			pChild = SysDecl();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		case Token::ASMMODULE:
			Expect(Token::ASMMODULE);
			pN = new CAct65AsmModule;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"NONE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = InlineAssBlock();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//---------------------------------------
			pChild = SysDecl();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		case Token::EOL:
			Loop = false;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//------------------------------------------
// Statements
//------------------------------------------


CAstNode* CParser::Statements()
{
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;
	bool Loop = true;

	pN = new CAct65Statements;
	pN->Create(
		GetLine(),
		GetSourceLine(GetLine()), 
		GetCurrentProc(), 
		(CSection*) GetSymTab()->FindSymbol(
			"CODE",
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pChild = Call();
	pN->SetChild(pChild);
	return pN;
}

//------------------------------------------
// Proceedure Calls
//------------------------------------------

CAstNode* CParser::Call()
{
	//--------------------------------------------
	//	Call	->ForStmt ProcCall_1;
	//	ProcCall_1	-> 'PROC_IDENT' ProcParams ForStmt ProcCall_1
	//				-> 'FUNC_IDENT' ProcParams ForStmt ProcCall_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = ForStmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::PROC_IDENT:
			Expect(Token::PROC_IDENT);
			pN = new CAct65ProcCall;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ProcParams();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//--------------------------------------------
			pChild = ForStmt();
			pNext = CAstNode::MakeNextList(pChild, pN);
			break;
		case Token::FUNC_IDENT:
			Expect(Token::FUNC_IDENT);
			pN = new CAct65FuncCall;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*) GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ProcParams();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//--------------------------------------------
			pChild = ForStmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::ProcParams()
{
	//--------------------------------------------
	//	ProcParams		->ProcParamsEnd ProcParams_1;
	//	ProcParams_1	->	'(' ProcParamsEnd
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = ProcParamsEnd();
	switch (m_LookAheadToken)
	{
	case Token('('):
		Expect(Token('('));
		pN = new CAct65FuncCall;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"PARAMS", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = ProcParams();
		pN->MakeNode(pChild,pNext);
		Expect(Token(')'));
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::ProcParamsEnd()
{
	//--------------------------------------------
	//	ProcParamsEnd	->ValueList ProcParamsEnd_1;
	//	ProcParamsEnd_1	-> ')'
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0;

	pNext = ValueList();
	switch (m_LookAheadToken)
	{
	case Token(')'):
		Expect(Token(')'));
		break;
	default:
		break;
	}
	return pNext;
}

//------------------------------------------------
// FOR statement
//------------------------------------------------

CAstNode* CParser::ForStmt()
{
	//--------------------------------------------
	//	ForStmt		-> IfStmt ForStmt_1;
	//	ForStmt_1	-> 'FOR' ForDOend IfStmt ForStmt_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = IfStmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::FOR:
			Expect(Token::FOR);
			pN = new CAct65FOR;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ForDOendOD();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//-------------------------------------------------
			pChild = IfStmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::ForDOendOD()
{
	//--------------------------------------------
	//	ForDOend->STEPoption ForDOend_1;
	//	ForDOend_1		-> 'DO' Statements
	//	-> 'OD';
	//--------------------------------------------
	CAstNode* pNOD = 0;
	CAstNode* pNDO = 0;
	CAstNode* pStatements = 0;
	CAstNode* pNext = 0;

	pNext = STEPoption();
	switch (m_LookAheadToken)
	{
	case Token::DO:
		Expect(Token::DO);
		pNDO = new CAct65DO;
		pNDO->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNOD = new CAct65OD;
		pNOD->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pStatements = Statements();
		pNDO = CAstNode::MakeChildList(pNDO, pStatements);
		pNDO = CAstNode::MakeChildList(pNDO, pNOD);
		pNext = CAstNode::MakeNextList(pNext, pNDO);
		Expect(Token::OD);
		break;
	default:
		break;
	}
	return pNext;;
}

CAstNode* CParser::STEPoption()
{
	//--------------------------------------------
	//	STEPoption	->ForTO STEPoption_1;
	//	STEPoption_1-> 'STEP' ArithExpr
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pNTO = 0;
	CAstNode* pNStep = 0;
	CAstNode* pNArithExpr = 0;

	pNTO = ForTO();
	switch (m_LookAheadToken)
	{
	case Token::STEP:
		Expect(Token::STEP);
		pNArithExpr = ArithExpr();
		pNStep = new CAct65ForSTEP;
		pNStep->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNStep->SetChild(pNArithExpr);
		pNTO = CAstNode::MakeNextList(pNTO, pNStep);
		break;
	default:
		break;
	}
	return pNTO;
}

CAstNode* CParser::ForTO()
{
	//--------------------------------------------
	//	ForTO	->Itterrator ForTO_1;
	//	ForTO_1	-> 'TO' ArithExpr
	//			;
	//--------------------------------------------
	CAstNode* pItterator = 0;
	CAstNode* pNTO = 0;
	CAstNode* pArithExpr = 0;

	pItterator = Itterrator();
	switch (m_LookAheadToken)
	{
	case Token::TO:
		Expect(Token::TO);
		pNTO = new CAct65ForTO;
		pNTO->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pArithExpr = ArithExpr();
		pNTO->SetChild(pArithExpr);
		pItterator = CAstNode::MakeNextList(pItterator, pNTO);
		break;
	default:
		break;
	}
	return pItterator;
}

CAstNode* CParser::Itterrator()
{
	//--------------------------------------------
	//	Itterrator		->MemoryValue Itterrator_1;
	//	Itterrator_1	-> '=' ArithExpr
	//					;
	//--------------------------------------------
	CAstNode* pMemoryValue = 0;
	CAstNode* pArithExpr = 0;

	pMemoryValue = MemoryValue();
	switch (m_LookAheadToken)
	{
	case Token('='):
		Expect(Token('='));
		pArithExpr = ArithExpr();
		pMemoryValue->SetChild(pArithExpr);
		break;
	default:
		break;
	}
	return pMemoryValue;
}

//-----------------------------------------------
// If Statement
//-----------------------------------------------

CAstNode* CParser::IfStmt()
{
	//--------------------------------------------
	//	IfStmt		-> WhileStmt IfStmt_1;
	//	IfStmt_1	-> 'IF' EndIF WhileStmt IfStmt_1
	//				-> .
	//				;
	//--------------------------------------------
	// I am going to be little naughty here
	// I am going to create a new type of NODE
	// called CAct65Conditional that will, I
	// hope, make the code a little cleaner
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = WhileStmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::IF:
			Expect(Token::IF);
			pN = new CAct65IF;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = EndIF();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//-------------------------------------------
			pChild = WhileStmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::EndIF()
{
	//--------------------------------------------
	//	EndIF	->ElsePart EndIF_1;
	//	EndIF_1	-> 'FI';
	//--------------------------------------------
	CAstNode* pElsePart = 0;
	CAstNode* pNFI = 0;

	pElsePart = ElsePart();
	switch (m_LookAheadToken)
	{
	case Token::FI:
		Expect(Token::FI);
		pNFI = new CAct65FI;
		pNFI->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pElsePart = CAstNode::MakeNextList(pElsePart, pNFI);
		break;
	default:
		break;
	}
	return pElsePart;
}

CAstNode* CParser::ElsePart()
{
	//--------------------------------------------
	//	ElsePart	->ElseIfPart ElsePart_1;
	//	ElsePart_1	-> 'ELSE' Statements
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pElseIfPart = 0;
	CAstNode* pNElse = 0;
	CAstNode* pStatements = 0;

	pElseIfPart = ElseIfPart();
	switch (m_LookAheadToken)
	{
	case Token::ELSE:
		Expect(Token::ELSE);
		pStatements = Statements();
		pNElse = new CAct65ELSE;
		pNElse->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNElse->SetChild(pStatements);
		pElseIfPart = CAstNode::MakeNextList(pElseIfPart, pNElse);
		break;
	default:
		break;
	}
	return pElseIfPart;
}

CAstNode* CParser::ElseIfPart()
{
	//--------------------------------------------
	//	ElseIfPart		->ThenPart ElseIfPart_1;
	//	ElseIfPart_1	-> 'ELSEIF' ThenPart ElseIfPart_1
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pNThenPart = 0;
	CAstNode* pNELSEIF = 0;
	CAstNode* pN;
	bool Loop = true;

	pNThenPart = ThenPart();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::ELSEIF:
			Expect(Token::ELSEIF);
			pNELSEIF = new CAct65ELSEIF;
			pNELSEIF->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN = ThenPart();
			pNELSEIF->SetChild(pN);
			pNThenPart = CAstNode::MakeNextList(pNThenPart, pNELSEIF);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNThenPart;
}

CAstNode* CParser::ThenPart()
{
	//--------------------------------------------
	//	ThenPart	->RelOperation ThenPart_1;
	//	ThenPart_1	-> 'THEN' Statements
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pNThen = 0;
	CAstNode* pNRelOp = 0;
	CAstNode* pStatements = 0;

	pNRelOp = RelOperation();
	switch (m_LookAheadToken)
	{
	case Token::THEN:
		Expect(Token::THEN);
		pStatements = Statements();
		pNThen = new CAct65THEN;
		pNThen->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNThen->SetChild(pStatements);
		pNRelOp = CAstNode::MakeChildList(pNRelOp, pNThen);
		break;
	default:
		break;
	}
	return pNRelOp;
}

//-------------------------------------------------
// WHILE Statement
//-------------------------------------------------

CAstNode* CParser::WhileStmt()
{
	//--------------------------------------------
	//	WhileStmt	->DoStmt WhileStmt_1;
	//	WhileStmt_1	-> 'WHILE'  WhileDOend DoStmt WhileStmt_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = DoStmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::WHILE:
			Expect(Token::WHILE);
			pN = new CAct65WHILE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = WhileDO();
			pChild = pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pChild);
			//----------------------------------
			pChild = DoStmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::WhileDO()
{
	//------------------------------------------------
	//	WhileDO		->RelOperation WhileDO_1;
	//	WhileDO_1	-> 'DO' Statements WhileDO_2;
	//	WhileDO_2	-> 'OD';
	//------------------------------------------------
	CAct65DO* pN = 0;
	CAct65OD* pNOD = 0;
	CAstNode* pStatements = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CAstNode* pNrel = 0;

	pNrel = RelOperation();
	switch (m_LookAheadToken)
	{
	case Token::DO:
		Expect(Token::DO);
		pStatements = Statements();
		pN = new CAct65DO;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pStatements);
		pNrel = CAstNode::MakeNextList(pNrel, pChild);
		break;
	default:
		break;
	}
	switch (m_LookAheadToken)
	{
	case Token::OD:
		Expect(Token::OD);
		pNOD = new CAct65OD;
		pNOD->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		CAstNode::MakeNextList(pStatements, pNOD);;
		break;
	default:
		break;
	}
	return pNrel;
}

//------------------------------------------------
// DO Statement
//------------------------------------------------

CAstNode* CParser::DoStmt()
{
	//--------------------------------------------
	//	DoStmt		->EXITstmt DoStmt_1;
	//	DoStmt_1	-> 'DO' DoEnd EXITstmt DoStmt_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = EXITstmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::DO:
			Expect(Token::DO);
			pN = new CAct65DO;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = DoEND();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//--------------------------------------
			pChild = EXITstmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::DoEND()
{
	//--------------------------------------------
	//	DoEnd		->Statements DoEnd_1;
	//	DoEnd_1		-> 'OD';
	//--------------------------------------------
	CAct65OD* pNOD= 0;
	CAstNode* pNext = 0, *pChild = 0;
	CAstNode* pStatements = 0;

	pStatements = Statements();
	switch (m_LookAheadToken)
	{
	case Token::OD:
		Expect(Token::OD);
		pNOD = new CAct65OD;
		pNOD->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pStatements = CAstNode::MakeNextList(pStatements, pNOD);
		break;
	default:
		break;
	}
	return pStatements;

}

//---------------------------------------------------
// EXIT Statement
//---------------------------------------------------

CAstNode* CParser::EXITstmt()
{
	//--------------------------------------------
	// EXITstmt		-> RetStmt EXITstmt_1;
	// EXITstmt_1	-> 'EXIT' RetStmt EXITstmt_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = RetStmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::EXIT:
			Expect(Token::EXIT);
			pN = new CAct65EXIT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//----------------------------------------
			pChild = RetStmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//-----------------------------------------------
// RETURN statement
//-----------------------------------------------
CAstNode* CParser::RetStmt()
{
	//--------------------------------------------
	// RetStmt		-> InlineAssembly RetStmt_1;
	// RetStmt_1	-> 'RETURN' OptReturnValue  InlineAssembly RetStmt_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAct65RETURN* pNodeReturn = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = InlineAssembly();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::RETURN:
			Expect(Token::RETURN);
			pNodeReturn = new CAct65RETURN;
			pNodeReturn->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE)
			);
			pChild = ArithExpr();
			pNodeReturn->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pNodeReturn);
			//----------------------------------------
			pChild = InlineAssembly();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//---------------------------------------------
// Inline Assembly Code
//---------------------------------------------

CAstNode* CParser::InlineAssembly()
{
	//--------------------------------------------
	//	InlineAssembly		->CodeBlock InlineAssembly_1;
	//	InlineAssembly_1	-> 'ASM' InlineAssBlock CodeBlock InlineAssembly_1
	//						-> .
	//						;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = CodeBlock();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::ASM:
			Expect(Token::ASM);
			pN = new CAct65ASM;	
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = InlineAssBlock();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//---------------------------------------------
			pChild = CodeBlock();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}


CAstNode* CParser::InlineAssBlock()
{
	//--------------------------------------------
	//	InlineAsmBlock	-> '{' AsmStmt InlineAsmBlock
	//					-> '}'
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pChild = 0;

	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('{'):
			Expect(Token('{'));
			pChild = Asm();
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pChild;
}

//-----------------------------------------------
// CODE (Kluge) BLOCK statement
//-----------------------------------------------

CAstNode* CParser::CodeBlock()
{
	//--------------------------------------------
	//	CodeBlock		->UntillStmt CodeBlock_1;
	//	CodeBlock_1		-> '[' ConstListEnd UntillStmt CodeBlock_1
	//					-> .
	//					;
	// parameters:
	//	LookaHead....This is the trunk
	//--------------------------------------------
	bool Loop = true;
	CAct65CodeBlock* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = UntillStmt();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('['):
			Expect(Token('['));
			pN = new CAct65CodeBlock;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				(CBin*)GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ConstListEnd();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//------------------------------------------
			pChild = UntillStmt();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//---------------------------------------------------
// UNTILE Statement
//---------------------------------------------------

CAstNode* CParser::UntillStmt()
{
	//--------------------------------------------
	//	UntillStmt		->Break UntillStmt_1;
	//	UntillStmt_1	-> 'UNTILL' RelOperation Break UntillStmt_1
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = Break();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::UNTIL:
			Expect(Token::UNTIL);
			pN = new CAct65UNTILL;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = RelOperation();
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//----------------------------------------------------
			pChild = Break();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//--------------------------------------------------
// BREAK Statement
//--------------------------------------------------

CAstNode* CParser::Break()
{
	//--------------------------------------------
	//	Break	->Rti Break_1;
	//	Break_1	-> 'BREAK' Rti Break_1
	//			-> .
	//			;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = Rti();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::BREAK:
			Expect(Token::BREAK);
			pN = new CAct65BREAK;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//-------------------------------------
			pChild = Rti();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//--------------------------------------------------
// RTI Statement
//--------------------------------------------------

CAstNode* CParser::Rti()
{
	//--------------------------------------------
	//	Rti		->Assignment Rti_1;
	//	Rti_1	-> 'RTI' Assignment Rti_1
	//			-> .
	//			;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0,*pNode =0;

	pNext = Assignment();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::RTI:
			Expect(Token::RTI);
			pN = new CAct65RTI;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = CAstNode::MakeNextList(pNext, pN);
			//--------------------------------------------
			pNode = Assignment();
			pNext = CAstNode::MakeNextList(pNext, pNode);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;

}

//---------------------------------------------------
// Assignment Statements
//---------------------------------------------------

CAstNode* CParser::Assignment()
{
	//--------------------------------------------
	// Assignment	-> MemContents Assignment_1;
	//--------------------------------------------
	// Assignment_1	->  '=' ArithExpr Assignment_1
	//				-> '==+' ArithExpr Assignment_1
	//				->  '==-' ArithExpr Assignment_1
	//				->  '==*' ArithExpr Assignment_1
	//				->  '==/' ArithExpr Assignment_1
	//				->  '==MOD' ArithExpr Assignment_1
	//				->  '==&' ArithExpr Assignment_1
	//				->  '==!' ArithExpr Assignment_1 	//XOR
	//				->  '==%' ArithExpr Assignment_1 	//OR
	//				->  '==LSH' ArithExpr Assignment_1
	//				->  '==RSH' ArithExpr Assignment_1
	//				-> .
	//				;
	// LookaHead is the Trunk
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pList = 0;
	CAct65Assignment* pAss = 0;
	CAstNode* pNext = 0, *pChild = 0;
	static int Recursions = 0;

	++Recursions;
	pNext = MemContents();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('='):
			Expect(Token('='));
			pN = new CAct65AssignEQ;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_ADD:
			Expect(Token::ASSIGN_ADD);
			pN = new CAct65AssignADD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_AND:
			Expect(Token::ASSIGN_AND);
			pN = new CAct65AssignAND;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_DIV:
			Expect(Token::ASSIGN_DIV);
			pN = new CAct65AssignDIV;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_LSH:
			Expect(Token::ASSIGN_LSH);
			pN = new CAct65AssignLSh;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_MOD:
			Expect(Token::ASSIGN_MOD);
			pN = new CAct65AssignMOD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_MUL:
			Expect(Token::ASSIGN_MUL);
			pN = new CAct65AssignMULT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_OR:
			Expect(Token::ASSIGN_OR);
			pN = new CAct65AssignOR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_RSH:
			Expect(Token::ASSIGN_RSH);
			pN = new CAct65AssignRSH;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_SUB:
			Expect(Token::ASSIGN_SUB);
			pN = new CAct65AssignSUB;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		case Token::ASSIGN_XOR:
			Expect(Token::ASSIGN_XOR);
			pN = new CAct65AssignXOR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pN->SetChild(pNext);
			pNext->SetChild(pChild);
			pList = CAstNode::MakeNextList(pList, pN);
			//-----------------------------------
			pNext = MemContents();
			break;
		default:
			Loop = false;
			break;
		}
	}
	--Recursions;
	return pList;
}

//----------------------------------------------
// Relation Operations
//----------------------------------------------

CAstNode* CParser::RelOperation()
{
	//--------------------------------------------
	// RelOperation	-> LogicalOR RelOperation_1;
	// RelOperation_1	-> '>' LogicalOR RelOperation_1
	//					-> '<' LogicalOR RelOperation_1
	//					-> 'GTEQ' LogicalOR RelOperation_1
	//					-> 'LTEQ' LogicalOR RelOperation_1
	//					-> '=' LogicalOR RelEquals_1
	//					-> '#' LogicalOR RelEquals_1	//not equal
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = LogicalOR();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::GTEQ:
			Expect(Token::GTEQ);
			pN = new CAct65GTEQ;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token::LTEQ:
			Expect(Token::LTEQ);
			pN = new CAct65LTEQ;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('<'):
			Expect(Token('<'));
			pN = new CAct65LessTHAN;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('>'):
			Expect(Token('>'));
			pN = new CAct65GreaterTHAN;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('='):
			Expect(Token('='));
			pN = new CAct65EqualTO;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('#'):	// not equals
			Expect(Token('#'));
			pN = new CAct65NotEquelTO;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::LogicalOR()
{
	//--------------------------------------------
	// LogicalOR	-> LogicalAND LogicalOR_1;
	// LogicalOR_1	-> 'OR' LogicalAND LogicalOR_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = LogicalAND();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::OR:	//logical and
			Expect(Token::OR);
			pN = new CAct65LogicalOR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = LogicalAND();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::LogicalAND()
{
	//--------------------------------------------
	// LogicalAND		-> RelOperation LogicalAND_1;
	// LogicalAND_1	-> 'AND' RelOperation LogicalAND_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = ArithExpr();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::AND:	//Logical AND
			Expect(Token::AND);
			pN = new CAct65LogicalAND;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ArithExpr();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//--------------------------------------
// Arithmetic Expressions
//--------------------------------------


CAstNode* CParser::ArithExpr()
{
	//--------------------------------------------
	// ArithExpr	-> BitwiseAND BitwiseOR_1;
	// BitwiseOR_1	-> '%' BitwiseAND BitwiseOR_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = BitwiseAND();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('%'):	// botwise OR
			Expect(Token('%'));
			pN = new CAct65BitWiseOR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = BitwiseAND();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::BitwiseAND()
{
	//--------------------------------------------
	// BitwiseAND	-> BitwiseXOR BitwiseAND_1;
	// BitwiseAND_1	-> '&' BitwiseXOR BitwiseAND_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = BitwiseXOR();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('&'):	// Bitwise AND
			Expect(Token('&'));
			pN = new CAct65BitWiseAND;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = BitwiseXOR();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::BitwiseXOR()
{
	//--------------------------------------------
	// BitwiseXOR	-> AddExpr BitwiseXOR_1;
	// BitwiseXOR_1	-> '!' AddExpr BitwiseXOR_1
	//				-> 'XOR' AddExpr BitwiseXOR_1
	//				-> 'EOR' AddExpr BitwiseXOR_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = AddExpr();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('!'):
		case Token::EOR:
		case Token::XOR:	
			Expect(Token::XOR);
			pN = new CAct65XOR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = AddExpr();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::AddExpr()
{
	//--------------------------------------------
	// AddExpr	-> ShifExpr AddExpr_1;
	// AddExpr_1	-> '+' ShifExpr AddExpr_1
	//				-> '-' ShifExpr AddExpr_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;

	pNext = ShifExpr();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('+'):
			Expect(Token('+'));
			pN = new CAct65ADD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ShifExpr();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('-'):
			Expect(Token('-'));
			pN = new CAct65SUB;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ShifExpr();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//CAstNode* CParser::AddExpr()
//{
//	//--------------------------------------------
//	// AddExpr	-> ShifExpr AddExpr_1;
//	// AddExpr_1	-> '+' ShifExpr AddExpr_1
//	//				-> '-' ShifExpr AddExpr_1
//	//				-> .
//	//				;
//	//--------------------------------------------
//	bool Loop = true;
//	CAstNode* pN = 0;
//	CAstNode* pNext = 0, *pChild = 0;
//
//	pNext = ShifExpr();
//	while (Loop)
//	{
//		switch (m_LookAheadToken)
//		{
//		case Token('+'):	
//			Expect(Token('+'));
//			pN = new CAct65ADD;
//			pChild = ShifExpr();
//			pNext = pN->MakeNode(pChild,pNext);
//			break;
//		case Token('-'):	
//			Expect(Token('-'));
//			pN = new CAct65SUB;
//			pChild = ShifExpr();
//			pNext = pN->MakeNode(pChild, pNext);
//			break;
//		default:
//			Loop = false;
//			break;
//		}
//	}
//	return pNext;
//}

CAstNode* CParser::ShifExpr()
{
	//--------------------------------------------
	// ShifExpr	-> MultExpr ShiftExpr_1;
	// ShiftExpr_1	-> 'LSH' MultExpr ShiftExpr_1
	//				-> 'RSH' MultExpr ShiftExpr_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = MultExpr();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::LSH:
			Expect(Token::LSH);
			pN = new CAct65LSH;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = MultExpr();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token::RSH:
			Expect(Token::RSH);
			pN = new CAct65RSH;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = MultExpr();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::MultExpr()
{
	//--------------------------------------------
	// MultExpr	-> Unary MultExpr_1;
	// MultExpr_1	-> '*' Unary MultExpr_1
	//				-> '/' Unary MultExpr_1
	//				-> 'MOD' Unary MultExpr_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = Unary();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('*'):
			Expect(Token('*'));
			pN = new CAct65MUL;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = Unary();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('/'):
			Expect(Token('/'));
			pN = new CAct65DIV;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = Unary();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token::MOD:
			Expect(Token::MOD);
			pN = new CAct65MOD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = Unary();
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}


CAstNode* CParser::Unary()
{
	//--------------------------------------------
	// Unary	-> '-' Unary
	//			-> Value
	//			;
	// I really wanted to call this Urinary
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	while (Loop) 
	{
		switch (m_LookAheadToken)
		{
		case Token('-'):
			Expect(Token('-'));
			pN = new CAct65UnaryNEG;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			break;
		default:
			pChild = Value();
			if (pN)
				pChild = pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pChild);
			Loop = false;
			break;
		}
	}
	return pNext;
}


//----------------------------------
//	Variable References
//	Memory References
//----------------------------------

CAstNode* CParser::ValueList()
{
	//--------------------------------------------
	//	ValueList	->Value ValueList_1;
	//	ValueList_1	-> ',' Value ValueList_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = Value();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):
			Expect(Token(','));
			pChild = Value();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;

}
CAstNode* CParser::Value()
{
	//--------------------------------------------
	//	Value	->MemContentsType Value_1;
	//	Value_1	-> 'NUMBER'
	//			-> 'CUR_LOC'		// current memroy location
	//			-> '@' AddressOf
	//			-> .
	//			;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	int V = 0;
	CSymbol* pSym = 0;
	CValue* pVal = 0;
	CSection* pSec = 0;

	pNext = MemContentsType();
	switch (m_LookAheadToken)
	{
	case Token::NUMBER:
		V = GetLexer()->GetLexValue();
		Expect(Token::NUMBER);
		pN = new CAct65NUMBER;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pN->CreateValue(V);
		pNext = CAstNode::MakeNextList(pNext,pN);
		break;
	case Token::CUR_LOC:
		Expect(Token::CUR_LOC);
		pN = new CAct65CurrentLocation;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		V = pSec->GetLocationCounter();
		pN->CreateValue(V);
		pNext = CAstNode::MakeNextList(pNext, pN);
		break;
	case Token('@'):
		Expect(Token('@'));
		pChild = AddressOf();
		pN = new CAct65AddressOF;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	default:
		break;
	}
	return pNext;

}

CAstNode* CParser::AddressOf()
{
	//--------------------------------------------
	//	AddressOf	->MemContentsType AddressOf_1;
	//	AddressOf_1	->'PROC_IDENT'//
	//				-> 'FUNC_IDENT'
	//				-> 'INTERRUPT_IDENT'
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CSymbol* pSym;

	pNext = MemContentsType();
	switch (m_LookAheadToken)
	{
	case Token::INTERRUPT_IDENT:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::INTERRUPT_IDENT);
		pN = new CAct65INTERRUPT;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pN->SetSymbol(pSym);
		pNext = pN;
		break;
	case Token::FUNC_IDENT:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::FUNC_IDENT);
		pN = new CAct65FUNC;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pN->SetSymbol(pSym);
		pNext = pN;
		break;
	case Token::PROC_IDENT:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::PROC_IDENT);
		pN = new CAct65PROC;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pN->SetSymbol(pSym);
		pNext = pN;
		break;
	default:
		break;
	}
	return pNext;

}

CAstNode* CParser::MemContentsType()
{
	//--------------------------------------------
	//	MemContentsType		->MemContents MemContentsType_1;
	//	MemContentsType_1 	-> '^'					// Pointer Dereference
	//						-> '.' MemContents MemContentsType_1		//record ref
	//						-> .
	//						;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = MemContents();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('^'):
			Expect(Token('^'));
			pN = new CAct65PointerDeREF;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = pN->MakeNode(pNext, 0);
			Loop = false;
			break;
		case Token('.'):
			Expect(Token('.'));
			pChild = MemContents();
			pN = new CAct65TypeDotField;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()), 
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = pN->MakeNode(pChild,pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::MemContents()
{
	//--------------------------------------------
	//	MemContents		->Factor MemContents_1;
	//	MemContents_1	-> 'VAR_GLOBAL' ArrayIndex
	//					-> 'VAR_LOCAL' ArrayIndex
	//					-> 'VAR_PARAM' ArrayIndex
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CSymbol* pSym;

	pNext = Factor();
	switch (m_LookAheadToken)
	{
	case Token::VAR_GLOBAL:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::VAR_GLOBAL);
		pChild = ArrayIndex();
		pN = new CAct65VarGlobal;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	case Token::VAR_LOCAL:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::VAR_LOCAL);
		pChild = ArrayIndex();
		pN = new CAct65VarLocal;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	case Token::VAR_PARAM:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::VAR_PARAM);
		pChild = ArrayIndex();
		pN = new CAct65VarParameter;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	case Token::IDENT:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::IDENT);
		fprintf(LogFile(), "%s is Undefined Line %d\n", 
			pSym->GetName(),
			GetLexer()->GetLineNumber()
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	case Token::LABEL:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::LABEL);
		pN = new CAct65Label;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::ArrayIndex()
{
	//--------------------------------------------
	//	ArrayIndex	-> '(' ArithExpr ')'
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	switch (m_LookAheadToken)
	{
	case Token('('):
		Expect(Token('('));
		pChild = ArithExpr();
		Expect(Token(')'));
		pN = new CAct65ArrayINDEX;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN->SetChild(pChild);
		pNext->MakeNode();
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::Factor()
{
	//--------------------------------------------
	//	Factor	-> '(' RelOperation ')'
	//			-> .
	//			;
	//--------------------------------------------
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	switch (m_LookAheadToken)
	{
	case Token('('):
		Expect(Token('('));
		pChild = RelOperation();
		Expect(Token(')'));
		pNext = pNext->SetChild(pChild);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::MemoryValue()
{
	//--------------------------------------------
	//	MemoryValue		->MemValLocation MemoryValue_1;
	//	MemoryValue_1	-> '^'
	//					-> '.' MemValLocation MemoryValue_1
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pNMemValLocation = 0;
	CAstNode* pNPointerDeReference = 0;
	CAstNode* pNFeildMember = 0;
	bool Loop = true;

	pNMemValLocation = MemValLocation();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('^'):
			Expect(Token('^'));
			pNPointerDeReference = new CAct65PointerDeREF;
			pNPointerDeReference->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNMemValLocation->SetChild(pNPointerDeReference);
			Loop = false;
			break;
		case Token('.'):
			Expect(Token('.'));
			pNFeildMember = new CAct65TypeFIELD;
			pNFeildMember->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNMemValLocation->SetChild(pNFeildMember);			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNMemValLocation;
}

CAstNode* CParser::MemValLocation()
{
	//--------------------------------------------
	//	MemValLocation	-> 'VAR_GLOBAL' ArrayIndex
	//					-> 'VAR_LOCAL' ArrayIndex
	//					-> 'VAR_PARAM' ArrayIndex
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;
	CSymbol* pSym;

	pNext = Factor();
	switch (m_LookAheadToken)
	{
	case Token::VAR_GLOBAL:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::VAR_GLOBAL);
		pChild = ArrayIndex();
		pN = new CAct65IDENT;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	case Token::VAR_LOCAL:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::VAR_LOCAL);
		pChild = ArrayIndex();
		pN = new CAct65IDENT;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	case Token::VAR_PARAM:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::VAR_PARAM);
		pChild = ArrayIndex();
		pN = new CAct65IDENT;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pN->SetSymbol(pSym);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	case Token::IDENT:
		pSym = GetLexer()->GetLexSymbol();
		fprintf(LogFile(), "%s is Undefined\n", pSym->GetName());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	default:
		break;
	}
	return pNext;
}

//--------------------------------------------
// Fundemental Declarations.  These are the
// base types that every thing is based on
//--------------------------------------------


//-------------------------------------------
// Declarations
//-------------------------------------------

CAstNode* CParser::SysDecl()
{
	//--------------------------------------------
	//	SysDecl		->TypeDefDecl Vector_1;
	//	Vector_1	-> 'VECTOR' VectorEnd TypeDefDecl Vector_1
	//				-> .
	//				;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = TypeDefDecl();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::VECTOR:
			Expect(Token::VECTOR);
			pChild = VectorEnd();
			pN = new CAct65VECTOR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pChild);;
			//--------------------------------------
			pChild = TypeDefDecl();
			pNext = CAstNode::MakeNextList(pNext, pChild);;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::VectorEnd()
{
	//--------------------------------------------
	//	VectorEnd	->AddressEnd VectorEnd_1;
	//	VectorEnd_1	-> '=' CompConst;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = AddressEnd();
	switch (m_LookAheadToken)
	{
	case Token('='):
		Expect(Token('='));
		pChild = CompConst();
		pNext->SetChild(pChild);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::AddressEnd()
{
	//--------------------------------------------
	//	AddressEnd		->VectorAddress AddressEnd_1;
	//	AddressEnd_1	-> ')'
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = VectorAddress();
	switch (m_LookAheadToken)
	{
	case Token(')'):
		Expect(Token(')'));
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::VectorAddress()
{
	//--------------------------------------------
	//	VectorAddress	-> '('  CompConst;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	Expect(Token('('));
	pChild = CompConst();	// Vector Address
	pNext->SetChild(pChild);
	return pNext;
}

//--------------------------------------
// TYPE Definition
//--------------------------------------

CAstNode* CParser::TypeDefDecl()
{
	//--------------------------------------------
	//	TypeDefDecl		->Declare TypeDefDecl_1;
	//	TypeDefDecl_1	-> 'TYPE' TypeDef Declare TypeDefDecl_1
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;
	CSymbol* pSym = 0;

	pNext = Declare();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::TYPE :
			Expect(Token::TYPE);
			pChild = TypeDef();
			pN = new CAct65TYPE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pChild);
			//-------------------------------------------
			pChild = Declare();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::TypeDef()
{
	//--------------------------------------------
	//	TypeDef			-> 'IDENT' TypeDef
	//					-> '=' TypeDef
	//					-> '[' TypeField TypeDef
	//					-> ']'				// End of the TypeDef
	//					;
	//--------------------------------------------
	CAstNode* pTypeFields= 0;
	CAstNode* pFieldEnd = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CAstNode* pTypeName = 0;
	CSymbol* pSym = 0;
	bool bLoop = true;

	while (bLoop)
	{
		switch (m_LookAheadToken)
		{
		case Token::IDENT:
			pSym = GetLexer()->GetLexSymbol();
			pSym->SetToken(Token::RECORDTYPE);
			SetCurrentTypeDef(pSym);
			Expect(Token::IDENT);
			pTypeName = new CAct65TYPEname;
			pTypeName->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pTypeName->SetSymbol(pSym);
			pNext = pTypeName;
			break;
		case Token('='):
			Expect(Token('='));
			break;
		case Token('['):
			Expect(Token('['));
			//--------------------------------------
			// Create the Type chain for the TypeDef
			//--------------------------------------
			pChild = TypeField();
			pTypeFields = new CAct65TypeFIELDS;
			pTypeFields->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = pTypeFields->SetChild(pChild);
			pNext = pTypeName->SetChild(pChild);
			break;
		case Token(']'):
			Expect(Token(']'));
			pFieldEnd = new CAct65TypeFieldsEND;
			pFieldEnd->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pTypeFields  = CAstNode::MakeNextList(pTypeFields, pFieldEnd);
			bLoop = false;
			break;
		default:
			bLoop = false;
			fprintf(LogFile(), "Unexpected Token %s in TypeDef\n", GetLexer()->LookupTokenToString(m_LookAheadToken));
			CActionApp::Act()->Exit(EXITCODE_SYNTAX_ERROR);
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::TypeField()
{
	//--------------------------------------------
	//	TypeField		->TypeFieldSpec TypeField_1;
	//	TypeField_1		-> 'CHAR' TypeFieldSpec  TypeField_1
	//					-> 'BYTE' TypeFieldSpec  TypeField_1
	//					-> 'INT' TypeFieldSpec  TypeField_1
	//					-> 'CARD' TypeFieldSpec  TypeField_1
	//					-> 'BOOL' TypeFieldSpec TypeField_1
	//					-> 'RECORDTYPE' TypeFieldSpec TypeField_1
	//					-> .
	//					;	
	//--------------------------------------------
	// On Entry:
	//	LookaHead.m_pTypeChain = 0 or Don't Care
	//	LookaHead.m_pSymbol = Symbol for function name
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	CChainTypeSpec* pTypeSpecChain = 0;

	pNext = TypeFieldSpec(pTypeSpecChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CHAR:
			//--------------- Declaration -------------
			pTypeSpecChain = new CChainTypeSpec;
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//---------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CHAR);
			pTypeSpecChain->AddToTail(pOTC);		
			//------------------ Parse ------------------------
			Expect(Token::CHAR);
			pChild = TypeFieldSpec(pTypeSpecChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65CHAR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeSpecChain;
			break;
		case Token::BYTE:
			//--------------- Declaration -------------
			pTypeSpecChain = new CChainTypeSpec;
			pTypeSpecChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//-----------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BYTE);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::BYTE);
			pChild = TypeFieldSpec(pTypeSpecChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65BYTE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeSpecChain;
			break;
		case Token::CARD:
			//--------------- Declaration -------------
			pTypeSpecChain = new CChainTypeSpec;
			pTypeSpecChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::CARD);
			pChild = TypeFieldSpec(pTypeSpecChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65CARD;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeSpecChain;
			break;
		case Token::INT:
			//--------------- Declaration -------------
			pTypeSpecChain = new CChainTypeSpec;
			pTypeSpecChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INT);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::INT);
			pChild = TypeFieldSpec(pTypeSpecChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65INT;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeSpecChain;
			break;
		case Token::BOOL:
			//--------------- Declaration -------------
			pTypeSpecChain = new CChainTypeSpec;
			pTypeSpecChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BOOL);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::BOOL);
			pChild = TypeFieldSpec(pTypeSpecChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65BOOL;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeSpecChain;
			break;
		case Token::RECORDTYPE:
			pTypeSpecChain = new CChainTypeSpec;
			pTypeSpecChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTypeSpecChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::RECORDTYPE);
			pChild = TypeFieldSpec(pTypeSpecChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65RECTYPE;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeSpecChain;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::TypeFieldSpec(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	TypeFieldSpec	-> IdentList TypeFieldSpec_1;
	//	TypeFieldSpec_1	-> 'POINTER' IdentList TypeFieldSpec_1
	//					-> 'ARRAY' IdentList TypeFieldSpec_1
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	bool Loop = true;
	int LoopCount = 0;

	pNext = IdentList(pTypeChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CONST:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CONST);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::CONST);
			pN = new CAct65CONST;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::POINTER:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::POINTER);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::POINTER);
			pN = new CAct65POINTER;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::ARRAY:
			//----------- Declaration -----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::ARRAY);
			pTypeChain->AddToTail(pOTC);
			//-------------- Parsing ------------------------
			Expect(Token::ARRAY);
			pN = new CAct65ARRAY;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//------- Abstract Syntax Tree Node --------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			//			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//----------------------------------------
// Function/Procedure/Interrupt
// Declarations
// 
// These Methods do not generate any
// Abstract Syntax Trees:
//		Declare
//		DeclareEnd
//		DeclareParams
//		DeclParamList
//		DeclPramPointer
//		DeclareParamIdentList
//		DeclareParamIdent
//		DeclarFuncName
//		DeclareType
//		DeclarePointer
//		DeclareArray
//		DeclarFuncType
//----------------------------------------

CAstNode* CParser::Declare()
{
	//--------------------------------------------
	//	Declare		->FundDecl Declare_1;
	//	Declare_1	-> 'DECLARE' DECLAREnd FundDecl Declare_1
	//				-> .
	//				;
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pNext = 0;
	CChainTypeSpec* pTypeChain = 0;

	pNext = FundamentalDecl();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::DECLARE:
			Expect(Token::DECLARE);
			DECLAREnd();
			//			LookaHead.m_pTypeChain = LookaHead.GetTypeChain();
			//-------------------------------
			pNext = FundamentalDecl();
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

void CParser::DECLAREnd()
{
	//--------------------------------------------
	//	DECLAREnd	->DECLAREFuncType DECLAREnd_1;
	//	DECLAREnd_1 -> '(' DECLAREParamList DECLAREnd_1
	//				-> ')'
	//				;
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	bool Loop = true;

	DECLAREFuncType();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('('):
			Expect(Token('('));
			DECLAREParamList();
			break;
		case Token(')'):
			Expect(Token(')'));
			break;
		default:
			Loop = false;
			break;
		}
	}
}

void CParser::DECLAREParamList()
{
	//--------------------------------------------
	//	DECLAREParamList	->DECLAREParamTypeSpec DECLAREParamList_1;
	//	DECLAREParamList_1	-> 'RECORDTYPE' DECLAREParamTypeSpec DECLAREParamList_1
	//						-> 'CHAR' DECLAREParamTypeSpec DECLAREParamList_1
	//						-> 'BYTE' DECLAREParamTypeSpec DECLAREParamList_1
	//						-> 'INT' DECLAREParamTypeSpec DECLAREParamList_1
	//						-> 'CARD' DECLAREParamTypeSpec DECLAREParamList_1
	//						-> 'BOOL' DECLAREParamTypeSpec DECLAREParamList_1
	//						-> .
	//						;
	// On Entry:
	//	LookaHead.m_pTypeChain = 0 or don't care
	//	LookaHead.m_pSymbol = pointer to proceedure symbol
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	bool Loop = true;
	CChainTypeSpecItem* pOTC = 0;
	CChainTypeSpec* pTypeChain = 0;

	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::RECORDTYPE:	// DECLARE
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPEDEF);
			pTypeChain->AddToTail(pOTC);
			//--------------------------
			Expect(Token::RECORDTYPE);
			DECLAREParamTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::CHAR: // DECLARE
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTypeChain->AddToTail(pOTC);
			//--------------------------
			Expect(Token::CHAR);
			DECLAREParamTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::BYTE: // DECLARE
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BYTE);
			pTypeChain->AddToTail(pOTC);
			//-----------------------
			Expect(Token::BYTE);
			DECLAREParamTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::INT: // DECLARE
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INT);
			pTypeChain->AddToTail(pOTC);
			//--------------------------
			Expect(Token::INT);
			DECLAREParamTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::CARD: // DECLARE
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			Expect(Token::CARD);
			DECLAREParamTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::BOOL: // DECLARE
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BOOL);
			pTypeChain->AddToTail(pOTC);
			//-------------------------
			Expect(Token::BOOL);
			DECLAREParamTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		default:
			Loop = false;
			break;
		}
	}
}

void CParser::DECLAREParamTypeSpec(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	DECLAREParamTypeSpec	->DECLAREParamIdentList DECLAREParamTypeSpec_1;
	//	DECLAREParamTypeSpec_1	-> 'POINTER'  DECLAREParamIdentList DECLAREParamTypeSpec_1
	//							-> 'ARRAY' DECLAREParamIdentList DECLAREParamTypeSpec_1
	//							-> .
	//							;
	//--------------------------------------------
	CChainTypeSpecItem* pOTC = 0;
	bool Loop = true;
	
	DECLAREParamIdentList(pTypeChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CONST:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CONST);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::CONST);
			DECLAREParamIdentList(pTypeChain);
			break;
		case Token::POINTER:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::POINTER);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::POINTER);
			DECLAREParamIdentList(pTypeChain);
			break;
		case Token::ARRAY:
			//----------- Declaration -----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::ARRAY);
			pTypeChain->AddToTail(pOTC);
			//-------------- Parsing ------------------------
			Expect(Token::ARRAY);
			DECLAREParamIdentList(pTypeChain);
			break;
		default:
			Loop = false;
			break;
		}
	}
}

void CParser::DECLAREParamIdentList(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	DECLAREParamIdentList	->DECLAREParamIdent DECLAREParamIdentList_1;
	//	DECLAREParamIdentList_1	-> ',' DECLAREParamIdent DECLAREParamIdentList_1
	//							-> .
	//							;
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pNext = 0, *pChild = 0;

	DECLAREParamIdent(pTypeChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):
			Expect(Token(','));
			DECLAREParamIdent(pTypeChain);
			break;
		default:
			Loop = false;
			break;
		}
	}
}

void CParser::DECLAREParamIdent(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	DECLAREParamIdent		-> 'IDENT';
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	CSymbol* pSym;

	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		pSym = GetLexer()->GetLexSymbol();
		pSym->SetToken(Token::VAR_PARAM);
		Expect(Token::IDENT);
		break;
	case Token(')'):
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::EXPECTED_IDENT);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::DECLAREParamIdent: Line %d: Col %d Expected An Identifier\nGot a %s\n",
			GetLexer()->GetLineNumber(),
			GetLexer()->GetColumn(),
			GetLexer()->LookupTokenToString(m_LookAheadToken)
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
}

//-----------------------------------

void CParser::DECLAREFuncType()
{
	//--------------------------------------------
	//	DECLAREFuncType		->DECLARETypeSpec DECLAREFuncType_1;
	//	DECLAREFuncType_1	-> 'BYTE' DECLARETypeSpec DECLAREFuncType_1
	//						-> 'CHAR' DECLARETypeSpec DECLAREFuncType_1
	//						-> 'INT' DECLARETypeSpec DECLAREFuncType_1
	//						-> 'CARD' DECLARETypeSpec DECLAREFuncType_1
	//						-> 'BOOL' DECLARETypeSpec DECLAREFuncType_1
	//						-> 'RECORDTYPE' DECLARETypeSpec DECLAREFuncType_1
	//						-> .
	//						;
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	CChainTypeSpecItem* pOTC = 0;
	CChainTypeSpec* pTypeChain = 0;
	bool Loop = true;

	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::BYTE:
			pTypeChain = new CChainTypeSpec;
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BYTE);
			pTypeChain->AddToTail(pOTC);
			Expect(Token::BYTE);
			DECLAREFuncTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::CHAR:
			pTypeChain = new CChainTypeSpec;
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CHAR);
			pTypeChain->AddToTail(pOTC);
			Expect(Token::CHAR);
			DECLAREFuncTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::INT:
			pTypeChain = new CChainTypeSpec;
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INT);
			pTypeChain->AddToTail(pOTC);
			Expect(Token::INT);
			DECLAREFuncTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::CARD:
			pTypeChain = new CChainTypeSpec;
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTypeChain->AddToTail(pOTC);
			Expect(Token::CARD);
			DECLAREFuncTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::BOOL:
			pTypeChain = new CChainTypeSpec;
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BOOL);
			pTypeChain->AddToTail(pOTC);
			Expect(Token::BOOL);
			DECLAREFuncTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		case Token::RECORDTYPE:
			pTypeChain = new CChainTypeSpec;
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPEDEF);
			pTypeChain->AddToTail(pOTC);
			Expect(Token::RECORDTYPE);
			DECLAREFuncTypeSpec(pTypeChain);
			delete pTypeChain;
			break;
		default:
			break;
		}
	}
}


void CParser::DECLAREFuncTypeSpec(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	DECLARETypeSpec		->DECLAREfunction DECLARETypeSpec_1;
	//	DECLARETypeSpec_1	-> 'POINTER' DECLAREfunction DECLARETypeSpec_1
	//						-> 'ARRAY' DECLAREfunction DECLARETypeSpec_1
	//						-> .
	//						;
	//--------------------------------------------
	CChainTypeSpecItem* pOTC = 0;
	bool Loop = true;

	DECLAREfunction(pTypeChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CONST:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CONST);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::CONST);
			DECLAREfunction(pTypeChain);
			break;
		case Token::POINTER:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::POINTER);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::POINTER);
			DECLAREfunction(pTypeChain);
			break;
		case Token::ARRAY:
			//----------- Declaration -----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::ARRAY);
			pTypeChain->AddToTail(pOTC);
			//-------------- Parsing ------------------------
			Expect(Token::ARRAY);
			DECLAREfunction(pTypeChain);
			break;
		default:
			Loop = false;
			break;
		}
	}
}


void CParser::DECLAREfunction(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	DECLAREfunction	-> 'FUNC' DECLAREFuncName
	//					-> 'PROC' DECLAREFuncName
	//					-> 'INTERRUPT' DECLAREFuncName
	//					;
	// 
	// This Method does not generate any ASTs
	//--------------------------------------------
	bool Loop = true;
	CChainTypeSpecItem* pOTC = 0;

	switch (m_LookAheadToken)
	{
	case Token::FUNC:
		Expect(Token::FUNC);
		pOTC = new CChainTypeSpecItem;
		pOTC->Create();
		pOTC->SetSpec(TypeSpec::FUNC_SCOPE);
		pTypeChain->AddToTail(pOTC);
		DECLAREFuncName(pTypeChain);
		break;
	case Token::PROC:
		Expect(Token::PROC);
		pOTC = new CChainTypeSpecItem;
		pOTC->Create();
		pOTC->SetSpec(TypeSpec::PROC_SCOPE);
		pTypeChain->AddToTail(pOTC);
		DECLAREFuncName(pTypeChain);
		break;
	case Token::INTERRUPT:
		Expect(Token::INTERRUPT);
		pOTC = new CChainTypeSpecItem;
		pOTC->Create();
		pOTC->SetSpec(TypeSpec::INTERRUPT_SCOPE);
		pTypeChain->AddToTail(pOTC);
		DECLAREFuncName(pTypeChain);
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::EXPECTED_PROC_FUNC_INTERRUPT);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::DECLAREfunction: Line %d: Col %d Expected A PROC, FUNC or INTERRUPT Keyword\nGot a %s\n",
			GetLexer()->GetLineNumber(),
			GetLexer()->GetColumn(),
			GetLexer()->LookupTokenToString(m_LookAheadToken)
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
}


void CParser::DECLAREFuncName(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	DECLAREFuncName	-> 'IDENT';
	//					;
	// 
	// This Method does not generate any AST Nodes
	//--------------------------------------------
	CSymbol* pSym;

	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		pSym = GetLexer()->GetLexSymbol();
//		pSym->CreateTypeChain(pTypeChain);
		if (pTypeChain->Is(TypeSpec::FUNC_SCOPE))
		{
			pSym->SetToken(Token::FUNC_IDENT);
		}
		else if (pTypeChain->Is(TypeSpec::PROC_SCOPE))
		{
			pSym->SetToken(Token::PROC_IDENT);
		}
		else if (pTypeChain->Is(TypeSpec::INTERRUPT_SCOPE))
		{
			pSym->SetToken(Token::INTERRUPT_IDENT);
		}
		GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
		Expect(Token::IDENT);
		break;
	default:
		break;
	}
}

//--------------------------------------------
// Fundemental Declarations.  These are the
// base types that every thing is based on
//--------------------------------------------

CAstNode* CParser::FundamentalDecl()
{
	//--------------------------------------------
	//	FundDecl	->FundPointerDecl FundDecl_1;
	//	FundDecl_1	-> 'BOOL' FundPointerDecl FundDecl_1
	//				-> 'CHAR' FundPoterDecl FundDecl_1
	//				-> 'BYTE' FundPointerDecl FundDecl_1
	//				-> 'INT' FundPointerDecl FundDecl_1
	//				-> 'CARD' FundPointerDecl FundDecl_1
	//				-> 'RECORDTYPE' FundPointerDecl FundDecl_1
	//				-> 'PROC' ProcDecl
	//				-> 'INTERRUPT' IrqDecl
	//				-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;
	CAstNode* pOtherNode = 0;
	CChainTypeSpecItem* pOTC = 0;
	CChainTypeSpec* pTC = 0;

	pNext = FundTypeSpec(NULL);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::RECORDTYPE:
			//------------ Declaration - Create Type Chain ---------
			pTC = new CChainTypeSpec;
			pTC->Create();
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);		//node -> ROOT
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPE_FIELD);
			pTC->AddToTail(pOTC);
			//------------- Parsing -----------------------
			Expect(Token::RECORDTYPE);
			pN = new CAct65RECTYPE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = FundTypeSpec(pTC);
			//------------------ Abstract Syntax Tree ---------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		case Token::CHAR:
			//------------ Declaration - Create Type Chain ---------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//-----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);
			//-------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CHAR);
			pTC->AddToTail(pOTC);		//node -> ROOT
			//--------------- Parsing ---------------------------
			Expect(Token::CHAR);		//LookaHead node -> Root
			pN = new CAct65CHAR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = FundTypeSpec(pTC);			//LookaHead node -> IDENT
			//------------- Abstract Syntax Tree Node --------------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;		// why is this here?
			break;
		case Token::BYTE:
			//------------ Declaration - Create Type Chain ---------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);
			//--------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BYTE);
			pTC->AddToTail(pOTC);
			//--------------- Parsing ---------------------------
			Expect(Token::BYTE);
			pN = new CAct65BYTE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = FundTypeSpec(pTC);			//LookaHead node -> IDENT
			//------------- Abstract Sumtax Tree Node --------------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		case Token::CARD:
			//------------ Declaration - Create Type Chain ---------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);		//node -> ROOT
			//------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTC->AddToTail(pOTC);
			//--------------- Parsing ---------------------------
			Expect(Token::CARD);
			pN = new CAct65CARD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = FundTypeSpec(pTC);			//LookaHead node -> IDENT
			//---------- Abstract Syntax Tree Node -------------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		case Token::INT:
			//------------ Declaration - Create Type Chain ---------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);		
			//------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INT);
			pTC->AddToTail(pOTC);
			//--------------- Parsing ---------------------------
			Expect(Token::INT);
			pN = new CAct65INT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = FundTypeSpec(pTC);			//LookaHead node -> IDENT
			//------------ Abstract Syntax Tree Node --------------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		case Token::BOOL:
			//------------ Declaration - Create Type Chain ---------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);
			//-----------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BOOL);
			pTC->AddToTail(pOTC);
			//--------------- Parsing ---------------------------
			Expect(Token::BOOL);
			pN = new CAct65BOOL;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = FundTypeSpec(pTC);			//LookaHead node -> IDENT
			//-------------- Abstract Syntax Tree Node ------------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		case Token::PROC:
			//--------------- Declaration ----------------------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::GLOBAL_SCOPE);
			pTC->AddToTail(pOTC);		
			//-------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PROC_SCOPE);
			pTC->AddToTail(pOTC);
			//------------------- Parsing ----------------------
			Expect(Token::PROC);
			pN = new CAct65PROC;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = ProcDecl(pTC);
			//------------Abstract syntax Tree Node -----------
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		case Token::INTERRUPT:
			//-------------- Declaration ------------------
			pTC = new CChainTypeSpec;
			pTC->Create();
			//----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INTERRUPT_SCOPE);
			pTC->AddToTail(pOTC);
			//----------------- Parsing -------------------
			Expect(Token::INTERRUPT);
			pChild = IrqDecl(pTC);
			pN = new CAct65INTERRUPT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			//------------Abstract syntax Tree Node -----------
			pN->SetChild(pChild);
			pOtherNode = IrqBody();
			pChild = CAstNode::MakeNextList(pChild, pOtherNode);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTC;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::FundTypeSpec(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	FundTypeSpec	->IdentList FundTypeSpec_1;
	//	FundTypeSpec_1	-> 'POINTER' IdentList FundTypeSpec_1
	//					-> 'ARRAY'  IdentList FundTypeSpec_1
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	bool Loop = true;
	int LoopCount = 0;

	pNext = IdentList(pTypeChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CONST:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CONST);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::CONST);
			pN = new CAct65CONST;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::POINTER:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::POINTER);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::POINTER);
			pN = new CAct65POINTER;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::ARRAY:
			//----------- Declaration -----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::ARRAY);
			pTypeChain->AddToTail(pOTC);
			//-------------- Parsing ------------------------
			Expect(Token::ARRAY);
			pN = new CAct65ARRAY;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//------- Abstract Syntax Tree Node --------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			//			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//----------------------------------
// Identifiers
//BYTE a,b;
//BYTE x=$a0
//BYTE y=[15]
//BYTE ARRAY a=$2000
//BYTE ARRAY b =["This is a string"]
//BYTE ARRAY c = [1 2 3 4 55 6]
//BYTE ARRAY d(156) =$2100
//----------------------------------

CAstNode* CParser::IdentList(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	// IdentList	-> Ident IdentList_1;
	// IdentList_1	-> ',' Ident IdentList_1
	//				-> .
	//				;
	// 
	// parameters:
	// pTypeChain..Type definition string
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = Ident(pTypeChain);

	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):
			Expect(Token(','));
			pChild = Ident(pTypeChain);
			//-------------------------------------
			pNext = CAstNode::MakeNextList(pNext,pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::Ident(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	Ident	-> 'IDENT' IdentInitType
	//			-> 'FUNC' FuncDecl
	//			;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CSymbol* pSym = 0;
	CChainTypeSpecItem* pOTC = 0;
	CSection* pSection = 0; 
	char* pS = new char[2048];
	int Size;

	memset(pS, 0, 2048);
	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		pSym = GetLexer()->GetLexSymbol();
		pSym->GetTypeChain()->Copy(pTypeChain);
		pTypeChain->Print(pS, 2048, 2, pSym->GetName());
		fprintf(LogFile(), "TypeChain:%s%s\n",pSym->GetName(), pS);
		//---------------------------------------------------
		// Declarations Decode the Symbol Scope
		//---------------------------------------------------
		switch (pTypeChain->GetScope())
		{
		case TypeSpec::GLOBAL_SCOPE:
			pSym->SetSection(FindSection("GLOBALS"));
			pSym->SetToken(Token::VAR_GLOBAL);
			Size = pTypeChain->SizeOf();
			pSym->SetSize(Size);
			// Add to Symbol Table
			GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
			pN = new CAct65VarGlobal();
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				pSym->GetSection()
			);
			break;
		case TypeSpec::LOCAL_SCOPE:
			pSym->SetSection(FindSection("LOCALS"));
			pSym->SetToken(Token::VAR_LOCAL);
			Size = pTypeChain->SizeOf();
			pSym->SetSize(Size);
			if (GetCurrentProc())
			{
				GetCurrentProc()->AddToTail(pSym, CBin::SubList::LOCALS);
				//------------------------------------------------
				// Do Not Add Local Symbol to Global Symbol Table
				// Rather, Add to PROC's Local Symbol Table.
				//------------------------------------------------
				if(GetCurrentProc()->GetPrivateSymTab() == NULL)
					GetCurrentProc()->CreatePrivateSymTab();
				GetCurrentProc()->GetPrivateSymTab()->AddSymbol(
					pSym, 
					CBin::BinType::SYMBOL, 
					TypeSpec::LOCAL_SCOPE
				);
			}
			else
			{
				fprintf(LogFile(), "Local Variable, But no PROC? Symbol:%s Line:%dn",
					pSym->GetName(),
					GetLexer()->GetLineNumber()
				);
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
			pN = new CAct65VarLocal();
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				pSym->GetSection()
			);
			pN->SetSymbol(pSym);
			break;
		case TypeSpec::PARAM_SCOPE:
			pSym->SetSection(FindSection("PARAMETERS"));
			pSym->SetToken(Token::VAR_PARAM);
			Size = pTypeChain->SizeOf();
			pSym->SetSize(Size);
			if (GetCurrentProc())
			{
				//------------------------------------------------
				// Do Not Add Parameter Symbol to Global Symbol
				// Rather, Add to PROC's Parameter Symbol List
				//------------------------------------------------
				GetCurrentProc()->AddToTail(pSym, CBin::SubList::PARAMETERS);
			}
			else
			{
				fprintf(LogFile(), "Parameter Variable, But no PROC? Symbol:%s Line:%dn",
					pSym->GetName(),
					GetLexer()->GetLineNumber()
				);
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
			pN = new CAct65VarParameter();
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				pSym->GetSection()
			);
			break;
		case TypeSpec::PROC_SCOPE:
			pSym->SetToken(Token::PROC_IDENT);
			pSym->CreatePrivateSymTab();
			GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
			pN = new CAct65PROCname;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				NULL, 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			break;
		case TypeSpec::FUNC_SCOPE:
			pSym->SetToken(Token::FUNC_IDENT);
			GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
			pN = new CAct65FuncIDENT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				NULL,
				(CSection*)GetSymTab()->FindSymbol(
					"CODE",
					CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			break;
		case TypeSpec::INTERRUPT_SCOPE:
			pSym->SetToken(Token::INTERRUPT_IDENT);
			GetLexer()->GetSymTab()->AddSymbol(
				pSym, 
				CBin::BinType::SYMBOL, 
				TypeSpec::GLOBAL_SCOPE
			);
			pN = new CAct65InterruptIDENT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				NULL,
				(CSection*)GetSymTab()->FindSymbol(
					"CODE",
					CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			break;
		case TypeSpec::TYPE_FIELD:
			pSym->SetToken(Token::TYPE_FIELD);
			Size = pTypeChain->SizeOf();
			pSym->SetSize(Size);
			if (GetCurrentTypeDef())
			{
				GetCurrentTypeDef()->AddToTail(pSym, CBin::SubList::TYPEDEF);
			}
			else
			{
				fprintf(CActionApp::Act()->LogFile(), "Type Field, But no TYPEDEF? Symbol:%s Line:%dn",
					pSym->GetName(),
					GetLexer()->GetLineNumber()
				);
			}
			pN = new CAct65TYPEFieldIDENT();
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			break;
		default:
			fprintf(stderr, "Ident: Unknown Scope Type:%d\n", pTypeChain->GetScope());
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
		//---------------- Parse --------------------------
		Expect(Token::IDENT);
		pN->SetSymbol(pSym);
		pChild = IdentInitType(); //TODO Add Later
		//--------------Create AST Node -------------------
		pNext = pN->SetChild(pChild);
		break;
		//--------------------------------------------------------------
		// Function Declaration.
		//----------------------------------------------------------------
	case Token::FUNC:
		//-------------- Declaration -------------------
		pOTC = new CChainTypeSpecItem;
		pOTC->Create();
		pOTC->SetSpec(TypeSpec::FUNC_SCOPE);
		pTypeChain->AddToTail(pOTC);
		//----------------- Parsing --------------------
		Expect(Token::FUNC);
		pChild = FuncDecl(pTypeChain);
		//---------------------------------------------
		pN = new CAct65FUNC;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = pN->SetChild(pChild);
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::EXPECTED_IDENT);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Line %d: Col %d Expected An Identifier\nGot a %s\n",
			GetLexer()->GetLineNumber(),
			GetLexer()->GetColumn(),
			GetLexer()->LookupTokenToString(m_LookAheadToken)
		);
		//throw(ThrownException);
//		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
	delete[] pS;
	return pNext;
}

CAstNode* CParser::IdentInitType()
{
	//--------------------------------------------
	//	IdentInitType	-> '(' CompConst ')'
	//					-> '=' InitData
	//					.
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	switch (m_LookAheadToken)
	{
	case Token('('):
		Expect(Token('('));
		pN = new CAct65ARRAYdim;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = CompConst();
		pNext = pN->MakeNode(pChild, pNext);
		//---------------------------------------
		Expect(Token(')'));
		break;
	case Token('='):
		Expect(Token('='));
		pN = new CAct65IDENTaddress;;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = InitData();
		pNext = pN->MakeNode(pChild, pNext);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::InitData()
{
	//--------------------------------------------
	//	InitData	->CompConst InitData_1;
	//	InitData_1	-> 'STRING'
	//				-> '[' ConstListEnd
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	char* pString;

	pNext = CompConst();
	switch (m_LookAheadToken)
	{
	case Token('['):
		Expect(Token('['));
		pN = new CAct65ConstLIST;;
		pChild = ConstListEnd();
		pNext = pNext->MakeNode(pChild,pNext);
		//-----------------------------------------
		Expect(Token(']'));
		break;
	case Token::STRING:
		pN = new CAct65STRING;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pString = GetLexer()->GetLexBuffer();
		pN->CreateValue(pString);
		pNext = CAstNode::MakeNextList(pNext, pN);
		Expect(Token::STRING);
		break;
	default:
		break;
	}
	return pNext;
}

//---------------- INTERRUPT Procedure ----------------

CAstNode* CParser::IrqDecl(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	IrqDecl	-> 'IDENT' OptInit;
	//--------------------------------------------
	CAstNode* pNext = 0;
	CAstNode* pInit = 0;
	CAstNode* pChild = 0;
	CSymbol* pSym;
	CSection* pSection = 0;
	//--------------------
	// Set symbol type to
	// INTERRUPT_IDENT
	//--------------------
	
	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		//--------------- Declaration --------------
		//--------------------------
		pSym = (CSymbol*)GetLexer()->GetLexSymbol();
		pSym->SetToken(Token::INTERRUPT_IDENT);
		//pSym->CreateTypeChain(pTypeChain);
		pSection = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pSym->SetSection(pSection);
		//--------------------------
		// Set the current IRQ proc
		// name that will be used
		// by all of the nodes that
		// are created for this proc.
		// This is at the parser level
		// This value will be used
		// when the nodes are created
		//--------------------------
		SetCurrentProc(pSym);
		GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
		//------------- Parsing ------------
		Expect(Token::IDENT);
		//------- Abstract Syntax Tree Node ---------
		pNext = new CAct65InterruptIDENT;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext->CreateValue(pSym);
		pInit = OptInit();
		pNext->SetChild(pInit);
		//--------------- Wrap Up ------------------------
		break;
	default:
		break;
	}
	return pNext;

}

CAstNode* CParser::IrqDeclParams()
{
	//--------------------------------------------
	//	IrqDeclParams	-> '(' ')';
	//--------------------------------------------
	CAstNode* pBody = 0;
	CAstNode* pParamList = 0;

	Expect(Token('('));
	pParamList = new CAct65ParamList;
	pParamList->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	Expect(Token(')'));
	return pParamList;
}


CAstNode* CParser::IrqBody()
{
	//--------------------------------------------
	//	IrqBody->IrqDeclParams IrqBody_1;
	//	IrqBody_1->LocalDecls IrqBody_2;
	//	IrqBody_2->Statements;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pChild = 0;
	CAstNode* pStatements = 0;
	CAstNode* pNext = 0;
	CAstNode* pLocal = 0;
	CAstNode* pParamList = 0;

	pN = new CAct65BODY;
	pN->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pParamList = IrqDeclParams();
	pChild = LocalDecls();
	pParamList = CAstNode::MakeNextList(pParamList, pChild);
	//-------------------
	pStatements = Statements();
	pParamList = CAstNode::MakeNextList(pParamList, pStatements);
	pN->SetChild(pParamList);
	SetCurrentProc(0);
	return pN;

}

//----------------- PROC ---------------

CAstNode* CParser::ProcDecl(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	ProcDecl	-> 'IDENT' OptInit ProcDeclParams;
	//--------------------------------------------
	CAstNode* pNext = 0, *pChild = 0;
	CAstNode* pInit = 0;
	CAstNode* pN = 0;
	CSymbol* pSym;
	
	//--------------------
	// Set symbol type to
	// PROC_IDENT
	//--------------------
	//--------------- Declaration --------------
	
	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		pSym = (CSymbol*)GetLexer()->GetLexSymbol();
		pSym->SetToken(Token::PROC_IDENT);
		SetCurrentProc(pSym);
		//-------- Add Typechain to Symbol ---------
		//pSym->CreateTypeChain(pTypeChain);
		GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
		//-------------- Parse ------------------------
		Expect(Token::IDENT);
		pN = new CAct65PROCname;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pN->SetSymbol(pSym);
		if (Accept(Token('=')))
		{
			pInit = OptInit();
		}
		pChild = ProcDeclParams(pSym);
		if (pInit)
		{
			pInit->SetChild(pChild);
			pN->SetChild(pInit);
		}
		else
		{
			pN->SetChild(pChild);
		}
		//-------- Abstract Syntax Tree Node --------
		break;
	default:
		break;
	}
	return pN;

}

CAstNode* CParser::ProcDeclParams(CSymbol* pFuncSym)
{
	//--------------------------------------------
	//	ProcDeclParams	-> '(' ParamList ')' ProcBody;
	//--------------------------------------------
	CAstNode* pNext = 0, *pChild = 0;

	switch (m_LookAheadToken)
	{
	case Token('('):
		Expect(Token('('));
		//--------- Declaration ----------------------
		//----------- Parse --------------------------
		pChild = ParamList(pFuncSym);
		pNext = new CAct65ParamList;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		pNext->SetChild(pChild);
		Expect(Token(')'));
		pChild = ProcBody();
		pNext = CAstNode::MakeNextList(pNext, pChild);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::ProcBody()
{
	//--------------------------------------------
	// ProcBody	-> LocalDecls Statements;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pChild = 0;
	CAstNode* pStatements = 0;
	CAstNode* pNext = 0;
	CAstNode* pLocal = 0;


	pLocal = new CAct65LocalVariables;
	pLocal->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
	);
	pN = new CAct65BODY;
	pN->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pChild = LocalDecls();
	pLocal->SetChild(pChild);
	pNext = CAstNode::MakeNextList(pNext, pLocal);
	//--------------------------------------------
	pStatements = Statements();
	pChild = CAstNode::MakeNextList(pNext, pStatements);
	pNext = pN->SetChild(pChild);
	SetCurrentProc(0);
	return pNext;
}

//----------------- FUNC -----------------

CAstNode* CParser::FuncDecl(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	FuncDecl	-> 'IDENT' OptInit FuncDeclParams;
	//--------------------------------------------
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;
	CAstNode* pInit = 0;
	CSymbol* pSym;

	//--------------------
	// Set symbol type to
	// FUNC_IDENT
	//--------------------
	switch (m_LookAheadToken)
	{
	case Token::IDENT:		// Function Name
		pSym = (CSymbol*)GetLexer()->GetLexSymbol();
		pSym->SetToken(Token::FUNC_IDENT);
		//pSym->CreateTypeChain(pTypeChain);
		SetCurrentProc(pSym);
		GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
		Expect(Token::IDENT);
		pInit = OptInit();
		pN = new CAct65FuncIDENT;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pN->SetSymbol(pSym);
		pN->SetChild(pInit);
		pChild = FuncDeclParams(pSym);
		pNext = CAstNode::MakeNextList(pN, pChild);
		break;
	default:
		break;
	}
	//-----------------------------------------
	return pNext;

}

CAstNode* CParser::FuncDeclParams(CSymbol* pFuncSym)
{
	//--------------------------------------------
	//	FuncDeclParams	-> '(' ParamList ')' FuncBody;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	Expect(Token('('));
	//----------- Parse --------------------------
	pChild = ParamList(pFuncSym);
	pNext = new CAct65ParamList;
	pNext->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
	);
	pNext->SetChild(pChild);
	Expect(Token(')'));
	pChild = FuncBody();
	pNext = CAstNode::MakeNextList(pNext, pChild);
	return pNext;
}

CAstNode* CParser::FuncBody()
{
	//--------------------------------------------
	// FuncBody	-> LocalDecls Statements;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pChild = 0;
	CAstNode* pStatements = 0;
	CAstNode* pNext = 0;
	CAstNode* pLocal = 0;


	pLocal = new CAct65LocalVariables;
	pLocal->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
	);
	pN = new CAct65BODY;
	pN->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pChild = LocalDecls();
	pLocal->SetChild(pChild);
	pNext = CAstNode::MakeNextList(pNext, pLocal);
	//--------------------------------------------
	pStatements = Statements();
	pChild = CAstNode::MakeNextList(pNext, pStatements);
	pNext = pN->SetChild(pChild);
	SetCurrentProc(0);
	return pNext;
}

//-------------------

CAstNode* CParser::OptInit()
{
	//--------------------------------------------
	// OptInit		-> '=' CompConst
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pNext = 0;
	int V = 0;

	switch (m_LookAheadToken)
	{
	case Token('='):
		Expect(Token('='));
		pNext = CompConst();
		break;
	default:
		break;
	}
	return pNext;
}


//-------------------------------------------
// Function Parameters Declarations
//-------------------------------------------

CAstNode* CParser::ParamList(CSymbol* pFuncSym)
{
	//--------------------------------------------
	//	ParamList->ParamTypeSpec Param_1;
	//	Param_1		-> 'RECORDTYPE' ParamTypeSpec Param_1
	//				-> 'CHAR' ParamTypeSpec Param_1
	//				-> 'BYTE' ParamTypeSpec Param_1
	//				-> 'INT' ParamTypeSpec Param_1
	//				-> 'CARD' ParamTypeSpec Param_1
	//				-> 'BOOL' ParamTypeSpec Param_1
	//				-> .
	//				;
	//--------------------------------------------
	// On Entry:
	//	LookaHead.m_pTypeChain = 0 or Don't Care
	//	LookaHead.m_pSymbol = Symbol for function name
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	CChainTypeSpec* pTypeChain = 0;

	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CHAR:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//--------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CHAR);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::CHAR);
			pChild = ParamTypeSpec(pTypeChain, pFuncSym);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65CHAR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::BYTE:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//--------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BYTE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::BYTE);
			pChild = ParamTypeSpec(pTypeChain, pFuncSym);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65BYTE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::CARD:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//---------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::CARD);
			pChild = ParamTypeSpec(pTypeChain, pFuncSym);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65CARD;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::INT:
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INT);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::INT);
			pChild = ParamTypeSpec(pTypeChain, pFuncSym);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65INT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::BOOL:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//---------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BOOL);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::BOOL);
			pChild = ParamTypeSpec(pTypeChain, pFuncSym);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65BOOL;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::RECORDTYPE:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//---------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::PARAM_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPEDEF);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::RECORDTYPE);
			pChild = ParamTypeSpec(pTypeChain, pFuncSym);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65RECTYPE;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::ParamTypeSpec(CChainTypeSpec* pTypeChain, CSymbol* pFuncSym)
{
	//--------------------------------------------
	//	ParamTypeSpec	->DefineParamIdentList ParamTypeSpec_1;
	//	ParamTypeSpec_1	-> 'POINTER' DefineParamIdentList ParamTypeSpec_1
	//					-> 'ARRAY' DefineParamIdentList ParamTypeSpec_1
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	bool Loop = true;
	int LoopCount = 0;

	pNext = DefineParamIdentList(pTypeChain, pFuncSym);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CONST:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CONST);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::CONST);
			pN = new CAct65CONST;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = DefineParamIdentList(pTypeChain, pFuncSym);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::POINTER:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::POINTER);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::POINTER);
			pChild = DefineParamIdentList(pTypeChain, pFuncSym);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN = new CAct65POINTER;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::ARRAY:
			//----------- Declaration -----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::ARRAY);
			pTypeChain->AddToTail(pOTC);
			//-------------- Parsing ------------------------
			Expect(Token::ARRAY);
			pChild = DefineParamIdentList(pTypeChain, pFuncSym);
			//------- Abstract Syntax Tree Node --------------
			pN = new CAct65ARRAY;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::DefineParamIdentList(CChainTypeSpec* pTypeChain, CSymbol* pFuncSym)
{
	//--------------------------------------------
	//	DefineParamIdentList	->DefineParamIdent DefineParamIdentList_1;
	//	DefineParamIdentList_1	-> ',' DefineParamIdent DefineParamIdentList_1
	//							-> .
	//							;
	//
	// LookaHead.m_Token.....LookaHead token
	// LookaHead.m_pSymbol...Function Symbol Name
	// LookaHead.m_pTypeChain.Type Chain for
	//                        This group of
	//						  Identifiers
	// LookaHead.m_pNode......Previous Node
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CChainTypeSpecItem* pOTC = 0;

	pNext = DefineParamIdent(pTypeChain, pFuncSym);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):

			Expect(Token(','));
			pChild = DefineParamIdent(pTypeChain, pFuncSym);
			pNext = CAstNode::MakeNextList(pNext, pChild);;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::DefineParamIdent(CChainTypeSpec* pTypeChain, CSymbol* pFuncSym)
{
	//--------------------------------------------
	//	DefineParamIdent	-> 'IDENT';
	// 
	// LookaHead.m_Token.....LookaHead token
	// LookaHead.m_pSymbol...Function Symbol Name
	// LookaHead.m_pTypeChain.Type Chain for
	//                        This group of
	//						  Identifiers
	// LookaHead.m_pNode......Previous Node
	//--------------------------------------------
	CAstNode* pN = 0;
	CSymbol* pSym = 0;

	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		//--------------- Declaration -----------------
		pSym = GetLexer()->GetLexSymbol();
		pSym->SetToken(Token::VAR_PARAM);
		pFuncSym->AddToTail(pSym, CBin::SubList::PARAMETERS);
		//--------------------- Parse ------------------------
		Expect(Token::IDENT);
		//--------------- Abstract Syntax  --------------------
		pN = new CAct65VarParameter;
		pN->SetSymbol(pSym);
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		break;
	default:
		// error - Expected an Identifier
		break;
	}
	return pN;
}




//-----------------------------------------------
// Local Variableas
//-----------------------------------------------


CAstNode* CParser::LocalDecls()
{
	//--------------------------------------------
	//	LocalDcls		->LocalVarDecls LocalTypeDef_1;
	//	LocalTypeDef_1	-> 'TYPE' 'IDENT' EndTypeDef LocalVarDecls LocalTypeDef_1
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CSymbol* pSym = 0;

	pNext = LocalVarDecls();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::TYPE:
			Expect(Token::TYPE);
			pChild = TypeDef();
			pN = new CAct65TYPE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pChild);
			//-------------------------------------------
			pNext = LocalVarDecls();
			pNext = CAstNode::MakeNextList(pNext, pN);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::LocalVarDecls()
{
	//--------------------------------------------
	//	LocalVarDecls	->LocalTypeSpec LocalVarDecls_1;
	//	LocalVarDecls_1	-> 'CHAR' LocalTypeSpec  LocalVarDecls_1
	//					-> 'BYTE' LocalTypeSpec  LocalVarDecls_1
	//					-> 'INT' LocalTypeSpec  LocalVarDecls_1
	//					-> 'CARD' LocalTypeSpec  LocalVarDecls_1
	//					-> 'BOOL' LocalTypeSpec LocalVarDecls_1
	//					-> 'RECORDTYPE' LocalTypeSpec LocalVarDecls_1
	//					-> .
	//					;
	//--------------------------------------------
	// On Entry:
	//	LookaHead.m_pTypeChain = 0 or Don't Care
	//	LookaHead.m_pSymbol = Symbol for function name
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	CChainTypeSpec* pTypeChain = 0;
	CSection* pSection = FindSection("LOCALS");

	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CHAR:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::LOCAL_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//---------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CHAR);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::CHAR);
			pChild = LocalTypeSpec(pTypeChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65CHAR;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::BYTE:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::LOCAL_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//-----------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BYTE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::BYTE);
			pChild = LocalTypeSpec(pTypeChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65BYTE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::CARD:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::LOCAL_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CARD);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::CARD);
			pChild = LocalTypeSpec(pTypeChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65CARD;;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::INT:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::LOCAL_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::INT);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::INT);
			pChild = LocalTypeSpec(pTypeChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65INT;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);	
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::BOOL:
			//--------------- Declaration -------------
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::LOCAL_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::BOOL);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::BOOL);
			pChild = LocalTypeSpec(pTypeChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65BOOL;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		case Token::RECORDTYPE:
			pTypeChain = new CChainTypeSpec;
			pTypeChain->Create();
			//----------------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::LOCAL_SCOPE);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//-------------------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::TYPEDEF);
			pTypeChain->AddToTail(pOTC);		//node -> ROOT
			//------------------ Parse ------------------------
			Expect(Token::RECORDTYPE);
			pChild = LocalTypeSpec(pTypeChain);
			//-------- Abstract Syntax Tree Node --------------
			pN = new CAct65RECTYPE;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->SetChild(pChild);
			pNext = CAstNode::MakeNextList(pNext, pN);
			delete pTypeChain;
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::LocalTypeSpec(CChainTypeSpec* pTypeChain)
{
	//--------------------------------------------
	//	LocalTypeSpec	->IdentList LocalTypeSpec_1;
	//	LocalTypeSpec_1	-> 'POINTER' IdentList LocalTypeSpec_1
	//					-> 'ARRAY' IdentList LocalTypeSpec_1
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;
	CChainTypeSpecItem* pOTC = 0;
	bool Loop = true;
	int LoopCount = 0;
	CSection* pSection = FindSection("LOCALS");

	pNext = IdentList(pTypeChain);
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token::CONST:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::CONST);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::CONST);
			pN = new CAct65CONST;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				pSection
			);
			pChild = IdentList(pTypeChain);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::POINTER:
			//-------------- Declaration ----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::POINTER);
			pTypeChain->AddToTail(pOTC);
			//---------------- Parsing -------------------
			Expect(Token::POINTER);
			pN = new CAct65POINTER;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//--------- Abstract Syntax Tree Node ----------------------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		case Token::ARRAY:
			//----------- Declaration -----------------------
			pOTC = new CChainTypeSpecItem;
			pOTC->Create();
			pOTC->SetSpec(TypeSpec::ARRAY);
			pTypeChain->AddToTail(pOTC);
			//-------------- Parsing ------------------------
			Expect(Token::ARRAY);
			pN = new CAct65ARRAY;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IdentList(pTypeChain);
			//------- Abstract Syntax Tree Node --------------
			pN->SetChild(pChild);
			pNext = CAstNode::AddToChildChain(pNext, pN);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

//-------------------------------
// Compiler Constants
//-------------------------------


CAstNode* CParser::ConstListEnd()
{
	//--------------------------------------------
	//	ComstListEnd	->CompConst ComstListEnd_1;
	//	ComstListEnd_1	-> ']'
	//					-> ',' CompConst ComstListEnd_1
	//					-> .
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = CompConst();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(']'):
			Expect(Token(']'));
			Loop = false;
			break;
		case Token(','):
			Expect(Token(','));
			pChild = CompConst();
			pNext = CAstNode::MakeNextList(pNext,pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::CompConst()
{
	//--------------------------------------------
	// CompConst		-> BaseCompConst CompConst_1;
	// CompConst_1		-> '+' BaseCompConst CompConst_1
	//					-> '-' BaseCompConst CompConst_1
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN= 0;
	CAstNode* pNext = 0, *pChild = 0;

	pNext = BaseCompConst();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('+'):
			Expect(Token('+'));
			pChild = BaseCompConst();
			pN = new CAct65ADD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = pN->MakeNode(pChild, pNext);
			break;
		case Token('-'):
			Expect(Token('-'));
			pChild = BaseCompConst();
			pN = new CAct65SUB;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pNext = pN->MakeNode(pChild, pNext);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::BaseCompConst()
{
	//--------------------------------------------
	//	BaseCompConst	-> 'NUMBER'
	//					-> 'CUR_LOC'
	//					-> '@' IDENT
	//					-> 'INTERRUPT_IDENT'
	//					-> 'FUNC_IDENT'
	//					-> 'PROC_IDENT'
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pNext= 0;
	CValue* pVal = 0;
	CSymbol* pSym = 0;
	CChainTypeSpecItem* pTCobj = 0;
	int V = 0;
	CSection* pSec = 0;

	switch (m_LookAheadToken)
	{
	case Token::NUMBER:
		V = GetLexer()->GetLexValue();
		pVal = new CValue;
		pVal->Create(V);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pTCobj = new CChainTypeSpecItem;
		pTCobj->SetSpec(TypeSpec::CONSTANT);
		pVal->GetTypeChain()->AddToHead(pTCobj);
		pNext = new CAct65NUMBER;
		pNext->SetValue(pVal);
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		Expect(Token::NUMBER);
		break;
	case Token::CUR_LOC:
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		V = pSec->GetLocationCounter();
		pVal = new CValue;
		pVal->Create(V);
		pTCobj = new CChainTypeSpecItem;
		pTCobj->SetSpec(TypeSpec::CONSTANT);
		pVal->GetTypeChain()->AddToHead(pTCobj);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pVal->GetSymbol()->SetSection(pSec);
		pNext = new CAct65CurrentLocation;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		pNext->SetValue(pVal);
		Expect(Token::CUR_LOC);
		break;
	case Token('@'):
		Expect(Token('@'));
		pVal = new CValue;
		pVal->Create(GetLexer()->GetLexSymbol());
		pVal->SetValueType(CValue::ValueType::ADDRESS_OF);
		pTCobj = new CChainTypeSpecItem;
		pTCobj->SetSpec(TypeSpec::CONSTANT);
		pVal->GetTypeChain()->AddToHead(pTCobj);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pVal->GetSymbol()->SetSection(pSec);
		pNext = new CAct65AdrOfCONST;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		pNext->SetValue(pVal);
		Expect(Token::IDENT);
		break;
	case Token::INTERRUPT_IDENT:
		pVal = new CValue;
		pVal->Create(GetLexer()->GetLexSymbol());
		pVal->SetValueType(CValue::ValueType::ADDRESS_OF);
		pTCobj = new CChainTypeSpecItem;
		pTCobj->SetSpec(TypeSpec::CONSTANT);
		pVal->GetTypeChain()->AddToHead(pTCobj);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pVal->GetSymbol()->SetSection(pSec);
		pNext = new CAct65AddrOfINTERRUPT;
		pNext->SetValue(pVal);
		Expect(Token::INTERRUPT_IDENT);
		break;
	case Token::FUNC_IDENT:
		pVal = new CValue;
		pVal->Create(GetLexer()->GetLexSymbol());
		pVal->SetValueType(CValue::ValueType::ADDRESS_OF);
		pTCobj = new CChainTypeSpecItem;
		pTCobj->SetSpec(TypeSpec::CONSTANT);
		pVal->GetTypeChain()->AddToHead(pTCobj);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pVal->GetSymbol()->SetSection(pSec);
		pNext = new CAct65FuncADDR;
		pNext->SetValue(pVal);
		Expect(Token::FUNC_IDENT);
		break;
	case Token::PROC_IDENT:
		pVal = new CValue;
		pVal->Create(GetLexer()->GetLexSymbol());
		pVal->SetValueType(CValue::ValueType::ADDRESS_OF);
		pTCobj = new CChainTypeSpecItem;
		pTCobj->SetSpec(TypeSpec::CONSTANT);
		pVal->GetTypeChain()->AddToHead(pTCobj);
		pSec = (CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE);
		pVal->GetSymbol()->SetSection(pSec);
		pNext = new CAct65ProcADDR;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		pNext->SetValue(pVal);
		Expect(Token::PROC_IDENT);
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::EXPECTED_CONSTANT);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CParser::BaseCompConst: Line %d: Expected a Constant\n",
			GetLexer()->GetLineNumber()
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		break;
	}
	return pNext;
}


//-----------------------------------------------------------
// Inline Assembler Methods
//-----------------------------------------------------------


//------------------------------------------------
// Assembler Statement
//------------------------------------------------


CAstNode* CParser::Asm()
{
	//--------------------------------------------
	//	Asm		->AsmStmts Asm_1;
	//	Asm_1	-> '}'
	//			->AsmStmts Asm_1
	//			;
	//--------------------------------------------
	CAstNode* pNext = 0, * pChild = 0;
	bool bLoop = true;

	pNext = AsmStatements();
	while (bLoop)
	{
		switch (m_LookAheadToken)
		{
		case Token('}'):
			Expect(Token('}'));
			bLoop = false;
			break;
		case Token::END:
			Expect(Token::END);
			bLoop = false;
			break;
		default:
			pChild = AsmStatements();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		}
	}
	return pNext;
}


//--------------------------------------------------
// Instruction/PL65 Statements Parsing
//--------------------------------------------------

CAstNode* CParser::AsmStatements()
{
	//--------------------------------------------------
	//AsmStmts->OptLabel AsmStmts_1;
	//AsmStmts_1		-> 'ADC'  Operand  OptLabel AsmStmts_1 //ALU Opcodes		
	//	-> 'AND'  Operand  OptLabel AsmStmts_1
	//	-> 'EOR'  Operand OptLabel AsmStmts_1
	//	-> 'ORA'  Operand 	OptLabel AsmStmts_1
	//	-> 'CMP'  Operand OptLabel AsmStmts_1
	//	-> 'SBC'  Operand OptLabel AsmStmts_1
	//	-> 'LDA'  Operand OptLabel AsmStmts_1
	//	-> 'STA'  Operand OptLabel AsmStmts_1
	//	-> 'ASL' Operand OptLabel AsmStmts_1			//shift addressing modes
	//	-> 'ROL' Operand OptLabel AsmStmts_1
	//	-> 'LSR' Operand OptLabel AsmStmts_1
	//	-> 'ROR' Operand OptLabel AsmStmts_1
	//	-> 'BCC' RelAddressingMode OptLabel AsmStmts_1				// Branch Op Codes
	//	-> 'BCS' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BEQ' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BMI' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BNE' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BPL' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BVC' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BVS' RelAddressingMode OptLabel AsmStmts_1
	//	-> 'BIT' Operand OptLabel AsmStmts_1			//BIT opcode
	//	-> 'BRK' OptLabel AsmStmts_1				//Implied Addressing Mode 
	//	-> 'CLC' OptLabel AsmStmts_1
	//	-> 'CLD' OptLabel AsmStmts_1
	//	-> 'CLI' OptLabel AsmStmts_1
	//	-> 'CLV' OptLabel AsmStmts_1
	//	-> 'DEX' OptLabel AsmStmts_1
	//	-> 'DEY' OptLabel AsmStmts_1
	//	-> 'INX' OptLabel AsmStmts_1
	//	-> 'INY' OptLabel AsmStmts_1
	//	-> 'NOP' OptLabel AsmStmts_1
	//	-> 'PHA' OptLabel AsmStmts_1
	//	-> 'PLA' OptLabel AsmStmts_1
	//	-> 'PHP' OptLabel AsmStmts_1
	//	-> 'PLP' OptLabel AsmStmts_1
	//	-> 'RTI' OptLabel AsmStmts_1
	//	-> 'RTS' OptLabel AsmStmts_1
	//	-> 'SEC' OptLabel AsmStmts_1
	//	-> 'SED' OptLabel AsmStmts_1
	//	-> 'SEI' OptLabel AsmStmts_1
	//	-> 'TAX' OptLabel AsmStmts_1
	//	-> 'TAY' OptLabel AsmStmts_1
	//	-> 'TXA' OptLabel AsmStmts_1
	//	-> 'TYA' OptLabel AsmStmts_1
	//	-> 'TXS' OptLabel AsmStmts_1
	//	-> 'TSX' OptLabel AsmStmts_1
	//	-> 'INC' Operand OptLabel AsmStmts_1			//Inc/Dec Addressing Modes
	//	-> 'DEC' Operand OptLabel AsmStmts_1
	//	-> 'JMP' Operand OptLabel AsmStmts_1		// Jump
	//	-> 'JSR' Operand OptLabel AsmStmts_1			// Jump To Subroutine
	//	-> 'CPX'  Operand OptLabel AsmStmts_1
	//	-> 'CPY'  Operand OptLabel AsmStmts_1
	//	-> 'LDX' Operand OptLabel AsmStmts_1
	//	-> 'LDY' Operand OptLabel AsmStmts_1
	//	-> 'STX' Operand OptLabel AsmStmts_1
	//	-> 'STY' Operand OptLabel AsmStmts_1
	//	-> 'PROC' AsmProcEnd OptLabel AsmStmts_1
	//	-> 'DS' AsmConstant OptLabel AsmStmts_1
	//	-> 'DB' AsmConstList OptLabel AsmStmts_1
	//	-> 'DW' AsmConstList OptLabel AsmStmts_1
	//	-> 'DL' AsmConstList OptLabel AsmStmts_1
	//	-> 'DAS' 'STRING' OptLabel AsmStmts_1
	//	-> 'DCS' 'STRING' OptLabel AsmStmts_1
	//	-> 'ORG' AsmConstant OptLabel AsmStmts_1
	//	-> 'PUSH' PushSourceList OptLabel AsmStmts_1
	//	-> 'POP' PopDestList OptLabel AsmStmts_1
	//	-> 'IFF' IFFend OptLabel AsmStmts_1
	//	-> .
	//	;
	//--------------------------------------------------
	bool Loop = true;
	CAstNode* pChild = 0;
	CAstNode* pLabelNode = 0;	// label node for this statement, this is the "NEXT" node
	CAstNode* pN = 0;
	CAstNode* pASMstmtList = 0;
	Token OpCodeToken = Token::NONE;
	CAct65Opcode* pOpCode = 0;
	CValue* pValue = 0;
	int Address = 0;
	CSymbol* pSym = 0;

	pLabelNode = OptLabel();
	while(Loop)
	{
		OpCodeToken = m_LookAheadToken;
		switch(OpCodeToken)
		{
		case Token::ADC:	//ALU addressing
		case Token::AND:
		case Token::CMP:
		case Token::EOR:
		case Token::LDA:
		case Token::ORA:
		case Token::SBC:
		case Token::STA:	//store accumalator 
		case Token::ASL:	//shift addressing modes
		case Token::LSR:
		case Token::ROL:
		case Token::ROR:
		case Token::BIT:
		case Token::CPX:	//compare index registers
		case Token::CPY:
		case Token::DEC:	//inc/dec
		case Token::INC:
		case Token::LDX:	//load index register
		case Token::LDY:
		case Token::STX:	//store index registers
		case Token::STY:
		case Token::JSR:	//jsr addressing modes
		case Token::JMP:	//jump addressing modes
			Expect(OpCodeToken);
			if (OpCodeToken == Token::STY)
			{
				printf("STY\n");
			}
			if (OpCodeToken == Token::JMP)
			{
				pChild = JmpOperand();
			}
			else
			{
				pChild = Operand();
			}
			pOpCode = new CAct65Opcode;
			pOpCode->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pOpCode->SetOpCodeToken(OpCodeToken);
			pOpCode->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pOpCode);
			pLabelNode = OptLabel();
			DebugTraverse(pOpCode, "ALU/etc", 20, 20);
			break;
		case Token::BCC:	//Branch Operations relative addressing
		case Token::BCS:
		case Token::BEQ:
		case Token::BMI:
		case Token::BNE:
		case Token::BPL:
		case Token::BVC:
		case Token::BVS:
			Expect(OpCodeToken);
			pChild = RelAddressingMode(OpCodeToken, pLabelNode);
			pOpCode = new CAct65Opcode;
			pOpCode->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			pOpCode->SetOpCodeToken(OpCodeToken);
			pOpCode->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pOpCode);
			pLabelNode = OptLabel();
			break;
		case Token::BRK:	//implicit addressing
		case Token::CLC:
		case Token::CLD:
		case Token::CLI:
		case Token::CLV:
		case Token::DEX:
		case Token::DEY:
		case Token::INX:
		case Token::INY:
		case Token::NOP:
		case Token::PHA:
		case Token::PLA:
		case Token::PHP:
		case Token::PLP:
		case Token::RTI:
		case Token::RTS:
		case Token::SEC:
		case Token::SED:
		case Token::SEI:
		case Token::TAX:
		case Token::TAY:
		case Token::TXA:
		case Token::TYA:
		case Token::TXS:
		case Token::TSX:
			Expect(OpCodeToken);
			pOpCode = new CAct65Opcode;
			pOpCode->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			pOpCode->SetOpCodeToken(OpCodeToken);
			pOpCode->SetChild(pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pOpCode);
			pLabelNode = OptLabel();
			break;
		case Token::PROC:
			Expect(Token::PROC);
			pChild = AsmProcEnd();
			pN = new CAct65PROCasm;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::DS:		// define storage
			Expect(Token::DS);
			pChild = AsmConstant();
			pN = new CAct65DS;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::DB:		// define byte constant
			Expect(Token::DB);
			pChild = AsmConstList();
			pN = new CAct65DB;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			DebugTraverse(pN, "DW", 20, 20);	// TODO: remove this debug code
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::DW:		// define word constant
			Expect(Token::DW);
			pChild = AsmConstList();
			pN = new CAct65DW;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			DebugTraverse(pN, "DW", 20, 20);	// TODO: remove this debug code
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::DL:		// define long constant
			Expect(Token::DL);
			pChild = AsmConstList();
			pN = new CAct65DL;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			DebugTraverse(pN, "DW", 20, 20);	// TODO: remove this debug code
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::DAS:	//define action string
			Expect(Token::DAS);
			pChild = AsmConstList();
			pN = new CAct65DAS;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::DCS:	//define 'C' string
			Expect(Token::DCS);
			pChild = AsmConstList();
			pN = new CAct65DCS;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			DebugTraverse(pN, "DW", 20, 20);	// TODO: remove this debug code
			pLabelNode = OptLabel();
			break;
		case Token::ORG:		// set location counter
			Expect(Token::ORG);
			pChild = AsmConstant();
			pN = new CAct65ORG;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::PUSH:		// push data onto stack
			Expect(Token::PUSH);
			pN = new CAct65PUSH;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = PushSourceList();
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::POP:		// pop data from stack	
			Expect(Token::POP);
			pN = new CAct65POP;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = PopDestList();
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			DebugTraverse(pN, "POP", 20, 20);	// TODO: remove this debug code")
			pLabelNode = OptLabel();
			break;
		case Token::IFF:		// conditional assembly
			Expect(Token::IFF);
			pN = new CAct65IFF;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pChild = IFFend();
			pN->MakeNode(pChild, pLabelNode);
			pASMstmtList = CAstNode::MakeNextList(pASMstmtList, pN);
			pLabelNode = OptLabel();
			break;
		case Token::IDENT:
			//---------------------------------------------
			// If we end up here, somebody forgot to put
			// a (:) in front of a label.
			//---------------------------------------------
			pSym = GetLexer()->GetLexSymbol();
			fprintf(stderr, "Line %d: Missing ':' in front of label %s\n", GetLexer()->GetLineNumber(), pSym->GetName());
			CActionApp::Act()->Exit(EXITCODE_SYNTAX_ERROR);
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pASMstmtList;
}


//------------------------------------------
// Optional Label
//------------------------------------------
// Labels
// <symbol>:	Global Label
// :<symbol>	Local Label
//------------------------------------------

CAstNode* CParser::OptLabel()
{
	//--------------------------------------------
	//	OptLabel		->LocalLabel GlobalLabel_1;
	//	GlobalLabel_1	-> ':' 
	//					-> .		
	//					;
	//--------------------------------------------
	bool bLoop = true;
	CAstNode* pNext = 0, * pChild = 0;
	CValue* pVal = 0;

	pNext = LocalLabel();
	switch (m_LookAheadToken)
	{
	case Token(':'):
		Expect(Token(':'));
		if (pNext->GetValue()->GetValueType() == CValue::ValueType::LOCAL_LABEL)
		{
			fprintf(stderr, "Line %d: Local Label %s cannot be a Global Label\nStupid Error, you have a \':\' on both sides of the Label\n", 
				GetLexer()->GetLineNumber(), 
				pNext->GetValue()->GetSymbol()->GetName()
			);
			CActionApp::Act()->Exit(EXITCODE_SYNTAX_ERROR);
		}
		else
		{
			pVal = pNext->GetValue();
			pVal->SetValueType(CValue::ValueType::GLOBAL_LABEL);
		}
		break;
	default:
		bLoop = false;
		break;
	}
	return pNext;
}

CAstNode* CParser::LocalLabel()
{
	//--------------------------------------------
	//	LocalLabel		-> ':' LocalLabel
	//					->Label
	//					;
	//--------------------------------------------
	CAstNode* pNext = 0;
	bool bLocalLabel = false;
	CValue* pVal = 0;
	CSymbol* pSym = 0;

	switch (m_LookAheadToken)
	{
	case Token(':'):
		Expect(Token(':'));
		bLocalLabel = true;
		break;
	}
	pNext = Label();
	if (pNext)
	{
		CAct65Label* pLabel = dynamic_cast<CAct65Label*>(pNext);
		if (pLabel)
		{
			pVal = pLabel->GetValue();
			if (bLocalLabel)
			{
				//---------------------------------------------
				// Now things get a little tricky.  The symbol
				// is currently in the global symbol tabel.
				// If there is a current procedure (PROC,
				// FUNC or INTERRUPT), then we need to move
				// that symbol into the local symbol table
				// that is maintained by the procedure.
				// What Fun!
				//---------------------------------------------
				pVal->SetValueType(CValue::ValueType::LOCAL_LABEL);
				pSym = pVal->GetSymbol();
				GetSymTab()->RemoveSymbol(pSym);
				if (GetCurrentProc())
				{
					if (GetCurrentProc()->GetPrivateSymTab() == nullptr)
					{
						GetCurrentProc()->CreatePrivateSymTab();
					}
					GetCurrentProc()->GetPrivateSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::LOCAL_SCOPE);
				}
				else
				{
					fprintf(stderr, "Line %d: Local Label %s cannot be defined outside of a PROC/FUNC/INTERRUPT\n",
						GetLexer()->GetLineNumber(),
						pSym->GetName()
					);
					CActionApp::Act()->Exit(EXITCODE_SYNTAX_ERROR);
				}
			}
		}
	}
	return pNext;
}

CAstNode* CParser::Label()
{
	//--------------------------------------------
	//	Label		-> IDENT
	//				-> .
	//				;
	//--------------------------------------------
	CValue* pVal = 0;
	CAstNode* pNext = 0;
	CSymbol* pSym = 0;

	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		//---------------------------------------------
		// This symbol has never been used, so this is
		// where it is going to be defined.
		//---------------------------------------------
		pSym = GetLexer()->GetLexSymbol();
		pSym->SetToken(Token::LABEL);
		pVal = new CValue;
		pVal->Create(pSym);
		pVal->SetValueType(CValue::ValueType::NONE);
		pSym->SetSection(GetCurrentSection());
		pNext = new CAct65Label;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			GetCurrentSection()
		);
		pNext->SetValue(pVal);
		Expect(Token::IDENT);
		break;
	case Token::LABEL:
		pSym = GetLexer()->GetLexSymbol();
		if (strcmp(pSym->GetName(), "Go") == 0)
		{
			fprintf(CActionApp::Act()->LogFile(), "Line %d: Label %s is a reserved word\n", GetLexer()->GetLineNumber(), pSym->GetName());
		}
		if (pSym->IsUnResolved())
		{
			pVal = new CValue;
			pVal->Create(pSym);
			pVal->SetValueType(CValue::ValueType::NONE);
			pNext = new CAct65Label;
			pNext->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE",
					CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			pNext->SetValue(pVal);
		}
		else
		{
			fprintf(
				CActionApp::Act()->LogFile(),
				"Line %d: Redefinition of label %s\n",
				GetLexer()->GetLineNumber(),
				GetLexer()->GetLexSymbol()->GetName()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		}
		Expect(Token::LABEL);
		break;
	default:
		break;
	}
	return pNext;
}


//------------------------------------------
// Operand (addressing modes)
//------------------------------------------

CAstNode* CParser::Operand()
{
	//--------------------------------------------------
	//	Operand		->	Absolute Operand_1;
	//	Operand_1	-> '#' Immediate
	//				-> '(' Indirect
	//				-> 'AREG'
	//				-> .
	//				;
	//--------------------------------------------------
	CAstNode* pAbs = 0;
	CAstNode* pChild = 0;
	CAct65AsmOperand* pOperand = 0;
	CValue* pValue = 0;
	Token OpCodeToken = Token::NONE;

	pOperand = new CAct65AsmOperand;
	pOperand->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	switch (m_LookAheadToken)
	{
	case Token('#'):
		Expect(Token('#'));
		pChild = Immediate();
		pOperand->SetChild(pChild);
		break;
	case Token('('):
		Expect(Token('('));
		pChild = Indirect();
		pOperand->SetChild(pChild);
		break;
	case Token::AREG:
		Expect(Token::AREG);
		pChild = new CAct65AsmAREG;
		pChild->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pOperand->SetChild(pChild);
		break;
	default:
		pChild = Absolute();
		pOperand->SetChild(pChild);
		break;
	}
	return pOperand;
}

CAstNode* CParser::JmpOperand()
{
	CAstNode* pAbs = 0;
	CAstNode* pChild = 0;
	CAct65AsmOperand* pOperand = 0;
	CValue* pValue = 0;
	Token OpCodeToken = Token::NONE;

	pOperand = new CAct65AsmOperand;
	pOperand->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(),
		(CSection*)GetSymTab()->FindSymbol(
			"CODE",
			CBin::BinType::SECTION,
			TypeSpec::NONE
		)
	);
	switch (m_LookAheadToken)
	{
	case Token('('):
		Expect(Token('('));
		pChild = Indirect();
		pOperand->SetChild(pChild);
		break;
	default:
		pChild = Absolute();
		pOperand->SetChild(pChild);
		break;
	}
	return pOperand;
}


//--------------------------------------------------
// Addressing Modes
//--------------------------------------------------

CAstNode* CParser::Indirect()
{
	//--------------------------------------------------
	//	Indirect	-> AsmConstant  Indirect_1;
	//	Indirect_1	-> ')' IndirectY
	//				-> ',' IndirectX
	//				-> .
	//				;
	//--------------------------------------------------
	CAstNode* pNext = 0, * pN = 0;
	CAct65AsmYREG* pYREG = 0;
	CAct65AsmXREG* pXREG = 0;

	pNext = AsmConstant();
	switch (m_LookAheadToken)
	{
	case Token(')'):	//indirect indexed,Y
		Expect(Token(')'));
		pYREG = (CAct65AsmYREG*)IndirectY();
		pN = new CAct65AsmIndirectAddrMode;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pN->MakeNode(pYREG, pNext);
		break;
	case Token(','):	// indexed indirect X 
		Expect(Token(','));
		pXREG = (CAct65AsmXREG*)IndexedIndirectX();
		pN = new CAct65AsmIndirectAddrMode;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pN->MakeNode(pXREG, pNext);
		break;
	default:
		break;
	}
	return pN;
}

CAstNode* CParser::IndirectY()
{
	//---------------------------------------
	// Indirect_2	-> ',' 'YREG'
	//				-> .
	//				;
	//---------------------------------------
	CAstNode* pNode = 0;

	switch (m_LookAheadToken)
	{
	case Token(','):
		Expect(Token(','));
		Expect(Token::YREG);
		pNode = new CAct65AsmYREG;
		pNode->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		break;
	default:
		break;
	}
	return pNode;
}

CAstNode* CParser::IndexedIndirectX()
{
	CAstNode* pNode = 0;
	CValue* pIndexRegValue = 0;

	switch (m_LookAheadToken)
	{
	case Token::XREG:
		Expect(Token::XREG);
		pNode = new CAct65AsmXREG;
		pNode->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pIndexRegValue = new CValue;
		pIndexRegValue->Create(CValue::ValueType::XREG);
		Expect(Token(')'));
		break;
	default:
		break;
	}
	return pNode;
}


CAstNode* CParser::Immediate()
{
	//---------------------------------------
	//	Immediate	->AsmConstant;
	//---------------------------------------
	CValue* pValue = 0;
	CAct65AsmImmediate* pImdData = 0;
	CAstNode* pChild;

	pChild = AsmConstant();
	pImdData = new CAct65AsmImmediate;
	pImdData->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pImdData->SetChild(pChild);
	return pImdData;
}

CAstNode* CParser::Absolute()
{
	//---------------------------------------
	// Absolute:
	//	Absolute	->AsmConstant Absolute_1;
	//	Absolute_1	-> ',' OptIndexReg
	//				-> .
	//				;
	//	Generates Opcode and argument for
	// Absolute and Zero Page Arguments
	// with or without index registers
	//---------------------------------------
	// The arguments can be eiter a litteral
	// such as a NUMBER or it can be a LABEL.
	//---------------------------------------

	CValue* pOperandValue = 0;
	AdrModeType AddressMode = AdrModeType::NA;
	CAstNode* pNext = 0;
	CAstNode* pChild = 0;
	CAct65AsmAbsoluteAdrMode* pAbsAdrMode = 0;

	pNext = AsmConstant();	// GetAddress
	switch (m_LookAheadToken)
	{
	case Token(','):	//indexed
		Expect(Token(','));
		pChild = IndexRegister();
		pNext->SetChild(pChild);
		pAbsAdrMode = new CAct65AsmAbsoluteAdrMode;
		pAbsAdrMode->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pAbsAdrMode->SetChild(pNext);
		break;
	default:
		pAbsAdrMode = new CAct65AsmAbsoluteAdrMode;
		pAbsAdrMode->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pAbsAdrMode->SetChild(pNext);
		break;
	}
	return pAbsAdrMode;
}

CAstNode* CParser::IndexRegister()
{
	//---------------------------------------
	// IndexReg		-> YReg XReg;
	// XReg			-> 'XREG'
	//				-> .
	//				;
	//---------------------------------------
	CAstNode* pNext = 0;
	CValue* pRegValue = 0;

	pNext = YReg();
	switch (m_LookAheadToken)
	{
	case Token::XREG:
		Expect(Token::XREG);
		pNext = new CAct65AsmXREG;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pRegValue = new CValue;
		pRegValue->Create(CValue::ValueType::XREG);
		pNext->SetValue(pRegValue);
		break;		
	}
	return pNext;
}

CAstNode* CParser::YReg()
{
	//---------------------------------------
	//	YReg		-> 'YREG'
	//				-> .
	//				;
	//---------------------------------------
	CAstNode* pNext = 0;
	CValue* pRegValue = 0;

	switch (m_LookAheadToken)
	{
	case Token::YREG:
		Expect(Token::YREG);
		pNext = new CAct65AsmYREG;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pRegValue = new CValue;
		pRegValue->Create(CValue::ValueType::YREG);
		pNext->SetValue(pRegValue);
		break;
	default:
		break;
	}
	return pNext;
}

CSymbol* CParser::GenerateSymbol(const char* pPrefix)
{
	CSymbol* pTheNewSymbol = 0;
	char* s = new char[256];

	pTheNewSymbol = new CSymbol;
	sprintf_s(s, 256, "%s_%d", pPrefix, pTheNewSymbol->GetID());
	pTheNewSymbol->SetName(s);
	delete[]s;
	return pTheNewSymbol;
}


//------------------------------------------
// Branch Instructions Addressing Mode
//------------------------------------------

CAstNode* CParser::RelAddressingMode(Token OpCodeToken, CAstNode* pLabel)
{
	//--------------------------------------------------
	//	RelAddressingMode	-> AsmConstant;
	//--------------------------------------------------
	CAstNode* pChild = 0;
	CAct65AsmRelativeAdrMode* pRelAdrMode = 0;
	CValue* pValue = 0;

	pChild = AsmConstant();
	pRelAdrMode = new CAct65AsmRelativeAdrMode;
	pRelAdrMode->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pRelAdrMode->SetChild(pChild);
	return pRelAdrMode;
}

//---------------------------------------------
//	Optional Index Registers
//---------------------------------------------

CReg::RegType CParser::OptIndexReg()
{
	//--------------------------------------------------
	//	OptIndexReg_1	-> XREG
	//					-> YREG
	//					;
	//--------------------------------------------------
	CReg::RegType Reg = CReg::RegType::NONE;

	switch (m_LookAheadToken)
	{
	case Token::XREG:
		Expect(Token::XREG);
		Reg = CReg::RegType::X;
		break;
	case Token::YREG:
		Expect(Token::YREG);
		Reg = CReg::RegType::Y;
		break;
	default:
		Reg = CReg::RegType::NONE;
		break;
	}
	return Reg;
}

//------------------------------------------------
// IFF Statement
//------------------------------------------------


CAstNode* CParser::IFFend()
{
	//--------------------------------------------
	//	IFFend		-> IFFthenpart IFFend_1;
	//	IFFend_1	-> 'FFI';
	//--------------------------------------------
	CAstNode* pIFFthenPart = 0;
	CAstNode* pNFFI = 0;

	pIFFthenPart = IFFthenpart();
	switch (m_LookAheadToken)
	{
	case Token::FFI:
		Expect(Token::FFI);
		pNFFI = new CAct65FFI;
		pNFFI->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		pIFFthenPart = CAstNode::MakeNextList(
			pIFFthenPart,
			pNFFI
		);
		break;
	default:
		break;
	}
	return pIFFthenPart;
}

CAstNode* CParser::IFFthenpart()
{
	//--------------------------------------------
	//	IFFthenpart		->IffRelOper IFFthenpart_1;
	//	IFFthenpart_1	-> 'THEN' AsmLabel
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pIffRelOper = 0;
	CAstNode* pTHEN = 0;
	CAstNode* pLabel = 0;
	CAstNode* pChild = 0;
	CSymbol* pLabelSym = 0;
	CValue* pValue = 0;

	pIffRelOper = IffRelOper();
	switch (m_LookAheadToken)
	{
	case Token::THEN:
		Expect(Token::THEN);
		pTHEN = new CAct65THEN;
		pTHEN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		//		pLabelSym = GetLexer()->GetLexSymbol();
		pLabel = new CAct65Label;
		pLabel->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pChild = AsmConstant();
		pLabel->SetChild(pChild);	// TODO Fix?
		pTHEN->SetChild(pLabel);
		pIffRelOper = CAstNode::MakeNextList(pIffRelOper, pTHEN);
		break;
	default:
		break;
	}
	return pIffRelOper;
}

CAstNode* CParser::IffRelOper()
{
	//--------------------------------------------
	//	IffRelOper		->IffRegister IffRelOper_1;
	//	IffRelOper_1	-> '<' Value
	//					-> 'GTEQ' Value
	//					-> '=' Value
	//					-> '^' '=' Value	//not equal
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;

	pNext = IffRegister();
	switch (m_LookAheadToken)
	{
	case Token('<'):
		Expect(Token('<'));
		pChild = Value();
		pN = new CAct65LessTHAN;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN->MakeNode(pChild, pNext);
		break;
	case Token::GTEQ:	// >=
		Expect(Token::GTEQ);
		pChild = Value();
		pN = new CAct65GTEQ;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN->MakeNode(pChild, pNext);
		break;
	case Token('='):
		Expect(Token('='));
		pChild = Value();
		pN = new CAct65EqualTO;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN->MakeNode(pChild, pNext);
		break;
	case Token('^'):
		Expect(Token('^'));
		Expect(Token('='));
		pChild = Value();
		pN = new CAct65EqualTO;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN->MakeNode(pChild, pNext);
		break;
	default:
		break;
	}
	return pNext;

}

CAstNode* CParser::IffRegister()
{
	//--------------------------------------------
	//	IffRegister		->Bits IffRegister_1;
	//	IffRegister_1	-> 'AREG' 
	//					-> 'XREG' 
	//					-> 'YREG' 
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0;

	pNext = Bits();
	switch (m_LookAheadToken)
	{
	case Token::AREG:
		Expect(Token::AREG);
		pN = new CAct65AsmAREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	case Token::XREG:
		Expect(Token::XREG);
		pN = new CAct65AsmXREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	case Token::YREG:
		Expect(Token::YREG);
		pN = new CAct65AsmYREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	default:
		break;
	}
	return pNext;

}

CAstNode* CParser::Bits()
{
	//--------------------------------------------
	//	Bits	->StatusFlags Bits_1;
	//	Bits_1	-> 'BITS' BitValue
	//			-> BIT BitValue
	//			-> .
	//			;
	//--------------------------------------------
	bool Loop = true;
	CAct65BITS* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;

	pNext = StatusFlags();
	switch (m_LookAheadToken)
	{
	case Token::BITS:
		Expect(Token::BITS);
		pChild = BitValue();
		pN = new CAct65BITS;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN->MakeNode(pChild, pNext);
		break;
	default:
		Loop = false;
		break;
	}
	return pNext;
}

CAstNode* CParser::BitValue()
{
	//--------------------------------------------
	//	BitValue	-> '[' ArithExpr
	//				-> ']';
	//--------------------------------------------
	CAstNode* pNext;

	Expect(Token('['));
	pNext = ArithExpr();
	Expect(Token(']'));
	return pNext;

}

CAstNode* CParser::StatusFlags()
{
	//--------------------------------------------
	//	StatusFlags		->OptNot StatusFlags_1;
	//	StatusFlags_1	-> 'NEG'		//negative flag
	//					-> 'CARRY'		//Carry flag
	//					-> 'ZERO'		//Zero
	//					-> 'OVERFLOW'		//Overflow
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;

	pNext = OptNot();
	switch (m_LookAheadToken)
	{
	case Token::NEG:
		Expect(Token::NEG);
		pN = new CAct65FlagNEG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	case Token::ZERO:
		Expect(Token::ZERO);
		pN = new CAct65FlagZERO;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	case Token::CARRY:
		Expect(Token::CARRY);
		pN = new CAct65FlagCARRY;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	case Token::OVERFLOW:
		Expect(Token::OVERFLOW);
		pN = new CAct65FlagOVERFLOW;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);;
		break;
	default:
		break;
	}
	return pNext;

}

CAstNode* CParser::OptNot()
{
	//--------------------------------------------
	//	OptNot	-> '^'
	//			-> .
	//			;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0;

	switch (m_LookAheadToken)
	{
	case Token('^'):
		Expect(Token('^'));
		pNext = new CAct65OptNOT;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol("CODE", CBin::BinType::SECTION, TypeSpec::NONE)
		);
		break;
	default:
		break;
	}
	return pNext;
}



//--------------------------------------------------
// POP Statement
//--------------------------------------------------

CAstNode* CParser::PopDestList()
{
	//--------------------------------------------
	//	PopDestList		->PopDest PopDestList_1;
	//	PopDestList_1	-> ',' PopDest PopDestList_1
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;
	CAstNode* pList = 0;

	pList = PopDest();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):
			Expect(Token(','));
			pChild = PopDest();
			pList = CAstNode::MakeNextList(pList, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	CAct65PopDestList* pPopDestList = new CAct65PopDestList;
	pPopDestList->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(), 
		(CSection*)GetSymTab()->FindSymbol(
			"CODE", 
			CBin::BinType::SECTION, 
			TypeSpec::NONE
		)
	);
	pPopDestList->SetChild(pList);
	DebugTraverse(pPopDestList, "PopDestList", 20, 20);	// TODO: remove this debug code")
	return pPopDestList;
}

CAstNode* CParser::PopDest()
{
	//--------------------------------------------
	//	PopDest		->MemContentsType PopDest_1;
	//	PopDest_1	-> 'AREG'
	//				-> 'XREG'
	//				-> 'YREG'
	//				-> 'PSREG'
	//				-> .
	//				;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext = 0;

	
	switch (m_LookAheadToken)
	{
	case Token::AREG:
		pN = new CAct65AsmAREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::AREG);
		break;
	case Token::XREG:
		pN = new CAct65AsmXREG;;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::XREG);
		break;
	case Token::YREG:
		pN = new CAct65AsmYREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::YREG);
		break;
	case Token::PSREG:
		pN = new CAct65PSReg;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::PSREG);
		break;
	default:
		pNext = MemContentsType();
		break;
	}
	return pNext;
}


//-------------------------------------------------
// PUSH statment
//-------------------------------------------------

CAstNode* CParser::PushSourceList()
{
	//--------------------------------------------
	//	PushSourceList		->PushSource PushSourceList_1;
	//	PushSourceList_1	-> ',' PushSource PushSourceList_1
	//						-> .
	//						;
	//--------------------------------------------
	bool Loop = true;
	CAstNode* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;
	CAct65PushSourceList* pPushSourceList = 0;

	pPushSourceList = new CAct65PushSourceList;
	pPushSourceList->Create(
		GetLine(),
		GetSourceLine(GetLine()),
		GetCurrentProc(),
		(CSection*)GetSymTab()->FindSymbol(
			"CODE",
			CBin::BinType::SECTION,
			TypeSpec::NONE
		)
	);
	pNext = PushSource();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):
			Expect(Token(','));
			pChild = PushSource();
			pNext->MakeNextList(pNext, pChild);
			break;
		default:
			Loop = false;
			break;
		}
	}
	pPushSourceList->SetChild(pNext);
	return pPushSourceList;
}

CAstNode* CParser::PushSource()
{
	//--------------------------------------------
	//	PushSource		->ArithExpr PushSource_1;
	//	PushSource_1	-> 'AREG'
	//					-> 'XREG'
	//					-> 'YREG'
	//					-> 'SR'
	//					-> .
	//					;
	//--------------------------------------------
	CAstNode* pN = 0;
	CAstNode* pNext;

	switch (m_LookAheadToken)
	{
	case Token::AREG:
		pN = new CAct65AsmAREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::AREG);
		break;
	case Token::XREG:
		pN = new CAct65AsmXREG;;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::XREG);
		break;
	case Token::YREG:
		pN = new CAct65AsmYREG;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()), 
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::YREG);
		break;
	case Token::PSREG:	//processor status register
		pN = new CAct65PSReg;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = pN;
		Expect(Token::PSREG);
		break;
	default:
		pNext = ArithExpr();
		break;
	}
	return pNext;
}

//-------------------------------------
// Assembly Proceedure
//-------------------------------------

CAstNode* CParser::AsmProcEnd()
{
	//--------------------------------------------------
	//	AsmProcEnd-> AsmProcBody AsmProcEnd_1;
	//	AsmProcEnd_1	-> 'EPROC';
	//--------------------------------------------------
	CAct65EPROC* pN = 0;
	CAstNode* pNext = 0, * pChild = 0;

	pNext = AsmProcBody();
	switch (m_LookAheadToken)
	{
	case Token::EPROC:
		Expect(Token::EPROC);
		pN = new CAct65EPROC;
		pN->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);
		pNext = CAstNode::MakeNextList(pNext, pN);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::AsmProcBody()
{
	//--------------------------------------------------
	//	AsmProcBody		->AsmProcName AsmProcBody_1;
	//	AsmProcBody_1	-> 'BEFIN' AsmStmt;
	//--------------------------------------------------
	CAstNode* pNext = 0, * pChild = 0;

	pNext = AsmProcName();
	switch (m_LookAheadToken)
	{
	case Token::BEGIN:
		Expect(Token::BEGIN);
		pChild = Asm();
		pNext->SetChild(pChild);
		break;
	default:
		break;
	}
	return pNext;
}

CAstNode* CParser::AsmProcName()
{
	//--------------------------------------------------
	//	AsmProcName->IDENT;
	//--------------------------------------------------
	CAct65PROCname* pNext = 0;
	CSymbol* pSym = 0;

	switch (m_LookAheadToken)
	{
	case Token::IDENT:
		pSym = GetLexer()->GetLexSymbol();
		Expect(Token::IDENT);
		pNext = new CAct65PROCname;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE", 
				CBin::BinType::SECTION, 
				TypeSpec::NONE
			)
		);	
		pNext->SetSymbol(pSym);
		break;
	default:
		break;
	}
	return pNext;
}

//---------------------------------------
// Assembler Constants
//---------------------------------------

CAstNode* CParser::AsmConstList()
{
	//--------------------------------------------------
	//	AsmConstList	->AsmConstant AsmConstList_1;
	//	AsmConstList_1	-> ','AsmConstant AsmConstList_1
	//					-> .
	//					;
	//--------------------------------------------------
	int l = 0, i = 0;
	int c = 0;
	CAstNode* pList= 0;
	CAstNode* pNext = 0, *pChild = 0;
	bool bLoop = true;

	pNext = AsmConstant();
	while (bLoop)
	{
		switch (m_LookAheadToken)
		{
		case Token(','):
			Expect(Token(','));
			pChild = AsmConstant();
			pNext = CAstNode::MakeNextList(pNext, pChild);
			break;
		default:
			bLoop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::AsmConstant()
{
	//--------------------------------------------------
	//	AsmConstant		->AsmConstUpLow AsmConstant_1;
	//	AsmConstant_1	-> '+' AsmConstUpLow AsmConstant_1
	//					-> '-' AsmConstUpLow AsmConstant_1
	//					-> .
	//					;
	//--------------------------------------------------
	bool Loop = true;
	CAstNode* pNext = 0, * pChild = 0;
	CAstNode* pN = 0;
	CAstNode* pList = 0;
	int v = 0;

	pNext = AsmConstUpLow();
	while (Loop)
	{
		switch (m_LookAheadToken)
		{
		case Token('+'):
			Expect(Token('+'));
			pChild = AsmConstUpLow();
			pN = new CAct65AsmConstADD;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pNext);
			pList = CAstNode::MakeNextList(pList, pN);
			pNext = AsmConstUpLow();
			break;
		case Token('-'):
			Expect(Token('-'));
			pChild = AsmConstUpLow();
			pN = new CAct65AsmConstSUB;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(), 
				(CSection*)GetSymTab()->FindSymbol(
					"CODE", 
					CBin::BinType::SECTION, 
					TypeSpec::NONE
				)
			);
			pN->MakeNode(pChild, pNext);
			pList = CAstNode::MakeNextList(pList, pN);
			pNext = AsmConstUpLow();
			break;
		default:
			Loop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::AsmConstUpLow()
{
	//--------------------------------------------------
	//	AsmConstUpLow	-> '>'  AsmConstUpLow //Lower Part
	//					-> '<'  AsmConstUpLow //Upper Part
	// 					-> '-'  AsmConstUpLow //Lower Part
	//					-> BaseAsmConstant
	//					;
	//--------------------------------------------------
	CAstNode* pNext = 0, * pChild = 0;
	CAstNode* pN = 0;
	bool bLoop = true;

	while (bLoop)
	{
		switch (m_LookAheadToken)
		{
		case Token('>'):	//Lower
			Expect(Token('>'));
			pN = new CAct65AsmLOWER;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE",
					CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			pNext = CAstNode::MakeNextList(pNext, pN);
			break;
		case Token('<'):	//upper
			Expect(Token('<'));
			pN = new CAct65AsmUPPER;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE",
					CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			pNext = CAstNode::MakeNextList(pNext, pN);
			break;
		case Token('-'):	//NEGATE
			Expect(Token('-'));
			pN = new CAct65UnaryNEG;
			pN->Create(
				GetLine(),
				GetSourceLine(GetLine()),
				GetCurrentProc(),
				(CSection*)GetSymTab()->FindSymbol(
					"CODE",
					CBin::BinType::SECTION,
					TypeSpec::NONE
				)
			);
			pNext = CAstNode::MakeNextList(pNext, pN);
			DebugTraverse(pNext, "AsmConstUpLow", 20, 20);	// TODO: remove this debug code")
			break;
		default:
			pChild = BaseAsmConstant();
			if (pNext)
				pNext->SetChild(pChild);
			else
				pNext = pChild;
			bLoop = false;
			break;
		}
	}
	return pNext;
}

CAstNode* CParser::BaseAsmConstant( )
{
	//--------------------------------------------------
	//	BaseAsmConstant		-> 'NUMBER'
	//						-> 'CHAR_CONSTANT'
	//						-> '*'				//current location counter
	//						-> 'LABEL'
	//						-> 'IDENT'
	//						-> 'FUNC_IDENT'
	//						-> 'PROC_IDENT'
	//						-> 'INTERRUPT_IDENT'
	//						-> 'STRING'
	//						;
	//--------------------------------------------------
	CValue* pValue = 0;
	CSymbol* pSym = 0;
	CAstNode* pNext = 0;

	switch (m_LookAheadToken)
	{
	case Token::NUMBER:
		pValue = new CValue;
		pValue->Create(CValue::ValueType::CONSTANT);
		pValue->SetConstVal(GetLexer()->GetLexValue());
		Expect(Token::NUMBER);
		pNext = new CAct65NUMBER;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(), 
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext->SetValue(pValue);
		break;
	case Token::CHAR_CONSTANT:
		pValue = new CValue;
		pValue->Create(CValue::ValueType::CONSTANT);
		pValue->SetConstVal(GetLexer()->GetLexValue());
		Expect(Token::CHAR_CONSTANT);
		pNext = new CAct65CharConstant;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext->SetValue(pValue);
		break;
	case Token('*'):
		pValue = new CValue;
		pValue->Create(CValue::ValueType::CONSTANT);
		pValue->SetConstVal(GetCurrentSection()->GetLocationCounter());
		Expect(Token('*'));
		pNext = new CAct65CurrentLocation;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext->SetValue(pValue);
		break;
	case Token::LABEL:
		pSym = GetLexer()->GetLexSymbol();
		pValue = new CValue;
		pValue->Create(CValue::ValueType::SYMBOL);
		pValue->SetConstVal(0);
		pValue->SetSymbol(pSym);
		pNext = new CAct65Label;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext->SetValue(pValue);
		Expect(Token::LABEL);
		break;
	case Token::IDENT:
		//--------------------------------------------------
		// Arriving here means that the symbol is not yet
		// defined.  In assembler, all identifiers boil
		// down to labels.  Set the Token to LABEL and set
		// the IdentType to LABEL_UNRESOLVED.  This will
		// allow the symbol to be resolved in a later pass.
		//--------------------------------------------------
		pSym = GetLexer()->GetLexSymbol();
		if (pSym && pSym->IsNewSymbol())
		{
			pSym->SetToken(Token::LABEL);
			pSym->SetUnResolved();
			GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::GLOBAL_SCOPE);
		}
		pValue = new CValue;
		pValue->Create(CValue::ValueType::SYMBOL);
		pValue->SetConstVal(0);
		pValue->SetSymbol(pSym);
		pNext = new CAct65Label;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext->SetValue(pValue);
		Expect(Token::IDENT);
		break;
	case Token::FUNC_IDENT:
		break;
	case Token::PROC_IDENT:
		break;
	case Token::INTERRUPT_IDENT:
		break;
	case Token::STRING:
		pValue = new CValue;
		pValue->SetString(GetLexer()->GetLexBuffer(),CValue::ValueType::STRING);
		Expect(Token::STRING);
		pNext = new CAct65STRING;
		pNext->Create(
			GetLine(),
			GetSourceLine(GetLine()),
			GetCurrentProc(),
			(CSection*)GetSymTab()->FindSymbol(
				"CODE",
				CBin::BinType::SECTION,
				TypeSpec::NONE
			)
		);
		pNext->SetValue(pValue);
		break;
	default:
		break;
	}
	return pNext;
}

//-------------------------------------------
// Debug Utilities
//-------------------------------------------

void CParser::NextPass()
{
	const char* pPass = m_Pass.NextPass();
	fprintf(stderr, "%s\n", pPass);
	fprintf(LogFile(), "------------  %s  ------------------\n", pPass);
}

void CParser::DebugTraverse(
	CAstNode* pN,
	const char* pTitle,
	int MaxRecursions,
	int MaxLoops,
	int Misc,
	const char* pSmiscLabel
)
{
	FILE* pOut = LogFile();
	bool* pbNextFlags = new bool[256];
	char* s = new char[8192];
	int Indent = 0;
	int Line = 0, Col = 0;
	char* psTitle = new char[256];

	if (pN)
	{
		if (pSmiscLabel)
		{
			sprintf_s(psTitle, 256, "------- %s : %d - %s --------",
				pSmiscLabel,
				Misc,
				pTitle
			);
		}
		else
		{
			sprintf_s(psTitle, 256, "-------- %s --------",
				pTitle
			);
		}
		Line = CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber();
		Col = CActionApp::Act()->GetParser()->GetLexer()->GetColumn();
		for (int i = 0; i < 256; ++i)
			pbNextFlags[i] = false;
		memset(s, 0, 512);
		if (pTitle)
			fprintf(pOut, "---- %s ----\n", psTitle);
		fprintf(
			pOut,
			"\t NUMB  CHILD  NEXT  Line:%d  Col:%d\n",
			pN->GetLine(),
			pN->GetColumn()
		);
		if (pN->GetNext())
			pbNextFlags[Indent] = true;
		CAstTree::TraverseTree(pOut, pN, s, 8192, Indent, pbNextFlags, MaxRecursions, MaxLoops);
	}
	else
	{
		fprintf(pOut, "%s <NODE is NULL>\n", pTitle);
	}
	if (pTitle)
		fprintf(pOut, "---- End ----\n");
	fflush(pOut);
	delete[]psTitle;
	delete[]s;
	delete[]pbNextFlags;
}

const char* CParser::PASS::NextPass()
{
	m_Phase = PHASE(int(m_Phase) + 1);
	return CParser::ParsePhase[int(m_Phase)].m_pName;
}

void CParser::ProgramListing()
{
	CSection* pSec = 0;

	pSec = GetSectionHead();
	while (pSec)
	{
		pSec->EmitListing();
		pSec->Dump(LogFile());
		pSec = (CSection*)pSec->GetNextSection();
	}
}

void CParser::ProgramEmitSections()
{
	int i = 1;
	CSection* pSec = 0;
	bool Loop = true;
	const char* pStr = 0;

	while (Loop)
	{
		pStr = CSection::GetSectionTypeNameStr(i);
		fprintf(CActionApp::Act()->LogFile(), "Emitting Section Type: %s\n", pStr);
		if (pStr)
		{
			pSec = (CSection*)GetSymTab()->FindSymbol(
				pStr,
				CBin::BinType::SECTION,
				TypeSpec::NONE
			);
			if (pSec)
			{
				ProgramEmitSection(pSec);
				++i;
			}
			else
				Loop = false;
		}
		else
		{
			Loop = false;
		}
	}
}

void CParser::ProgramEmitSection(CSection* pSection)
{
	pSection->EmitBinary();
}
