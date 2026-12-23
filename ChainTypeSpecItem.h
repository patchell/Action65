#pragma once

class CChainTypeSpecItem : public CChainItem
{
public:
	struct Types {
		TypeSpec m_SpecType;
		const char* m_pName;
		Types() {
			m_SpecType = TypeSpec::NONE;
			m_pName = 0;
		}
		Types(TypeSpec T, const char* pName) {
			m_SpecType = T;
			m_pName = pName;
		}
		static const char* FindName(TypeSpec T);
	};
private:
	static inline Types TypesLUT[] = {
		{TypeSpec::NONE,"NONE"},
		{TypeSpec::BYTE,"BYTE"},
		{TypeSpec::CHAR,"CHAR"},
		{TypeSpec::INT,"INT"},
		{TypeSpec::CARD,"CARD"},
		{TypeSpec::BOOL,"BOOL"},
		{TypeSpec::TYPEDEF,"TYPE DEF"},
		{TypeSpec::ARRAY,"ARRAY"},
		{TypeSpec::POINTER,"POINTER"},
		{TypeSpec::CONST,"CONST"},
		{TypeSpec::PROC_SCOPE,"PROC SCOPE"},
		{TypeSpec::FUNC_SCOPE,"FUNC SCOPE"},
		{TypeSpec::INTERRUPT_SCOPE,"INTERRUPT SCOPE"},
		{TypeSpec::LOCAL_SCOPE,"LOCAL SCOPE"},
		{TypeSpec::PARAM_SCOPE,"PARAM SCOPE"},
		{TypeSpec::GLOBAL_SCOPE,"GLOBAL SCOPE"},
		{TypeSpec::TYPE_FIELD,"Dereferenced POINTER"},
		{TypeSpec::POINTER_DREF,"FIELD"},
		{TypeSpec::AREG,"AREG"},
		{TypeSpec::XREG,"XREG"},
		{TypeSpec::YREG,"YREG"},
		{TypeSpec::VIRTUAL_REG,"VIRTUAL REGister"},
		{TypeSpec::CONSTANT,"CONSTANT"},
		{TypeSpec::PROCEDURE,"PROCEDURE"},
		{TypeSpec::FUNCTION,"FUNCTION"},
		{TypeSpec::INTERRUPT,"INTERRUPT"},
		{TypeSpec::END,0},
	};
	TypeSpec m_SpecType;
public:
	CChainTypeSpecItem();
	virtual ~CChainTypeSpecItem();
	virtual bool Create();
	virtual bool Compare(const char* pName);
	const char* FindName(TypeSpec T) {
		return Types::FindName(T);
	}
	TypeSpec GetSpec() const { 
		return m_SpecType; 
	}
	void SetSpec(TypeSpec s) { m_SpecType = s; }
	bool IsFundamentalType();
	bool IsScopeType();
	bool Is(TypeSpec SpecType) const;
	virtual int Print(char* pSO, int l, int Indent, const char* s = 0);
	virtual void Emit(CSection* pSec) {}
	virtual void EmitListing(CSection* pSec) {}
	//------------------------------------------
	// Pure Virtual Methods
	//------------------------------------------
	virtual CChainItem* Copy();
	virtual void Copy(CChainItem* pI);
};

