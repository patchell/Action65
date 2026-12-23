#pragma once

class CChainTypeSpec : public CChain
{
public:
	CChainTypeSpec();
	virtual ~CChainTypeSpec() {}
	bool Create();
	bool Is(TypeSpec Type);
	bool IsFundamentalType();
	bool IsByte() {
		return Is(TypeSpec::BYTE) || 
			Is(TypeSpec::CHAR) ||
			Is(TypeSpec::BOOL
			);
	}
	bool IsWord() {
		return Is(TypeSpec::INT) ||
			Is(TypeSpec::CARD) || 
			Is(TypeSpec::POINTER);
	}
	TypeSpec GetProcType();
	TypeSpec GetScope();
	TypeSpec GetFundSpec();
	int SizeOf();
	bool MoveTypeChain(CChain* pC) {
		bool rV = false;

		if (pC) {
			while (pC->GetHead()) {
				CChainItem* pItem = pC->GetHead();
				pC->Unlink(pItem);
				AddToTail(pItem);
			}
			rV = true;
		}
		return rV;
	}
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChain* Copy();	
	virtual void Copy(CChain* pC);
protected:
	virtual void CopyTypeChain(CChain* pC);

};