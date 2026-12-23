#include "pch.h"

class CCodeGeneration;

CAstNode::CAstNode()
{
	m_NodeID = ++m_NodeCount;
	m_NodeType = NodeType::BASE;
	m_pStart = 0;
	m_pNext = 0;
	m_pPrev = 0;
	m_pChild = 0;
	m_pParent = 0;
	m_pNodeName = 0;
	m_pValue = 0;
	m_pHead = 0;
	m_pTail = 0;
	m_pSection = (CSection*)GetParser()->GetSymTab()->FindSymbol("NONE", CBin::BinType::SECTION, TypeSpec::NONE);
	m_Line = CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber();
	m_Column = CActionApp::Act()->GetParser()->GetLexer()->GetColumn();
	m_pChildValue = 0;
	m_pNextValue = 0;
	m_pResultValue = 0;
}

CAstNode::CAstNode(const char* pName, NodeType NT)
{
	m_NodeID = ++m_NodeCount;
	m_NodeType = NT;
	m_pStart = 0;
	m_pNext = 0;
	m_pPrev = 0;
	m_pChild = 0;
	m_pParent = 0;
	m_pNodeName = pName;
	m_pValue = 0;
	m_pHead = 0;
	m_pTail = 0;
	m_pSection = (CSection*)GetParser()->GetSymTab()->FindSymbol("NONE", CBin::BinType::SECTION, TypeSpec::NONE);
	m_Line = GetParser()->GetLexer()->GetLineNumber();
	m_Column = GetParser()->GetLexer()->GetColumn();
}

CAstNode::~CAstNode()
{
	if (m_pValue)
		delete m_pValue;
}

bool CAstNode::Create(int Line, char* pssLine, CBin* pSym, CSection* pSec)
{
	bool rV = true;

	CSymbol* pProcSym = 0;

	SetSection(pSec);
	m_Line = Line;
	m_pssLine = pssLine;	// Save the source line for debugging and logging
	m_Column = GetParser()->GetLexer()->GetColumn();
	pProcSym = CActionApp::Act()->GetParser()->GetCurrentProc();
	m_pProcSym = pProcSym;
	if (pSym)
	{
		CreateValue((CSymbol*)pSym);
	}
	return rV;
}

CAstNode* CAstNode::MakeNode(
	CAstNode* pChild,
	CAstNode* pNext
)
{
	//------------------------------------------------
	//
	// MakeNode
	//
	// Paramerters:
	//	pChild.......Child node
	//	pNext........Next Node
	// Returns:
	//	"this"
	//
	// When done, you should have this:
	// 
	//		+THIS_NODE-pSym
	//		|	+ CHILD
	//		|	+ NEXT
	//------------------------------------------------
	// If pChild is NULL, then check to see if
	// this->GetChild() is also NULL.  If it is, then
	// Abort.  If it is not NULL, then add pNext to
	// the end of this->GetChild() next list.
	// If both pChild and pNext are null, do nothing.
	//------------------------------------------------

	CAstNode* pNode = 0;

	if (pChild)
	{
		SetChild(pChild);
		pChild->SetParent(this);
		if(pNext)
			pNext->SetParent(this);
		pNode = pChild;
		while (pNode->GetNext())
			pNode = pNode->GetNext();
		pNode->SetNext(pNext);
		if(pNext)
			pNext->SetPrev(pNode);
	}
	else if (pNext)
	{
		pNode = GetChild();
		if (pNode)
		{
			while (pNode->GetNext())
				pNode = pNode->GetNext();
			pNode->SetNext(pNext);
			pNext->SetPrev(pNode);

		}
		else
		{
			SetChild(pNext);
		}
	}
	else
	{
		fprintf(CActionApp::Act()->LogFile(),
			"\nERROR: CAstNode::MakeNode: Line:%d Col:%d Something went wrong\n",
			GetLine(),
			GetColumn()
		);
		CActionApp::Act()->Exit(EXIT_FAILURE);
	}
	return this;
}

