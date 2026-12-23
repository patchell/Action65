#include "pch.h"

CChainTypeSpec::CChainTypeSpec() : CChain(CChain::ChainType::CHAINTYPESPEC)
{
}

bool CChainTypeSpec::Create()
{
	return CChain::Create();
}

bool CChainTypeSpec::Is(TypeSpec Type)
{
	bool rV = false;
	CChainItem* pItem = GetHead();

	while (pItem && !rV)
	{
		if (pItem->Is(CChainItem::ChainItemType::TYPESPEC))
		{
			CChainTypeSpecItem* pTO = (CChainTypeSpecItem*)pItem;
			if (pTO->Is(Type))
			{
				rV = true;
			}
		}
		pItem = pItem->GetNext();
	}
	return rV;
}

bool CChainTypeSpec::IsFundamentalType()
{
	bool rV = false;
	CChainItem* pItem = GetHead();

	if (pItem && pItem->Is(CChainItem::ChainItemType::TYPESPEC))
	{
		CChainTypeSpecItem* pTO = (CChainTypeSpecItem*)pItem;
		rV = pTO->IsFundamentalType();
	}
	return rV;
}

TypeSpec CChainTypeSpec::GetProcType()
{
	TypeSpec ProcTypeResult = TypeSpec::NONE;
	bool bLoop = true;
	CChainTypeSpecItem* pItem = (CChainTypeSpecItem*)GetHead();

	while (pItem && bLoop)
	{
		if(pItem->Is(TypeSpec::PROCEDURE))
		{
			ProcTypeResult = TypeSpec::PROCEDURE;
			bLoop = false;
		}
		else if(pItem->Is(TypeSpec::FUNCTION))
		{
			ProcTypeResult = TypeSpec::FUNCTION;
			bLoop = false;
		}
		else if(pItem->Is(TypeSpec::INTERRUPT))
		{
			ProcTypeResult = TypeSpec::INTERRUPT;
			bLoop = false;
		}
		pItem = (CChainTypeSpecItem*)pItem->GetNext();
	}
    return ProcTypeResult;
}

TypeSpec CChainTypeSpec::GetScope()
{
	//------------------------------------------
	// The Scope is the first Item in the chain.
	// Or, at least, it had better be.
	//------------------------------------------
	CChainTypeSpecItem* pItem = (CChainTypeSpecItem*)GetHead();
	TypeSpec rV = TypeSpec::NONE;

	if (pItem)
	{
		if (pItem->IsScopeType())
			rV = pItem->GetSpec();
		else
			fprintf(
				CActionApp::Act()->LogFile(),
				"Error: Type Chain does not start with a Scope Type, It is actuall \'%s\'\n",
				CChainTypeSpecItem::Types::FindName(pItem->GetSpec())
			); 
	}
	return rV;
}

TypeSpec CChainTypeSpec::GetFundSpec()
{
	CChainTypeSpecItem* pItem = (CChainTypeSpecItem*)GetHead();
	TypeSpec rV = TypeSpec::NONE;

	if (pItem)
	{
		if (pItem->IsFundamentalType())
			rV = pItem->GetSpec();
	}
	return rV;
}

int CChainTypeSpec::SizeOf()
{
	int Size = 0;

	CChainTypeSpecItem* pItem = (CChainTypeSpecItem*)GetHead();

	while (pItem)
	{
		switch(pItem->GetSpec())
		{
		case TypeSpec::BYTE:
		case TypeSpec::CHAR:
		case TypeSpec::BOOL:
			if (Size < 1 )
				Size = 1;
			break;
		case TypeSpec::INT:
		case TypeSpec::CARD:
		case TypeSpec::POINTER:
			if (Size < 2)
				Size = 2;
			break;
		case TypeSpec::ARRAY:
			if (Size < 2)
				Size = 2;
			break;
		case TypeSpec::TYPEDEF:
			break;
		case TypeSpec::CONST:
			break;
		}
		pItem = (CChainTypeSpecItem*)pItem->GetNext();
	}
	return Size;
}

CChain* CChainTypeSpec::Copy()
{
	CChainTypeSpec* pNewChain = new CChainTypeSpec();
	Copy(pNewChain);
    return pNewChain;
}

void CChainTypeSpec::Copy(CChain* pC)
{
	CopyTypeChain(pC);
}

void CChainTypeSpec::CopyTypeChain(CChain* pC)
{
	CChainItem* pItemSrc = pC->GetHead();

	while (pItemSrc)
	{
		CChainTypeSpecItem* pNewItem = new CChainTypeSpecItem();
		pNewItem->Create();
		pNewItem->Copy(pItemSrc);
		AddToTail(pNewItem);
		pItemSrc = pItemSrc->GetNext();
	}
}
