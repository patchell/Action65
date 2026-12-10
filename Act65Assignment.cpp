#include "pch.h"

CAct65Assignment::CAct65Assignment() :CAstNode(m_pNodeTyypeName, NodeType::BASE)
{
}

CAct65Assignment::~CAct65Assignment()
{
}

bool CAct65Assignment::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65Assignment::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65Assignment::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65Assignment::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65Assignment::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	//----------------------------------------------
	// Value to store (assign to) is in pVn
	// Value to store to is pVc
	//----------------------------------------------
	CInstruction* pOpCode = 0;
	Token OpToken = Token::NONE;
	AdrModeType AddressingMode = AdrModeType::NA;
	int ValueSizeC;
	int ValueSizeN;
	CValue* pTempValue = 0;
	int V = 0;

	ValueSizeC = pVc->SizeOf();
	ValueSizeN = pVn->SizeOf();
	
	for (int i = 0; i < ValueSizeN; ++i)
	{
		switch (pVc->GetValueType())	// from here
		{
		case CValue::ValueType::CONSTANT:
			if (i == 0)
			{
				pTempValue = new CValue;
				V = pVc->GetConstVal();
				pTempValue->Create(V & 0xff);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Token::LDA,
					AdrModeType::IMMEDIATE_ADR,
					pTempValue,
					0
				);
				GetSection()->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				// Second Byte if any
				pTempValue = new CValue;
				pTempValue->Create((V & 0xff00) >> 8);
				pOpCode->GenInstruction(
					Token::LDA,
					AdrModeType::IMMEDIATE_ADR,
					pTempValue,
					0
				);
				GetSection()->AddInstruction(pOpCode);
				pOpCode = 0;
				delete pTempValue;
			}
			break;
		case CValue::ValueType::REG:
			switch (pVc->GetRegister()->GetType())
			{
			case CReg::RegType::A:
				OpToken = Token::STA;
				break;
			case CReg::RegType::X:
				OpToken = Token::STX;
				break;
			case CReg::RegType::Y:
				OpToken = Token::STY;
				break;
			}
			break;
		case CValue::ValueType::SYMBOL:
			break;
		case CValue::ValueType::VIRTUAL_REGISTER:
			break;
		default:
			break;
		}

		switch (pVn->GetValueType())	//to here
		{
		case CValue::ValueType::SYMBOL:
			if (pVn->IsPageZero())
				AddressingMode = AdrModeType::ZERO_PAGE_ADR;
			else
				AddressingMode = AdrModeType::ABSOLUTE_ADR;
			pOpCode = new CInstruction;
			pTempValue = new CValue;
			pTempValue->Copy(pVn);
			pTempValue->SetConstVal(i);
			pOpCode->GenInstruction(
				OpToken,
				AddressingMode,
				pTempValue,	// operand Value
				0		// Label Value
			);
			GetSection()->AddInstruction(pOpCode);
			break;
		case CValue::ValueType::VIRTUAL_REGISTER:
			break;
		default:
			break;
		}
	}
    return nullptr;
}

bool CAct65Assignment::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
