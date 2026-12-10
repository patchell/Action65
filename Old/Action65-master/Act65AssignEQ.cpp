#include "pch.h"

CAct65AssignEQ::CAct65AssignEQ() :CAstNode(m_pNodeTyypeName, NodeType::ASSIGN_EQ)
{
}

CAct65AssignEQ::~CAct65AssignEQ()
{
}

bool CAct65AssignEQ::Create(CAstNode* pChild, CAstNode* pNext, CBin* pSym, CSection* pSec)
{
	{
		bool rV = true;
		rV = CAstNode::Create(pChild, pNext, pSym, pSec);
		return rV;
	}
}

CValue* CAct65AssignEQ::Process(SAuxEmitInfo* pAuxInfo)
{
	//-------------------------------
	// Process Node
	// pChild = value to assign
	// pNext = location to assign to
	//-------------------------------
	CAstNode* pChild = 0, * pNext = 0;
	CValue* pValue = 0;
	SAuxEmitInfo AuxInfo;
	bool bLoop = true;
	
	fprintf(CActionApp::Act()->LogFile(), "Process %s Node:%d\n", GetNodeName(), GetID());
	pChild = GetChild();
	if (pChild)
	{
		pNext = pChild->GetNext();
	}
	if(!pChild || !pNext)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::INTERNAL_VALUE_NULL);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"Internal Error:AssignEQ Child or Next node is NULL Line:%d Col:%d\n",
			GetLine(),
			GetColumn()
		);
		throw(ThrownException);
	}
	while (bLoop)
	{
		m_pChildValue = pChild->Process(&AuxInfo);
		m_pNextValue = pNext->Process(&AuxInfo);
		if (m_pNextValue->SizeOf() == ++AuxInfo.m_Iteration)
			bLoop = false;
		Emit(m_pChildValue, m_pChildValue, &AuxInfo);
	}
	return pValue;
}

int CAct65AssignEQ::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65AssignEQ::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AssignEQ::Emit(CValue* pVc, CValue* pVn, SAuxEmitInfo* pAuxInfo)
{
    return nullptr;	// No value is returned, end of the road
}
