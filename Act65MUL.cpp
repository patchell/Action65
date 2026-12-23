#include "pch.h"

CAct65MUL::CAct65MUL() :CAstNode(m_pNodeTyypeName, NodeType::MULTIPLY)
{
}

CAct65MUL::~CAct65MUL()
{
}

bool CAct65MUL::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65MUL::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65MUL::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65MUL::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65MUL::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	CVirtualReg* pVReg = 0;
	CChainTypeSpec* pTypeChain = 0;
	CChainTypeSpecItem* pCI = 0;

	pTypeChain = new CChainTypeSpec;
	pTypeChain->Create();

	pCI = new CChainTypeSpecItem;
	pCI->Create();
	pCI->SetSpec(TypeSpec::VIRTUAL_REG);
	pTypeChain->AddToTail(pCI);

	pCI = new CChainTypeSpecItem;
	pCI->Create();
	pCI->SetSpec(TypeSpec::INT);
	pTypeChain->AddToTail(pCI);

	pVReg = CActionApp::Act()->GetCodeGen()->GetVirtRegPool();

	pResultValue = pVReg->Lock(CVirtualReg::RegStatus::LOCKED_WORD,0);
	pResultValue->SetTypeChain(pTypeChain);
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return pResultValue;
}

bool CAct65MUL::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
