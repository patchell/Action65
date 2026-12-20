#include "pch.h"

//----------------------------------------
// Section Settings LEXER
//----------------------------------------

CSection::Parser::Lexer::Lexer()
{
	m_UngetBuffer = 0;
	m_LexBuffIndex = 0;		// index into ^
	m_Line = 0;
	m_Col = 0;
	m_LexValue = 0;
	m_pLexSymbol = 0;
	m_pFileBuffeer = 0;	// Buffer the source file is stored in
	m_InFileSize = 0;	// Size of the buffer
	m_FileIndex = 0;	// Current index into file buffer
	m_pSettings = 0;
	memset(m_aLexBuff, 0, 256);	// Buffer for the current token string
}

CSection::Parser::Lexer::~Lexer()
{
}

bool CSection::Parser::Lexer::Create(CSettings* pSettings)
{
	bool rV = true;
	m_pSettings = pSettings;
	GetSymTab()->Create(11, "SECTION Sym Table");
	return rV;
}

CSection::Parser::Lexer::SecLexToken CSection::Parser::Lexer::Lex()
{
	CSection::Parser::Lexer::SecLexToken TokenValue = CSection::Parser::Lexer::SecLexToken(0);
	bool Loop = true;
	bool auxLoop = true;
	int c;

	m_LexBuffIndex = 0;
	m_aLexBuff[0] = 0;
	while (Loop)
	{
		c = LexGet();
		switch (c)
		{
		case EOF:
			TokenValue = SecLexToken::ENDOFFILE;
			Loop = false;
			break;
		case '\n':	//white space
			m_Col = 0;
			m_Line++;
			//			printf("Line = %d\n", m_Line);
			break;
		case '\r':	//more white space
		case '\t':
		case ' ':
			break;
		case '0': case '1': case '2': case '3': case '4':
		case '5': case '6': case '7': case '8': case '9':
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
			TokenValue = SecLexToken::NUMBER;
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
			TokenValue = SecLexToken::NUMBER;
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
			TokenValue = SecLexToken::STRING;
			break;
		case '(':
		case ')':
		case ',':
		case '=':
		case '[':
		case ']':
			TokenValue = Lexer::SecLexToken(c);
			Loop = false;
			break;
		default:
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
			TokenValue = LookupKeyWord(m_aLexBuff);
			if (int(TokenValue))
			{
				//--------------------------
				// Keyword has matched
				//--------------------------
				Loop = 0;
			}
			else
			{
				//-------------------------------------
				// Is it an Identifier?
				//-------------------------------------
				m_pLexSymbol = (CSymbol*)LookupSymbol(m_aLexBuff);
				if (m_pLexSymbol)
				{
					TokenValue = (CSection::Parser::Lexer::SecLexToken)m_pLexSymbol->GetToken();
					Loop = false;
				}
				else
				{
					//-------------------------------------
					// Identifier is New/Undefined
					//-------------------------------------
					m_pLexSymbol = new CSymbol;
					m_pLexSymbol->Create();
					TokenValue = SecLexToken::IDENT;
					m_pLexSymbol->SetIdentType(CBin::IdentType::NEW_SYMBOL);
					m_pLexSymbol->SetName(GetLexBuffer());
					Loop = false;
				}
			}
			break;
		}
	}
	return TokenValue;
}

int CSection::Parser::Lexer::LexGet()
{
	int c = m_pSettings->LexGet();
	return c;
}

int CSection::Parser::Lexer::LexLook(int index)
{
	return m_pSettings->LexLook(index);
}

void CSection::Parser::Lexer::LexUnGet(int c)
{
	m_pSettings->LexUnGet(c);
}

bool CSection::Parser::Lexer::IsValidHexNumber(int c)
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

bool CSection::Parser::Lexer::IsValidNumber(int c)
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

bool CSection::Parser::Lexer::IsValidNameFirstChar(int c)
{
	bool IsValid = false;

	if (isalpha(c) || c == '_')
		IsValid = true;
	return IsValid;;
}

bool CSection::Parser::Lexer::IsValidNameChar(int c)
{
	bool IsValid = false;

	if (isalnum(c) || c == '_')
		IsValid = true;
	return IsValid;;
}