void CAstNode::CreateValue(CSymbol* pSym)
{
	m_pValue = new CValue;
	m_pValue->Create(pSym);
}

void CAstNode::CreateValue(const char* s)
{
	m_pValue = new CValue;
	m_pValue->Create(s);

}

CAstNode* CAstNode::CreateValue(int V)
{
	m_pValue = new CValue;
	m_pValue->Create(V);
	return this;
}

CValue* CAstNode::Process(SAuxEmitInfo* pAuxInfo)
{
	CAstNode* pChild = 0, * pNext = 0;
	CValue* pValue = 0;
	bool bEntryStatus = false;
	bool bNT = false;
	NodeType NT = GetNodeType();
	int Iteration = 0;
	int ID = GetID();

//	Log(CActionApp::Act()->LogFile(), pAuxInfo);

	CActionApp::Act()->PushNode(this);
	pChild = GetChild();
	bEntryStatus = EmitEntry(pChild, pAuxInfo, &pValue);
	if (pChild && bEntryStatus)
	{
		if (bNT)
		{
			fprintf(CActionApp::Act()->LogFile(),
				"\t\tCAct65FUNC::Process: Process Child Node Iteration %d\n", Iteration);
		}
		m_pChildValue = pChild->Process(pAuxInfo);
		pNext = pChild->GetNext();
		if (pNext)
		{
			while (pNext)
			{
				if (bNT)
				{
					fprintf(CActionApp::Act()->LogFile(),
						"\t\tCAct65FUNC::Process: Process Next Node Iteration %d\n", ++Iteration);
				}
				m_pNextValue = pNext->Process(pAuxInfo);
				m_pResultValue = EmitExit(m_pChildValue, m_pNextValue, pValue, pAuxInfo);
				pNext = pNext->GetNext();
			}
		}
		else
		{
			if (bNT)
			{
				fprintf(CActionApp::Act()->LogFile(),
					"\t\tCAct65FUNC::Process: Alternate Process Child Node\n");
			}
			m_pResultValue = EmitExit(m_pChildValue, 0, m_pResultValue, pAuxInfo);
		}
	}
	else
	{
		//--------------------------------
		// The Child node is NULL, this
		// means were are at a terminal
		// node, so Emit is executed the
		// value nodes set to zero.
		//--------------------------------
		if (bNT)
		{
			fprintf(CActionApp::Act()->LogFile(),
				"\t\tCAct65FUNC::Process: Default Emit Exit\n");
		}
		m_pResultValue = EmitExit(0, 0, 0, pAuxInfo);
	}
	if (m_pChildValue && m_pChildValue->GetValueType() == CValue::ValueType::VIRTUAL_REGISTER)
	{
		GetCodeGen()->GetVirtRegPool()->UnLock(m_pChildValue);
		m_pChildValue = 0;
	}
	if (m_pNextValue && m_pNextValue->GetValueType() == CValue::ValueType::VIRTUAL_REGISTER)
	{
		GetCodeGen()->GetVirtRegPool()->UnLock(m_pNextValue);
		m_pNextValue = 0;
	}
	CActionApp::Act()->PopNode();
	return m_pResultValue;
}

void CAstNode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	if (pOut)
	{
		char* s = new char[1024];
		Print(s, 1024, Indent, NULL, pbNextFlag);
		fprintf(pOut, "%s\n",s);
		delete[] s;
		fflush(pOut);
	}	 
}

