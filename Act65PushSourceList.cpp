#include "pch.h"

CAct65PushSourceList::CAct65PushSourceList() :CAstNode(m_pNodeTyypeName, NodeType::PUSH_SOURCE_LIST)
{
}

CAct65PushSourceList::~CAct65PushSourceList()
{
}

bool CAct65PushSourceList::Create(int Line, char* pssLine, CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65PushSourceList::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65PushSourceList::Print(char* s, int StrLen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, StrLen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65PushSourceList::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65PushSourceList::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return nullptr;
}

bool CAct65PushSourceList::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}

