#include "pch.h"

CAct65VarLocal::CAct65VarLocal() :CAstNode(m_pNodeTyypeName, CAstNode::NodeType::VAR_LOCAL)
{
}

CAct65VarLocal::~CAct65VarLocal()
{
}

bool CAct65VarLocal::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65VarLocal::Process(SAuxEmitInfo* pAuxInfo)
{
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	return pResultValue;
}

int CAct65VarLocal::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;
	int Size = 0;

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

void CAct65VarLocal::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65VarLocal::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	CChainTypeSpec* pTypeChain = 0;
	CValue* pResultValue = 0;
	char* pStr = 0;
	int ls = 0, l = 0;
	int size = 0;
	int ObjectSize = 0;
	char* pIndentStr = 0;
	int Indent = 2;
	CInstruction* pOpCode = 0;
	CChainInstructionItem* pCII = 0;
	AdrModeType AdrMode = AdrModeType::NA;

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);	// Write out Logging Data
	pIndentStr = new char[256];

	if (pAuxInfo)
		CActionApp::Act()->IndentString(pIndentStr, 256, (pAuxInfo->m_Iteration << 1) + Indent,' ');
	else
		CActionApp::Act()->IndentString(pIndentStr, 256, Indent, ' ');
	l = 2048;
	pStr = new char[l];
	memset(pStr, 0, l);
	size = l - ls;
	ls += sprintf_s(&pStr[ls], size, "%sCAct65VarLocal::Emit Node:%d %s:\n",
		pIndentStr,
		GetID(),
		GetValue()->GetName() ? GetValue()->GetName() : "<unnamed>"
	);
	Indent += 2;
	if (pAuxInfo)
		CActionApp::Act()->IndentString(pIndentStr, 256, (pAuxInfo->m_Iteration << 1) + Indent, ' ');
	else
		CActionApp::Act()->IndentString(pIndentStr, 256, Indent, ' ');
	if(!pVc && !pVn)
	{
		size = l - ls;
		ls += sprintf_s(&pStr[ls], size, "%sCAct65VarLocal::Emit Node:%d:No Value Nodes Passed In!\n",
			pIndentStr,
			GetID()
		);
		Indent += 2;
		if (pAuxInfo)
			CActionApp::Act()->IndentString(pIndentStr, 256, (pAuxInfo->m_Iteration << 1) + Indent, ' ');
		else
			CActionApp::Act()->IndentString(pIndentStr, 256, Indent, ' ');	
	}
	else
	{
		if (pVn)	//--- This should never happen TODO delete?
		{
			ObjectSize = pVn->SizeOf();
			switch (ObjectSize)
			{
			case 0:
				break;
			case 1:	// CHAR, BYTE, BOOL
				break;
			case 2:	// WORD, INT, POINTER, ARRAY
				break;
			default:
				break;
			}
			size = l - ls;
			ls += sprintf_s(&pStr[ls], size, "%sCAct65VarLocal::Emit Node:%d-%s: Object Size %d\n",
				pIndentStr,
				GetID(),
				pVn->GetName() ? pVn->GetName() : "<unnamed>",
				ObjectSize
			);
		}
		if (pVc)
		{
			ObjectSize = pVc->SizeOf();
			switch (ObjectSize)
			{
			case 0:
				break;
			case 1:	// CHAR, BYTE, BOOL
				break;
			case 2:	// WORD, INT, POINTER, ARRAY
				break;
			default:
				break;
			}
			size = l - ls;
			ls += sprintf_s(&pStr[ls], size, "%s*CAct65VarLocal::Emit* Node:%d+%s: Object Size %d\n",
				pIndentStr,
				GetID(),
				pVc->GetName() ? pVn->GetName() : "<unnamed>",
				ObjectSize
			);
		}
	}
	if (GetValue())
	{
		ObjectSize = GetValue()->SizeOf();
		switch (ObjectSize)
		{
		case 0:
			size = l - ls;
			ls += sprintf_s(&pStr[ls], size, "Not Implemented Yet\n");
			break;
		case 1:	// CHAR, BYTE, BOOL
			size = l - ls;
			ls += sprintf_s(&pStr[ls], size, "%s%s:Object Size 1 byte object\n",
				pIndentStr,
				GetValue()->GetName()? GetValue()->GetName() : "<unnamed>"
			);
			if (GetValue()->GetTypeChain())
			{
				if(GetValue()->GetTypeChain()->Is(CChainTypeSpecItem::Spec::BYTE) ||
					GetValue()->GetTypeChain()->Is(CChainTypeSpecItem::Spec::CHAR) ||
					GetValue()->GetTypeChain()->Is(CChainTypeSpecItem::Spec::BOOL)
				)
				{
					AdrMode = GetValue()->GuessAddressingMode();
					pOpCode = new CInstruction();
					pCII = new CChainInstructionItem();
					pOpCode->GenInstruction(
						Token::LDA,
						AdrMode,
						GetValue(),
						0
					);
					pCII->SetInstruction(pOpCode);
					GetSection()->GetSectionDataChain()->AddToTail(pCII);
				}
				else
				{
					fprintf(stderr, "CAct65VarLocal::Emit: Internal Error:Line %d  Col %d",
						CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber(),
						CActionApp::Act()->GetParser()->GetLexer()->GetColumn()
					);

				}
			}
			break;
		case 2:	// WORD, INT, POINTER, ARRAY
			size = l - ls;
			ls += sprintf_s(&pStr[ls], size, "%s%s:Object Size 2 byte object\n",
				pIndentStr,
				GetValue()->GetName() ? GetValue()->GetName() : "<unnamed>"
			);
			//-------------------------------------------------
			// Are we looking at a pointer type?
			//-------------------------------------------------
			// TODO: I fucked up something here.
			if (GetValue() && GetValue()->GetTypeChain())
			{
				if (GetValue()->GetTypeChain()->Is(CChainTypeSpecItem::Spec::POINTER))
				{
					fprintf(CActionApp::Act()->LogFile(), "\tPointer\n");
				}
				else if (GetValue()->GetTypeChain()->Is(CChainTypeSpecItem::Spec::CARD) || 
					pResultValue->GetTypeChain()->Is(CChainTypeSpecItem::Spec::INT)
					)
				{
					fprintf(CActionApp::Act()->LogFile(), "\tCard or Int\n");
				}
				else if (GetValue()->GetTypeChain()->Is(CChainTypeSpecItem::Spec::ARRAY))
				{
					fprintf(CActionApp::Act()->LogFile(), "\tArray\n");
				}
				else
				{
					fprintf(CActionApp::Act()->LogFile(), 
						"CAct65VarLocal::Emit: Who Knows? :Line %d  Col %d",
						GetLine(),
						GetColumn()
					);
				}
			}
			else
			{
				//---------------------------------
				// There is no type chain
				// associated with this value.
				//---------------------------------
			}
			break;
		}
	}
	else
	{
		//--------------------------------
		// There is no value associated
		// with this node.
		//--------------------------------
	}
	fprintf(CActionApp::Act()->LogFile(), "%s\n",
		pStr
	);
	delete[] pIndentStr;
	delete[] pStr;
	return GetValue();
}

bool CAct65VarLocal::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
    return true;
}
