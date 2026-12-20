#include "pch.h"

#define BYTE_SIZE	1
#define WORD_SIZE	2

CValue::CValue()
{
	m_pSym = 0;
	m_ValType = ValueType::NONE;
	m_ConstantValue = 0;
	m_UpperLOwer = UpperLower::NONE;
	m_pString = 0;
	m_pVirtualReg = 0;
	m_AltTypeChain.Create();
	m_pReg = 0;
	m_AdrMode = AdrModeType::NA;
}

CValue::~CValue()
{
	if (m_pString)
	{
		delete[] m_pString;
		m_pString = 0;
	}
}

bool CValue::Create(CVirtualReg::VREG* pVReg)
{
	bool rV = true;
		
	m_ValType = ValueType::VIRTUAL_REGISTER;
	m_pVirtualReg = pVReg;
	return rV;
}

bool CValue::Create(const char* s)
{
	bool rV = true;
	SetString(s, ValueType::CSTRING);	//default is C-String
	return rV;
}

bool CValue::Create(CSymbol* pSym)
{
	//-----------------------------------------------
	// Creates a Value from a symbol
	//-----------------------------------------------
	bool rV = true;

	if (pSym)
	{
		SetSymbol(pSym);
		m_ValType = ValueType::SYMBOL;
	}
	else
	{
		//-------------------------
		// Symbol was NULL, so fail
		//-------------------------
		rV = false;
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_SYMBOL_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CValue::Create: Internal Error: Value Create Error:NULL Symbol\n"
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
    return rV;
}

bool CValue::Create(ValueType VT)
{
	m_ValType = VT;
	return true;
}

bool CValue::Create(int V)
{
	m_ConstantValue = V;
	m_ValType = ValueType::CONSTANT;
	return true;
}

bool CValue::Create(CReg* pReg)
{
	m_pReg = pReg;
	switch (pReg->GetType())
	{
	case CReg::RegType::A:
		m_ValType = ValueType::AREG;
		break;
	case CReg::RegType::X:
		m_ValType = ValueType::XREG;
		break;
	case CReg::RegType::Y:
		m_ValType = ValueType::YREG;
		break;
	case CReg::RegType::S:
		m_ValType = ValueType::SREG;
		break;
	case CReg::RegType::P:
		m_ValType = ValueType::PREG;
		break;
	case CReg::RegType::D:
		m_ValType = ValueType::DREG;
		break;
	default:
		m_ValType = ValueType::NONE;
		break;
	}
	return true;
}

CValue* CValue::Copy()
{
	CValue* pNewValue = new CValue;

	pNewValue->m_ValType = m_ValType;
	pNewValue->m_ConstantValue = m_ConstantValue;
	pNewValue->m_UpperLOwer = m_UpperLOwer;
	pNewValue->m_pSym = m_pSym;
	if (m_pString)
	{
		int l = (int)strlen(m_pString) + 1;
		pNewValue->m_pString = new char[l];
		strcpy_s(pNewValue->m_pString, l, m_pString);
	}
	else
	{
		pNewValue->m_pString = 0;
	}
	pNewValue->m_AltTypeChain.Copy(&m_AltTypeChain);
	pNewValue->m_pVirtualReg = m_pVirtualReg;
	pNewValue->m_pReg = m_pReg;
	return pNewValue;
}

void CValue::Copy(CValue* pV)
{
	m_ValType = pV->m_ValType;
	m_ConstantValue = pV->m_ConstantValue;
	m_UpperLOwer = pV->m_UpperLOwer;
	m_pSym = pV->m_pSym;
	m_pReg = pV->m_pReg;
	m_pVirtualReg = pV->m_pVirtualReg;
	if (pV->m_pString)
	{
		int l = (int)strlen(pV->m_pString) + 1;
		m_pString = new char[l];
		strcpy_s(m_pString, l, pV->m_pString);
	}
	else
	{
		m_pString = 0;
	}
	m_AltTypeChain.Copy(&pV->m_AltTypeChain);
}

void CValue::Print(FILE* pOut, int Indent)
{
	if (pOut)
	{
		if (GetSymbol())
		{
			fprintf(pOut, "\n%*sValue: \'%s\' Type:\'%s\' ConstVal:%d\n",
				Indent,
				"",
				GetSymbol()->GetName(),
				ValueTypeStr(GetValueType()),
				GetConstVal()
			);
		}
		else
		{
			fprintf(pOut, "%*sValue: \'%s\' Type:\'%s\' ConstVal:%d\n",
				Indent,
				"",
				"NULL",
				ValueTypeStr(GetValueType()),
				GetConstVal()
			);
		}
		fprintf(pOut,
			"%*sAddress Mode:\'%s\'\n", 
			Indent + 2,
			"",
			AdrModeToTxtTabel.LookupAddressingMode(GetAdrMode())
		);
		if(GetIndexValue())
			GetIndexValue()->Print(pOut, Indent + 4);
		fprintf(pOut, "\n");
	}
}

int CValue::Print(char* pSO, int l, int Indent, const char* s)
{
	// Implementation of Print function
	int ls = 0;

	ls = GetSymbol()->Print(pSO, l, Indent, s);
	return ls;
}

void CValue::SetSymbol(CSymbol* pSym)
{
	m_pSym = pSym;
	if (pSym)
	{
		m_ValType = ValueType::SYMBOL;
	}
}

CChainTypeSpec* CValue::GetTypeChain()
{
	CChainTypeSpec* pTC = 0;

	switch (m_ValType)
	{
	case ValueType::VIRTUAL_REGISTER:
	case ValueType::SYMBOL:
		if (GetSymbol())
		{
			pTC = GetSymbol()->GetTypeChain();
		}
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CVALUE_NO_SYMBOL);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CValue::GetTypeChain(): Internal Error:No Symbol Attached to Value\n"
			);
			throw(ThrownException);
		}
		break;
	case ValueType::CONSTANT:
	case ValueType::ADDRESS_OF:
		pTC = &m_AltTypeChain;
		break;
	case ValueType::AREG:
	case ValueType::DREG:
	case ValueType::SREG:
	case ValueType::XREG:
	case ValueType::YREG:
	case ValueType::PREG:
		pTC = m_pReg->GetTypeChain();
		break;
	}
	return pTC;
}
CSymbol* CValue::GetSymbol()
{
	CSymbol* pSym = 0;

	switch (m_ValType)
	{
	case ValueType::SYMBOL:
	case ValueType::GLOBAL_LABEL:
	case ValueType::LOCAL_LABEL:
		pSym = m_pSym;
		break;
	case ValueType::VIRTUAL_REGISTER:
		pSym = m_pVirtualReg->GetSymbol();
		break;
	default:
		fprintf(
			CActionApp::Act()->LogFile(),
			"CValue::GetSymbol: Symbol:%s Value Type:%s does not have a symbol\n",
			m_pSym ? m_pSym->GetName() : "NULL",
			ValueTypeStr(m_ValType)
		);
//		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	}
	return pSym;
}

void CValue::SetTypeChain(CChain* pTC)
{
	switch (GetValueType())
	{
	case ValueType::SYMBOL:
	case ValueType::VIRTUAL_REGISTER:
		GetSymbol()->GetTypeChain()->Copy(pTC);
		break;
	case ValueType::CONSTANT:
		break;
	}
}

char* CValue::GetName()
{
	char* pName = 0;

	fflush(CActionApp::Act()->LogFile());
	if (GetSymbol())
		pName = GetSymbol()->GetName();
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CVALUE_NO_SYMBOL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CValue::GetName(): Internal Error:No Symbol Attached to Value\n"
		);
//		throw(ThrownException);
		fprintf(CActionApp::Act()->LogFile(), "CValue::GetName(): Internal Error:No Symbol Attached to Value\n");
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
    return pName;
}