int CAstNode::Print(char* s, int strLen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int i = 0, l = 0;
	int Id, Child, Next;
	int size;

	Id = GetID();
	if (GetChild())
		Child = GetChild()->GetID();
	else
		Child = -1;
	if (GetNext())
		Next = GetNext()->GetID();
	else
		Next = -1;
	size = strLen - l;
	l += sprintf_s(
		&s[l], size, 
		"%6d %6d %6d  ", 
		Id, 
		Child, 
		Next
	);
	size = strLen - l;
	l += MakeIndentString(&s[l], size, Indent, pbNextFlag);
	size = strLen - l;
	l += sprintf_s(
		&s[l], 
		size, 
		"+- \'%s\'", 
		GetNodeName()
	);
	if(GetSection() && GetSection()->GetName())
	{
		size = strLen - l;
		l += sprintf_s(
			&s[l], 
			size, 
			" (Section: "
		);
		size = strLen - l;
		l += sprintf_s(
			&s[l], 
			size, 
			"%s Line %d)", 
			GetSection()->GetName(),
			GetLine()
		);
	}
	return l;
}

int CAstNode::PrintAll(char* pSO, int l, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int i = 0, ls = 0;
	int Id, Child, Next, Prev, Parent;
	int size;
	char* pIndentStr = new char[256];

	CActionApp::Act()->IndentString(pIndentStr, 256, Indent, ' ');
	Id = GetID();
	if (GetChild())
		Child = GetChild()->GetID();
	else
		Child = -1;
	if (GetNext())
		Next = GetNext()->GetID();
	else
		Next = -1;
	if(GetParent())
		Parent = GetParent()->GetID();
	else
		Parent = -1;
	if (GetPrev())
		Prev = GetPrev()->GetID();
	else
		Prev = -1;

	size = l - ls;
	ls += sprintf_s(&pSO[ls], size, "%s%6d %6d %6d %6d %6d  ", pIndentStr, Id, Child, Next, Prev, Parent);
	size = l - ls;
	ls += MakeIndentString(&pSO[ls], size, Indent, pbNextFlag);
	size = l - ls;
	ls += sprintf_s(&pSO[ls], size, "+- \'%s\'", GetNodeName());
	if (GetSection() && GetSection()->GetName())
	{
		size = l - ls;
		ls += sprintf_s(&pSO[ls], size, " (Section: ");
		size = l - ls;
		ls += sprintf_s(&pSO[ls], size, "%s)", GetSection()->GetName());
	}
	if (GetSection() && GetSection()->GetName())
	{
		size = l - ls;
		ls += sprintf_s(&pSO[ls], size, "%s\'", GetSection()->GetName());
	}
	return ls;
}

bool CAstNode::IsBinOpNode()
{
	bool rV = false;

	switch (GetNodeType())
	{
	case NodeType::SUBTRACT:
	case NodeType::ADDEXPR:
	case NodeType::BITWISE_AND:
	case NodeType::BITWISE_OR:
	case NodeType::XOR:
	case NodeType::LSH:
	case NodeType::RSH:
	case NodeType::MULTIPLY:
	case NodeType::DIVIDE:
	case NodeType::MOD:
		rV = true;
		break;
	}
    return rV;
}

CValue* CAstNode::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	//------------------------------------------------
	// Default Emit just returns NULL
	//------------------------------------------------
	LogEmit(CActionApp::Act()->LogFile(), pVc, pVn, pVr, pAuxInfo);
	CValue* pResultValue = 0;
	pResultValue = GetValue();
	return nullptr;
}

bool CAstNode::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue** ppValue)
{
	//------------------------------------------------
	// Default Emit just returns true
	//------------------------------------------------
	return true;
}

CAstNode* CAstNode::SetChild(CAstNode* pAN)
{
	m_pChild = pAN;
	if(pAN)
		pAN->SetParent(this);
	return this;
}

bool CAstNode::SetSymbol(CSymbol* pSym)
{
	bool rV = true;

	if (pSym == nullptr)
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CAstNode::SetSymbol: Symbol is NULL\n"
		);
	}
	if (m_pValue)
		m_pValue->SetSymbol(pSym);
	else
	{
		CreateValue(pSym);
	}
	return rV;
}

CBin* CAstNode::GetSymbol()
{
	CBin* pSym = 0;

	if (m_pValue)
		pSym = m_pValue->GetSymbol();
	return pSym;
}

