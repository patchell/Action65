#include "pch.h"

CAct65InterruptIDENT::CAct65InterruptIDENT() : CAstNode(m_pNodeTyypeName, NodeType::INTERRUPTIDENT)
{
}

CAct65InterruptIDENT::~CAct65InterruptIDENT()
{
}

bool CAct65InterruptIDENT::Create(int Line, char* pssLine, CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65InterruptIDENT::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65InterruptIDENT::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65InterruptIDENT::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65InterruptIDENT::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	fprintf(CActionApp::Act()->LogFile(), "CAct65LocalVar::Emit %s Node:%d\n", GetNodeName(), GetID());
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return nullptr;
}

bool CAct65InterruptIDENT::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}
;

