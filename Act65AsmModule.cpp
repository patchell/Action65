#include "pch.h"

CAct65AsmModule::CAct65AsmModule() :CAstNode(m_pNodeTyypeName, NodeType::ASM_MODULE)
{
}

CAct65AsmModule::~CAct65AsmModule()
{
}

bool CAct65AsmModule::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AsmModule::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

void CAct65AsmModule::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	if (pOut)
	{
		char* s = new char[256];
		int l = 0;
		l = Print(s, 256, Indent, NULL,pbNextFlag);
		fprintf(pOut, "%s\n", s);
		delete[]s;
	}
}

int CAct65AsmModule::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	l = CAstNode::Print(s, l, Indent, NULL, pbNextFlag);
	int size = 256 - l;
	l += sprintf_s(&s[l], size, " %s", m_pNodeTyypeName);
	size = 256 - l;
	if (GetSection())
	{
		l += sprintf_s(&s[l], size, " SECTION:%s", GetSection()->GetName());
	}
	else
	{
		l += sprintf_s(&s[l], size, "ERROR:No Section");
	}
	if (GetParent())
	{
		size = 256 - l;
		l += sprintf_s(&s[l], size, " (Parent:%s", GetParent()->GetNodeName());
	}
	return l;
}

CValue* CAct65AsmModule::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	return nullptr;
}

bool CAct65AsmModule::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	return true;
}