CAstNode* CAstNode::AddToNext(CAstNode* pNode)
{
	CAstNode* pN = this;

	while (pN->GetNext())
		pN = pN->GetNext();
	pN->SetNext(pNode);
	return this;
}

CAstNode* CAstNode::AddToChildChain(CAstNode* pHead, CAstNode* pNode)
{
	CAstNode* pN = 0;

	if (pHead)
	{
		pN = pHead;
		while (pN->GetChild())
			pN = pN->GetChild();
		pN->SetChild(pNode);
	}
	else
	{
		pHead = pNode;
	}
	return pHead;
}

CAstNode* CAstNode::MakeNextList(CAstNode* pList, CAstNode* pListMember)
{
	//------------------------------------------------
	// Add pListMember to the end of pList
	//------------------------------------------------
	CAstNode* pNode;

	if (pList)
	{
		if (pListMember)
		{
			pListMember->SetParent(pList->GetParent());
			pNode = pList->GetNext();
			if (pNode)
			{
				//--------------------------------
				// Find the end of the list and
				// add pListMember to the end
				//--------------------------------
				while (pNode->GetNext())
				{
					pNode = pNode->GetNext();
				}
				pNode->SetNext(pListMember);
				pListMember->SetPrev(pNode);
			}
			else
			{
				pList->SetNext(pListMember);
			}
		}
	}
	else
		pList = pListMember;
	return pList;
}

