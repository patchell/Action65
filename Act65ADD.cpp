#include "pch.h"

CAct65ADD::CAct65ADD() :CAstNode(m_pNodeTyypeName, NodeType::ADDEXPR)
{
}

CAct65ADD::~CAct65ADD()
{
}

bool CAct65ADD::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65ADD::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65ADD::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	if (GetValue())
	{
		if (GetValue()->GetSymbol())
		{
			if (GetValue()->GetSymbol()->GetName())
			{
				int size = Strlen - l;
				l += sprintf_s(&s[l], size, ": %s", GetValue()->GetSymbol()->GetName());
			}
		}
	}
	return l;
}
void CAct65ADD::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65ADD::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	static int RecursionCount = 0;
	CValue* pResultValue = 0;

	++RecursionCount;
	if (RecursionCount > 100)
	{
		fprintf(CActionApp::Act()->LogFile(), "CAct65ADD::Emit Excessive Recursions NODE ID:%d\n", GetID());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	if (!pVc)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_VALUE_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:ADD op Next Value is NULL  Line:%d Col:%d\n",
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
			"Internal Error:ADD op Next Value is NULL  Line:%d Col:%d\n", 
			GetLine(), 
			GetColumn()
		);
		fprintf(CActionApp::Act()->LogFile(), "%s\n", ThrownException.GetErrorString());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
//		throw(ThrownException);
	}
	pResultValue = CActionApp::Act()->GetCodeGen()->EmitBinaryOp(Token::ADC, pVc, pVn, pVr, GetSection(), Token::CLC);
	RecursionCount--;
	return pResultValue;
}

bool CAct65ADD::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	return true;
}
