#include "pch.h"

CVirtualReg::CVirtualReg()
{
	m_MaxRegs = 0;
	m_pLockTabel = 0;
	m_pSection = 0;
	m_BaseAddress = 0;
	m_RegPoolID = ++m_ID;
}

CVirtualReg::~CVirtualReg()
{
	if (m_pLockTabel)
		delete[] m_pLockTabel;
}

bool CVirtualReg::Create(int RHeapSize, CSection* pSection)
{
	int i = 0;

	m_pSection = pSection;
	m_MaxRegs = RHeapSize;
	m_pLockTabel = new LockTableItem[m_MaxRegs];
	for (i = 0; i < m_MaxRegs; ++i)
	{
		m_pLockTabel[i].m_Status = RegStatus::FREE;
		m_pLockTabel[i].m_pVReg = nullptr;
	}
	return true;
}

CValue* CVirtualReg::Lock(RegStatus size, CChain* pTC)
{
	//--------------------------
	// Find a free register
	//--------------------------
	int i;
	int Reg = -1;
	VREG* pVReg = 0;
	CValue* pValue = 0;

	DumpLockTable(CActionApp::Act()->LogFile(), "Before Lock");
	for (i = 0; (i < m_MaxRegs) && (0 > Reg); ++i)
	{
		if (m_pLockTabel[i].m_Status == RegStatus::FREE)
		{
			if (RegStatus::LOCKED_WORD == size)
			{
				if (m_pLockTabel[i + 1].m_Status == RegStatus::FREE)
				{
					Reg = i;
					m_pLockTabel[i].m_Status = RegStatus::LOCKED_WORD;
					m_pLockTabel[i+1].m_Status = RegStatus::LOCKED_WORD;
				}
			}
			else
			{
				// Byte sized register
				Reg = i;
				m_pLockTabel[i].m_Status = RegStatus::LOCKED_BYTE;
			}
		}
	}
	//------------------------------------------
	// Create register
	//------------------------------------------
	if (Reg >= 0 && Reg < m_MaxRegs)
	{
		pVReg = new CVirtualReg::VREG;
		pVReg->Create(size,m_BaseAddress + Reg, Reg);
		pValue = new CValue;
		pValue->Create(pVReg);
		
		pVReg->GetSymbol()->SetSection(m_pSection);
		if (pTC)
			pVReg->GetSymbol()->GetTypeChain()->MoveTypeChain(pTC);
		m_pLockTabel[Reg].m_pVReg = pVReg;
		if (m_pLockTabel[Reg].m_Status == RegStatus::LOCKED_WORD)
			m_pLockTabel[Reg + 1].m_pVReg = pVReg;
	}
	if (!pValue)
	{
		fprintf(CActionApp::Act()->LogFile(), "CVirtualReg::Lock Virtual Register All Gone\n");
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	else
	{
		fprintf(
			CActionApp::Act()->LogFile(),
			"CVirtualReg::Lock Virtual Register ID=%d Name=%s Size=%s\n",
			pVReg->GetTableIndex(),
			pVReg->GetSymbol()->GetName(),
			pVReg->GetStatusName()
		);
	}
	DumpLockTable(CActionApp::Act()->LogFile(), "After Lock");
	return pValue;
}

bool CVirtualReg::UnLock(CValue* pVRegValue)
{
	bool rV = false;
	VREG* pVReg = 0;
	RegStatus Size;
	int TableIndex = 0;

	pVReg = pVRegValue->CVirtualReg();
	fprintf(
		CActionApp::Act()->LogFile(), 
		"CVirtualReg::UnLock Virtual Register ID=%d Name=%s Size=%s\n", 
		pVReg->GetTableIndex(), 
		pVReg->GetSymbol()->GetName(),
		pVReg->GetStatusName()
	);
	DumpLockTable(CActionApp::Act()->LogFile(), "Before UnLock");
	if (pVReg)	//Is this value a vertual register?
	{
		Size = pVReg->GetSize();
		TableIndex = pVReg->GetTableIndex();
		fprintf(
			CActionApp::Act()->LogFile(),
			"Size=%d:%s Table[%d] = %s Table[%d] = %s\n",
			int(Size), RegStatusLUT[int(Size)].m_pName,
			TableIndex, RegStatusLUT[TableIndex].m_pName,
			TableIndex + 1, RegStatusLUT[TableIndex + 1].m_pName
		);
		if (Size == m_pLockTabel[TableIndex].m_Status)
		{
			if (Size == RegStatus::LOCKED_WORD)
			{
				if (TableIndex + 1 < m_MaxRegs)
				{
					if (Size == m_pLockTabel[TableIndex + 1].m_Status)
					{
						m_pLockTabel[TableIndex].m_Status = RegStatus::FREE;
						m_pLockTabel[TableIndex + 1].m_Status = RegStatus::FREE;
						m_pLockTabel[TableIndex].m_pVReg = nullptr;
						m_pLockTabel[TableIndex + 1].m_pVReg = nullptr;
						rV = true;
						delete pVRegValue;
					}
					else
					{
						fprintf(
							CActionApp::Act()->LogFile(), 
							"CVirtualReg::UnLock->Register Lock Type Mismatch ID=%d Name=%s Size=%s\n", 
							pVReg->GetTableIndex(),
							pVReg->GetSymbol()->GetName(),
							pVReg->GetStatusName()
						);
						CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
					}
				}
				else
				{
					fprintf(
						CActionApp::Act()->LogFile(), 
						"Internal Error:Virtual Reg Tabel Index Exceeds Max Entries\n"
					);
					CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
				}
			}
			else if (Size == RegStatus::LOCKED_BYTE)
			{
				if (Size == m_pLockTabel[TableIndex].m_Status)
				{
					m_pLockTabel[TableIndex].m_Status = RegStatus::FREE;
					m_pLockTabel[TableIndex].m_pVReg = nullptr;
					rV = true;
					delete pVRegValue;
				}
				else
				{
					fprintf(
						CActionApp::Act()->LogFile(), 
						"Internal Error:Virtual Register Lock Type Mismatch ID=%d Name=%s Size=%s\n", 
						pVReg->GetTableIndex(),
						pVReg->GetSymbol()->GetName(),
						pVReg->GetStatusName()
					);
					CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
				}
			}
			else
			{
				fprintf(CActionApp::Act()->LogFile(), "Internal Error:Unlock Virtual Register:Well I Never!\n");
				CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
			}
		}
		else
		{
			fprintf(CActionApp::Act()->LogFile(), "Internal Error:Unlock Virtual Register:Not Even Close\n");
			CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
		}
	}
	else
	{
		// Value is not a virtual register
		switch (pVRegValue->GetValueType())
		{
		case CValue::ValueType::AREG:
		case CValue::ValueType::DREG:
		case CValue::ValueType::SREG:
		case CValue::ValueType::XREG:
		case CValue::ValueType::YREG:
		case CValue::ValueType::PREG:
			fprintf(CActionApp::Act()->LogFile(), "Internal Error:Using Hardware Register as Virtual Register\n");
			break;
		case CValue::ValueType::ASTRING:
		case CValue::ValueType::CSTRING:
		case CValue::ValueType::STRING:
			fprintf(CActionApp::Act()->LogFile(), "Inte3rnal Error:Using String as Virtual Register:%s\n", pVRegValue->GetString());
			break;
		case CValue::ValueType::CONSTANT:
			fprintf(CActionApp::Act()->LogFile(), "Inte3rnal Error:Using Constant as Virtual Register:%d\n", pVRegValue->GetConstVal());
			break;
		case CValue::ValueType::NONE:
			fprintf(CActionApp::Act()->LogFile(), "Inte3rnal Error:Using Undefined Value as Virtual Register\n");
			break;
		case CValue::ValueType::SYMBOL:
			fprintf(CActionApp::Act()->LogFile(), "Inte3rnal Error:Using Symbol Value as Virtual Register:%s\n",pVRegValue->GetSymbol()->GetName());
			break;
		default:
			break;
		}
		CActionApp::Act()->Exit(EXITCODE_INTERNAL_ERROR);
	}
	DumpLockTable(CActionApp::Act()->LogFile(), "After UnLock");
	return rV;
}

void CVirtualReg::DumpLockTable(FILE* pOut, const char* pTitle)
{
	int i = 0;

	fprintf(pOut, "----- Virtual Register Lock Table ----%s----\n", pTitle ? pTitle : "");
	for (i = 0; i < m_MaxRegs; ++i)
	{
		fprintf(pOut, 
			"Table[%d] = %s VReg:%s\n", 
			i, 
			RegStatusLUT[m_pLockTabel[i].m_Status].m_pName,
			m_pLockTabel[i].m_pVReg ? m_pLockTabel[i].m_pVReg->GetSymbol()->GetName() : "(NULL)"
		);
	}
}

bool CVirtualReg::VREG::Create(RegStatus Size, int Address, int TableIndex)
{
	CSymbol* pSym = 0;
	CChainTypeSpecItem* pOTC = 0;

	m_nBytes = Size;
	m_TableIndex = TableIndex;
	m_pName = new char[32];
	sprintf_s(m_pName, 16, "VR%d_%d", ++m_ID, TableIndex);
	pSym = new CSymbol;
	pSym->SetName(m_pName);
	pSym->SetAddress(Address);
//	pSym->CreateTypeChain();
	pOTC = new CChainTypeSpecItem;
	pOTC->SetSpec(TypeSpec::VIRTUAL_REG);
	pSym->GetTypeChain()->AddToHead(pOTC);
	if (Size == RegStatus::LOCKED_BYTE)
	{
		pOTC = new CChainTypeSpecItem;
		pOTC->SetSpec(TypeSpec::BYTE);
	}
	else
	{
		pOTC = new CChainTypeSpecItem;
		pOTC->SetSpec(TypeSpec::CARD);
	}
	pSym->GetTypeChain()->AddToHead(pOTC);
	CActionApp::Act()->GetParser()->GetLexer()->GetSymTab()->AddSymbol(pSym, CBin::BinType::SYMBOL, TypeSpec::LOCAL_SCOPE);
	SetSymbol(pSym);
	delete[] m_pName;
	return true;
}

const char* CVirtualReg::VREG::GetStatusName()
{
	return RegStatusLUT[m_nBytes].m_pName;
}
