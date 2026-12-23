#include "pch.h"

CAct65AsmYREG::CAct65AsmYREG() :CAstNode(m_pNodeTyypeName, NodeType::YREG)
{
	m_Reg = CReg::RegType::Y;
}

CAct65AsmYREG::~CAct65AsmYREG()
{
}

bool CAct65AsmYREG::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AsmYREG::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmYREG::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AsmYREG::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	if (pOut)
	{
		char* s = new char[256];
		int l = 0;
		int size = 0;

		l = Print(s, 256, Indent, 0, pbNextFlag);
		size = 256 - l;
		sprintf_s(&s[l], size, " - \'Y\'");
		fprintf(pOut, "%s\n", s);
		delete[]s;
	}
}

CValue* CAct65AsmYREG::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CValue* pYRegValue = GetValue();

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	
    return pYRegValue;
}

bool CAct65AsmYREG::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
