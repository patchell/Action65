#include "pch.h"

CAct65BIT::CAct65BIT() :CAstNode(m_pNodeTyypeName, NodeType::BIT)
{
}

CAct65BIT::~CAct65BIT()
{
}

bool CAct65BIT::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65BIT::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65BIT::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65BIT::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65BIT::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65BIT::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
