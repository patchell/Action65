#include "pch.h"

CChainParameter::CChainParameter() :CChain(CChain::ChainType::CHAINPARAMETERS)
{
}

CChainParameter::~CChainParameter()
{
}

bool CChainParameter::Create()
{
	return CChain::Create();
}

CSymbol* CChainParameter::FindParamSymbol(const char* pName)
{
	CChainParameterItem* pItem = (CChainParameterItem*)GetHead();
	bool bFound = false;
	CSymbol* pSym = 0;
	while (pItem && !bFound)
	{
		if (pItem->Is(pName))
		{
			bFound = true;
			pSym = pItem->GetSymbol();
		}
		pItem = (CChainParameterItem*)pItem->GetNext();
	}
	return pSym;
}


CValue* CChainParameter::FindParamValue(const char* pName)
{
	CChainParameterItem* pItem = (CChainParameterItem*)GetHead();
	bool bFound = false;
	CValue* pValue = nullptr;
	while (pItem && !bFound)
	{
		if (pItem->Is(pName))
		{
			bFound = true;
			pValue = pItem->GetValue();
		}
		pItem = (CChainParameterItem*)pItem->GetNext();
	}
	return pValue;
}

//------------------------------------------
// Pure Virtual Methods
//------------------------------------------

void CChainParameter::Copy(CChain* pC)
{
	CChainItem::ChainItemType ItemType;

	if (pC)
	{
		CChainItem* pItem = pC->GetHead();
		while (pItem)
		{
			CChainItem* pNewItem = 0;
			ItemType = pItem->GetItemType();
			switch (ItemType)
			{
			case CChainItem::ChainItemType::LOCAL_SYMBOL:
				pNewItem = new CChainLocalItem();
				break;
			case CChainItem::ChainItemType::INSTRUCTION:
				pNewItem = new CChainInstructionItem();
				break;
			case CChainItem::ChainItemType::VALUE:
				pNewItem = new CChainValueItem();
				break;
			case CChainItem::ChainItemType::BIN:
				pNewItem = new CChainBinItem();
				break;
			case CChainItem::ChainItemType::PARAMETER:
				pNewItem = new CChainParameterItem();
				break;
			case CChainItem::ChainItemType::TYPESPEC:
				pNewItem = new CChainTypeSpecItem();
				break;
			case CChainItem::ChainItemType::SYMBOL_USED:
				pNewItem = new CChainSymUsedItem();
				break;
			default:
				break;
			}
			if (pNewItem)
			{
				if (pNewItem->Create(0))
				{
					pNewItem->Copy(pItem);
					AddToTail(pNewItem);
				}
				else
				{
					delete pNewItem;
					pNewItem = 0;
				}
			}
			pItem = pItem->GetNext();
		}
	}
}

CChain* CChainParameter::Copy()
{
	return nullptr;
}
