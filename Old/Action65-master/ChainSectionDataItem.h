#pragma once

class CChainSectionDataItem : public CChainItem
{
public:
	CChainSectionDataItem();
	virtual ~CChainSectionDataItem() {}
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChainItem* Copy();
	virtual void Copy(CChainItem* pI);
};

