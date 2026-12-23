#pragma once
#include <cstdio>

class CAct65AsmConstSUB : public CAstNode
{
	inline static const char* m_pNodeTyypeName = "AsmConstSUB";
public:
	CAct65AsmConstSUB();
	virtual ~CAct65AsmConstSUB();
	virtual bool Create(
		int Line,
		char* pssLine,
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);
	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual int Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue);
};

