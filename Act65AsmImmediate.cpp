#include "pch.h"

CAct65AsmImmediate::CAct65AsmImmediate() :CAstNode(m_pNodeTyypeName, NodeType::ASM_IMMEDIATE)
{}

CAct65AsmImmediate::~CAct65AsmImmediate()
{}

bool CAct65AsmImmediate::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;

}

CValue* CAct65AsmImmediate::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmImmediate::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmImmediate::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmImmediate::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmImmediate::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}
