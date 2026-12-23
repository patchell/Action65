#include "pch.h"

CAct65Label::CAct65Label() :CAstNode(m_pNodeTyypeName, NodeType::LABEL)
{
	m_LabelType = LabelType::GLOBAL;
}

CAct65Label::~CAct65Label()
{
}

bool CAct65Label::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	if (pSym == nullptr)
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CAct65Label::Create: Symbol is NULL\n"
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65Label::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65Label::Print(char* s, int Strlen, int Indent, const char* pAuxStr	, bool* pbNextFlag)
{
	int l = 0;
	int Size;
	CSymbol* pSym = 0;
	CChainBinItem* pCBI = 0;
	CChainInstructionItem* pCInstr = 0;
	CChainValueItem* pCVI = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	Size = Strlen - l;
	pSym = (CSymbol*)GetSymbol();

	if(!pSym)
	{
		fprintf(
			CActionApp::Act()->LogFile(), 
			"CAct65Label::Print: Symbol is NULL\n"
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	l += sprintf_s(&s[l], Size, " \'%s\'", 
		pSym->GetName()
	);
	if (GetHead())	//print where the symbol is used
	{
		CChain* pWhereIsItUsed = pSym->GetWhereUsed();
		CChainItem* pCI = pWhereIsItUsed->GetHead();
		while (pCI)
		{
			Size = Strlen - l;
			l += sprintf_s(&s[l], Size, "\t\t");
			Size = Strlen - l;
			l += pCI->Print(&s[l], Size, 0);
			pCI = pCI->GetNext();
			if (pCI)
			{
				Size = Strlen - l;
				l += sprintf_s(&s[l], Size, "\n");
			}
		}
	}
	return l;
}

CValue* CAct65Label::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	//--------------------------------------------------------------
	// EmitExit is called when the parser has finished processing
	// if there is a child value, it can be:
	//	1. An Index Register
	//--------------------------------------------------------------
	CSection* pSection = GetSection();
	CValue* pValue = GetValue();

	CAstNode::EmitExit(pVc, pVn, pVr,pAuxInfo);
	pValue = GetValue();
	if(pVc)
	{
		switch (pVc->GetValueType())
		{
		case CValue::ValueType::AREG:
			break;
		case CValue::ValueType::XREG:
		case CValue::ValueType::YREG:
			pValue->SetIndexValue(pVc);
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CAct65Label::EmitExit: Invalid child value type:%d\n",
				pVc->GetValueType()
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	pValue->Print(CActionApp::Act()->LogFile(), 0);
	return pValue;
}

bool CAct65Label::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}

void CAct65Label::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}
