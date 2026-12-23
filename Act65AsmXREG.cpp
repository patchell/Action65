#include "pch.h"

CAct65AsmXREG::CAct65AsmXREG() :CAstNode(m_pNodeTyypeName, NodeType::XREG)
{
	m_Reg = CReg::RegType::X;
}

CAct65AsmXREG::~CAct65AsmXREG()
{
}

bool CAct65AsmXREG::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	{
		bool rV = true;
		rV = CAstNode::Create(Line, pssLine, pSym, pSec);
		return rV;
	}
}

CValue* CAct65AsmXREG::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmXREG::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AsmXREG::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	if (pOut)
	{
		char* s = new char[256];
		int l = 0;
		int size = 0;

		l = Print(s, 256, Indent, 0, pbNextFlag);
		size = 256 - l;
		sprintf_s(&s[l], size, " - \'X\'");
		fprintf(pOut, "%s\n", s);
		delete[]s;
	}
}

CValue* CAct65AsmXREG::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CValue* pXRegValue = GetValue();

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	
    return pXRegValue;
}

bool CAct65AsmXREG::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