bool CSection::Parser::Lexer::IsWhiteSpace(int c)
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

FILE* CSection::Parser::Lexer::LogFile()
{
	return CActionApp::Act()->LogFile();
}

CSection::Parser::Lexer::SecLexToken CSection::Parser::Lexer::LookupKeyWord(const char* pKeyWord)
{
	int i = 0;
	Lexer::SecLexToken TokenValue = Lexer::SecLexToken(0);
	bool Loop = true;

	for (i = 0; KeyWordLUT[i].m_pName && Loop; ++i)
	{
		if (KeyWordLUT[i].IsKeyword(pKeyWord))
		{
			TokenValue = KeyWordLUT[i].m_Token;
			Loop = false;
		}
	}
	return TokenValue;
}

CBin* CSection::Parser::Lexer::LookupSymbol(const char* pName)
{
	return GetSymTab()->FindSymbol(pName, CBin::BinType::ANY, TypeSpec::NONE);
}



//----------------------------------------
// Section Settings Parser
//----------------------------------------

CSection::Parser::Parser()
{
	m_pSection = 0;
	LookaHeadToken = CSection::Parser::Lexer::SecLexToken::NONE;
}

CSection::Parser::~Parser()
{
}

bool CSection::Parser::Create(CSettings* pSettings, CSection* pThisInstance)
{
	GetLexer()->Create(pSettings);
	m_pSection = pThisInstance;
	return true;
}

FILE* CSection::Parser::LogFile()
{
	return  CActionApp::Act()->LogFile();
}

bool CSection::Parser::Run()
{
	bool rV = true;

	LookaHeadToken = GetLexer()->Lex();
	Section();
	return rV;
}

bool CSection::Parser::Accept(CSection::Parser::Lexer::SecLexToken Expected)
{
	bool rv = false;

	if (Expected == LookaHeadToken)
		rv = true;
	return rv;
}

void CSection::Parser::Expect(CSection::Parser::Lexer::SecLexToken Expected)
{
	if (Accept(Expected))
		LookaHeadToken = GetLexer()->Lex();
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::UNEXPECTED_TOKEN);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CSection::Parser::Expect:Line %d: Unexpected CLHead:Got %d Expected %d\n",
			GetLexer()->GetLineNumber(),
			(int)LookaHeadToken,
			Expected
		);
		throw(ThrownException);
	}
}

void CSection::Parser::Section()
{
	//--------------------------------------------
	//	Section		-> SectionKind Section_1;
	//	Section_1	-> SectionName Section_2;
	//	Section_2	-> ParamBlock;
	//--------------------------------------------
	SectionKind();
	SectionName();
	ParamBlock();
}

void CSection::Parser::SectionKind()
{
	//--------------------------------------------
	//	SectionKind		-> 'KIND' '(' KindType 'SectionName')'
	//					-> .
	//					;
	//--------------------------------------------
	Expect(CSection::Parser::Lexer::SecLexToken::KIND);
	Expect(CSection::Parser::Lexer::SecLexToken('('));
	SectionKindType();
	Expect(CSection::Parser::Lexer::SecLexToken(')'));
}