CAstNode* CAstNode::MakeChildList(CAstNode* pList, CAstNode* pChild)
{
	CAstNode* pNode = 0;

	if (pList)
	{
		if (pChild)
		{
			pChild->SetParent(pList);
			pNode = pList->GetChild();
			if (pNode)
			{
				while (pNode->GetNext())
				{
					pNode = pNode->GetNext();
				}
				pNode->SetNext(pChild);
				pChild->SetPrev(pNode);
			}
			else
			{
				pList->SetChild(pChild);
			}
		}
		else
		{
			fprintf(stderr, "WARNING CAstNode::MakeChildList ... Child was NULL\n");
		}
	}
	else
	{
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
    return pList;
}

CAstNode* CAstNode::RemoveAndSubstituteChild(CAstNode* pParent, CAstNode* pOldChild, CAstNode* pNewChild)
{
	//------------------------------------------------
	// Remove pOldChild from pParent child chain list
	// and substitute pNewChild in its place
	//------------------------------------------------

	//------------------------------------------------
	// Find Old Child in Parent Child Chain
	//------------------------------------------------

	CAstNode* pNode = 0;

	if (pParent)
	{
		pNode = pParent->GetChild();
		if (pNode)
		{
			while (pNode && pNode != pOldChild)
			{
				pNode = pNode->GetNext();
			}
			if (pNode)
			{
				if (pNode->GetPrev())
					pNode->GetPrev()->SetNext(pNewChild);
				else
					pParent->SetChild(pNewChild);
				if (pNewChild)
				{
					pNewChild->SetPrev(pNode->GetPrev());
				}
			}
		}
		else
		{

		}
	}
	return nullptr;
}

CAstNode* CAstNode::GetLastNext()
{
	CAstNode* pN = this;

	while (pN->GetNext())
		pN = pN->GetNext();
	return pN;
}

int CAstNode::MakeIndentString(char* s, int size, int Indent, bool* pbNextFlag)
{
	int j;
	int l = 0;
	int sz = size;

	for (j = 0; j < Indent; ++j)
	{
		if (pbNextFlag && pbNextFlag[j])
			l += sprintf_s(&s[l], sz, "|  ");
		else
			l += sprintf_s(&s[l], sz, "   ");
		sz = size - l;
	}
	return l;
}

CParser* CAstNode::GetParser()
{
	return CActionApp::Act()->GetParser();
}

CCodeGeneration* CAstNode::GetCodeGen()
{
    return CActionApp::Act()->GetCodeGen();
}

TypeSpec CAstNode::GetProcType()
{
	TypeSpec pT = TypeSpec::NONE;
	CSymbol* pSym = (CSymbol*)GetProcSym();

	if (pSym && pSym->GetTypeChain())
	{
		pT = pSym->GetTypeChain()->GetProcType();
	}
	return pT;
}

void CAstNode::Log(FILE* pOut, SAuxEmitInfo* pAux)
{
	if (pOut)
	{
		fprintf(pOut,
			"CAstNode::Process %s :%d Count:%d Line:%d Col:%d",
			GetNodeName(),
			GetID(),
			m_EmitCount,
			GetLine(),
			GetColumn()
		);
		if (GetChild())
		{
			fprintf(pOut, 
				" Child:%s:%d", 
				GetChild()->GetNodeName(), 
				GetChild()->GetID()
			);
/*			if (GetChild()->GetValue())
			{
				if (GetChild()->GetValue()->GetSymbol())
				{
					fprintf(pOut,
						" Symbol:%s",
						GetChild()->GetValue()->GetSymbol()->GetName()
					);
				}
			}*/
			if (GetChild()->GetNext())
			{
				fprintf(pOut,
					" Next:%s:%d",
					GetChild()->GetNext()->GetNodeName(),
					GetChild()->GetNext()->GetID()
				);
/*				if (GetChild()->GetNext()->GetValue())
				{
					if (GetChild()->GetNext()->GetValue()->GetSymbol())
					{
						fprintf(pOut,
							" Symbol:%s",
							GetChild()->GetNext()->GetValue()->GetSymbol()->GetName()
						);
					}
				} */
			}
		}
		fprintf(pOut, "\n");
	}
}

void CAstNode::LogEmit(
	FILE* pOut, 
	CValue* pVc, 
	CValue* pVn, 
	CValue* pVr, 
	SAuxEmitInfo* pAux
)
{
	++m_EmitCount;
	fprintf(CActionApp::Act()->LogFile(),
		"Emit %s Node:%d Count:%d Line:%d Col:%d",
		GetNodeName(),
		GetID(),
		m_EmitCount,
		GetLine(),
		GetColumn()
	);
	if (pVc)
	{
		if (pVc->GetSymbol())
		{
			fprintf(CActionApp::Act()->LogFile(),
				" Child Symbol:%s",
				pVc->GetSymbol()->GetName()
			);
		}
		else
		{
			fprintf(CActionApp::Act()->LogFile(),
				" Child Value:%d",
				pVc->GetConstVal()
			);
		}
	}
	if (pVn)
	{
		if (pVn->GetSymbol())
		{
			fprintf(CActionApp::Act()->LogFile(),
				" Next Symbol:%s",
				pVn->GetSymbol()->GetName()
			);
		}
		else
		{
			fprintf(CActionApp::Act()->LogFile(),
				" Next Value:%d",
				pVn->GetConstVal()
			);
		}
	}
	if (pVr)
	{
		if (pVr->GetSymbol())
		{
			fprintf(CActionApp::Act()->LogFile(),
				" Result Symbol:%s",
				pVr->GetSymbol()->GetName()
			);
		}
		else
		{
			fprintf(CActionApp::Act()->LogFile(),
				" Result Value:%d",
				pVr->GetConstVal()
			);
		}
	}
	fprintf(CActionApp::Act()->LogFile(), "\n");
}

char* CAstNode::GenSourceLine(char* s, int l)
{
	char* pLine = new char[1024];

	CopySourceLine(pLine, 1024);
	sprintf_s(s, l, "%5d::%s", GetLine(), pLine);
	delete[] pLine;
	return s;
}

void CAstNode::CopySourceLine(char* s, int l)
{
	char* pSrcLine = m_pssLine;
	int i = 0;

	if (pSrcLine)
	{
		while (pSrcLine[i] != '\n' && i < l - 1)
		{
			s[i] = pSrcLine[i];
			++i;
		}
		s[i] = '\0';
	}
	else
	{
		sprintf_s(s, l, "<No Source Line>");
	}
}
