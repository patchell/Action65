#pragma once

class CAct65CharConstant : public CAstNode
{
	int m_Value;
	inline static const char* m_pNodeTyypeName = "CHAR-CONST";
public:
	CAct65CharConstant();
	virtual ~CAct65CharConstant();
	virtual bool Create(
		int Line,
		char* pssLine,
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);

	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	int GetValue() { return m_Value; }
	virtual int Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag);
	void SetValue(int V) { m_Value = V; }
	virtual const char* GetNodeName() { return m_pNodeTyypeName; }
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo = 0, CValue** ppValue = 0);
};

