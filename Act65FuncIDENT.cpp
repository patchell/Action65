#include "pch.h"

CAct65FuncIDENT::CAct65FuncIDENT() :CAstNode(m_pNodeTyypeName, NodeType::FUNCTION_IDENT)
{

}
CAct65FuncIDENT::~CAct65FuncIDENT()
{}
bool CAct65FuncIDENT::Create(CBin * pSym, CSection * pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}
CValue* CAct65FuncIDENT::Process(SAuxEmitInfo* pAuxInfo)
{
	return nullptr;
}
int CAct65FuncIDENT::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	return 0;
}
void CAct65FuncIDENT::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{}
CValue* CAct65FuncIDENT::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	return nullptr;
}
bool CAct65FuncIDENT::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	bool rV = true;
	return rV;
}
;

