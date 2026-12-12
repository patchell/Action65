#include "pch.h"

CCodeGeneration::CCodeGeneration()
{
	m_pPendingLabel = 0;
	m_ProcessorType = Processor::R6502;
}

CCodeGeneration::~CCodeGeneration()
{
}

bool CCodeGeneration::Create(int VirtRegPoolSize, CSection* pVirtRegSection)
{
	bool rV = true;
	rV = m_VirtualRegisterPool.Create(VirtRegPoolSize, pVirtRegSection);
	return rV;
}

//------------------ Emit Operations -----------------

CValue* CCodeGeneration::EmitBinaryOp(
	Token Op,			//Operation to perform (Op Code, ie ADC, SBC, AND, EOR, ORA ...)
	CValue* pVc,		//Second Operand (Child)
	CValue* pVn,		//First Operand (Next)
	CValue* pVr,		// Result
	CSection* pSection,	// Memory section to emit code to
	Token OpAux			// used for things like CLC, SEC, INX, ...etc
)
{
	//------------------------------------------------
	//	EmitBinaryOp
	// Parameters:
	//	Op:		Operation to perform (Op Code, ie ADC,
	//			SBC, AND, EOR, ORA ...)
	// pVc:		Second Operand (Child)
	// pVn:		First Operand (Next)
	// pVr:		Result
	// pSection:	Memory section to emit code to
	// OpAux:	This OpCode must have the IMPLIED
	//			Addressing Mode. Used for things 
	//			like CLC, SEC, INX, ...etc
	//------------------------------------------------
	CChainTypeSpec* pTypeChainChild = 0;
	CChainTypeSpec* pTypeChainNext = 0;
	int MaxNumberOfBytes = 0;
	CReg::RegType ChildDref = CReg::RegType::NONE;
	CReg::RegType NextDref = CReg::RegType::NONE;
	CVirtualReg::VREG* pR1 = 0, * pR2 = 0;
	AdrModeType AddressMode = AdrModeType::NA;
	CValue* pReturnValue = 0;
	CValue* pTempConst = 0;
	CValue* pTempValue = 0;
	CChainTypeSpecItem* pTypeObj = 0;
	int YregValue = -1;
	CValue* pLabel = 0;
	CInstruction* pOpCode = 0;

	if(pVc)
		pTypeChainChild = pVc->GetTypeChain();
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_CHILD_VALUE);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitBinaryOp: No Child Value\n"
		);
		fprintf(CActionApp::Act()->LogFile(), "%s\n", ThrownException.GetErrorString());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
