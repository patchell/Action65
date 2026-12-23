#include "pch.h"

CAct65AsmAREG::CAct65AsmAREG() : CAstNode(m_pNodeTyypeName, NodeType::AREG)
{

}

CAct65AsmAREG::~CAct65AsmAREG()
{}

bool CAct65AsmAREG::Create(int Line, char* pssLine, CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AsmAREG::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmAREG::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AsmAREG::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AsmAREG::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return nullptr;
}

bool CAct65AsmAREG::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}
