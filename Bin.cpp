#include "pch.h"

//-----------------------------------------------
// Sub list methods
//-----------------------------------------------

void CBin::AddToTail(CBin* pSym, SubList slList)
{
	if (GetHead(slList))
	{
		GetTail(slList)->SetNext(pSym);
		pSym->SetPrev(GetTail(slList));
		SetTail(pSym, slList);
	}
	else
	{
		SetTail(pSym, slList);
		SetHead(pSym, slList);
	}
}

void CBin::AddToHead(CBin* pSym, SubList slList)
{
	if (pSym)
	{
		if (GetHead(slList))
		{
			GetHead(slList)->SetPrev(pSym);
			pSym->SetNext(GetHead(slList));
			SetHead(pSym, slList);
		}
		else
		{
			SetTail(pSym, slList);
			SetHead(pSym, slList);
		}
	}
}

CBin* CBin::Find(const char* pName, CBin::BinType Type, SubList slList)
{
	CBin* pBin = 0;
	bool loop = true;

	pBin = GetHead(slList);
	while (pBin && loop)
	{
		if (pBin->Compare(pName, Type))
			loop = false;
		else
			pBin = pBin->GetNext();
	}
	return pBin;
}

void CBin::Delete(CBin* pSym, SubList slList)
{
	Unlink(pSym, slList);
	delete pSym;
}

void CBin::Unlink(CBin* pSym, SubList slList)
{
	if (GetHead(slList) == pSym)
	{
		SetHead(pSym->GetNext(), slList);
		if (GetHead(slList))
			GetHead(slList)->SetPrev(0);
	}
	else if (GetTail(slList) == pSym)
	{
		SetTail(pSym->GetPrev(), slList);
		if (GetTail(slList))
			GetTail(slList)->SetNext(0);
	}
	else
	{
		pSym->GetNext()->SetPrev(pSym->GetPrev());
		pSym->GetPrev()->SetNext(pSym->GetNext());
	}
}

const char* CBin::GetIdentTypeString(IdentType IT) const
{
	const char* prStr = 0;

	prStr = CIdentTypeItem::LookupIdentType(IT);
	return prStr;
}

