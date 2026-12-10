#include "pch.h"

CAct65AsmConstADD::CAct65AsmConstADD() :CAstNode(m_pNodeTyypeName, NodeType::ASM_CONST_ADD)
{

}

CAct65AsmConstADD::~CAct65AsmConstADD()
{

}

bool CAct65AsmConstADD::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmConstADD::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmConstADD::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmConstADD::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
}

CValue* CAct65AsmConstADD::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmConstADD::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}

