#pragma once

class CAct65ORG : public CAstNode
{
	int m_Address;
	inline static const char* m_pNodeTyypeName = "ORG";
public:
	CAct65ORG();
	virtual ~CAct65ORG();
	virtual bool Create(
		int Line,
		char* pssLine,
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);

	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual int Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	int GetAddress() const { return m_Address; }
	void SetAddress(int A) { m_Address = A; }
	virtual const char* GetNodeName() { return m_pNodeTyypeName; }
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo = 0, CValue** ppValue = 0);
};

