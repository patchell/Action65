#include "pch.h"

CAct65BitWiseOR::CAct65BitWiseOR() :CAstNode(m_pNodeTyypeName, NodeType::BITWISE_OR)
{
}

CAct65BitWiseOR::~CAct65BitWiseOR()
{
}

bool CAct65BitWiseOR::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65BitWiseOR::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65BitWiseOR::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65BitWiseOR::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65BitWiseOR::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	if (!pVc)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_VALUE_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:ADD op Child Value is NULL Line:%d Col:%d\n",
			GetLine(),
			GetColumn()
		);
		throw(ThrownException);
	}
	if (!pVn)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_VALUE_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:ADD op Child Value is NULL Line:%d Col:%d\n",
			GetLine(),
			GetColumn()
		);
		throw(ThrownException);
	}
	return GetCodeGen()->EmitBinaryOp(
		Token::ORA,
		pVc,
		pVn,
		pVr,
		GetSection()
	);
}

bool CAct65BitWiseOR::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
