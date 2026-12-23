#include "pch.h"

CAct65BitWiseAND::CAct65BitWiseAND() :CAstNode(m_pNodeTyypeName, NodeType::BITWISE_AND)
{
}

CAct65BitWiseAND::~CAct65BitWiseAND()
{
}

bool CAct65BitWiseAND::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65BitWiseAND::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65BitWiseAND::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65BitWiseAND::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65BitWiseAND::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	if (!pVc)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_VALUE_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:BitWiseAND op Child Value is NULL Line:%d Col:%d\n",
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
			"Internal Error:BitWiseAND op Child Value is NULL Line:%d Col:%d\n",
			GetLine(),
			GetColumn()
		);
		throw(ThrownException);
	}
	return GetCodeGen()->EmitBinaryOp(
		Token::AND, 
		pVc, 
		pVn, 
		pVr, 
		GetSection()
	);
}

bool CAct65BitWiseAND::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	return true;
}

