#pragma once

class CParser;
class CCodeGeneration;

struct SAuxEmitInfo {
	int m_Iteration;
public:
	SAuxEmitInfo() {
		m_Iteration = 0;
	}
};

class CAstNode
{
public:
	enum class NodeType {
		BASE,
		ABSOLUTE_ADR_MODE,
		ADDRESS_MODE,
		AREG,
		ADDEXPR,
		ADDRESS_OF,
		ARRAY,
		ARRAY_INDEX,
		ARRAY_DIM,
		ASM,
		ASM_CONST_ADD,
		ASM_CONST_SUB,
		ASM_CONSTANT,
		ASM_CONSTANT_BASE,
		ASM_CONSTANT_UPR_LOWR,
		ASM_IMMEDIATE,
		ASM_INDIRECT_ADR_MODE,
		ASM_MODULE,
		ASM_OPERAND,
		ASM_PROC,
		ASM_STATEMENT,
		ASSIGN_ADD,
		ASSIGN_AND,
		ASSIGN_DIV,
		ASSIGN_LSH,
		ASSIGN_EQ,
		ASM_LOWER,
		ASM_UPPER,
		ASSIGN_MOD,
		ASSIGN_MULT,
		ASSIGN_OR,
		ASSIGN_RSH,
		ASSIGN_SUB,
		ASSIGN_XOR,
		BEGIN,
		BIT,
		BITS,
		BITWISE_AND,
		BITWISE_OR,
		BODY,
		BOOL,
		BREAK,
		BYTE,
		CARD,
		CARRY_FLAG,
		CHAR,
		CHAR_CONSTANT,
		CODE_BLOCK,
		CONDITIONAL,
		CONST,
		CONSTANT,
		CONSTANT_ADDRESS,
		CONSTANT_LIST,
		CURRENT_LOCATION,
		DAS,
		DCS,
		DEFINE_ACTION_STRING,
		DEFINE_BYTE,
		DEFINE_C_STRING,
		DECLARE_PARAMS,
		DEFINE,
		DEFINE_LONG,
		DEFINE_OBJECT,
		DEFINE_LIST,
		DEFINE_STORAGE,
		DEFINE_WORD,
		DIVIDE,
		DO,
		ELSE,
		ELSEIF,
		END,
		EPROC,
		EQUAL_TO,
		EXIT,
		FFI,
		FI,
		FOR,
		FOR_ITTERATOR,
		FOR_STEP,
		FOR_TO,
		FUNCTION,
		FUNCTION_ADDRESS,
		FUNCTION_CALL,
		FUNCTION_IDENT,
		GREATER_THAN,
		GREATER_THAN_OR_EQUAL,
		INTERRUPT_ADDRESS,
		INTERRUPTIDENT,
		NEG_FLAG,
		OVERFLOW_FLAG,
		IDENT,
		IDENTIFIER,
		IDENT_LIST,
		IDENT_ADDRESS,
		IF,
		IFF,
		INIT_DATA,
		INT,
		INTERRUPT,
		LABEL,
		LESS_THAN,
		LESS_THAN_OR_EQUAL,
		LOCAL_VARIABLES,
		LOCAL_VAR_DECL,
		LOGICAL_AND,
		LOGICAL_OR,
		LOWER_PART,
		LSH,
		MOD,
		MODULE,
		MULTIPLY,
		NOT_EQUAL_TO,
		NUMBER,
		OD,
		OPCODE,
		OPTIONAL_NOT,
		ORG,
		PARAMETER_LIST,
		POINTER,
		POINTER_DEREFERENCE,
		POP,
		POP_DESTINATION,
		POP_DEST_LIST,
		PRIVATE,
		PROC,
		PROC_ADDRESS,
		PROC_CALL,
		PROCESSOR,
		PROCESSOR_STATUS_REGISTER,
		PROC_NAME,
		PROC_PARAMETERS,
		PUSH,
		PUSH_SOURCE,
		PUSH_SOURCE_LIST,
		R6502,
		RECORD_TYPE,
		RETURN,
		ROL,
		ROOT,
		ROR,
		RSH,
		RTI,
		SECTION,
		SECTION_ATTRIBUTES,
		SECTION_ATTRIBUTE_FALSE,
		SECTION_ATTRIBUTE_MODE,
		SECTION_ATTRIBUTE_PAGE_ZERO,
		SECTION_ATRRIBUTE_READ_ONLY,
		SECTION_ATTRIBUTE_READ_WRITE,
		SECTION_ATTRIBUTE_SIZE,
		SECTION_ATTRIBUTE_START,
		SECTION_NAME,
		SET,
		STATEMENTS,
		STATUS_FLAGS,
		STRING,
		SUBTRACT,
		THEN,
		TRUE,
		TYPE,
		TYPEDEF,
		TYPED_DOT_FIELD,
		TYPE_FIELD,
		TYPE_FIELDS,
		TYPE_FIELDS_END,
		TYPE_FIELD_IDENT,
		TYPE_NAME,
		UNARY_NEG,
		UNTIL,
		UPPER_PART,
		VALUE,
		VAR_GLOBAL,
		VAR_LOCAL,
		VAR_PARAMETER,
		VECTOR,
		W65C02,
		W65C816,
		WHILE,
		XOR,
		XREG,
		YREG,
		ZERO_FLAG
	};

