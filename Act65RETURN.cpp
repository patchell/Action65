#include "pch.h"

CAct65RETURN::CAct65RETURN() :CAstNode(m_pNodeTyypeName, NodeType::RETURN)
{
}

CAct65RETURN::~CAct65RETURN()
{
}

bool CAct65RETURN::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	
	return rV;
}

CValue* CAct65RETURN::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	fprintf(CActionApp::Act()->LogFile(),
		"\nCAct65RETURN::Process: Line:%d Col:%d\n\n",
		GetLine(),
		GetColumn()
	);
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65RETURN::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65RETURN::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65RETURN::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CInstruction* pOpCode = 0;
	TypeSpec PT = GetProcType();

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	switch(PT)
	{
	case TypeSpec::INTERRUPT:
		//------------------------------
		// Generate code to pop stack
		//------------------------------
		GetCodeGen()->EmitImplied(Token::PLA, GetSection(), 0);
		GetCodeGen()->EmitImplied(Token::TAY, GetSection(), 0);
		GetCodeGen()->EmitImplied(Token::PLA, GetSection(), 0);
		GetCodeGen()->EmitImplied(Token::TAX, GetSection(), 0);
		GetCodeGen()->EmitImplied(Token::PLA, GetSection(), 0);
		GetCodeGen()->EmitImplied(Token::RTI, GetSection(), 0);
		break;
	case TypeSpec::FUNCTION:
		CActionApp::Act()->GetCodeGen()->EmitImplied(Token::RTS, GetSection(), 0);
		break;
	case TypeSpec::NONE:
		break;
	case TypeSpec::PROCEDURE:
		CActionApp::Act()->GetCodeGen()->EmitImplied(Token::RTS, GetSection(), 0);
		break;
	}
    return nullptr;
}

bool CAct65RETURN::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	//------------------------------
	// Create a temorary value to
	// store the return value of
	// the function
	//------------------------------
	
	*ppValue = CActionApp::Act()->GetCodeGen()->GetVirtRegPool()->Lock(CVirtualReg::RegStatus::LOCKED_BYTE, 0);
    return true;
}
