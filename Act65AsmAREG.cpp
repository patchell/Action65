#include "pch.h"

CAct65AsmAREG::CAct65AsmAREG() : CAstNode(m_pNodeTyypeName, NodeType::AREG)
{

}

CAct65AsmAREG::~CAct65AsmAREG()
{}

bool CAct65AsmAREG::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmAREG::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmAREG::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmAREG::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmAREG::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmAREG::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}
