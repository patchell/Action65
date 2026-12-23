#include "pch.h"

CAct65SECTION::CAct65SECTION() :CAstNode(m_pNodeTyypeName, NodeType::SECTION)
{
	m_pSection = 0;
}

CAct65SECTION::~CAct65SECTION()
{
}

bool CAct65SECTION::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65SECTION::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65SECTION::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;
	int size = 0;
	CSection* pSec = 0;

	pSec = GetSection();
	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	size = Strlen - l;
	l += sprintf_s(&s[l], size, " %s Start:$%04X SIZE:$%04X MODE:%s PAGE0:%s",
		pSec->GetName(),
		pSec->GetStartAddress(),
		pSec->GetSectionSize(),
		pSec->ModeLUT[int(pSec->GetAccessMode())],
		pSec->AddressSizeLUT[int(pSec->GetZeroPageFlag())]
	);
	return l;
}

void CAct65SECTION::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65SECTION::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65SECTION::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
