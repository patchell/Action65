#include "pch.h"

CAct65AsmOperand::CAct65AsmOperand() :CAstNode(m_pNodeTyypeName, NodeType::ASM_OPERAND)
{}

CAct65AsmOperand::~CAct65AsmOperand()
{}

bool CAct65AsmOperand::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmOperand::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmOperand::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmOperand::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmOperand::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmOperand::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}
