#pragma once

class CAct65Label : public CAstNode
{
public:
	enum class LabelType {
		PRIVATE,
		GLOBAL
	};
private:
	LabelType m_LabelType;
	inline static const char* m_pNodeTyypeName = "LABEL";
public:
	CAct65Label();
	virtual ~CAct65Label();
	virtual bool Create(
		int Line,
		char* pssLine,
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);

	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual int Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo = 0, CValue** ppValue = 0);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	virtual const char* GetNodeName() { return m_pNodeTyypeName; }
	LabelType GetLabelType() { return m_LabelType; }
	void SetLabelType(LabelType LT) { m_LabelType = LT; }
	virtual bool IsLabel() { return true; }
};

