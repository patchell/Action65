#include "pch.h"

CAct65PopDest::CAct65PopDest() :CAstNode(m_pNodeTyypeName, NodeType::POP_DESTINATION)
{
}

CAct65PopDest::~CAct65PopDest()
{
}

bool CAct65PopDest::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65PopDest::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65PopDest::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
}

void CAct65PopDest::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65PopDest::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65PopDest::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