void CSection::Parser::SectionKindType()
{
	//--------------------------------------------
	// KindType	-> 'CODE'
	//			-> 'STACK'
	//			-> 'CONST'
	//			-> 'STRINGS'
	//			-> 'PAGE_ZERO'
	//			-> 'VECTOR'
	//			-> 'GLOBALS'
	//			-> 'PARAMS'
	//			-> 'LOCALS'
	//			-> .
	//			;
	//--------------------------------------------
	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken::CODE:
		Expect(CSection::Parser::Lexer::SecLexToken::CODE);
		m_pSection->SetSectionKind(CSection::SectionKinds::CODE);
		break;
	case CSection::Parser::Lexer::SecLexToken::STACK:
		Expect(CSection::Parser::Lexer::SecLexToken::STACK);
		m_pSection->SetSectionKind(CSection::SectionKinds::STACK);
		break;
	case CSection::Parser::Lexer::SecLexToken::CONST:
		Expect(CSection::Parser::Lexer::SecLexToken::CONST);
		m_pSection->SetSectionKind(CSection::SectionKinds::CONST);
		break;
	case CSection::Parser::Lexer::SecLexToken::STRINGS:
		Expect(CSection::Parser::Lexer::SecLexToken::STRINGS);
		m_pSection->SetSectionKind(CSection::SectionKinds::STRINGS);
		break;
	case CSection::Parser::Lexer::SecLexToken::PAGE_ZERO:
		Expect(CSection::Parser::Lexer::SecLexToken::PAGE_ZERO);
		m_pSection->SetSectionKind(CSection::SectionKinds::PAGE_ZERO);
		break;
	case CSection::Parser::Lexer::SecLexToken::VECTOR:
		Expect(CSection::Parser::Lexer::SecLexToken::VECTOR);
		m_pSection->SetSectionKind(CSection::SectionKinds::VECTOR);
		break;
	case CSection::Parser::Lexer::SecLexToken::GLOBALS:
		Expect(CSection::Parser::Lexer::SecLexToken::GLOBALS);
		m_pSection->SetSectionKind(CSection::SectionKinds::GLOBALS);
		break;
	case CSection::Parser::Lexer::SecLexToken::PARAMS:
		Expect(CSection::Parser::Lexer::SecLexToken::PARAMS);
		m_pSection->SetSectionKind(CSection::SectionKinds::PARAMS);
		break;
	case CSection::Parser::Lexer::SecLexToken::LOCALS:
		Expect(CSection::Parser::Lexer::SecLexToken::LOCALS);
		m_pSection->SetSectionKind(CSection::SectionKinds::LOCALS);
		break;
	case CSection::Parser::Lexer::SecLexToken::NONE:
		Expect(CSection::Parser::Lexer::SecLexToken::NONE);
		m_pSection->SetSectionKind(CSection::SectionKinds::NONE);
		break;
	case CSection::Parser::Lexer::SecLexToken::VREG:
		Expect(CSection::Parser::Lexer::SecLexToken::VREG);
		m_pSection->SetSectionKind(CSection::SectionKinds::VREG);
		break;
	default:
		break;
	}
}

void CSection::Parser::SectionName()
{
	//--------------------------------------------
	//	SectionName		-> 'NAME' '(' 'STRING' ')'
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;

	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken::NAME:
		Expect(CSection::Parser::Lexer::SecLexToken::NAME);
		Expect(CSection::Parser::Lexer::SecLexToken('('));
		m_pSection->SetName(GetLexer()->GetLexBuffer());
		Expect(CSection::Parser::Lexer::SecLexToken::STRING);
		Expect(CSection::Parser::Lexer::SecLexToken(')'));
		break;
	default:
		Loop = false;
		break;
	}
}

void CSection::Parser::ParamBlock()
{
	//--------------------------------------------
	//	ParamBlock	-> '[' SectionParams ']';
	//--------------------------------------------
	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken('['):
		Expect(CSection::Parser::Lexer::SecLexToken('['));
		SectionParams();
		Accept(CSection::Parser::Lexer::SecLexToken(']'));
		break;
	default:
		break;
	}
}

void CSection::Parser::SectionParams()
{
	//--------------------------------------------
	//	SectionParams	->Param SectionParams_1;
	//	SectionParams_1	-> ',' Param SectionParams_1
	//					-> .
	//					;
	//--------------------------------------------
	bool Loop = true;

	Param();
	while (Loop)
	{
		switch (LookaHeadToken)
		{
		case CSection::Parser::Lexer::SecLexToken(','):
			Expect(CSection::Parser::Lexer::SecLexToken(','));
			Param();
			break;
		default:
			Loop = false;
			break;
		}
	}
}

