#include "pch.h"

CAct65AsmAbsoluteAdrMode::CAct65AsmAbsoluteAdrMode() :CAstNode(m_pNodeTyypeName, NodeType::ABSOLUTE_ADR_MODE)
{
}

CAct65AsmAbsoluteAdrMode::~CAct65AsmAbsoluteAdrMode()
{

}

bool CAct65AsmAbsoluteAdrMode::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmAbsoluteAdrMode::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmAbsoluteAdrMode::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int rV = 0;

	rV = CAstNode::Print(s, l, Indent, pAuxStr, pbNextFlag);
	return rV;
}

void CAct65AsmAbsoluteAdrMode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AsmAbsoluteAdrMode::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return nullptr;
}

bool CAct65AsmAbsoluteAdrMode::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}

