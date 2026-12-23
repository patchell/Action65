#include "pch.h"

CAct65STRING::CAct65STRING() :CAstNode(m_pNodeTyypeName, NodeType::STRING)
{
}

CAct65STRING::~CAct65STRING()
{
}

void CAct65STRING::SetString(const char* s)
{
	CreateValue(s);
	GetValue()->SetValueType(CValue::ValueType::CSTRING);
}

bool CAct65STRING::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	{
		bool rV = true;
		rV = CAstNode::Create(Line, pssLine, pSym, pSec);
		return rV;
	}
}

CValue* CAct65STRING::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65STRING::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;
	int size = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	size = Strlen - l;
	l += sprintf_s(&s[l], size, ":\'%s\'", GetValue()->GetString());
	return l;
}

void CAct65STRING::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	if (pOut)
	{
		char* s = new char[512];
		int l = 0;
		int size = 0;

		l = Print(s, 512, Indent, 0, pbNextFlag);
		size = 256 - l;
		sprintf_s(&s[l], size, " = \"%s\"", GetString());
		fprintf(pOut, "%s\n", s);
		delete[] s;
		fflush(pOut);
	}
}

CValue* CAct65STRING::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CValue* pValue;

	pValue = GetValue();
    CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return pValue;
}

bool CAct65STRING::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}

char* CAct65STRING::GetString()
{
	return GetValue()->GetString();
}

int CAct65STRING::GetStrLen()
{
	return GetValue()->GetConstVal();
}