void CSection::Parser::Param()
{
	//--------------------------------------------
	//	Param	-> 'START' '=' 'NUMBER'
	//			-> 'SIZE' '=' 'NUMBER'
	//			-> 'MODE' '=' Mode
	//			-> 'PAGEZERO' '=' PageZero
	//			-> 'TYPE' '=' Type
	//			-> .
	//			;
	//--------------------------------------------

	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken::START:
		Expect(CSection::Parser::Lexer::SecLexToken::START);
		Expect(CSection::Parser::Lexer::SecLexToken('='));
		m_pSection->SetStartAddress(GetLexer()->GetLexValue());
		Expect(CSection::Parser::Lexer::SecLexToken::NUMBER);
		break;
	case CSection::Parser::Lexer::SecLexToken::SIZE:
		Expect(CSection::Parser::Lexer::SecLexToken::SIZE);
		Expect(CSection::Parser::Lexer::SecLexToken('='));
		m_pSection->SetSectionSize(GetLexer()->GetLexValue());
		Expect(CSection::Parser::Lexer::SecLexToken::NUMBER);
		break;
	case CSection::Parser::Lexer::SecLexToken::MODE:
		Expect(CSection::Parser::Lexer::SecLexToken::MODE);
		Expect(CSection::Parser::Lexer::SecLexToken('='));
		Mode();
		break;
	case CSection::Parser::Lexer::SecLexToken::ADRSIZE:
		Expect(CSection::Parser::Lexer::SecLexToken::ADRSIZE);
		Expect(CSection::Parser::Lexer::SecLexToken('='));
		PageZero();		break;
		break;
	case CSection::Parser::Lexer::SecLexToken::TYPE:
		Expect(CSection::Parser::Lexer::SecLexToken::TYPE);
		Expect(CSection::Parser::Lexer::SecLexToken('='));
		Type();
		break;
	default:
		break;
	}
}

void CSection::Parser::Mode()
{
	//--------------------------------------------
	//	Mode	-> 'READONLY'
	//			-> 'READWRITE'
	//			;
	//--------------------------------------------

	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken::READONLY:
		Expect(CSection::Parser::Lexer::SecLexToken::READONLY);
		m_pSection->SetAccessMode(SectionMode::MODE_READ_ONLY);
		break;
	case CSection::Parser::Lexer::SecLexToken::READWRITE:
		Expect(CSection::Parser::Lexer::SecLexToken::READWRITE);
		m_pSection->SetAccessMode(SectionMode::MODE_READ_WRITE);
		break;
	default:
		break;
	}
}

void CSection::Parser::PageZero()
{
	//--------------------------------------------
	//	PageZero	-> 'EIGHTBITS'
	//				-> 'SIXTEENBITS'
	//				;
	//--------------------------------------------

	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken::EIGHTBITS:
		Expect(CSection::Parser::Lexer::SecLexToken::EIGHTBITS);
		m_pSection->SetZeroPageFlag(CSection::SectionAddressSize::ADDRESSSIZE_ZEROPAGE);
		break;
	case CSection::Parser::Lexer::SecLexToken::SIXTEENBITS:
		Expect(CSection::Parser::Lexer::SecLexToken::SIXTEENBITS);
		m_pSection->SetZeroPageFlag(CSection::SectionAddressSize::ADDRESSSIZE_WORD);
		break;
	default:
		break;
	}
}

void CSection::Parser::Type()
{
	switch (LookaHeadToken)
	{
	case CSection::Parser::Lexer::SecLexToken::RELOCATABLE:
		Expect(CSection::Parser::Lexer::SecLexToken::RELOCATABLE);
		m_pSection->SetSectionType(CSection::SectionType::TYPE_RELOCATALE);
		break;
	case CSection::Parser::Lexer::SecLexToken::ABSOLUTE:
		Expect(CSection::Parser::Lexer::SecLexToken::ABSOLUTE);
		m_pSection->SetSectionType(CSection::SectionType::TYPE_ABSOLUTE);
		break;
	default:
		break;
	}
}

bool CSection::Parser::Lexer::KeyWord::IsKeyword(const char* pLookupName) const
{
	bool rV = false;
	int Result = 0;

	Result = strcmp(m_pName, pLookupName);
	if (Result == 0)
		rV = true;
	return rV;
}

