#include "pch.h"

CAct65ARRAY::CAct65ARRAY() :CAstNode(m_pNodeTyypeName, NodeType::ARRAY)
{
}

CAct65ARRAY::~CAct65ARRAY()
{
}

bool CAct65ARRAY::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65ARRAY::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65ARRAY::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	if (GetValue())
	{
		if (GetValue()->GetSymbol())
		{
			if (GetValue()->GetSymbol()->GetName())
			{
				int size = Strlen - l;
				l += sprintf_s(&s[l], size, ": %s", GetValue()->GetSymbol()->GetName());
			}
		}
	}
	return l;
}

void CAct65ARRAY::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65ARRAY::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65ARRAY::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	return true;
}
