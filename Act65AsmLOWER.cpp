#include "pch.h"

CAct65AsmLOWER::CAct65AsmLOWER() :CAstNode(m_pNodeTyypeName, NodeType::ASM_LOWER)
{

}

CAct65AsmLOWER::~CAct65AsmLOWER()
{}

bool CAct65AsmLOWER::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmLOWER::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmLOWER::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmLOWER::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmLOWER::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmLOWER::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}

