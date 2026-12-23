#pragma once

class CReg;

class CCodeGeneration
{
public:
	enum class Processor {
		R6502,
		W65C02,
		W65C816
	};
	enum ByteOrder {
		LOWBYTE,
		HIGHBYTE
	};
public:
	class CodeTemplate {
		char* m_pName;
	public:
		CodeTemplate();
		virtual ~CodeTemplate();
	};
	class CodeObject {
		const char* m_pName;
	public:
		CodeObject();
		virtual ~CodeObject();
	};
	class CodeTable {
	public:
		CodeTable();
		virtual ~CodeTable();
	};
	CVirtualReg m_VirtualRegisterPool;
	CValue* m_pPendingLabel;
	Processor m_ProcessorType;
public:
	CCodeGeneration();
	virtual ~CCodeGeneration();
	bool Create(int VirtRegPoolSize, CSection* pVirtRegSection);
	CVirtualReg* GetVirtRegPool() {
		return &m_VirtualRegisterPool;
	}
	//---------------------------
	CValue* EmitBinaryOp(
		Token Op, 
		CValue* pV1, 
		CValue* pV2, 
		CValue* pV3, 
		CSection* pSection,
		Token OpAux = Token::NONE
	);
	CValue* EmitShift(
		Token Op,
		CValue* pV1,
		CValue* pV2,
		CValue* pV3,
		CSection* pSection,
		Token OpAux = Token::NONE
	);
	CValue* EmitMultiply(
		Token Op,
		CValue* pVc,
		CValue* pVn,
		CValue* pVr,
		CSection* pSection,
		Token OpAux = Token::NONE
	);
	CValue* EmitLogical(
		Token Op,
		CValue* pV1,
		CValue* pV2,
		CValue* pV3,
		CSection* pSection,
		Token OpAux = Token::NONE
	);
	CValue* EmitCompare(
		Token Op,
		CValue* pV1,
		CValue* pV2,
		CValue* pV3,
		CSection* pSection,
		Token OpAux = Token::NONE
	);
	//--------------------------------------------------------
	//Emit code for loading an Index Register.
	//--------------------------------------------------------
	bool IsValidLoadIndexRegOpcode(Token Op);
	CValue* EmitLoadIndexReg(
		Token Op,			// LDX or LDY
		CValue* pVdest,		// Destination Value
		CValue* pIndex,		// Index Value (XREG or YREG)
		bool bUpperByte,	// Upper byte of a word value
		AdrModeType AdrMode,// Addressing Mode
		CSection* pSection, // Destination section for the emitted code
		CValue* pLabel = 0  // Label associated with this instruction
	);
	//----------------------------------------------------------
	// Emit the code for an implied operation
	//----------------------------------------------------------
	int EmitImplied(Token Op, CSection* pSection, CValue* pLabel = 0);
	//----------------------------------------------------------
	// Emit the code for an accumulator operation
	//----------------------------------------------------------
	bool IsValidAddressModeForALUOp(Token Op, AdrModeType AdrMode);
	bool IsALUOp(Token Op);
	int EmitALU(
		Token Op,			// OpCode ADC,AND, CMP, EOR, LDA, ORA, SBC, STA
		CValue* pValue,		// Operand Value
		CValue* pIndex,		// Index Value (XREG or YREG)
		CValue* pIndirect,	// Value of the Indirect Pointer (if any)
		bool bUpperByte,		// Upper byte of a word value
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Destination section for the emitted code
		CValue* pLabel			// Label associated with this instruction
	);
private:
	int AluImmediate(Token Op, CValue* pVsrc, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluAbsolute(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluZeroPage(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluIndexedIndirectX(Token Op, CValue* pVdestPointer, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluIndirectIndexedY(Token Op, CValue* pVdestPointer, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluAbsoluteX(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluAbsoluteY(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
	int AluPageZeroX(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel = 0);
public:
	//----------------------------------------------------------
	// Branch Operations
	//----------------------------------------------------------
	bool IsValidBranchOp(Token Op);
	int EmitBranch(
		Token Op,			// Branch OpCode (BEQ, BNE, BPL, BMI, BCS, BCC, BVS, BVC)
		CValue* pVtarget,	// Destination Label Target Value
		CSection* pSection,	// Section to emit the code to
		CValue* pLabel = 0	// Label associated with this instruction
	);
	//----------------------------------------------------------
	// Shift Operations LSL, LSR, ROL, ROR
	//----------------------------------------------------------
	bool IsValidShiftOp(Token Op);
	bool IsValidShiftAddressMode(Token Op, AdrModeType AdrMode);
	int EmitShiftOp(
		Token Op,				// Shift OpCode (LSL, LSR, ROL, ROR)
		CValue* pVtarget,		// Destination Value
		CValue* pVindex,		// Index Value (XREG or YREG)
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Section to emit the code to
		CValue* pLabel = 0		// Label associated with this instruction
	);

	//---------------------------------------------------------
	// INC, DEC Operations
	//---------------------------------------------------------
	bool IsValidIncDecOp(Token Op);
	bool IsValidIncDecAddressMode(Token Op, AdrModeType AdrMode);
	int EmitIncDecOp(
		Token Op,				// INC or DEC OpCode
		CValue* pVtarget,		// Destination Value
		CValue* pVindex,		// Index Value (XREG or YREG)
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Section to emit the code to
		CValue* pLabel = 0		// Label associated with this instruction
	);

	//----------------------------------------------------------
	// CPX, CPY Operations
	//----------------------------------------------------------
	bool IsValidCompareIndexRegAdrMode(Token Op, AdrModeType AdrMode);
	int EmitCompareIndexRegOp(
		Token Op,				// CPX or CPY OpCode
		CValue* pVtarget,		// Destination Value
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Section to emit the code to
		CValue* pLabel = 0		// Label associated with this instruction
	);

	//----------------------------------------------------------
	// STX and STY Operations
	//----------------------------------------------------------

	bool IsValidStoreIndexRegAdrMode(Token Op, AdrModeType AdrMode);
	int EmitStoreIndexRegOp(
		Token Op,				// STX or STY OpCode
		CValue* pVtarget,		// Destination Value
		CValue* pIndex,			// Index Value (XREG or YREG)	
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Section to emit the code to
		CValue* pLabel = 0		// Label associated with this instruction
	);

	//----------------------------------------------------------
	// LDX and LDY Operations
	//----------------------------------------------------------

	bool IsValidLoadIndexRegAdrMode(Token Op, AdrModeType AdrMode);
	int EmitLoadIndexRegOp(
		Token Op,				// LDX or LDY OpCode
		CValue* pVtarget,		// Destination Value
		CValue* pIndex,			// Index Value (XREG or YREG)	
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Section to emit the code to
		CValue* pLabel = 0		// Label associated with this instruction
	);
	//----------------------------------------------------------
	// BIT Operations
	//----------------------------------------------------------
	bool IsValidBITAdrMode(Token Op, AdrModeType AdrMode);
	int EmitBitOp(
		Token Op,				// BIT OpCode
		CValue* pVtarget,		// Destination Value
		AdrModeType AdrMode,	// Addressing Mode
		CSection* pSection,		// Section to emit the code to
		CValue* pLabel = 0		// Label associated with this instruction
	);
	//----------------------------------------------------------
	bool SetPendingLabel(CValue* pPendingLabel);
	CValue* GetPendingLabel();
	void EmitSource();
	void EmitListing(Token Op, CSection* pSection, int Address, CValue* pLabel = 0);
	//------------------
	Processor GetProcessorType() const { return m_ProcessorType; }
	void SetProcessorType(Processor P) { m_ProcessorType = P; }
};

