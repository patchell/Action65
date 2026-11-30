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
	m_pSection = (CSection*)GetParser()->GetSymTab()->FindSymbol("NONE", CBin::BinType::SECTION, CBin::IdentScope::NONE);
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
	m_pSection = (CSection*)GetParser()->GetSymTab()->FindSymbol("NONE", CBin::BinType::SECTION, CBin::IdentScope::NONE);
	m_Line = GetParser()->GetLexer()->GetLineNumber();
	m_Column = GetParser()->GetLexer()->GetColumn();
}

CAstNode::~CAstNode()
{
	if (m_pValue)
		delete m_pValue;
}

bool CAstNode::Create(CAstNode* pChild, CAstNode* pNext, CBin* pSym, CSection* pSec)
{
	bool rV = true;

	CSymbol* pProcSym = 0;

	SetSection(pSec);
	m_Line = GetParser()->GetLexer()->GetLineNumber();
	pProcSym = CActionApp::Act()->GetParser()->GetCurrentProc();
	SetProcSym(pProcSym);
	if (pChild)
	{
		SetChild(pChild);
		pChild->SetParent(this);
		if (pNext)
			pNext->SetParent(this);
		CAstNode* pNode = pChild;
		while (pNode->GetNext())
			pNode = pNode->GetNext();
		pNode->SetNext(pNext);
	}
	if (pSym)
	{
		CreateValue((CSymbol*)pSym);
	}
	return rV;
}

bool CAstNode::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;

	CSymbol* pProcSym = 0;

	SetSection(pSec);
	m_Line = GetParser()->GetLexer()->GetLineNumber();
	pProcSym = CActionApp::Act()->GetParser()->GetCurrentProc();
	SetProcSym(pProcSym);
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
	//	pSym.........Symbol associated with this node
	// Returns:
	//	"this"
	//
	// When done, you should have this:
	// 
	//		+THIS_NODE-pSym
	//		|	+ CHILD
	//		|	+ NEXT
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

void CAstNode::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	if (pOut)
	{
		char* s = new char[1024];
		Print(s, 1024, Indent, NULL, pbNextFlag);
		fprintf(pOut, "%s\n",s);
		delete[] s;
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
	l += sprintf_s(&s[l], size, "%6d %6d %6d  ", Id, Child, Next);
	size = strLen - l;
	l += MakeIndentString(&s[l], size, Indent, pbNextFlag);
	size = strLen - l;
	l += sprintf_s(&s[l], size, "+- \'%s\'", GetNodeName());
	if(GetSection() && GetSection()->GetName())
	{
		size = strLen - l;
		l += sprintf_s(&s[l], size, " (Section: ");
		size = strLen - l;
		l += sprintf_s(&s[l], size, "%s)", GetSection()->GetName());
	}
	size = strLen - l;
	if (GetSection() && GetSection()->GetName())
		l += sprintf_s(&s[l], size, "%s\'", GetSection()->GetName());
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

CValue* CAstNode::Emit(CValue* pVc, CValue* pVn, SAuxEmitInfo* pAuxInfo)
{
	//------------------------------------------------
	// Default Emit just returns NULL
	//------------------------------------------------
	return nullptr;
}

CAstNode* CAstNode::SetChild(CAstNode* pAN)
{
	m_pChild = pAN;
	if(pAN)
		pAN->SetParent(this);
	return this;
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

FILE* CAstNode::LogFile()
{
	return GetParser()->LogFile();
}

CCodeGeneration* CAstNode::GetCodeGen()
{
    return CActionApp::Act()->GetCodeGen();
}

CAstNode::ProcType CAstNode::GetProcType()
{
	ProcType pT = m_ProcType;
	CSymbol* pSym = (CSymbol*)GetProcSym();

	if (pSym)
	{
		switch (pSym->GetIdentType())
		{
		case CBin::IdentType::PROC:
			pT = ProcType::PROC;
			break;
		case CBin::IdentType::FUNC:
			pT = ProcType::FUNC;
			break;
		case CBin::IdentType::IRQPROC:
			pT = ProcType::IRQPROC;
			break;
		default:
			pT = ProcType::NONE;
			break;
		}
	}
	return pT;
}

void CAstNode::SetProcType(ProcType PT)
{
	m_ProcType = PT;
}
