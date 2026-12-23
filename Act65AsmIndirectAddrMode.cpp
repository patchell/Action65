#include "pch.h"

CAct65AsmIndirectAddrMode::CAct65AsmIndirectAddrMode() :CAstNode(m_pNodeTyypeName, NodeType::ASM_INDIRECT_ADR_MODE)
{}

CAct65AsmIndirectAddrMode::~CAct65AsmIndirectAddrMode()
{}

bool CAct65AsmIndirectAddrMode::Create(int Line, char* pssLine, CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AsmIndirectAddrMode::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmIndirectAddrMode::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AsmIndirectAddrMode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AsmIndirectAddrMode::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return pResultValue;
}

bool CAct65AsmIndirectAddrMode::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}
