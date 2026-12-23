#pragma once

class CAct65AsmLOWER : public CAstNode
{
	inline static const char* m_pNodeTyypeName = "LOWER";
public:
	CAct65AsmLOWER();
	virtual ~CAct65AsmLOWER();
	virtual bool Create(
		int Line,
		char* pssLine, 
		CBin* pSym, 
		CSection* pSec
	);
	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual int Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	virtual const char* GetNodeName() { return m_pNodeTyypeName; }
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue);
};

