#include "pch.h"

CAct65SUB::CAct65SUB() :CAstNode(m_pNodeTyypeName, NodeType::SUBTRACT)
{
}

CAct65SUB::~CAct65SUB()
{
}

bool CAct65SUB::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65SUB::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65SUB::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65SUB::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}


CValue* CAct65SUB::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	if (!pVc)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_VALUE_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:SUB op Next Value is NULL  Line:%d Col:%d\n",
			GetLine(),
			GetColumn()
		);
		fprintf(CActionApp::Act()->LogFile(), "%s\n", ThrownException.GetErrorString());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		//		throw(ThrownException);
	}
	if (!pVn)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_UNKNOWN_BYTE_ORDER);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:SUB op Next Value is NULL  Line:%d Col:%d\n",
			GetLine(),
			GetColumn()
		);
		fprintf(CActionApp::Act()->LogFile(), "%s\n", ThrownException.GetErrorString());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		//		throw(ThrownException);
	}
	pResultValue = CActionApp::Act()->GetCodeGen()->EmitBinaryOp(
		Token::SBC, 
		pVc, 
		pVn, 
		pVr, 
		GetSection(), 
		Token::SEC
	);
	return pResultValue;
}

bool CAct65SUB::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