	struct NodeTypeNameItem {
		NodeType m_NodeType;
		const char* m_pName;
		NodeTypeNameItem() {
			m_NodeType = NodeType::BASE;
			m_pName = 0;
		}
		NodeTypeNameItem(NodeType NT, const char* pName) {
			m_NodeType = NT;
			m_pName = pName;
		}
		bool Is(NodeType NT) const {
			return (NT == m_NodeType);
		}
	};

	inline static NodeTypeNameItem NodeTypeLUT[] = {
		{ NodeType::BASE,"BASE" },
		{ NodeType::ABSOLUTE_ADR_MODE,"ABSOLUTE_ADR_MODE" },
		{ NodeType::ADDRESS_MODE,"ADDRESS_MODE" },
		{ NodeType::AREG,"AREG" },
		{ NodeType::ADDEXPR,"ADDEXPR" },
		{ NodeType::ADDRESS_OF,"ADDRESS_OF" },
		{ NodeType::ARRAY,"ARRAY" },
		{ NodeType::ARRAY_INDEX,"ARRAY_INDEX" },
		{ NodeType::ARRAY_DIM,"ARRAY_DIM" },
		{ NodeType::ASM,"ASM" },
		{ NodeType::ASM_CONST_ADD,"ASM_CONST_ADD" },
		{ NodeType::ASM_CONST_SUB,"ASM_CONST_SUB" },
		{ NodeType::ASM_CONSTANT,"ASM_CONSTANT" },
		{ NodeType::ASM_CONSTANT_BASE,"ASM_CONSTANT_BASE" },
		{ NodeType::ASM_CONSTANT_UPR_LOWR,"ASM_CONSTANT_UPR_LOWR" },
		{ NodeType::ASM_IMMEDIATE,"ASM_IMMEDIATE" },
		{ NodeType::ASM_INDIRECT_ADR_MODE,"ASM_INDIRECT_ADR_MODE" },
		{ NodeType::ASM_MODULE,"ASM_MODULE" },
		{ NodeType::ASM_OPERAND,"ASM_OPERAND" },
		{ NodeType::ASM_PROC,"ASM_PROC" },
		{ NodeType::ASM_STATEMENT,"ASM_STATEMENT" },
		{ NodeType::INTERRUPTIDENT,"INTERRUPTIDENT" },
		{ NodeType::ASSIGN_ADD,"ASSIGN_ADD" },
		{ NodeType::ASSIGN_AND,"ASSIGN_AND" },
		{ NodeType::ASSIGN_DIV,"ASSIGN_DIV" },
		{ NodeType::ASSIGN_LSH,"ASSIGN_LSH" },
		{ NodeType::ASSIGN_EQ,"ASSIGN_EQ" },
		{ NodeType::ASM_LOWER,"LOWER" },
		{ NodeType::ASM_UPPER,"UPPER" },
		{ NodeType::ASSIGN_MOD,"ASSIGN_MOD" },
		{ NodeType::ASSIGN_MULT,"ASSIGN_MULT" },
		{ NodeType::ASSIGN_OR,"ASSIGN_OR" },
		{ NodeType::ASSIGN_RSH,"ASSIGN_RSH" },
		{ NodeType::ASSIGN_SUB,"ASSIGN_SUB" },
		{ NodeType::ASSIGN_XOR,"ASSIGN_XOR" },
		{ NodeType::BEGIN,"BEGIN" },
		{ NodeType::BIT,"BIT" },
		{ NodeType::BITS,"BITS" },
		{ NodeType::BITWISE_AND,"BITWISE_AND" },
		{ NodeType::BITWISE_OR,"BITWISE_OR" },
		{ NodeType::BODY,"BODY" },
		{ NodeType::BOOL,"BOOL" },
		{ NodeType::BREAK,"BREAK" },
		{ NodeType::BYTE,"BYTE" },
		{ NodeType::CARD,"CARD" },
		{ NodeType::CARRY_FLAG,"CARRY_FLAG" },
		{ NodeType::CHAR,"CHAR" },
		{ NodeType::CHAR_CONSTANT,"CHAR_CONSTANT" },
		{ NodeType::CODE_BLOCK,"CODE_BLOCK" },
		{ NodeType::CONDITIONAL,"CONDITIONAL" },
		{ NodeType::CONST,"CONST" },
		{ NodeType::CONSTANT,"CONSTANT" },
		{ NodeType::CONSTANT_ADDRESS,"CONSTANT_ADDRESS" },
		{ NodeType::CONSTANT_LIST,"CONSTANT_LIST" },
		{ NodeType::CURRENT_LOCATION,"CURRENT_LOCATION" },
		{ NodeType::DAS,"DAS" },
		{ NodeType::DCS,"DCS" },
		{ NodeType::DEFINE_ACTION_STRING,"DEFINE_ACTION_STRING" },
		{ NodeType::DEFINE_BYTE,"DEFINE_BYTE" },
		{ NodeType::DEFINE_C_STRING,"DEFINE_C_STRING" },
		{ NodeType::DECLARE_PARAMS,"DECLARE_PARAMS" },
		{ NodeType::DEFINE,"DEFINE" },
		{ NodeType::DEFINE_LONG,"DEFINE_LONG" },
		{ NodeType::DEFINE_OBJECT,"DEFINE_OBJECT" },
		{ NodeType::DEFINE_LIST,"DEFINE_LIST" },
		{ NodeType::DEFINE_STORAGE,"DEFINE_STORAGE" },
		{ NodeType::DEFINE_WORD,"DEFINE_WORD" },
		{ NodeType::DIVIDE,"DIVIDE" },
		{ NodeType::DO,"DO" },
		{ NodeType::ELSE,"ELSE" },
		{ NodeType::ELSEIF,"ELSEIF" },
		{ NodeType::END,"END" },
		{ NodeType::EPROC,"EPROC" },
		{ NodeType::EQUAL_TO,"EQUAL_TO" },
		{ NodeType::EXIT,"EXIT" },
		{ NodeType::FFI,"FFI" },
		{ NodeType::FI,"FI" },
		{ NodeType::FOR,"FOR" },
		{ NodeType::FOR_ITTERATOR,"FOR_ITTERATOR" },
		{ NodeType::FOR_STEP,"FOR_STEP" },
		{ NodeType::FOR_TO,"FOR_TO" },
		{ NodeType::FUNCTION,"FUNCTION" },
		{ NodeType::FUNCTION_ADDRESS,"FUNCTION_ADDRESS" },
		{ NodeType::FUNCTION_CALL,"FUNCTION CALL" },
		{ NodeType::FUNCTION_IDENT,"FUNCTION IDENT" },
		{ NodeType::GREATER_THAN,"GREATER_THAN" },
		{ NodeType::GREATER_THAN_OR_EQUAL,"GREATER_THAN_OR_EQUAL" },
		{ NodeType::INTERRUPT_ADDRESS,"INTERRUPT_ADDRESS" },
		{ NodeType::NEG_FLAG,"NEG_FLAG" },
		{ NodeType::OVERFLOW_FLAG,"OVERFLOW_FLAG" },
		{ NodeType::IDENT,"IDENT" },
		{ NodeType::IDENTIFIER,"IDENTIFIER" },
		{ NodeType::IDENT_LIST,"IDENT_LIST" },
		{ NodeType::IDENT_ADDRESS,"IDENT_ADDRESS" },
		{ NodeType::IF,"IF" },
		{ NodeType::IFF,"IFF" },
		{ NodeType::INIT_DATA,"INIT_DATA" },
		{ NodeType::INT,"INT" },
		{ NodeType::INTERRUPT,"INTERRUPT" },
		{ NodeType::LABEL,"LABEL" },
		{ NodeType::LESS_THAN,"LESS_THAN" },
		{ NodeType::LESS_THAN_OR_EQUAL,"LESS_THAN_OR_EQUAL" },
		{ NodeType::LOCAL_VARIABLES,"LOCAL_VARIABLES" },
		{ NodeType::LOCAL_VAR_DECL,"LOCAL_VAR_DECL" },
		{ NodeType::LOGICAL_AND,"LOGICAL_AND" },
		{ NodeType::LOGICAL_OR,"LOGICAL_OR" },
		{ NodeType::LOWER_PART,"LOWER_PART" },
		{ NodeType::LSH,"LSH" },
		{ NodeType::MOD,"MOD" },
		{ NodeType::MODULE,"MODULE" },
		{ NodeType::MULTIPLY,"MULTIPLY" },
		{ NodeType::NOT_EQUAL_TO,"NOT_EQUAL_TO" },
		{ NodeType::NUMBER,"NUMBER" },
		{ NodeType::OD,"OD" },
		{ NodeType::OPCODE,"OPCODE" },
		{ NodeType::OPTIONAL_NOT,"OPTIONAL_NOT" },
		{ NodeType::ORG,"ORG" },
		{ NodeType::PARAMETER_LIST,"PARAMETER_LIST" },
		{ NodeType::POINTER,"POINTER" },
		{ NodeType::POINTER_DEREFERENCE,"POINTER_DEREFERENCE" },
		{ NodeType::POP,"POP" },
		{ NodeType::POP_DESTINATION,"POP_DESTINATION" },
		{ NodeType::POP_DEST_LIST,"POP DEST LIST" },
		{ NodeType::PRIVATE,"PRIVATE" }, 
		{ NodeType::PROC, "PROC" },
		{ NodeType::PROC_ADDRESS,"PROC_ADDRESS" },
		{ NodeType::PROC_CALL,"PROC_CALL" },
		{ NodeType::PROCESSOR,"PROCESSOR" },
		{ NodeType::PROCESSOR_STATUS_REGISTER,"PROCESSOR_STATUS_REGISTER" },
		{ NodeType::PROC_NAME,"PROC_NAME" },
		{ NodeType::PROC_PARAMETERS,"PROC_PARAMETERS" },
		{ NodeType::PUSH,"PUSH" },
		{ NodeType::PUSH_SOURCE,"PUSH_SOURCE" },
		{ NodeType::PUSH_SOURCE_LIST,"PUSH_SOURCE_LIST" },
		{ NodeType::R6502,"R6502" },
		{ NodeType::RECORD_TYPE,"RECORD_TYPE" },
		{ NodeType::RETURN,"RETURN" },
		{ NodeType::ROL,"ROL" },
		{ NodeType::ROOT,"ROOT" },
		{ NodeType::ROR,"ROR" },
		{ NodeType::RSH,"RSH" },
		{ NodeType::RTI, "RTI" },
		{ NodeType::SECTION,"SECTION" },
		{ NodeType::SECTION_ATTRIBUTES,"SECTION_ATTRIBUTES" },
		{ NodeType::SECTION_ATTRIBUTE_FALSE,"SECTION_ATTRIBUTE_FALSE" },
		{ NodeType::SECTION_ATTRIBUTE_MODE,"SECTION_ATTRIBUTE_MODE" },
		{ NodeType::SECTION_ATTRIBUTE_PAGE_ZERO,"SECTION_ATTRIBUTE_PAGE_ZERO" },
		{ NodeType::SECTION_ATRRIBUTE_READ_ONLY,"SECTION_ATRRIBUTE_READ_ONLY" },
		{ NodeType::SECTION_ATTRIBUTE_READ_WRITE,"SECTION_ATTRIBUTE_READ_WRITE" },
		{ NodeType::SECTION_ATTRIBUTE_SIZE,"SECTION_ATTRIBUTE_SIZE" },
		{ NodeType::SECTION_ATTRIBUTE_START,"SECTION_ATTRIBUTE_START" },
		{ NodeType::SECTION_NAME,"SECTION_NAME" },
		{ NodeType::SET,"SET" },
		{ NodeType::STATEMENTS,"STATEMENTS" },
		{ NodeType::STATUS_FLAGS,"STATUS_FLAGS" },
		{ NodeType::STRING,"STRING" },
		{ NodeType::SUBTRACT, "SUBTRACT" },
		{ NodeType::THEN,"THEN" },
		{ NodeType::TRUE,"TRUE" },
		{ NodeType::TYPE,"TYPE" },
		{ NodeType::TYPEDEF,"TYPEDEF" },
		{ NodeType::TYPED_DOT_FIELD,"TYPED_DOT_FIELD" },
		{ NodeType::TYPE_FIELD, "TYPE_FIELD" },
		{ NodeType::TYPE_FIELDS,"TYPE_FIELDS" },
		{ NodeType::TYPE_FIELDS_END,"TYPE_FIELDS_END" },
		{ NodeType::TYPE_FIELD_IDENT, "TYPE FIELD IDENT" },
		{ NodeType::TYPE_NAME,"TYPE_NAME" },
		{ NodeType::UNARY_NEG,"UNARY_NEG" },
		{ NodeType::UNTIL,"UNTIL" },
		{ NodeType::UPPER_PART,"UPPER_PART" },
		{ NodeType::VALUE,"VALUE" },
		{ NodeType::VAR_GLOBAL,"VAR_GLOBAL" },
		{ NodeType::VAR_LOCAL,"VAR_LOCAL" },
		{ NodeType::VAR_PARAMETER,"VAR_PARAMETER" },
		{ NodeType::VECTOR,"VECTOR" },
		{ NodeType::W65C02,"W65C02" },
		{ NodeType::W65C816,"W65C816" },
		{ NodeType::WHILE,"WHILE" },
		{ NodeType::XOR,"XOR" },
		{ NodeType::XREG,"XREG" },
		{ NodeType::YREG,"YREG" },
		{ NodeType::ZERO_FLAG, "ZERO_FLAG" },
		{ NodeType::BASE, (const char*)NULL }
	};

