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
//	CInstruction* pOpCode = 0;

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
			if (i == 0)	//first time through
			{
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				EmitALU(Op, pVn, NULL, NULL, false, AddressMode, pSection, pLabel);
			}
			else
			{
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_ADR;
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				EmitALU(
					Op, 
					pTempValue, 
					NULL, 
					NULL, 
					false, 
					AddressMode, 
					pSection, 
					pLabel
				);
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->Is(TypeSpec::POINTER_DREF))
		{
			if (i == 0)	//first time though
			{
				if (YregValue < 0)
				{
					YregValue = 0;
					pTempConst = new CValue;
					pTempConst->Create(YregValue);

					EmitLoadIndexReg(
						Token::LDY,
						pTempConst,	//constant to load
						nullptr,
						false,
						AdrModeType::IMMEDIATE_ADR,
						pSection,
						pLabel
					);
				}

				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pTempValue->SetConstVal(i);
				EmitALU(
					Token::LDA, 
					pTempValue, 
					NULL, 
					NULL, 
					false, 
					AdrModeType::ABSOLUTE_Y_ADR, 
					pSection, 
					pLabel
				);
			}
			else
			{
				EmitImplied(Token::INY, pSection, pLabel);
			}
			if (pTempValue->IsPageZero())
				EmitALU(Token::LDA, pTempValue, NULL, NULL, false, AdrModeType::ZERO_PAGE_Y_ADR, pSection, pLabel);
			else
			EmitALU(Token::LDA, pTempValue, NULL, NULL, false, AdrModeType::ABSOLUTE_Y_ADR, pSection, pLabel);
		}
		else if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->Is(TypeSpec::POINTER))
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


				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				pTempValue->SetConstVal(i);
				EmitALU(Token::LDA, pTempValue, NULL, NULL, 
					false, AddressMode, pSection, pLabel
				);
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
				EmitALU(Token::LDA, pTempValue, NULL, NULL,
					false, AddressMode, pSection, pLabel
				);
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainNext->GetTail())->Is(TypeSpec::ARRAY))
		{
			if (i == 0)	//first time through
			{
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_X_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_X_ADR;
				EmitALU(Token::LDA, pVn, NULL, NULL,
					false, AddressMode, pSection, pLabel
				);
			}
			else
			{
				//second time through
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_X_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_X_ADR;
				EmitALU(Token::LDA, pVn, NULL, NULL,
					false, AddressMode, pSection, pLabel
				);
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
				pTempValue = new CValue;
				pTempValue->Copy(pVc);
				pTempValue->SetConstVal(i);
				EmitALU(Op, pTempValue, NULL, NULL,
					false, AddressMode, pSection, pLabel
				);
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
				EmitALU(Op, pTempValue, NULL, NULL,
					false, AddressMode, pSection, pLabel
				);
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->Is(TypeSpec::POINTER_DREF))
		{
			if (i == 0)	//first time though
			{
				if (YregValue < 0)
				{
					YregValue = 0;
					pTempConst = new CValue;
					pTempConst->Create(YregValue);
					EmitLoadIndexReg(
						Token::LDY,
						pTempConst,	//constant to load
						nullptr,
						false,
						AdrModeType::IMMEDIATE_ADR,
						pSection,
						pLabel
					);
					pTempConst = 0;
				}
				pTempValue = new CValue;
				pTempValue->Copy(pVn);
				if (pVn->IsPageZero())
					AddressMode = AdrModeType::ZERO_PAGE_X_ADR;
				else
					AddressMode = AdrModeType::ABSOLUTE_X_ADR;
				EmitALU(Token::LDA, pVc, NULL, NULL, false, AddressMode, pSection, pLabel);
			}
			else
			{
				// second and greater times though
			}
		}
		else if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->Is(TypeSpec::POINTER))
		{
			fprintf(CActionApp::Act()->LogFile(), "Pointer Not Implemented\n");
		}
		else if (((CChainTypeSpecItem*)pTypeChainChild->GetTail())->Is(TypeSpec::ARRAY))
		{
			fprintf(CActionApp::Act()->LogFile(), "Array Not Implemented\n");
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
		// to put the result into(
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
					EmitALU(Token::STA, pVr, NULL, NULL, false, AddressMode, pSection, pLabel);
				}
				else
				{
					fprintf(CActionApp::Act()->LogFile(), "Not Implemented\n");
				}
				break;
			case CValue::ValueType::VIRTUAL_REGISTER:
				fprintf(CActionApp::Act()->LogFile(), "Not Implemented\n");
				break;
			case CValue::ValueType::ADDRESS_OF:
				fprintf(CActionApp::Act()->LogFile(), "Not Implemented\n");
				break;
			case CValue::ValueType::AREG:
				fprintf(CActionApp::Act()->LogFile(), "Not Implemented\n");
				break;
			case CValue::ValueType::XREG:
				fprintf(CActionApp::Act()->LogFile(), "Not Implemented\n");
				break;
			case CValue::ValueType::YREG:
				fprintf(CActionApp::Act()->LogFile(), "Not Implemented\n");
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
				pTypeObj->SetSpec(TypeSpec::AREG);
				pReg->GetTypeChain()->AddToHead(pTypeObj);

				pTypeObj = new CChainTypeSpecItem;
				pTypeObj->Create();
				pTypeObj->SetSpec(TypeSpec::BYTE);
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
					pTypeObj->SetSpec(TypeSpec::VIRTUAL_REG);
					pReturnValue->GetSymbol()->GetTypeChain()->AddToTail(pTypeObj);

					pTypeObj = new CChainTypeSpecItem;
					pTypeObj->SetSpec(TypeSpec::INT);
					pReturnValue->GetSymbol()->GetTypeChain()->AddToTail(pTypeObj);
					if(pReturnValue->IsPageZero())
						EmitALU(Token::STA, pReturnValue, NULL, NULL, false, AdrModeType::ZERO_PAGE_ADR, pSection, pLabel);
					else
						EmitALU(Token::STA, pReturnValue, NULL, NULL, false, AdrModeType::ABSOLUTE_ADR, pSection, pLabel);
				}
				else
				{
					pReturnValue->Inc();
					pReturnValue = GetVirtRegPool()->Lock(CVirtualReg::RegStatus::LOCKED_WORD);
					pTypeObj = new CChainTypeSpecItem;
					pTypeObj->SetSpec(TypeSpec::VIRTUAL_REG);
					pReturnValue->GetSymbol()->GetTypeChain()->AddToTail(pTypeObj);

					pTypeObj = new CChainTypeSpecItem;
					pTypeObj->SetSpec(TypeSpec::INT);
					pReturnValue->GetSymbol()->GetTypeChain()->AddToTail(pTypeObj);
					if (pReturnValue->IsPageZero())
						EmitALU(Token::STA, pReturnValue, NULL, NULL, false, AdrModeType::ZERO_PAGE_ADR, pSection, pLabel);
					else
						EmitALU(Token::STA, pReturnValue, NULL, NULL, false, AdrModeType::ABSOLUTE_ADR, pSection, pLabel);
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
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	case CValue::ValueType::VIRTUAL_REGISTER:
		pOpCode = new CInstruction();
		pOpCode->GenInstruction(
			Token::LDA,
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
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	case CValue::ValueType::CONSTANT:
		pOpCode = new CInstruction();
		pOpCode->GenInstruction(
			Token::LDA,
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
			0,
			0
		);
		pSection->AddInstruction(pPushOpCode);
		break;
	case CValue::ValueType::XREG:
		//------------------------------
		// In the 6502 registers, the
		// LSB is in the X reg and the
		// MSB is in the Accumulator
		//------------------------------
		CActionApp::Act()->GetCodeGen()->EmitImplied(Token::TXA, pSection, 0);
		//------------------------------
		// Push the first operand onto the stack
		//------------------------------
		CActionApp::Act()->GetCodeGen()->EmitImplied(Token::PHA, pSection, 0);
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
	case CValue::ValueType::AREG:
		break;
	case CValue::ValueType::XREG:
		break;
	case CValue::ValueType::YREG:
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

//--------------------------------------------------------
//Emit code for loading an Index Register.
//--------------------------------------------------------

bool CCodeGeneration::IsValidLoadIndexRegOpcode(Token Op)
{
	bool bIsValid = false;

	switch (Op)
	{
	case Token::LDX:
	case Token::LDY:
		bIsValid = true;
		break;
	}
	return bIsValid;
}

CValue* CCodeGeneration::EmitLoadIndexReg(Token Op, CValue* pSrc, CValue* pIndex, bool bUpperByte, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;
	if (IsValidLoadIndexRegOpcode(Op))
	{
		pOpCode = new CInstruction;
		switch (AdrMode)
		{
		case AdrModeType::IMMEDIATE_ADR:
			pSrc->SetAdrMode(AdrMode);
			pOpCode = new CInstruction;
			pOpCode->GenInstruction(
				Op,
				pSrc,
				pLabel
			);
			pSection->AddInstruction(pOpCode);
			break;
		case AdrModeType::ABSOLUTE_ADR:
			break;
		case AdrModeType::ABSOLUTE_X_ADR:
			if (Op == Token::LDY)
			{
				pSrc->SetAdrMode(AdrMode);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Op,
					pSrc,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
			}
			else
			{
				fprintf(
					CActionApp::Act()->LogFile(),
					"CCodeGeneration::EmitLoadIndexReg: Invalid Addressing Mode:\'%s\' For LDY\n",
					AdrModeToTextLUT::LookupAddressingMode(AdrMode)
				);
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
			break;
		case AdrModeType::ABSOLUTE_Y_ADR:
			if (Op == Token::LDX)
			{
				pSrc->SetAdrMode(AdrMode);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Op,
					pSrc,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
			}
			else
			{
				fprintf(
					CActionApp::Act()->LogFile(),
					"CCodeGeneration::EmitLoadIndexReg: Invalid Addressing Mode:\'%s\' For LDX\n",
					AdrModeToTextLUT::LookupAddressingMode(AdrMode)
				);
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
			break;
		case AdrModeType::ZERO_PAGE_ADR:
			pSrc->SetAdrMode(AdrMode);
			pOpCode = new CInstruction;
			pOpCode->GenInstruction(
				Op,
				pSrc,
				pLabel
			);
			pSection->AddInstruction(pOpCode);
			break;
		case AdrModeType::ZERO_PAGE_X_ADR:
			if (Op == Token::LDY)
			{
				pSrc->SetAdrMode(AdrMode);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Op,
					pSrc,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
			}
			else
			{
				fprintf(
					CActionApp::Act()->LogFile(),
					"CCodeGeneration::EmitLoadIndexReg: Invalid Addressing Mode:\'%s\' For LDY\n",
					AdrModeToTextLUT::LookupAddressingMode(AdrMode)
				);
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
			break;
		case AdrModeType::ZERO_PAGE_Y_ADR:
			if (Op == Token::LDX)
			{
				pSrc->SetAdrMode(AdrMode);
				pOpCode = new CInstruction;
				pOpCode->GenInstruction(
					Op,
					pSrc,
					pLabel
				);
				pSection->AddInstruction(pOpCode);
			}
			else
			{
				fprintf(
					CActionApp::Act()->LogFile(),
					"CCodeGeneration::EmitLoadIndexReg: Invalid Addressing Mode:\'%s\' For LDX\n",
					AdrModeToTextLUT::LookupAddressingMode(AdrMode)
				);
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
			break;
		default:			// Invalid Addressing Mode
			fprintf(
				CActionApp::Act()->LogFile(), 
				"CCodeGeneration::EmitLoadIndexReg: Invalid Addressing Mode:\'%s\'\n", 
				AdrModeToTextLUT::LookupAddressingMode(AdrMode)
			);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			break;
		}
	}
	else
	{
		fprintf(CActionApp::Act()->LogFile(), "CCodeGeneration::EmitLoadIndexReg: Invalid Load Index Register Opcode:%d\n", Op);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return nullptr;
}


//----------------------------------------------------------
// Implied Operations
//----------------------------------------------------------

int CCodeGeneration::EmitImplied(Token Op, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;
	int Address = 0;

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
	case Token::TYA:
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			0,
			pLabel
		);
		if(pSection)
			Address = pSection->AddInstruction(pOpCode);
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitImplied: No Section Defined for Instruction\n"
			);
//			throw(ThrownException);
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
		}
		break;
	default:
		ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_ILLEGAL_IMPLIED_OP);
		sprintf_s(
			ThrownException.GetErrorString(),
			ThrownException.GetMaxStringLen(),
			"CCodeGeneration::EmitImplied: Illegal Implied Operation:%s\n", 
			CActionApp::Act()->GetParser()->GetLexer()->LookupTokenToString(Op)
		);
	//	throw(ThrownException);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR, ThrownException.GetErrorString());
	}
	return Address;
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


int CCodeGeneration::EmitALU(
	Token Op,			// OpCode ADC,AND, CMP, EOR, LDA, ORA, SBC, STA
	CValue* pOperandValue,		// Operand Value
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
	AdrModeType AddressingMode = AdrModeType::NA;
	int Address = 0;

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
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluImmediate(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::ABSOLUTE_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluAbsolute(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::ZERO_PAGE_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluZeroPage(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::INDIRECT_INDEXED_Y_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluIndirectIndexedY(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::INDEXED_INDIRECT_X_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluIndexedIndirectX(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::ABSOLUTE_X_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluAbsoluteX(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::ABSOLUTE_Y_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluAbsoluteY(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::ZERO_PAGE_X_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluPageZeroX(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	case AdrModeType::ZERO_PAGE_Y_ADR:
		pOperandValue->SetAdrMode(AdrMode);
		Address = AluPageZeroX(Op, pOperandValue, bUpperByte, pSection, pLabel);
		break;
	default:
		break;
	}
	return Address;
}

int CCodeGeneration::AluImmediate(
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
		pVsrc,
		pLabel
	);
	
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluAbsolute(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdest,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluZeroPage(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdest,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluIndexedIndirectX(Token Op, CValue* pVdestPointer, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdestPointer,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluIndirectIndexedY(Token Op, CValue* pVdestPointer, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdestPointer,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluAbsoluteX(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdest,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluAbsoluteY(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdest,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
}

int CCodeGeneration::AluPageZeroX(Token Op, CValue* pVdest, bool bUpperByte, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;

	pOpCode = new CInstruction;
	pOpCode->GenInstruction(
		Op,
		pVdest,
		pLabel
	);
	return pSection->AddInstruction(pOpCode);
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

int CCodeGeneration::EmitBranch(
	Token Op, 
	CValue* pVtarget,	// destination address for the branch
	CSection* pSection, 
	CValue* pLabel
)
{
	CInstruction* pOpCode = 0;
	int Address = 0;

	if (IsValidBranchOp(Op))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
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
		Address = pSection->AddInstruction(pOpCode);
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
	return Address;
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

int CCodeGeneration::EmitShiftOp(Token Op, CValue* pVtarget, CValue* pVindex, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	int Address = 0;

	if (IsValidShiftAddressMode(Op, AdrMode))
	{
		CInstruction* pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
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
		Address = pSection->AddInstruction(pOpCode);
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
	return Address;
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

int CCodeGeneration::EmitIncDecOp(Token Op, CValue* pVtarget, CValue* pVindex, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	int Address = 0;
	CInstruction* pOpCode = 0;

	if (IsValidIncDecAddressMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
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
		Address = pSection->AddInstruction(pOpCode);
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
	return Address;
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

int CCodeGeneration::EmitCompareIndexRegOp(Token Op, CValue* pVtarget, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	CInstruction* pOpCode = 0;
	int Address = 0;

	if (IsValidCompareIndexRegAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			pVtarget,
			pLabel
		);
		if (pSection)
			Address = pSection->AddInstruction(pOpCode);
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
	return Address;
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

int CCodeGeneration::EmitStoreIndexRegOp(
	Token Op, 
	CValue* pVtarget, 
	CValue* pIndex, 
	AdrModeType AdrMode, 
	CSection* pSection, 
	CValue* pLabel
)
{
	int Address = 0;
	CInstruction* pOpCode = 0;

	if(IsValidStoreIndexRegAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			pVtarget,
			pLabel
		);
		if (pSection)
			Address = pSection->AddInstruction(pOpCode);
		else
		{
			ThrownException.SetXCeptType(Exception::ExceptionType::CODEGEN_NO_SECTION);
			sprintf_s(
				ThrownException.GetErrorString(),
				ThrownException.GetMaxStringLen(),
				"CCodeGeneration::EmitStoreIndexRegOp: No Section Defined for Instruction\n"
			);
			throw(ThrownException);
		}
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CCodeGeneration::IsValidStoreIndexRegAdrMode: Invalid STX/STY Operation:%d\n",
			Op
		);
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	return Address;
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

int CCodeGeneration::EmitLoadIndexRegOp(Token Op, CValue* pVtarget, CValue* pIndex, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	int Address = 0;
	CInstruction* pOpCode = 0;

	if (IsValidLoadIndexRegAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			pVtarget,
			pLabel
		);
		if (pSection)
			Address = pSection->AddInstruction(pOpCode);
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
	return Address;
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

int CCodeGeneration::EmitBitOp(Token Op, CValue* pVtarget, AdrModeType AdrMode, CSection* pSection, CValue* pLabel)
{
	int Address = 0;
	CInstruction* pOpCode = 0;

	if (IsValidBITAdrMode(Op, AdrMode))
	{
		pOpCode = new CInstruction;
		pOpCode->GenInstruction(
			Op,
			pVtarget,
			pLabel
		);
		if (pSection)
			Address = pSection->AddInstruction(pOpCode);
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
	return Address;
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
