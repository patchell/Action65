#pragma once


class CAct65Opcode : public CAstNode
{
	struct OperandByteCount {
		AdrModeType m_AdrMode;
		int m_OperandByteCount;
		OperandByteCount() {
			m_AdrMode = AdrModeType::NA;
			m_OperandByteCount = 0;
		}
		OperandByteCount(AdrModeType AMT, int Cnt)
		{
			m_AdrMode = AMT;
			m_OperandByteCount = Cnt;
		}
		static int GetOperandByteCount(AdrModeType AdrMode);
	};
	inline static OperandByteCount OperByteCntLUT[] = {
		{AdrModeType::IMPLIED,0},
		{AdrModeType::INDEXED_INDIRECT_X_ADR,1},
		{AdrModeType::ZERO_PAGE_ADR,1},
		{AdrModeType::IMMEDIATE_ADR,1},
		{AdrModeType::ABSOLUTE_ADR,2},
		{AdrModeType::INDIRECT_INDEXED_Y_ADR,1},
		{AdrModeType::ZERO_PAGE_X_ADR,1},
		{AdrModeType::ABSOLUTE_Y_ADR,2},
		{AdrModeType::ABSOLUTE_X_ADR,2},
		{AdrModeType::ZERO_PAGE_Y_ADR,1},
		{AdrModeType::INDIRECT_ADR,2},
		{AdrModeType::ACCUMULATOR,0},
		{AdrModeType::NA,-1}
	};

	inline static const char* m_pNodeTyypeName = "OPCODE";
	//----------- Source Location ------------------
	int m_LineNumber;
	int m_ColumnNumber;
	//------------------------
	Token m_OpcodeToken;
	KeyWord* m_pKeyWord;		// The Keyword associated with this instruction
	AdrModeType m_AdressMode;
	int m_OpCode;
	int m_ByteCount;
	CInstruction* m_pInstruction;
	//-----------------------
	CValue* m_pLabel;	// Symbol for instruction location
	int m_InstructionAddress;
public:
	CAct65Opcode();
	void Reset();
	virtual ~CAct65Opcode();
	virtual bool Create(
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);

	//-----------------------------
	// Node Processor
	//-----------------------------
	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo = 0, CValue** ppValue = 0);
	virtual int Print(char* s, int l, int Indent, const char* pAuxStr, bool* pbNextFlag);
	int AddressModeString(char* pS, int StrLen, AdrModeType AdrMode);
	virtual const char* GetNodeName() { return m_pNodeTyypeName; }
	virtual void PrepareInstruction(
		AdrModeType AddressMode,	// Operand Addressing Mode, Redundant?
		CValue* pOperandValue_Node,	// The Operand Value Node
		CValue* pLabel = 0			// Label associated with this instruction
	);
	//-----------------------------
	// Setter/Getter Methods
	//-----------------------------
	int GetInstructionAddress() const { return m_InstructionAddress; }
	void SetInstructionAddress(int Adr);
	Token GetOpCodeToken() const { return m_OpcodeToken; }
	void SetOpCodeToken(Token t);
	int GetLineNumber() const  { return m_LineNumber; }
	void SetLineNumber(int n) { m_LineNumber = n; }
	int GetColumnNumber() const { return m_ColumnNumber; }
	void SetColumnNumber(int c) { m_ColumnNumber = c; }
	int GetOpCode() const { return m_OpCode; }
	void SetOpCode(int Op) { m_OpCode = Op; }
	CValue* GetOperand() { 
		return CAstNode::GetValue(); 
	}
	void SetOperand(CValue* pOprnd) { 
		CAstNode::SetValue(pOprnd);
	}
	AdrModeType GetAdrModeType() const { return m_AdressMode; }
	void SetAdrModeType(AdrModeType AMT) { m_AdressMode = AMT; }
	int GetByteCount() const { return m_ByteCount; }
	void SetByteCount(int BC) { m_ByteCount = BC; }
	KeyWord* GetKeyWord() { return m_pKeyWord; }
	CValue *GetLabel() { return m_pLabel; }
	void SetLabel(CValue* pLab) { m_pLabel = pLab; }
	int ToString(char* s, int Size);
};
