#pragma once

class CAstNodeStack : public CStack
{
public:
	CAstNodeStack();
	virtual ~CAstNodeStack();
	void PushNode(CAstNode* pNode);
	CAstNode* PopNode();
	CAstNode* TopNode();
};

