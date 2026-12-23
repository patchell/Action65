#include "pch.h"

CAct65BEGIN::CAct65BEGIN() :CAstNode(m_pNodeTyypeName, NodeType::BEGIN)
{
}

CAct65BEGIN::~CAct65BEGIN()
{
}

bool CAct65BEGIN::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65BEGIN::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65BEGIN::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65BEGIN::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65BEGIN::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65BEGIN::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
