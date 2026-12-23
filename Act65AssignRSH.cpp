#include "pch.h"

CAct65AssignRSH::CAct65AssignRSH() :CAstNode(m_pNodeTyypeName, NodeType::ASSIGN_RSH)
{
}

CAct65AssignRSH::~CAct65AssignRSH()
{
}

bool CAct65AssignRSH::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AssignRSH::Process(SAuxEmitInfo* pAuxInfo)
{
	CAstNode::Process(pAuxInfo);
	return EmitExit(m_pChildValue, m_pChildValue, m_pChildValue, pAuxInfo);
}

int CAct65AssignRSH::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AssignRSH::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AssignRSH::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65AssignRSH::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
