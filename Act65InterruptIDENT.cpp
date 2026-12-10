#include "pch.h"

CAct65InterruptIDENT::CAct65InterruptIDENT() : CAstNode(m_pNodeTyypeName, NodeType::INTERRUPTIDENT)
{
}

CAct65InterruptIDENT::~CAct65InterruptIDENT()
{
}

bool CAct65InterruptIDENT::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65InterruptIDENT::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

int CAct65InterruptIDENT::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}

void CAct65InterruptIDENT::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}

CValue* CAct65InterruptIDENT::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}

bool CAct65InterruptIDENT::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}
;

