#include "pch.h"

CAct65DO::CAct65DO() :CAstNode(m_pNodeTyypeName, NodeType::DO)
{
}

CAct65DO::~CAct65DO()
{
}

bool CAct65DO::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65DO::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue =CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65DO::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65DO::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65DO::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
    return nullptr;
}

bool CAct65DO::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	//-------------------------------
	// Emit code for entry into a DO 
	// statement.
	//-------------------------------
	CSymbol* pStartSymbol = 0;
	CStackDOODItem* pDOODStackItem = 0;
	CValue* pLabelValue = 0;

	CAstNode::EmitEntry(pChildNode, pAuxInfo, ppValue);
	// TODO: Must make the symbol a LABEL
	pStartSymbol = CActionApp::Act()->GetParser()->GenerateSymbol("DOlabel_");
	pStartSymbol->SetSection(GetSection());
	pStartSymbol->SetIdentType(CBin::IdentType::LABEL_PRIVATE);
//	pStartSymbol->SetScope(	::GLOBAL);
	pStartSymbol->SetSize(2);	//Size of a label is 2 bytes
	CActionApp::Act()->GetSymTab()->AddSymbol(
		pStartSymbol, 
		CBin::BinType::SYMBOL, 
		TypeSpec::LOCAL_SCOPE
	);

	pLabelValue = new CValue;
	pLabelValue->Create(pStartSymbol);
	pDOODStackItem = new CStackDOODItem;
	pDOODStackItem->Create(pLabelValue);

	CActionApp::Act()->GetCodeGen()->SetPendingLabel(pLabelValue);
	CActionApp::Act()->GetDOODStack()->Push(pDOODStackItem);
	return true;
}
