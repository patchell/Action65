#pragma once

class CChainWhereSymIsUsedItem : public CChainItem
{
	CInstruction* m_pInstruction;	// Instruction where the symbol is used
public:
	CChainWhereSymIsUsedItem();
	virtual ~CChainWhereSymIsUsedItem() {}
	void Create(CInstruction* pI);
	CInstruction* GetInstruction() { return m_pInstruction; }
};

