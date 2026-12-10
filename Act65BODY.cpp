#include "pch.h"

CAct65BODY::CAct65BODY() :CAstNode(m_pNodeTyypeName, NodeType::BODY)
{
}

CAct65BODY::~CAct65BODY()
{
}

bool CAct65BODY::Create(CBin* pSym, CSection* pSec)
{
	bool rV = true;
	rV = CAstNode::Create(pSym, pSec);
	return rV;
}

CValue* CAct65BODY::Process(SAuxEmitInfo* pAuxInfo)
{
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** ENTER CAct65BODY::Process: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	CValue* pResultValue = 0;
	pResultValue = CAstNode::Process(pAuxInfo);
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** EXIT CAct65BODY::Process: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	return pResultValue;
}

int CAct65BODY::Print(char* s, int Strlen, int Indent, const char* pAuxStr, bool* pbNextFlag)
{
	int l = 0;

	l = CAstNode::Print(s, Strlen, Indent, pAuxStr, pbNextFlag);
	return l;
}

void CAct65BODY::PrintNode(FILE* pOut, int Indent, bool* pbNextFlag)
{
	CAstNode::PrintNode(pOut, Indent, pbNextFlag);
}

CValue* CAct65BODY::EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo)
{
	//-------------------------------
	// Emit code for entry into an
	// interrupt routine
	//-------------------------------
	CSymbol* pSym = 0;
	CValue* pLabelVal = 0;
	CInstruction* pInst = 0;
	int Address = 0;

	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** ENTER CAct65BODY::EmitExit: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);

	CAstNode::EmitExit(pVc, pVn, pVr, pAuxInfo);
	Address = GetSection()->GetLocationCounter();
	pLabelVal = new CValue;
	pSym = GetProcSym();
	pLabelVal->Create(pSym);	//this is the label for the instruction location

	pInst = new CInstruction;
	pInst->GenInstruction(
		Token::PHA, 
		AdrModeType::IMPLIED, 
		0, // operand
		pLabelVal
	);
	Address = GetSection()->AddInstruction(pInst);

	pInst = new CInstruction;
	pInst->GenInstruction(
		Token::TXA, 
		AdrModeType::IMPLIED, 
		0,	// Operand
		0	// Label
	);
	Address = GetSection()->AddInstruction(pInst);

	pInst = new CInstruction;
	pInst->GenInstruction(
		Token::PHA, 
		AdrModeType::IMPLIED, 
		0,	// Operand
		0	// Label
	);
	Address = GetSection()->AddInstruction(pInst);

	pInst = new CInstruction;
	pInst->GenInstruction(
		Token::TYA, 
		AdrModeType::IMPLIED, 
		0,	// Operand
		0	// Label
	);
	Address = GetSection()->AddInstruction(pInst);

	pInst = new CInstruction;
	pInst->GenInstruction(
		Token::PHA, 
		AdrModeType::IMPLIED, 
		0,	// Operand
		0	// Label
	);
	GetSection()->AddInstruction(pInst);
	//-------------------------------
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** ENTER CAct65BODY::EmitExit: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	return nullptr;
}

bool CAct65BODY::EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo, CValue**ppValue)
{
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** ENTER CAct65BODY::EmitEntry: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	fprintf(CActionApp::Act()->LogFile(),
		"\n************************** EXIT CAct65BODY::EmitEntry: Line:%d Col:%d ***********************************\n\n",
		GetLine(),
		GetColumn()
	);
	return true;
}