int CValue::GetConstVal()
{
	int rV = 0;
	CSymbol* pSym = 0;

	switch (m_ValType)
	{
	case ValueType::NONE:
		break;
	case ValueType::CONSTANT:
		rV = m_ConstantValue;
		break;
	case ValueType::SYMBOL:
	case ValueType::VIRTUAL_REGISTER:
		rV = m_ConstantValue;
		break;
	case ValueType::ASTRING:
	case ValueType::CSTRING:
	case ValueType::STRING:
		rV = m_ConstantValue;
		break;
	}
	return rV;
}

int CValue::GetTotalValue()
{
	int rV = 0;

	switch (GetValueType())
	{
	case ValueType::CONSTANT:
		rV = GetConstVal();
		break;
	case ValueType::SYMBOL:
		rV = GetSymbol()->GetAddress() + GetConstVal();
		break;
	}
	return rV;
}

void CValue::SetString(const char* s, ValueType Type)
{
	int l = int(strlen(s));

	m_pString = new char[l + 1];
	strncpy_s(m_pString, l + 1, s, l +1);
	m_ConstantValue = l;	//this is the string length
	m_ValType = Type;
}

void CValue::Add(CValue* pVal)
{
	if (m_ValType == ValueType::SYMBOL)
	{
		switch (pVal->GetValueType())
		{
		case ValueType::CONSTANT:
			m_ConstantValue += pVal->GetConstVal();
			break;
		default:
			fprintf(stderr, "Line:%d Col:%d Right hand side must be a CONST]n",
				CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
				CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	else if (m_ValType == ValueType::CONSTANT)
	{
		switch (pVal->GetValueType())
		{
		case ValueType::CONSTANT:
			m_ConstantValue += pVal->GetConstVal();
			break;
		default:
			fprintf(stderr, "Line:%d Col:%d Right hand side must be a CONST]n",
				CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
				CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}

	}
}

void CValue::Sub(CValue* pVal)
{
	if (m_ValType == ValueType::SYMBOL)
	{
		switch (pVal->GetValueType())
		{
		case ValueType::CONSTANT:
			m_ConstantValue -= pVal->GetConstVal();
			break;
		default:
			fprintf(stderr, "Line:%d Col:%d Right hand side must be a CONST]n",
				CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
				CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	else if (m_ValType == ValueType::CONSTANT)
	{
		switch (pVal->GetValueType())
		{
		case ValueType::CONSTANT:
			m_ConstantValue -= pVal->GetConstVal();
			break;
		default:
			fprintf(stderr, "Line:%d Col:%d Right hand side must be a CONST]n",
				CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
				CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}

	}
}

int CValue::Upper()
{
	int rV = 0;
	CSymbol* pSym = 0;

	pSym = (CSymbol *)GetSymbol();
	if (pSym)
	{
		rV = pSym->GetAddress();
	}
	rV += m_ConstantValue;
	rV &= 0x0ff00;
	rV >>= 8;
	m_ConstantValue = rV;
	m_UpperLOwer = UpperLower::UPPER;
	return rV;
}

int CValue::Lower()
{
	int rV = 0;
	CSymbol* pSym = 0;

	pSym = (CSymbol*)GetSymbol();
	if (pSym)
	{
		rV = pSym->GetAddress();
	}
	rV += m_ConstantValue;
	rV &= 0x0ff;
	m_ConstantValue = rV;
	m_UpperLOwer = UpperLower::LOWER;
	return rV;
}

bool CValue::IsPageZero()
{
	bool rV = false;

	switch (m_ValType)
	{
	case ValueType::CONSTANT:
		if (GetConstVal() >= 0 && GetConstVal() < 0x100)
			rV = true;
		break;
	case ValueType::SYMBOL:
	case ValueType::VIRTUAL_REGISTER:
		if (GetSymbol())
		{
			if (GetSymbol()->GetSection())
			{
				fprintf(CActionApp::Act()->LogFile(),
					"Symbol %s Section %s\n",
					GetSymbol()->GetName(),
					GetSymbol()->GetSection()->GetName()
				);
				if (GetSymbol()->GetSection()->IsPageZero())
					rV = true;
			}
			else
			{
				//------------------------------------------------
				// Symbol has no section, so it has not yet been
				// defined.  The default will be to report it as
				// not bing a Page Zero address.
				//------------------------------------------------
				CBin::IdentType IT =  GetSymbol()->GetIdentType();
				switch (IT)
				{
				case CBin::IdentType::NEW_SYMBOL:
					fprintf(CActionApp::Act()->LogFile(), "Symbol:%s CValue::IsPageZero(): New Symbol Line %d  Col %d",
						GetSymbol()->GetName(),
						CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
						CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
					);
					break;
				default:
					fprintf(CActionApp::Act()->LogFile(), 
						"Symbol:%s CValue::IsPageZero(): Something Else Line %d  Col %d",
						GetSymbol()->GetName(),
						CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
						CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
					);
					break;
				}
				//-------------------------------
				// Symbol has no section, so it 
				// is an error to be here
				//-------------------------------
				fprintf(CActionApp::Act()->LogFile(),
					"CValue::IsPageZero()\n     Symbol:%s:: Has No Section :Line %d  Col %d\n",
					GetSymbol()->GetName(),
					CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
					CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
				);
//				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
		}
		else
		{
			fprintf(CActionApp::Act()->LogFile(), 
				"CValue::IsPageZero()\n    Symbol is NULL:Line %d  Col %d\n",
				CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
				CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		}
		break;
	}
    return rV;
}

int CValue::SizeOf()
{
	int rV = 0;
	CChainTypeSpec* pTypeChain = 0;

	pTypeChain = GetTypeChain();
	if(pTypeChain)
		rV = GetConstVal() + pTypeChain->SizeOf();
	else
	{
		fprintf(stderr, "Type Chain Undefined for %s\n", 
			GetSymbol() ? GetSymbol()->GetName() : "<unnamed>");
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return rV;
}

int CValue::SizeOfTypeDef()
{
	int Size = 0;
	CChainItem* pItem = 0;
	CSymbol* pTypeDefSym = 0;


	if (GetSymbol())
		pTypeDefSym = (CSymbol*)GetSymbol()->GetHead(CBin::SubList::TYPEDEF);
	while (pTypeDefSym)
	{
		Size += pTypeDefSym->SizeOf();
//		pChain = this->GetTypeTypeDefFieldChain();
//		pItem = pChain->GetHead();
		while (pItem)
		{
			if (pItem->Is(CChainItem::ChainItemType::VALUE))
			{
				Size += ((CChainValueItem*)pItem)->GetValue()->SizeOf();
			}
			pItem = pItem->GetNext();
		}
	}
	return Size;
}

void CValue::SetAddress(int Addr)
{
	if(m_pSym)
		m_pSym->SetAddress(Addr);
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CVALUE_NO_SYMBOL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CValue::SetAddress: Value has no Symbol\n"
		);
		throw(ThrownException);
	}
}

int CValue::GetAddress()
{
	int Address = 0;
	if(m_pSym)
		Address = m_pSym->GetAddress();
	Address += m_ConstantValue;
	return Address;
}

void CValue::SetResolved(bool bRes)
{
	if(m_pSym)
	{
		if(bRes)
			m_pSym->SetResolved();
		else
			m_pSym->SetUnResolved();
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CVALUE_NO_SYMBOL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CValue::SetResolved: Value has no Symbol\n"
		);
		throw(ThrownException);
	}
}

void CValue::BackFillUnresolved()
{
	if (m_pSym)
		m_pSym->BackFillUnresolved();
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CVALUE_NO_SYMBOL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CValue::BackFillUnresolved: Value has no Symbol\n"
		);
		throw(ThrownException);
	}
}
AdrModeType CValue::GuessAddressingMode()
{
	AdrModeType rV = AdrModeType::NA;
	CSection* pSec = 0;

	switch (GetValueType())
	{
	case ValueType::CONSTANT:
		rV = AdrModeType::IMMEDIATE_ADR;
		break;
	case ValueType::SYMBOL:
		pSec = GetSymbol()->GetSection();
		if (pSec)
		{
			switch (pSec->GetSectionKind())
			{
			case CSection::SectionKinds::PAGE_ZERO:
				rV = AdrModeType::ZERO_PAGE_ADR;
				break;
			case CSection::SectionKinds::CODE:
			case CSection::SectionKinds::LOCALS:
			case CSection::SectionKinds::GLOBALS:
			case CSection::SectionKinds::STRINGS:
			case CSection::SectionKinds::STACK:
			case CSection::SectionKinds::VECTOR:
				[[fallthrough]];
			case CSection::SectionKinds::PARAMS:
				rV = AdrModeType::ABSOLUTE_ADR;
				break;
			case CSection::SectionKinds::CONST:
				rV = AdrModeType::IMMEDIATE_ADR;
				break;
			default:
				break;
			}
		}
		break;
	case ValueType::AREG:
	case ValueType::DREG:
	case ValueType::SREG:
	case ValueType::XREG:
	case ValueType::YREG:
	case ValueType::PREG:
		rV = AdrModeType::NA;
		break;
	}
	return rV;
}
