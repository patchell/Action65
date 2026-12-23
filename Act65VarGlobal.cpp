#include "pch.h"

CAct65VarGlobal::CAct65VarGlobal() :CAstNode(m_pNodeTyypeName, NodeType::VAR_GLOBAL)
{
}

CAct65VarGlobal::~CAct65VarGlobal()
{
}

bool CAct65VarGlobal::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65VarGlobal::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65VarGlobal::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;
	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65VarGlobal::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65VarGlobal::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	pResultValue = GetValue();
	return pResultValue;
}

bool CAct65VarGlobal::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
