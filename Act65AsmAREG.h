#pragma once

//------------------------------------------
// AST for the Accumulator in the 6502
//------------------------------------------

class CAct65AsmAREG : public CAstNode
{
	inline static const char* m_pNodeTyypeName = ".A";
public:
	CAct65AsmAREG();
	virtual ~CAct65AsmAREG();
	virtual bool Create(
		int Line,
		char* pssLine,
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);
	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual int Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	virtual const char* GetNodeName() { return m_pNodeTyypeName; }
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo = 0, CValue** ppValue = 0);
};