//		throw(ThrownException);
	}
	if (pVn)
		pTypeChainNext = pVn->GetTypeChain();
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_NEXT_VALUE);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitBinaryOp: No Next Value\n"
		);
		fprintf(CActionApp::Act()->LogFile(), "%s\n", ThrownException.GetErrorString());
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
//		throw(ThrownException);
	}
	pLabel = GetPendingLabel();
	if (OpAux > Token::NONE)
	{
		EmitImplied(OpAux, pSection, pLabel);
		// Clear the pending label after it has been used
		SetPendingLabel(0);
		pLabel = 0;
	}
	//-------------------------------
	// Determine the maximum number
	// of bytes to process for the
	// given operation.  This is the
	// maximum of the two operands.
	//-------------------------------
	MaxNumberOfBytes = pVc->SizeOf();
	if (MaxNumberOfBytes < pVn->SizeOf())
		MaxNumberOfBytes = pVn->SizeOf();

	for (int i = 0; i < MaxNumberOfBytes; ++i)
	{
		//------------------------------------------
		// Operand 1
		//------------------------------------------
		if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->IsFundamentalType())
		{
			if (i == 0)	//first time though
			{
				if (pVn->GetSymbol()->GetSection()->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pOpCode = new CInstruction;
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pOpCode->GenInstruction(
					Token::LDA,
					AddressMode,
					pTempValue,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				if (pVn->GetSymbol()->GetSection()->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Token::LDA,
					AddressMode,
					pTempValue,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->Is(CChainTypeSpecItem::Spec::POINTER_DREF))
		{
			if (i == 0)	//first time though
			{
				if (YregValue < 0)
				{
					YregValue = 0;
					pTempConst = new CValue;
					pTempConst->Create(YregValue);
					pOpCode = new CInstruction;
					pOpCode->GenInstruction(
						Token::LDY,
						AdrModeType::IMMEDIATE_ADR,
						pTempConst,
						pLabel
					);
					pSection->AddInstruction(pOpCode);
					pOpCode = 0;
				}
				pOpCode = new CInstruction;
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pTempValue->SetConstVal(i);
				pOpCode->GenInstruction(
					Token::LDA,
					AdrModeType::INDIRECT_INDEXED_Y_ADR,
					pTempValue,
					0
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Token::INY,
					AdrModeType::IMPLIED,
					0,
					pLabel
				);
				pOpCode = 0;
			}
			pOpCode = new CInstruction;
			pOpCode->GenInstruction(
				Token::LDA,
				AdrModeType::INDIRECT_INDEXED_Y_ADR,
				pVn,
				pLabel
			);
			pSection->AddInstruction(pOpCode);
			pOpCode = 0;
		}
		else if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->Is(CChainTypeSpecItem::Spec::POINTER))
		{
			//------------------------------------------------
			// Performing Arithmatic on a POINTER is the same
			// as performing arithmatic on a CARD
			//------------------------------------------------
			fprintf(CActionApp::Act()->LogFile(), "Pointer\n");
			if (i == 0)	//first time though
			{
				if (pVn->GetSymbol()->GetSection()->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pOpCode = new CInstruction;
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pTempValue->SetConstVal(i);
				pOpCode->GenInstruction(
					Token::LDA,
					AddressMode,
					pTempValue,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				// second time through
				if (pVn->GetSymbol()->GetSection()->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pTempValue->SetConstVal(i);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Token::LDA,
					AddressMode,
					pTempValue,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->Is(CChainTypeSpecItem::Spec::ARRAY))
		{
			if (i == 0)	//first time through
			{
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_X_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_X_ADR;
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Token::LDA,
					AddressMode,
					pVn,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				//second time through
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_X_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_X_ADR;
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Token::LDA,
					AddressMode,
					pVn,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
		}
		//------------------------------------------
		// Operand 2
		//------------------------------------------
		if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->IsFundamentalType())
		{
			if (i == 0)
			{
				if (pVc->GetSymbol()->GetSection()->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pOpCode = new CInstruction;
				pTempValue = new CValue;
				pTempValue->Copy(pVc);
				pTempValue->SetConstVal(i);
				pOpCode->GenInstruction(
					Op,
					AddressMode,
					pTempValue,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				if (pVc->GetSymbol()->GetSection()->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pTempValue = new CValue;
				pTempValue->Copy(pVc);
				pTempValue->SetConstVal(i);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Op,
					AddressMode,
					pTempValue,
					pLabel
				);
				pOpCode	= 0;
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->Is(CChainTypeSpecItem::Spec::POINTER_DREF))
		{
			if (i == 0)	//first time though
			{
				if (YregValue < 0)
				{
					YregValue = 0;
					pTempConst = new CValue;
					pTempConst->Create(YregValue);
					pOpCode = new CInstruction;
					pOpCode->GenInstruction(
						Token::LDY,
						AdrModeType::IMMEDIATE_ADR,
						pTempConst,
						pLabel
					);
					pSection->AddInstruction(pOpCode);
					pOpCode = 0;
					pTempConst = 0;
				}
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Op,
					AdrModeType::INDIRECT_INDEXED_Y_ADR,
					pVc,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
				pOpCode = 0;
			}
			else
			{
				// second and greater times though
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->Is(CChainTypeSpecItem::Spec::POINTER))
		{
			fprintf(CActionApp::Act()->LogFile(), "Pointer\n");
		}
		else if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->Is(CChainTypeSpecItem::Spec::ARRAY))
		{
			if (i == 0)
			{
				//---------------  First time Through ----------------------------

			}
			else
			{

			}
		}
		//------------------------------------------
		// Result
		// The result needs to be stored someplace.
		// If this is a BYTE operation, leave the
		// combination in the accumulator
		// otherewise, allocate a virtual register
		// to put the result into
		//------------------------------------------
		if (pVr)		//This is where the result will go
		{
			switch (pVr->GetValueType())
			{
			case CValue::ValueType::SYMBOL:
				if (i == 0)	//first time though?
				{
					if (pVr->IsPageZero())
						AddressMode = AdrModeType::ZERO_PAGE_ADR;
					else
						AddressMode = AdrModeType::ABSOLUTE_ADR;
					pOpCode = new CInstruction;
					pOpCode->GenInstruction(
						Token::STA,
						AddressMode,
						pVr,
						pLabel
					);
					pSection->AddInstruction(pOpCode);
					pOpCode = 0;
				}
				else
				{

				}
				break;
			case CValue::ValueType::VIRTUAL_REGISTER:
				break;
			case CValue::ValueType::ADDRESS_OF:
				break;
			case CValue::ValueType::REG:
				break;
			default:
				ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_UNKNOWN_BYTE_ORDER);
				sprintf_s(
					ThrownException.GetErrorString(),
					ThrownException.GetMaxStringLen(),
					"CCodeGeneration::EmitBinaryOp:Unknown Destination\n"
				);
				throw(ThrownException);
				break;
			}
		}
		else
		{
			//--------------------------------------------
			//The result needs to go someplace else
			// If this is a BYTE operation, then just leave
			// the value in the accumulator
			//---------------------------------------------
			if (MaxNumberOfBytes == 1)
			{
				//----------------------------------------
				// Just Eight bits, leave it in the A reg
				//----------------------------------------
				pReturnValue = new CValue;
				CReg* pReg = new CReg;

				pReg->CreateTypeChain();
				pTypeObj = new CChainTypeSpecItem;
				pTypeObj->Create();
				pTypeObj->SetSpec(CChainTypeSpecItem::Spec::AREG);
				pReg->GetTypeChain()->AddToHead(pTypeObj);

				pTypeObj = new CChainTypeSpecItem;
				pTypeObj->Create();
				pTypeObj->SetSpec(CChainTypeSpecItem::Spec::BYTE);
				pReg->GetTypeChain()->AddToHead(pTypeObj);
				pReg->SetType(CReg::RegType::A);
				pReturnValue->Create(pReg);
			}
			else      // Allocate a virtural Register
			{
				if (i == 0)		// is this the low order byte?
				{
					pReturnValue = GetVirtRegPool()->Lock(CVirtualReg::RegStatus::LOCKED_WORD);
					pTypeObj = new CChainTypeSpecItem;
					pTypeObj->SetSpec(CChainTypeSpecItem::Spec::VIRTUAL_REG);
					pReturnValue->GetSymbol()->GetTypeChain()->AddToTail(pTypeObj);

					pTypeObj = new CChainTypeSpecItem;
					pTypeObj->SetSpec(CChainTypeSpecItem::Spec::INT);
					pReturnValue->GetSymbol()->GetTypeChain()->AddToTail(pTypeObj);

					pOpCode = new CInstruction;
					pOpCode->GenInstruction(
						Token::STA,
						AdrModeType::ZERO_PAGE_ADR,
						pReturnValue,
						pLabel
					);
					pSection->AddInstruction(pOpCode);
					pOpCode = 0;
				}
				else
				{
					pReturnValue->Inc();
					pOpCode = new CInstruction;
					pOpCode->GenInstruction(
						Token::STA,
						AdrModeType::ZERO_PAGE_ADR,
						pReturnValue,
						pLabel
					);
					pSection->AddInstruction(pOpCode);
					pReturnValue->Dec();
					pOpCode = 0;
				}

			}
		}
	}
	return pReturnValue;
}

CValue* CCodeGeneration::EmitShift(Token Op, CValue* pV1, CValue* pV2, CValue* pV3, CSection* pSection, Token OpAux)
{
	return nullptr;
}

CValue* CCodeGeneration::EmitMultiply(
	Token Op, 
	CValue* pVc, 
	CValue* pVn, 
	CValue* pVr, 
	CSection* pSection, 
	Token OpAux)
{
	//------------------------------
	// Generates the code to call
	// an 8x8 multiply routine. 
	// The two operands are pushed
	// onto the stack from pVc and
	// pVn.  The result will be
	// left in a virtual register.
	// The result will be a 16 bit
	// number.  Even if the operands
	// are 16 bits, only the low
	// 8 bits can be used.
	//------------------------------

	CInstruction* pOpCode = 0;
	CInstruction* pPushOpCode = 0;
	int Size;
	AdrModeType AddressingMode = AdrModeType::NA;

	if (pSection == 0)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitMultiply: No Section Defined for Instruction\n"
		);
		throw(ThrownException);
	}
	Size = pVc->SizeOf();
	switch (pVc->GetValueType())
	{
	case CValue::ValueType::SYMBOL:
		if (pVc->IsPageZero())
			AddressingMode = AdrModeType::ZERO_PAGE_ADR;
		else
			AddressingMode = AdrModeType::ABSOLUTE_ADR;
		pOpCode = new CInstruction();
		pOpCode->GenInstruction(
			Token::LDA,
			AddressingMode,
			pVc,
			0
		);
		pSection->AddInstruction(pOpCode);
		//------------------------------
		// Push the first operand onto the stack
		//------------------------------
		pPushOpCode = new CInstruction();
		pPushOpCode->GenInstruction(
			Token::PHA,
			AdrModeType::IMPLIED,
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	case CValue::ValueType::VIRTUAL_REGISTER:
		pOpCode = new CInstruction();
		pOpCode->GenInstruction(
			Token::LDA,
			AdrModeType::ZERO_PAGE_ADR,
			pVc,
			0
		);
		pSection->AddInstruction(pOpCode);
		//------------------------------
		// Push the first operand onto the stack
		//------------------------------
		pPushOpCode = new CInstruction();
		pPushOpCode->GenInstruction(
			Token::PHA,
			AdrModeType::IMPLIED,
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	case CValue::ValueType::CONSTANT:
		pOpCode = new CInstruction();
		pOpCode->GenInstruction(
			Token::LDA,
			AdrModeType::IMMEDIATE_ADR,
			pVc,
			0
		);
		pSection->AddInstruction(pOpCode);
		//------------------------------
		// Push the first operand onto the stack
		//------------------------------
		pPushOpCode = new CInstruction();
		pPushOpCode->GenInstruction(
			Token::PHA,
			AdrModeType::IMPLIED,
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	case CValue::ValueType::REG:
		//------------------------------
		// In the 6502 registers, the
		// LSB is in the X reg and the
		// MSB is in the Accumulator
		//------------------------------
		pOpCode = new CInstruction();
		pOpCode->GenInstruction(
			Token::TXA,
			AdrModeType::IMPLIED,
			0,
			0
		);
		pSection->AddInstruction(pOpCode);
		//------------------------------
		// Push the first operand onto the stack
		//------------------------------
		pPushOpCode = new CInstruction();
		pPushOpCode->GenInstruction(
			Token::PHA,
			AdrModeType::IMPLIED,
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	default:
		break;
	}
	//------------------------------
	// Now do the same thing for the
	// second operand
	//------------------------------
	switch (pVn->GetValueType())
	{
	case CValue::ValueType::SYMBOL:
		break;
	case CValue::ValueType::VIRTUAL_REGISTER:
		break;
	case CValue::ValueType::CONSTANT:
		break;
	case CValue::ValueType::REG:
		break;
	default:
		break;
	}


	return pVr;
}

CValue* CCodeGeneration::EmitLogical(Token Op, CValue* pV1, CValue* pV2, CValue* pV3, CSection* pSection, Token OpAux)
{
	return nullptr;
}

CValue* CCodeGeneration::EmitCompare(Token Op, CValue* pV1, CValue* pV2, CValue* pV3, CSection* pSection, Token OpAux)
{
	return nullptr;
}

void CCodeGeneration::EmitInstruction(
	Token OpToken, 
	AdrModeType AddressMode,
	CValue* pOperandValue,
	CSection* pSection, 
	CValue* pLabel
)
{
	//------------------------------------------
	// Oct 28, 2025  This method does not seem
	// to be used at the moment.
	//------------------------------------------
	KeyWord* pKeyWord = 0;
	int StartAddress = 0;

	CParser::CLexer* pLex = CActionApp::Act()->GetParser()->GetLexer();
	if (pSection == 0)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitInstruction: Line %d: No Section Defined for Instruction\n",
			pLex->GetLineNumber()
		);
		throw(ThrownException);
	}
	if (pLabel)
	{
		pLabel->SetAddress(pSection->GetLocationCounter());
		pLabel->SetResolved(true);
		if (pLabel->GetSymbol())
		{
			pLabel->GetSymbol()->BackFillUnresolved();
		}
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CVALUE_NO_SYMBOL);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitInstruction: Instruction Label has no symbol\n"
			);
			throw(ThrownException);
		}
	}
	else   // :(
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::ILLEGAL_ADDRESSING_MODE);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitInstruction Line %d: Illegal Addressing Mode\n",
			CActionApp::Act()->GetParser()->GetLexer()->GetLineNumber()
		);
		throw(ThrownException);
	}
}

//----------------------------------------------------------
// Implied Operations
//----------------------------------------------------------

CValue* CCodeGeneration::EmitImplied(Token Op, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;
	switch (Op)
	{
	case Token::CLC:
	case Token::CLD:
	case Token::CLI:
	case Token::CLV:
	case Token::DEX:
	case Token::DEY:
	case Token::INX:
	case Token::INY:
	case Token::NOP:
	case Token::PHA:
	case Token::PHP:
	case Token::PLA:
	case Token::PLP:
	case Token::RTI:
	case Token::RTS:
	case Token::SEC:
	case Token::SED:
	case Token::SEI:
	case Token::TAX:
	case Token::TAY:
	case Token::TSX:
	case Token::TXA:
	case Token::TXS:
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrModeType::IMPLIED,
			0,
			pLabel
		);
		if(pSection)
			pSection->AddInstruction(pOpCode);
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitImplied: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_ILLEGAL_IMPLIED_OP);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitImplied: Illegal Implied Operation:%d\n", Op
		);
		throw(ThrownException);
	}
	return nullptr;
}

