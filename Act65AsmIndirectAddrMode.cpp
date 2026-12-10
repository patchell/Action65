#include "pch.h"

CAct65AsmIndirectAddrMode::CAct65AsmIndirectAddrMode() :CAstNode(m_pNodeTyypeName, NodeType::ASM_INDIRECT_ADR_MODE)
{}

CAct65AsmIndirectAddrMode::~CAct65AsmIndirectAddrMode()
{}

bool CAct65AsmIndirectAddrMode::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmIndirectAddrMode::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmIndirectAddrMode::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmIndirectAddrMode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmIndirectAddrMode::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmIndirectAddrMode::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}
