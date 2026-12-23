#include "pch.h"

CAct65FUNC::CAct65FUNC() :CAstNode(m_pNodeTyypeName, NodeType::FUNCTION)
{
}

CAct65FUNC::~CAct65FUNC()
{
}

bool CAct65FUNC::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65FUNC::Process(SAuxEmitInfo* pAuxInfo)
{
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** ENTER CAct65FUNC::Process: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** EXIT CAct65FUNC::Process: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	return pResultValue;
}

int CAct65FUNC::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65FUNC::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65FUNC::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** CAct65FUNC::EmitExit: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
    return nullptr;
}

bool CAct65FUNC::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
    return true;
}
