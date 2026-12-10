#include "pch.h"

CAct65ArrayINDEX::CAct65ArrayINDEX() :CAstNode(m_pNodeTyypeName, NodeType::ARRAY_INDEX)
{
}

CAct65ArrayINDEX::~CAct65ArrayINDEX()
{
}

bool CAct65ArrayINDEX::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65ArrayINDEX::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65ArrayINDEX::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	if (GetValue())
	{
		if (GetValue()->GetSymbol())
		{
			if (GetValue()->GetSymbol()->GetName())
			{
				int size = Strlen - l;
				l += sprintf_s(&s[l], size, ": %s", GetValue()->GetSymbol()->GetName());
			}
		}
	}
	return l;
}

void CAct65ArrayINDEX::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65ArrayINDEX::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	//---------------------------------
	// pVc...... Index Value
	// pVn.......Should be NULL
	// For now, the value will end up
	// in the XREG
	//---------------------------------
	CValue* pRetValue = 0;
	CInstruction* pOpCode = 0;
	CValue* pLabel;

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	pLabel = GetCodeGen()->GetPendingLabel();
	if (pVc)
	{
		switch (pVc->GetValueType())
		{
		case CValue::ValueType::REG:
			switch (pVc->GetRegister()->GetType())
			{
			case CReg::RegType::A:
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(Token::TAX, AdrModeType::IMPLIED, 0, pLabel);
				GetSection()->AddInstruction(pOpCode);
				pVc->GetRegister()->SetType(CReg::RegType::X);
				break;
			case CReg::RegType::X:
				break;
			case CReg::RegType::Y:
				break;
			}
			break;
		case CValue::ValueType::VIRTUAL_REGISTER:
		case CValue::ValueType::SYMBOL:
			break;
		case CValue::ValueType::CONSTANT:
			break;
		}
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_SYMBOL_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:CAct65ArrayINDEX cannot have a NULL child value (pVc) Line:%d\n",
			GetLine()
		);
//		throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);	
	}
    return pRetValue;
}

bool CAct65ArrayINDEX::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	return true;
}
