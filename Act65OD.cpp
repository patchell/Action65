#include "pch.h"

CAct65OD::CAct65OD() :CAstNode(m_pNodeTyypeName, NodeType::OD)
{
}

CAct65OD::~CAct65OD()
{
}

bool CAct65OD::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65OD::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65OD::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65OD::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65OD::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CStackDOODItem* pDOODItem = 0;
	CInstruction* pOpCode = 0;

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	pDOODItem = (CStackDOODItem*)CActionApp::Act()->GetDOODStack()->Pop();
	if (pDOODItem)
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Token::JMP,
			pDOODItem->GetLabelValue(),
			0
		);
		GetSection()->AddInstruction(pOpCode);
	}
	return nullptr;
}

bool CAct65OD::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
