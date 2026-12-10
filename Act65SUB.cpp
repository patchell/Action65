#include "pch.h"

CAct65SUB::CAct65SUB() :CAstNode(m_pNodeTyypeName, NodeType::SUBTRACT)
{
}

CAct65SUB::~CAct65SUB()
{
}

bool CAct65SUB::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65SUB::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65SUB::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65SUB::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}


CValue* CAct65SUB::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return GetCodeGen()->EmitBinaryOp(Token::SBC, pVc, pVn, pVr, GetSection(), Token::SEC);
}

bool CAct65SUB::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
