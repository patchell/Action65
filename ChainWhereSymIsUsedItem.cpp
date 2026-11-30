#include "pch.h"

CChainWhereSymIsUsedItem::CChainWhereSymIsUsedItem()
{
	m_pInstruction = nullptr;
}

void CChainWhereSymIsUsedItem::Create(CInstruction* pI)
{
	m_pInstruction = pI;
}
