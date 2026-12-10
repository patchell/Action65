#include "pch.h"

CAct65AsmConstSUB::CAct65AsmConstSUB() :CAstNode(m_pNodeTyypeName, NodeType::ASM_CONST_SUB)
{

}

CAct65AsmConstSUB::~CAct65AsmConstSUB()
{
}

bool CAct65AsmConstSUB::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmConstSUB::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmConstSUB::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmConstSUB::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmConstSUB::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmConstSUB::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}