//------------------------------
// CSection Class Methods
//------------------------------
CSection::CSection():CBin(BinType::SECTION)
{
	m_StartAddress = 0;
	m_Size = 0;
	m_LocationCounter = 0;
	m_pSectionData = 0;
	m_Type = SectionType::TYPE_ABSOLUTE;
	m_AccessMode = SectionMode::MODE_READ_ONLY;
	m_ZeroPageAddressSize = SectionAddressSize::ADDRESSSIZE_WORD;
	m_pNextSection = 0;
	m_pPrevSection = 0;
	m_SectionKind = SectionKinds::NONE;
}

CSection::~CSection()
{
	if (m_pSectionData) delete[] m_pSectionData;
}

bool CSection::Create(CSettings* pSettings)
{
	bool rV = true;
	CBin::Create();
	m_ChainSectionData.Create();
	if(pSettings)
		m_Parser.Create(pSettings, this);
	return rV;
}

bool CSection::Compare(const char* name, BinType Type, TypeSpec scope)
{
	bool rV = false;

	if (strcmp(name, GetName()) == 0)
	{
		if ((int)Type ==(int) BinType::ANY || (int)Type == (int)BinType::SECTION)
		{
			//if(scope ==	::NONE || scope ==  GetScope())
				rV = true;
		}
	}
	return rV;
}

void CSection::SetStartAddress(int Start)
{
	if ((Start + m_Size) <= 0x010000u)
	{
		m_LocationCounter = Start;
		m_StartAddress = Start;
		if (m_Size > 0)
		{
			int i;

			m_pSectionData = new char[m_Size];
			for (i = 0; i < m_Size; ++i)
				m_pSectionData[i] = 0;
		}
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::SECTION_ADDRES_RANGE_EXCEEDED);
		ThrownException.SetSymbol(this);
//		ThrownException.SetGotToken(CSection::Parser::Lexer::SecLexToken::NUMBER);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CSection::SetStartAddress: Section:%s  Start Address:$%04x  Size:$%04x Over By:$%04x\n",
			GetName(),
			Start,
			m_Size,
			Start + m_Size - 0x10000
		);
		throw(ThrownException);
	}
}

void CSection::SetSectionSize(int Size)
{
	if (m_StartAddress + Size <= 0x10000)
	{
		m_Size = Size;
		if (m_Size > 0)
		{
			int i;

			m_pSectionData = new char[m_Size];
			for (i = 0; i < m_Size; ++i)
				m_pSectionData[i] = 0;
		}
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::SECTION_ADDRES_RANGE_EXCEEDED);
		ThrownException.SetSymbol(this);
//		ThrownException.SetGotToken(CSection::Parser::Lexer::SecLexToken::NUMBER);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CSection::SetSectionSize: Section:%s  Start Address:$%04x  Size:$%04x Over By:$%04x\n",
			GetName(),
			m_StartAddress,
			Size,
			m_StartAddress + Size - 0x10000
		);
		throw(ThrownException);
	}
}

void CSection::SetLocationCounter(int NewAddress)
{
	if ((NewAddress < (m_StartAddress + m_Size)) &&
		(NewAddress >= m_StartAddress)
		)
	{
		m_LocationCounter = NewAddress;
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::SECTION_ADDRES_RANGE_EXCEEDED);
		ThrownException.SetSymbol(this);
//		ThrownException.SetGotToken(CSection::Parser::Lexer::SecLexToken::NUMBER);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CSection::SetLocationCounter: Section:%s  Start Address:$%04x  Size:$%04x Over By:$%04x\n",
			GetName(),
			0,
			m_Size,
			NewAddress
		);
		throw(ThrownException);
	}
}

int CSection::Relocate(int NewBaseAddress)
{
	CChainValueItem* pValChainItem = 0;

	pValChainItem = (CChainValueItem*)m_Values.GetHead();
	while (pValChainItem)
	{
		pValChainItem->GetValue()->GetSymbol()->SetAddress(NewBaseAddress + pValChainItem->GetLocation());
		pValChainItem->GetValue()->GetSymbol()->BackFillUnresolved();
		pValChainItem = (CChainValueItem*)pValChainItem->GetNext();
	}
    return 0;
}

