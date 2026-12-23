#include "pch.h"

CAct65PROCname::CAct65PROCname() :CAstNode(m_pNodeTyypeName, NodeType::PROC_NAME)
{
}

CAct65PROCname::~CAct65PROCname()
{
}

bool CAct65PROCname::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65PROCname::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65PROCname::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	if (GetSymbol())
	{
		if (GetSymbol()->GetName())
		{
			int size;
			char* z = GetSymbol()->GetName();
			size = Strlen - l;
			l += sprintf_s(&s[l], size, " - \'%s\'", z);
		}
	}
	return l;
}

void CAct65PROCname::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65PROCname::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65PROCname::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