//----------------------------------------------------------
// ALU Operations
//----------------------------------------------------------

bool CCodeGeneration::IsValidAddressModeForALUOp(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;

	if (IsALUOp(Op))
	{
		switch (AdrMode)
		{
		case AdrModeType::IMMEDIATE_ADR:
			if (Op != Token::STA)
				bIsValid = true;
			break;
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
		case AdrModeType::INDIRECT_INDEXED_Y_ADR:
		case AdrModeType::INDEXED_INDIRECT_X_ADR:
		case AdrModeType::ABSOLUTE_X_ADR:
		case AdrModeType::ABSOLUTE_Y_ADR:
		case AdrModeType::ZERO_PAGE_X_ADR:
		case AdrModeType::ZERO_PAGE_Y_ADR:
			bIsValid = true;
			break;
		default:
			break;
		}
	}
	return bIsValid;
}

bool CCodeGeneration::IsALUOp(Token Op)
{
	bool bIsALUOp = false;

	switch (Op)
	{
	case Token::ADC:
	case Token::AND:
	case Token::CMP:
	case Token::EOR:
	case Token::LDA:
	case Token::ORA:
	case Token::SBC:
	case Token::STA:
		bIsALUOp = true;
		break;
	}
	return bIsALUOp;
}


CValue* CCodeGeneration::EmitALU(
	Token Op,			// OpCode ADC,AND, CMP, EOR, LDA, ORA, SBC, STA
	CValue* pValue,		// Operand Value
	CValue* pIndex,		// Index Value (XREG or YREG)
	CValue* pIndirect,	// Value of the Indirect Pointer (if any)
	bool bUpperByte,		// Upper byte of a word value
	AdrModeType AdrMode,	// Addressing Mode
	CSection* pSection,		// Destination section for the emitted code
	CValue* pLabel			// Label associated with this instruction
)
{
	//------------------------------
	// Generates the code for the
	// "accumulator" opcodes,
	// ADD, AND, CMP, EOPR, LDA,
	// ORA, SBC and STA.
	//------------------------------
	CInstruction* pOpCode = 0;
	CInstruction* pPushOpCode = 0;
	AdrModeType AddressingMode = AdrModeType::NA;

	if (IsValidAddressModeForALUOp(Op, AdrMode) == false)
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_ILLEGAL_ACCUMULATOR_OP);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitALU: Illegal ALU Operation:%d\n", Op
		);
		throw(ThrownException);
	}
	//------------------------------
	if (pSection == 0)
	{
		//------------------------------
		//Can't do anything without a
		// section to put the
		// instruction into.
		//------------------------------
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitMultiply: No Section Defined for Instruction\n"
		);
		throw(ThrownException);
	}
	//------------------------------
	switch (AdrMode)
	{
	case AdrModeType::IMMEDIATE_ADR:
		break;
	case AdrModeType::ABSOLUTE_ADR:
		break;
	case AdrModeType::ZERO_PAGE_ADR:
		break;
	case AdrModeType::INDIRECT_INDEXED_Y_ADR:
		break;
	case AdrModeType::INDEXED_INDIRECT_X_ADR:
		break;
	case AdrModeType::ABSOLUTE_X_ADR:
		break;
	case AdrModeType::ABSOLUTE_Y_ADR:
		break;
	case AdrModeType::ZERO_PAGE_X_ADR:
		break;
	case AdrModeType::ZERO_PAGE_Y_ADR:
		break;
	default:
		break;
	}
	return nullptr;
}