//int CSection::AddInstruction(CInstruction* pInstruction)
//{
//	int OperandAddress = 0;
//	CWhereSymbolIsUsed* pWSIU = 0;
//	CSymbol* pSym = 0;
//
//	if (pInstruction->GetLabel())
//	{
//		AddLabelValue(pInstruction->GetLabel());
//		pInstruction->GetLabel()->GetSymbol()->SetAddress(m_LocationCounter);
//	}
//	switch (pInstruction->GetAdrModeType())
//	{
//	case AdrModeType::IMPLIED:
//		AddData(1, pInstruction->GetOpCode());
//		break;
//	case AdrModeType::IMMEDIATE_ADR:
//	case AdrModeType::ZERO_PAGE_ADR:
//	case AdrModeType::ZERO_PAGE_X_ADR:
//	case AdrModeType::ZERO_PAGE_Y_ADR:
//	case AdrModeType::INDEXED_INDIRECT_X_ADR:
//	case AdrModeType::INDIRECT_INDEXED_Y_ADR:
//		OperandAddress = AddData(1, pInstruction->GetOpCode());
//		if (pInstruction->GetOperand()->GetValueType() == CValue::ValueType::SYMBOL)
//		{
//			pWSIU = new CWhereSymbolIsUsed;
//			pWSIU->Create();
//			pWSIU->SetSection(this);
//			pWSIU->SetAddress(OperandAddress);
//			pWSIU->SetUnResType(CWhereSymbolIsUsed::UnResolvedType::ABSOLUTE_REFERENCE);
//			pInstruction->GetOperand()->GetSymbol()->Add(pWSIU);	//add where used entry
//			pSym = pInstruction->GetOperand()->GetSymbol();
//			if (pSym->IsResolved())
//				pWSIU->SetResolveProcessed();
//		}
//		AddData(1, pInstruction->GetOperand()->GetTotalValue());
//		break;
//	case AdrModeType::ABSOLUTE_ADR:
//	case AdrModeType::ABSOLUTE_X_ADR:
//	case AdrModeType::ABSOLUTE_Y_ADR:
//	case AdrModeType::INDIRECT_ADR:
//		OperandAddress = AddData(1, pInstruction->GetOpCode());
//		if (pInstruction->GetOperand()->GetValueType() == CValue::ValueType::SYMBOL)
//		{
//			pWSIU = new CWhereSymbolIsUsed;
//			pWSIU->Create();
//			pWSIU->SetSection(this);
//			pWSIU->SetAddress(OperandAddress);
//			pWSIU->SetUnResType(CWhereSymbolIsUsed::UnResolvedType::ABSOLUTE_REFERENCE);
//			pInstruction->GetOperand()->GetSymbol()->Add(pWSIU);	//add where used entry
//			pSym = pInstruction->GetOperand()->GetSymbol();
//			if (pSym->IsResolved())
//				pWSIU->SetResolveProcessed();
//		}
//		AddData(2, pInstruction->GetOperand()->GetTotalValue());
//		break;
//	case AdrModeType::RELATIVE:
//		//fprintf(CActionApp::Act()->LogFile(), "RELATIVE: Sym:%s  %04X  %d REL:%02X\n", 
//		//	pInstruction->GetOperand()->GetName(),
//		//	pInstruction->GetOperand()->GetSymbol()->GetAddress(),
//		//	pInstruction->GetOperand()->GetSymbol()->GetAddress(),
//		//	(pInstruction->GetOperand()->GetTotalValue() - (m_LocationCounter + 2)) & 0x0ff
//		//);
//		OperandAddress = AddData(1, pInstruction->GetOpCode());
//		if (pInstruction->GetOperand()->GetValueType() == CValue::ValueType::SYMBOL)
//		{
//			pWSIU = new CWhereSymbolIsUsed;
//			pWSIU->Create();
//			pWSIU->SetSection(this);
//			pWSIU->SetAddress(OperandAddress);
//			pWSIU->SetUnResType(CWhereSymbolIsUsed::UnResolvedType::RELATIVE_REFERENCE);
//			pInstruction->GetOperand()->GetSymbol()->Add(pWSIU);	//add where used entry
//			pSym = (CSymbol*)pInstruction->GetOperand()->GetSymbol();
//			if (pSym->IsResolved())
//				pWSIU->SetResolveProcessed();
//		}
//		//---------------------------------------------
//		// m_LocationCounter is one away from the
//		// next instruction, so by adding 1 to 
//		// m_LocationCounter that gets us up to the
//		// next instruction
//		//---------------------------------------------
//		AddData(1, pInstruction->GetOperand()->GetTotalValue() - (m_LocationCounter + 1));
//		break;
//	}
//    return m_LocationCounter;
//}

