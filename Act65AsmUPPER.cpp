#include "pch.h"

CAct65AsmUPPER::CAct65AsmUPPER() :CAstNode(m_pNodeTyypeName, NodeType::ASM_UPPER)
{

}

CAct65AsmUPPER::~CAct65AsmUPPER()
{}

bool CAct65AsmUPPER::Create(int Line, char* pssLine, CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AsmUPPER::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmUPPER::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AsmUPPER::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AsmUPPER::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return nullptr;
}

bool CAct65AsmUPPER::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}
