#pragma once

class CValue;

class CVirtualReg
{
	static inline int m_ID = 0;
	int m_RegPoolID;
	int m_MaxRegs;
	CSection* m_pSection;	//memory section where virtual registers reside
	int m_BaseAddress;
public:
	enum RegStatus {
		FREE,				// 0
		LOCKED_BYTE,		// 1
		LOCKED_WORD,		// 2
		END_OF_TABLE		// 3
	};
	struct RegStatusItem {
		RegStatus m_Status;
		const char* m_pName;
		RegStatusItem(RegStatus S, const char* pN) {
			m_Status = S;
			m_pName = pN;
		}
		bool Is(RegStatus S) const { return (m_Status == S); }
	};
private:
	inline static RegStatusItem RegStatusLUT[4] = {
		{ RegStatus::FREE,"FREE" },
		{ RegStatus::LOCKED_BYTE,"LOCKED BYTE" },
		{ RegStatus::LOCKED_WORD,"LOCKED WORD" },
		{ RegStatus::END_OF_TABLE,NULL}
	};
public:
	//--------------------------------------
	// Virtual Register Object Definition
	//--------------------------------------
	class VREG {
		RegStatus m_nBytes;
		int m_TableIndex;
		char* m_pName;
		CSymbol* m_pSym;
	public:
		VREG() {
			m_nBytes = RegStatus::LOCKED_BYTE;
			m_TableIndex = 0;
			m_pName = 0;
			m_pSym = 0;
		}
		virtual ~VREG() {
			if (m_pName)
				delete[] m_pName;
		}
		bool Create(RegStatus Size, int Address, int TabelIndex);
		RegStatus GetSize() const { return m_nBytes; }
		int GetTableIndex() const { return m_TableIndex; }
		CSymbol* GetSymbol() { return m_pSym; }
		void SetSymbol(CSymbol * pSym) { m_pSym = pSym; }
		const char* GetStatusName();
	};
	//------------------------------------------
	// VirtualRegister Pool Methods
	//------------------------------------------
	struct LockTableItem {
		RegStatus m_Status;
		VREG* m_pVReg;
		LockTableItem() : m_Status(RegStatus::FREE), m_pVReg(nullptr) {}
		LockTableItem(RegStatus S, VREG* pV) : m_Status(S), m_pVReg(pV) {}
	};
private:
	LockTableItem* m_pLockTabel;
public:
	CVirtualReg();
	virtual ~CVirtualReg();
	bool Create(int RHeapSize, CSection* pSection);
	CValue* Lock(RegStatus size, CChain* pTC = 0);
	bool UnLock(CValue* pVReg);
	void DumpLockTable(FILE* pOut, const char* pTitle = nullptr);
	LockTableItem* GetLockTable() { return m_pLockTabel; }
};
