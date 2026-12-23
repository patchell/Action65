#pragma once

class CAct65LocalVariables : public CAstNode
{
	//-------------------------------------------------------------
	// This class represents a list of lccal variables declared
	// in a function or procedure. It is used to manage the
	// local variable declarations and their associated values.
	//-------------------------------------------------------------
	inline static const char* m_pNodeTyypeName = "LOCAL Vars DECL";
public:
	CAct65LocalVariables();
	virtual ~CAct65LocalVariables();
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

