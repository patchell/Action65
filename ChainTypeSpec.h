#pragma once

class CChainTypeSpec : public CChain
{
public:
	CChainTypeSpec();
	virtual ~CChainTypeSpec() {}
	bool Create();
	bool Is(CChainTypeSpecItem::Spec Type);
	bool IsFundamentalType();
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
	bool IsByte() {
		return Is(CChainTypeSpecItem::Spec::BYTE) || 
			Is(CChainTypeSpecItem::Spec::CHAR) ||
			Is(CChainTypeSpecItem::Spec::BOOL
			);
	}
	bool IsWord() {
		return Is(CChainTypeSpecItem::Spec::INT) ||
			Is(CChainTypeSpecItem::Spec::CARD) || 
			Is(CChainTypeSpecItem::Spec::POINTER
		);
	}
	CChainTypeSpecItem::Spec GetScope();
	CChainTypeSpecItem::Spec GetFundSpec();
	int SizeOf();
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChain* Copy();	
	virtual void Copy(CChain* pC);
protected:
	virtual void CopyTypeChain(CChain* pC);

};