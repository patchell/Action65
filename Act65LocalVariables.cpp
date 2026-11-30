#include "pch.h"

CAct65LocalVariables::CAct65LocalVariables() :CAstNode(m_pNodeTyypeName, NodeType::LOCAL_VARIABLES)
{
}

CAct65LocalVariables::~CAct65LocalVariables()
{
}

bool CAct65LocalVariables::Create(CAstNode* pChild, CAstNode* pNext, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pChild, pNext, pSym, pSec);
	return rV;
}

CValue* CAct65LocalVariables::Process(SAuxEmitInfo* pAuxInfo)
{
	CAstNode* pChild = 0, * pNext = 0;
	CValue* pValue = 0;

	fprintf(CActionApp::Act()->LogFile(), "CAct65LocalVar::Process %s Node:%d\n", GetNodeName(), GetID());
	pChild = GetChild();
	if (pChild)
	{
		pNext = pChild->GetNext();
	}
	if (pChild)
	{
		m_pChildValue = pChild->Process(pAuxInfo);
	}
	if (pNext)
	{
		m_pNextValue = pNext->Process(pAuxInfo);
	}
	return Emit(m_pChildValue, m_pChildValue, pAuxInfo);
}

int CAct65LocalVariables::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65LocalVariables::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65LocalVariables::Emit(CValue* pVc, CValue* pVn, SAuxEmitInfo* pAuxInfo)
{
	fprintf(CActionApp::Act()->LogFile(), "CAct65LocalVar::Emit %s Node:%d\n", GetNodeName(), GetID());
    return nullptr;
}
