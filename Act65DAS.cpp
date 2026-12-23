#include "pch.h"

CAct65DAS::CAct65DAS() : CAstNode(m_pNodeTyypeName, NodeType::DAS)
{
}

CAct65DAS::~CAct65DAS()
{
}

bool CAct65DAS::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65DAS::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65DAS::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65DAS::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65DAS::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	CSection* pSec = GetSection();
	CValue* pValue = pVc;
	pSec->AddData(1, pValue->GetConstVal());
	pSec->AddData(pValue->GetConstVal(), pValue->GetString());
//	fprintf(LogFile(), "EMIT:DAS:ID=%d\n", GetID());

	return nullptr;
}

bool CAct65DAS::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
