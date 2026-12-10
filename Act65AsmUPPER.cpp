#include "pch.h"

CAct65AsmUPPER::CAct65AsmUPPER() :CAstNode(m_pNodeTyypeName, NodeType::ASM_UPPER)
{

}

CAct65AsmUPPER::~CAct65AsmUPPER()
{}

bool CAct65AsmUPPER::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65AsmUPPER::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65AsmUPPER::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65AsmUPPER::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65AsmUPPER::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}

bool CAct65AsmUPPER::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}