	enum class ProcType {
		NONE,
		PROC,
		FUNC,
		IRQPROC
	};
private:
	inline static int m_NodeCount = 0;
	ProcType m_ProcType = ProcType::NONE;
	CSymbol* m_pProcSym = 0;
	int m_NodeID;
	NodeType m_NodeType;
	const char* m_pNodeName;
	//------ Links/ Lists
	CAstNode* m_pStart;
	CAstNode* m_pNext;	//next node in chain
	CAstNode* m_pPrev;
	CAstNode* m_pHead;
	CAstNode* m_pTail;
	CAstNode* m_pChild;	// Child node
	CAstNode* m_pParent;
	//---------- Value ---------------
	CValue* m_pValue;
	CSection* m_pSection = 0;
	int m_Line;
	int m_Column;
public:
	//--------- Emit Values ----------------
	CValue* m_pChildValue;
	CValue* m_pNextValue;
	CValue* m_pResultValue;
	inline static int m_EmitCount = 0;
public:
	CAstNode();
	CAstNode(const char* pName, NodeType NT);
	virtual ~CAstNode();
	virtual bool Create(
		CBin* pSym = nullptr,
		CSection* pSec = nullptr
	);
	virtual CAstNode* MakeNode(
		CAstNode* pChild = 0,
		CAstNode* pNext = 0
	);
	virtual void CreateValue(CSymbol* pSym);
	virtual void CreateValue(const char* s);
	virtual CAstNode* CreateValue(int V);
	virtual CValue* Process(SAuxEmitInfo* pAuxInfo);
	virtual void PrintNode(FILE* pOut, int Indent, bool* pbNextFlag);
	virtual int Print(char* s, int strLen, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual int PrintAll(char* s, int strLen, int Indent, const char* pAuxStr, bool* pbNextFlag);
	virtual bool IsLabel() { bool rV = false; return rV; }
	virtual bool IsBinOpNode();
	virtual CValue* EmitExit(CValue* pVc, CValue* pVn, CValue* pVr, SAuxEmitInfo* pAuxInfo = 0);
	virtual bool EmitEntry(CAstNode* pChildNode, SAuxEmitInfo* pAuxInfo = 0, CValue** ppValue = 0);
	// *******  Getter/Setter Methods **********
	CAstNode* GetHead() { return m_pHead; }
	CAstNode* GetTail() { return m_pTail; }
	CAstNode* GetStart() { return m_pStart; }
	CAstNode* GetNext() { return m_pNext; }
	CAstNode* GetPrev() { return m_pPrev; }
	CAstNode* GetChild() { return m_pChild; } 
	CAstNode* GetParent() { return m_pParent; }
	CSection* GetSection() {
		return m_pSection;
	}
	void SetHead(CAstNode* pAN) { m_pHead = pAN; }
	void SetTail(CAstNode* pAN) { m_pTail = pAN; }
	void SetStart(CAstNode* pAN) { m_pStart = pAN; }
	void SetNext(CAstNode* pAN) { m_pNext = pAN; }
	void SetPrev(CAstNode* pAN) { m_pPrev = pAN; }
	CAstNode* SetChild(CAstNode* pAN);
	void SetSection(CSection* pSec) { m_pSection = pSec; }
	void SetParent(CAstNode* pAN) { m_pParent = pAN; }
	//---------------------------------------------------
	int GetID() const { return m_NodeID; }
	void SetID(int Id) { m_NodeID = Id; }
	NodeType GetNodeType() const { return m_NodeType; }
	virtual const char* GetNodeName() { return 0; }
	bool SetSymbol(CSymbol* pSym) {
		bool rV = true;

		if (m_pValue)
			m_pValue->SetSymbol(pSym);
		else
		{
			CreateValue(pSym);
		}
		return rV;
	}
	CBin* GetSymbol() { 
		CBin* pSym = 0;

		if (m_pValue)
			pSym = m_pValue->GetSymbol();
		return pSym; 
	}
	CAstNode* SetValue(CValue* pV) { 
		m_pValue = pV; 
		return this;
	}
	CValue* GetValue() {
		return m_pValue;
	}
	CAstNode* AddToNext(CAstNode* pNode);
	static CAstNode* AddToChildChain(CAstNode* pHead, CAstNode* pNode);
	static CAstNode* MakeNextList(CAstNode* pList, CAstNode* pListMember);
	static CAstNode* MakeChildList(
		CAstNode* pList, 
		CAstNode* pChild
	);
	static CAstNode* RemoveAndSubstituteChild(
		CAstNode* pParent,
		CAstNode* pOldChild,
		CAstNode* pNewChild
	);
	CAstNode* GetLastNext();
	int MakeIndentString(char* s, int size, int Indent, bool* pbNextFlag);
	int GetLine() const { return m_Line; }
	int GetColumn() const { return m_Column; }
	CParser* GetParser();
	CCodeGeneration* GetCodeGen();
	//------------------------------
	ProcType GetProcType();
	void SetProcType(ProcType PT); 
	CSymbol* GetProcSym() { return m_pProcSym; }
	void SetProcSym(CSymbol* pSym) { m_pProcSym = pSym; }
	//------------------------------
	// Debugging/ Logging
	//------------------------------

	void Log(FILE* pOut, SAuxEmitInfo* pAux);
	void LogEmit(
		FILE* pOut, 
		CValue* pVc, 
		CValue* pVn, 
		CValue* pVr, 
		SAuxEmitInfo* pAuxInfo
	);
};