CValue* CCodeGeneration::AluImmediate(
	Token Op, 
	CValue* pVsrc, 
	bool bUpperByte, 
	CSection* pSection, 
	CValue* pLabel
)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		AdrModeType::IMMEDIATE_ADR,
		pVsrc,
		pLabel
	);
	return nullptr;
}

CValue* CCodeGeneration::AluAbsolute(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

CValue* CCodeGeneration::AluZeroPage(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

CValue* CCodeGeneration::AluIndexedIndirectX(Token Op, CValue* pVdestPointer, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

CValue* CCodeGeneration::AluIndirectIndexedY(Token Op, CValue* pVdestPointer, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

CValue* CCodeGeneration::AluAbsoluteX(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

CValue* CCodeGeneration::AluAbsoluteY(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

CValue* CCodeGeneration::AluPageZeroX(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	return nullptr;
}

//--------------------------------------------------------------------------------------
// Branch Instructions
//--------------------------------------------------------------------------------------


bool CCodeGeneration::IsValidBranchOp(Token Op)
{
	bool bIsValid = false;

	switch (Op)
	{
	case Token::BCC:
	case Token::BCS:
	case Token::BEQ:
	case Token::BMI:
	case Token::BNE:
	case Token::BPL:
	case Token::BVC:
	case Token::BVS:
		bIsValid = true;
		break;
	default:
		fprintf(
			CActionApp::Act()->LogFile(), 
			"CCodeGeneration::IsValidBranchOp: Invalid Branch Op:%d\n", 
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	}
	return bIsValid;
}

void CCodeGeneration::EmitBranch(Token Op, CValue* pVtarget, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	if (IsValidBranchOp(Op))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrModeType::RELATIVE,
			pVtarget,
			pLabel
		);
		if (pSection == 0)
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitBranch: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}	
		pSection->AddInstruction(pOpCode);
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_ILLEGAL_BRANCH_OP);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitBranch: Illegal Branch Operation:%d\n", Op
		);
		throw(ThrownException);
	}
}

//----------------------------------------------------------
// Shift Operations LSL, LSR, ROL, ROR
//----------------------------------------------------------

bool CCodeGeneration::IsValidShiftOp(Token Op)
{
	bool bIsValid = false;

	switch (Op)
	{
	case Token::ASL:	// Arithmetic Shift Left
	case Token::LSR:	// Logical Shift Right
	case Token::ROL:	// Rotate Left
	case Token::ROR:	// Rotate Right
		bIsValid = true;
		break;
	default:
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::IsValidShiftOp: Invalid Shift Op:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	}
	return bIsValid;
}

bool CCodeGeneration::IsValidShiftAddressMode(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;

	if (IsValidShiftOp(Op))
	{
		switch (AdrMode)
		{
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ABSOLUTE_X_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
		case AdrModeType::ZERO_PAGE_X_ADR:
		case AdrModeType::ACCUMULATOR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidShiftAddressMode: Invalid Shift Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitShiftOp(Token Op, CValue* pVtarget, CValue* pVindex, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	if (IsValidShiftAddressMode(Op, AdrMode))
	{
		CInstruction* pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrMode,
			pVtarget,
			pLabel
		);
		if (pSection == 0)
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitShiftOp: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
		pSection->AddInstruction(pOpCode);
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_ILLEGAL_SHIFT_OP);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitShiftOp: Illegal Shift Operation:%d\n", Op
		);
		throw(ThrownException);
	}
	return nullptr;
}

//---------------------------------------------------------
// INC, DEC Operations
//---------------------------------------------------------

bool CCodeGeneration::IsValidIncDecOp(Token Op)
{
	bool bIsValid = false;

	switch (Op)
	{
	case Token::INC:
	case Token::DEC:
		bIsValid = true;
		break;
	default:
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::IsValidIncDecOp: Invalid INC/DEC Op:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	}
	return bIsValid;
}

bool CCodeGeneration::IsValidIncDecAddressMode(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;

	if (IsValidIncDecOp(Op))
	{
		switch (AdrMode)
		{
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ABSOLUTE_X_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
		case AdrModeType::ZERO_PAGE_X_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidIncDecAddressMode: Invalid INC/DEC Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitIncDecOp(Token Op, CValue* pVtarget, CValue* pVindex, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	if (IsValidIncDecAddressMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrMode,
			pVtarget,
			pLabel
		);
		if (pSection == 0)
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitIncDecOp: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
		pSection->AddInstruction(pOpCode);
	}
	else
	{
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_ILLEGAL_INCDEC_OP);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitIncDecOp: Illegal INC/DEC Operation:%d\n", Op
		);
		throw(ThrownException);
	}
	return nullptr;
}

//----------------------------------------------------------
// CPX, CPY Operations
//----------------------------------------------------------

bool CCodeGeneration::IsValidCompareIndexRegAdrMode(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;
	switch (Op)
	{
	case Token::CPX:
	case Token::CPY:
		switch (AdrMode)
		{
		case AdrModeType::IMMEDIATE_ADR:
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidCompareIndexRegAdrMode: Invalid CPX/CPY Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
		break;
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitCompareIndexRegOp(Token Op, CValue* pVtarget, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	if (IsValidCompareIndexRegAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrMode,
			pVtarget,
			pLabel
		);
		if (pSection)
			pSection->AddInstruction(pOpCode);
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitCompareIndexRegOp: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::IsValidCompareIndexRegAdrMode: Invalid CPX/CPY Operation:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return nullptr;
}

//----------------------------------------------------------
// STX and STY Operations
//----------------------------------------------------------

bool CCodeGeneration::IsValidStoreIndexRegAdrMode(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;

	switch (Op)
	{
	case Token::STX:
		switch (AdrMode)
		{
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
		case AdrModeType::ZERO_PAGE_Y_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidStoreIndexRegAdrMode: Invalid STX Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
		break;
	case Token::STY:
		switch (AdrMode)
		{
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
			[[fallthrough]];
		case AdrModeType::ZERO_PAGE_X_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidStoreIndexRegAdrMode: Invalid STY Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
		break;
	default:		
		fprintf(
			CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidStoreIndexRegAdrMode: Invalid STX/STY Operation:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		break;
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitStoreIndexRegOp(
	Token Op, 
	CValue* pVtarget, 
	CValue* pIndex, 
	AdrModeType AdrMode, 
	CSection* pSection, 
	CValue* pLabel
)
{
	return nullptr;
}

//----------------------------------------------------------
// LDX and LDY Operations
//----------------------------------------------------------

bool CCodeGeneration::IsValidLoadIndexRegAdrMode(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;

	switch (Op)
	{
	case Token::LDX:
		switch (AdrMode)
		{
		case AdrModeType::IMMEDIATE_ADR:
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
		case AdrModeType::ABSOLUTE_Y_ADR:
		case AdrModeType::ZERO_PAGE_Y_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidLoadIndexRegAdrMode: Invalid LDX Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
		break;
	case Token::LDY:
		switch (AdrMode)
		{
		case AdrModeType::IMMEDIATE_ADR:
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
		case AdrModeType::ABSOLUTE_X_ADR:
		case AdrModeType::ZERO_PAGE_X_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidLoadIndexRegAdrMode: Invalid LDY Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
		break;
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitLoadIndexRegOp(Token Op, CValue* pVtarget, CValue* pIndex, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	if (IsValidLoadIndexRegAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrMode,
			pVtarget,
			pLabel
		);
		if (pSection)
			pSection->AddInstruction(pOpCode);
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitLoadIndexRegOp: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::IsValidLoadIndexRegAdrMode: Invalid LDX/LDY Operation:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return nullptr;
}

//----------------------------------------------------------
// BIT Operations
//----------------------------------------------------------

bool CCodeGeneration::IsValidBITAdrMode(Token Op, AdrModeType AdrMode)
{
	bool bIsValid = false;

	if (Token::BIT == Op)
	{
		switch (AdrMode)
		{
		case AdrModeType::ABSOLUTE_ADR:
		case AdrModeType::ZERO_PAGE_ADR:
			bIsValid = true;
			break;
		default:
			fprintf(
				CActionApp::Act()->LogFile(),
				"CCodeGeneration::IsValidBITAdrMode: Invalid BIT Address Mode:%d\n",
				AdrMode
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::IsValidBITAdrMode: Invalid BIT Operation:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitBitOp(Token Op, CValue* pVtarget, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	if (IsValidBITAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			AdrMode,
			pVtarget,
			pLabel
		);
		if (pSection)
			pSection->AddInstruction(pOpCode);
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitBitOp: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::EmitBitOp: Invalid BIT Operation:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return nullptr;
}

//--------------------------------------------------------------------------------------
bool CCodeGeneration::SetPendingLabel(CValue* pPendingLabel)
{
	bool rV = true;

	if (m_pPendingLabel)
		rV = false;	//there is already a pending label
	else
		m_pPendingLabel = pPendingLabel;
	return rV;
}

CValue* CCodeGeneration::GetPendingLabel()
{
	CValue* pLabel = m_pPendingLabel;
	
	m_pPendingLabel = 0;
	return pLabel;
}

void CCodeGeneration::EmitSource()
{
}

void CCodeGeneration::EmitListing(Token Op, CSection* pSection, int Address, CValue* pLabel)
{
}

CCodeGeneration::CodeTemplate::CodeTemplate()
{
	m_pName = 0;
}

CCodeGeneration::CodeTemplate::~CodeTemplate()
{
}

CCodeGeneration::CodeObject::CodeObject()
{
	m_pName = 0;
}

CCodeGeneration::CodeObject::~CodeObject()
{
}

CCodeGeneration::CodeTable::CodeTable()
{
}

CCodeGeneration::CodeTable::~CodeTable()
{
}