int CSection::AddData(int ObjectSize, int Value, CValue* pLabelValue)
{
	char* b;
	short* s;
	long* l;

	if (pLabelValue)
		AddLabelValue(pLabelValue);
	Info();
	switch (ObjectSize)
	{
	case 1:
		b = (char*)&m_pSectionData[m_LocationCounter - m_StartAddress];
		m_LocationCounter += 1;
		*b = char(Value);
		break;
	case 2:
		s = (short*)&m_pSectionData[m_LocationCounter - m_StartAddress];
		m_LocationCounter += 2;
		*s = short(Value);
		break;
	case 4:
		l = (long*)&m_pSectionData[m_LocationCounter - m_StartAddress];
		m_LocationCounter += 4;
		*l = long(Value);
		break;
	}
    return m_LocationCounter;
}

int CSection::AddData(int ObjSize, const char* pData, CValue* pLabelValue)
{
	int i = 0;

	if (pLabelValue)
		AddLabelValue(pLabelValue);
	for (i = 0; i < ObjSize; ++i)
	{
		AddData(1, pData[i]);
	}
	return m_LocationCounter;
}

void CSection::AddDataAt(
	unsigned Address, 
	unsigned ObjectSize, 
	int Value
)
{
	char* b;
	short* s;
	long* l;

	Info();
	switch (ObjectSize)
	{
	case 1:
		b = (char*)&m_pSectionData[Address - m_StartAddress];
		*b = char(Value) + *b;
		break;
	case 2:
		s = (short*)&m_pSectionData[Address - m_StartAddress];
		*s = short(Value) + *s;
		break;
	case 4:
		l = (long*)&m_pSectionData[Address - m_StartAddress];
		*l = long(Value) + *l;
		break;
	}
}

int CSection::AddInstruction(CInstruction* pInstruction)
{
	int NextAddress = 0;
	CChainInstructionItem* pInsChainItem = new CChainInstructionItem;

	pInsChainItem->Create(pInstruction);
	if (pInstruction->GetOperand())
	{
		if (pInstruction->GetOperand()->GetSymbol())
		{
			CChainItemItem* pSubChainItem = new CChainItemItem;
			pSubChainItem->Create();
			pSubChainItem->SetSubItem(pInsChainItem);
			pInstruction->GetOperand()->GetSymbol()->GetWhereUsed()->AddToTail(pSubChainItem); //add where used entry
		}
		else if (pInstruction->GetOperand()->GetValueType() == CValue::ValueType::CONSTANT)
		{
		}
	}
	GetSectionDataChain()->AddToTail(pInsChainItem);
	return NextAddress;
}

int CSection::AllocateDataBlock(int size, CValue* pLabelValue)
{
	int Temp = m_LocationCounter;

	if (pLabelValue)
	{
		AddLabelValue(pLabelValue);
		if (pLabelValue->GetSymbol())
		{
			pLabelValue->GetSymbol()->SetAddress(Temp);
		}
	}
	m_LocationCounter += size;
	return Temp;
}

void CSection::AddLabelValue(CValue* pLabelValue)
{
	CChainValueItem* pValueItem = new CChainValueItem;
	pValueItem->SetValue(pLabelValue);
	pValueItem->SetLocation(m_LocationCounter);
	m_Values.AddToHead(pValueItem);
}

