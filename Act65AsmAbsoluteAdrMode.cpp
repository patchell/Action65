#include "pch.h"

CAct65AsmAbsoluteAdrMode::CAct65AsmAbsoluteAdrMode() :CAstNode(m_pNodeTyypeName, NodeType::ABSOLUTE_ADR_MODE)
{
}

CAct65AsmAbsoluteAdrMode::~CAct65AsmAbsoluteAdrMode()
{

}

bool CAct65AsmAbsoluteAdrMode::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(Line, pssLine, pSym, pSec);
	return rV;
}

CValue* CAct65AsmAbsoluteAdrMode::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;

	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65AsmAbsoluteAdrMode::Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int rV = 0;

	rV = CAstNode::Print(s, l, Indent, pAuxStr, pbNextFlag);
	return rV;
}

void CAct65AsmAbsoluteAdrMode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65AsmAbsoluteAdrMode::EmitExit(CValue * pVc, CValue * pVn, CValue * pVr, SAuxEmitInfo * pAuxInfo)
{
	//------------------------------------------------
	// pVc is the child value, which can be:
	//	1. A Label.  That label can have a child
	//	that is an index register.  If that is so,
	//	then <Value>.GetIndexValue() will return the
	// index register value.
	//------------------------------------------------
	CAstNode* pIndexRegNode = 0;
	CValue::ValueType vChildValueType = CValue::ValueType::NONE;
	bool bPageZero = false;

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	if (pVc)
	{
		pVc->Print(CActionApp::Act()->LogFile(), 0);
		vChildValueType = pVc->GetValueType();
		bPageZero = pVc->IsPageZero();
		switch (vChildValueType)
		{
		case CValue::ValueType::GLOBAL_LABEL:
		case CValue::ValueType::LOCAL_LABEL:
		case CValue::ValueType::CONSTANT:
		case CValue::ValueType::SYMBOL:
			if (pVc->GetIndexValue())
			{
				switch (pVc->GetIndexValue()->GetValueType())
				{
				case CValue::ValueType::XREG:
					if (bPageZero)
						pVc->SetAdrMode(AdrModeType::ZERO_PAGE_X_ADR);
					else
						pVc->SetAdrMode(AdrModeType::ABSOLUTE_X_ADR);
					break;
				case CValue::ValueType::YREG:
					if (bPageZero)
						pVc->SetAdrMode(AdrModeType::ZERO_PAGE_Y_ADR);
					else
						pVc->SetAdrMode(AdrModeType::ABSOLUTE_Y_ADR);
					break;
				default:
					if(bPageZero)
						pVc->SetAdrMode(AdrModeType::ZERO_PAGE_ADR);
					else
						pVc->SetAdrMode(AdrModeType::ABSOLUTE_ADR);
					break;
				}
			}
			else
			{
				if (bPageZero)
					pVc->SetAdrMode(AdrModeType::ZERO_PAGE_ADR);
				else
					pVc->SetAdrMode(AdrModeType::ABSOLUTE_ADR);

			}
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CAct65AsmAbsoluteAdrMode::EmitExit:Node ID %d %s Invalid child value type:%d\n",
				GetID(),
				pVc->GetSymbol() ? pVc->GetSymbol()->GetName() : "(NULL)",
				vChildValueType
			);
			break;
		}
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CAct65AsmAbsoluteAdrMode::EmitExit:Node ID %d %s Cchild value type:%d\n",
			GetID(),
			pVc->GetSymbol() ? pVc->GetSymbol()->GetName() : "(NULL)",
			vChildValueType
		);
	}
	return pVc;
}

bool CAct65AsmAbsoluteAdrMode::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	return true;
}

