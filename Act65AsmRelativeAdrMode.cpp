#include "pch.h"

CAct65AsmRelativeAdrMode::CAct65AsmRelativeAdrMode() :CAstNode(m_pNodeTyypeName, NodeType::ADDRESS_MODE)
{}

CAct65AsmRelativeAdrMode::~CAct65AsmRelativeAdrMode()
{}

bool CAct65AsmRelativeAdrMode::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmRelativeAdrMode::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmRelativeAdrMode::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmRelativeAdrMode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmRelativeAdrMode::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmRelativeAdrMode::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}
