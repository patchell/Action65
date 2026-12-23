#include "pch.h"

CAstNodeStack::CAstNodeStack()
{}

CAstNodeStack::~CAstNodeStack()
{}

void CAstNodeStack::PushNode(CAstNode * pNode)
{
	CStackNodeItem* pStackItem = new CStackNodeItem;
	pStackItem->Create(pNode);
	CStack::Push(pStackItem);
}

CAstNode* CAstNodeStack::PopNode()
{
	CAstNode* pNode = 0;
	CStackNodeItem* pStackItem = (CStackNodeItem*)CStack::Pop();
	pNode = pStackItem->GetNode();
	delete pStackItem;
	return pNode;
}

CAstNode* CAstNodeStack::TopNode()
{
	CAstNode* pNode = 0;

	CStackNodeItem* pStackItem = (CStackNodeItem*)CStack::Top();
	pNode = pStackItem->GetNode();
	return pNode;
}