bool CSection::EmitToSection(CAstNode* pNode, int ObjectSize, CSymbol* pLabel)
{
	bool rV = true;
	CValue* pValue;

	if (pLabel)
		pLabel->SetAddress(GetLocationCounter());
	while (pNode)
	{
		pValue = pNode->GetValue();
		switch (pValue->GetValueType())
		{
		case CValue::ValueType::SYMBOL:
			break;
		case CValue::ValueType::CONSTANT:
			AddData(ObjectSize, pValue->GetConstVal());
			break;
		case CValue::ValueType::STRING:
			break;
		}
		pNode = pNode->GetNext();
	}
    return rV;
}

int CSection::Print(char* pSO, int l, int Indent, const char* s)
{
	int size = 0;
	int ls = 0;
	char* pIndentString = 0;

	pIndentString = new char[256];
	memset(pIndentString, ' ', 255);
	CActionApp::Act()->IndentString(
		pIndentString,
		255,
		Indent,
		' '
	);
	size = l;

	ls = sprintf_s(pSO, size, "%sSection:%s:Start:$%04X Size:$%04X MODE:%s:%s Address Size:%s\n",
		s?s:"",
		GetName(),
		m_StartAddress,
		m_Size,
		int(m_AccessMode) ? "R/W" : "RO",
		int(m_Type) ? "RELOCATALE" : "ABSOLUTE",
		int(m_ZeroPageAddressSize)?"BYTE":"WORD"
	);
	delete[] pIndentString;
	return ls;
}

void CSection::Dump(FILE* pOut, const char* s)
{
	if (s)
		fprintf(pOut, "--------- %s ---------\n", s);
	else
		fprintf(pOut, "--------- %s ---------\n", GetName());
	CActionApp::Dump(
		pOut,
		m_pSectionData,
		GetStartAddress(),
		GetSectionSize()
	);
}

void CSection::Info()
{
	//fprintf(
	//	CActionApp::Act()->LogFile(),
	//	"%s Loc Cntr:%04x\n",
	//	GetName(),
	//	GetLocationCounter()
	//);
}

void CSection::EmitListing()
{
	CChainItem* pItem = (CChainItem*)m_ChainSectionData.GetHead();

	while (pItem)
	{
		pItem->EmitListing(this);
		pItem = pItem->GetNext();
	}
}

void CSection::EmitBinary()
{
	CInstruction* pIns = 0;
	CChainItem* pItem = m_ChainSectionData.GetHead();

	while (pItem)
	{
		pItem->Emit(this);
		pItem = pItem->GetNext();
	}
}


CSection::SectionSettings* CSection::GetDefaultSecSettings(int index)
{
	return CSection::SectionSettings::GetDefaultSecSettings(index);
}

bool CSection::Setup()
{
	//----------------------------------------
	// Setup Sections from the default
	// section table
	// This is used when there is no section
	// settings file specified or there are
	// no sections specified in the file.
	//----------------------------------------
	bool rV = true;
	int i = 0;
	SectionSettings* pSettings;
	CSection* pSec;

	// use default settings
	for (i = 0; i < SETTINGS_DEFAULT_SECTIONS; ++i)
	{
		pSettings = GetDefaultSecSettings(i);
		pSec = new CSection;
		pSec->Create(0);
		pSettings->CopyToSection(pSec);
		CActionApp::Act()->GetParser()->AddSection(pSec);
		fprintf(CActionApp::Act()->LogFile(), "Section:%s\n", pSec->GetName());
	}
	return rV;
}

bool CSection::SectionSettingsParser(const char* pLexBuff)
{
	return m_Parser.Run();
}


CSection* CSection::SectionSettings::CopyToSection(CSection* pSec)
{
	if (!pSec)
	{
	}
	pSec->SetAccessMode(SectionMode(m_Section_READWRITE));
	pSec->SetZeroPageFlag(m_Section_PageZero);
	pSec->SetName(m_pName);
	pSec->SetStartAddress(m_StartAddress);
	pSec->SetSectionSize(m_Section_Size);
	return pSec;
}

CSection::SectionSettings* CSection::SectionSettings::GetDefaultSecSettings(int index)
{
	CSection::SectionSettings* pSectionData = 0;

	if (index < SETTINGS_DEFAULT_SECTIONS)
		pSectionData = &DefaultLUT[index];
	return pSectionData;
}
