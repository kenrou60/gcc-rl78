#ifndef RL78_H
#define RL78_H

#define MEM_BC_OK

enum reg_class {
    NO_REGS,
    X_REGS,
    A_REGS,
    C_REGS,
    B_REGS,
    E_REGS,
    D_REGS,
    L_REGS,
    H_REGS,
    AX_REGS,
    BC_REGS,
    DE_REGS,
    HL_REGS,
    SP_REGS,
    PSW_REGS,
    FP_REGS,
    AP_REGS,
    BCAX_REGS,
    HLDE_REGS,
    MDBL_REGS,
    MDHL_REGS,
    QI_REGS,
    HI_REGS,
    GENERAL_REGS,
    IDX_REGS,
    Y_REGS,
    T_REGS,
    SPFPAP_REGS,
    SI_REGS,
    ALL_REGS,
    LIM_REG_CLASSES
};

#define N_REG_CLASSES (int)LIM_REG_CLASSES

#define REG_CLASS_NAMES { \
    "NO_REGS",            \
    "X_REGS",             \
    "A_REGS",             \
    "C_REGS",             \
    "B_REGS",             \
    "E_REGS",             \
    "D_REGS",             \
    "L_REGS",             \
    "H_REGS",             \
    "AX_REGS",            \
    "BC_REGS",            \
    "DE_REGS",            \
    "HL_REGS",            \
    "SP_REGS",            \
    "PSW_REGS",           \
    "FP_REGS",            \
    "AP_REGS",            \
    "BCAX_REGS",          \
    "HLDE_REGS",          \
    "MDBL_REGS",          \
    "MDHL_REGS",          \
    "QI_REGS",            \
    "HI_REGS",            \
    "GENERAL_REGS",       \
    "IDX_REGS",           \
    "Y_REGS",             \
    "T_REGS",             \
    "SPFPAP_REGS",        \
    "SI_REGS",            \
    "ALL_REGS"            \
}

//  76543210
//  ||||||||
//  ||||||||______AX_REGS X_REG
//  |||||||_______A_REGS
//  ||||||________BC_REGS C_REG
//  |||||_________B_REGS
//  ||||__________DE_REGS E_REG
//  |||___________D_REGS
//  ||____________HL_REGS L_REG
//  |_____________H_REGS
//        
//

#if 1
#define REG_CLASS_CONTENTS { \
  /* NO_REGS */        { 0x00000000 }, \
  { 0x00000001 }, /* X_REGS   000000000001 */ \
  { 0x00000002 }, /* A_REGS   000000000010 */ \
  { 0x00000004 }, /* C_REGS   000000000100 */ \
  { 0x00000008 }, /* B_REGS   000000001000 */ \
  { 0x00000010 }, /* E_REGS   000000010000 */ \
  { 0x00000020 }, /* D_REGS   000000100000 */ \
  { 0x00000040 }, /* L_REGS   000001000000 */ \
  { 0x00000080 }, /* H_REGS   000010000000 */ \
  /* AX = A(1), X(0) */{ (1<<1)  | (1<<0) }, \
  /* BC = B(3), C(2) */{ (1<<3)  | (1<<2) }, \
  /* DE = D(5), E(4) */{ (1<<5)  | (1<<4) }, \
  /* HL = H(7), L(6) */{ (1<<7)  | (1<<6) }, \
  /* SP */             { (1<<8) }, \
  /* PSW */            { (1<<10) }, \
  /* FP */             { (1<<12) }, \
  /* AP */             { (1<<14) }, \
  /* BCAX */           { (1<<16) }, \
  /* HLDE */           { (1<<20) }, \
  /* MDBL */           { (1<<24) }, \
  /* MDHL */           { (1<<28) }, \
  /*0x00010000       SP_REGS 0000 0001 0000 0000 */ \
  /*0x00040000      PSW_REGS 0000 0100 0000 0000 */ \
  /*0x00100000       FP_REGS 0001 0000 0000 0000 */ \
  /*0x00400000       AP_REGS 0100 0000 0000 0000 */ \
  { 0x000000FF }, /* QI_REGS R0〜R8 (X,A,C,B,E,D,L,H) */ \
  { 0x00000055 }, /* HI_REGS   */ \
  /* GENERAL_REGS = 全実レジスタ */ \
  { 0x000001FF }, /* R0〜R8 (X,A,C,B,E,D,L,H,SP) */ \
  { 0x00005154 }, /* IDX_REGS  */ \
  { 0x000000FC }, /* Y_REGS    */ \
  { 0x00000054 }, /* T_REGS  */ \
  { 0x00005100 }, /* SPFPAP_REGS  */ \
  { 0x11110000 }, /* SI_REGS  */ \
  /* ALL_REGS */       { 0xffffffFF } \
}

#endif

//#define FIRST_PSEUDO_REGISTER (AP_REG+2) //(MDHL_REG + 4)
#define FIRST_PSEUDO_REGISTER (MDHL_REG + 4)

#define REGISTER_NAMES { "x","a","c","b","e","d","l","h","sp","SP","psw","PSW","fp","FP","ap","AP",\
"bcax","bcax","bcax","bcax",\
"hlde","hlde","hlde","hlde",\
"mdbl","mdbl","mdbl","mdbl",\
"mdhl","mdhl","mdhl","mdhl" \
}

#if 1
#define ADDITIONAL_REGISTER_NAMES \
{ \
  { "ax", 0 }, /* ax が指定されたら内部の 0番(x/axの下位) を指す */ \
  { "bc", 2 }, /* bc が指定されたら内部の 2番(c/bcの下位) を指す */ \
  { "de", 4 }, /* de が指定されたら内部の 4番(e/deの下位) を指す */ \
  { "hl", 6 }  /* hl が指定されたら内部の 6番(l/hlの下位) を指す */ \
}
#endif

#define FIXED_REGISTERS { \
  0,0,0,0,0,0,0,0, \
  1,1,/* sp */     \
  1,1,/* psw */    \
  1,1,/* fp */     \
  1,1,/* ap */     \
  1,1,1,1,1,1,1,1, \
  1,1,1,1,1,1,1,1  \
 }

#define CALL_USED_REGISTERS { \
  1,1,1,1,1,1,1,1, \
  1,1, /* sp */    \
  1,1, /* psw */   \
  1,1,/* fp */     \
  1,1,/* ap */     \
  1,1,1,1,1,1,1,1, \
  1,1,1,1,1,1,1,1  \
}

#define REG_ALLOC_ORDER		         \
  {                                      \
    6, 7, 4, 5, 2, 3, 1, 0,          	 \
    FP_REG,AP_REG,                       \
    SP_REG,PSW_REG,                      \
    BCAX_REG,HLDE_REG,MDBL_REG,MDHL_REG  \
 }

int
rl78_hard_regno_rename_ok (unsigned int old_reg,
			    unsigned int new_reg);

#define HARD_REGNO_RENAME_OK(OLD_REG, NEW_REG)		\
   rl78_hard_regno_rename_ok(OLD_REG, NEW_REG)


enum reg_class rl78_regno_reg_class (int regno);
#define REGNO_REG_CLASS(REGNO) rl78_regno_reg_class (REGNO)
#if 0
#if 1
#define REGNO_REG_CLASS(REGNO) \
  ((REGNO) < FIRST_PSEUDO_REGISTER \
     ? ((REGNO) == RL78_SP_REG ? SP_REGS \
        : (REGNO) == RL78_AX_REG ? HI_REGS \
        : (REGNO) == RL78_BC_REG ? HI_REGS \
        : (REGNO) == RL78_DE_REG ? HI_REGS \
        : (REGNO) == RL78_HL_REG ? HI_REGS \
        : QI_REGS) \
     : BC_REGS)
#else
#define REGNO_REG_CLASS(REGNO)          ((REGNO) < FIRST_PSEUDO_REGISTER \
					 ? GENERAL_REGS : NO_REGS)
#endif
#endif


#define MOVE_MAX 2
#define APPLY_RESULT_SIZE 16

#define ADDR_SPACE_NEAR                 1
#define ADDR_SPACE_FAR                  2

#define LOAD_EXTEND_OP(MODE)		ZERO_EXTEND

/* RL78 はリトルエンディアン */
#define BYTES_BIG_ENDIAN 0
#define WORDS_BIG_ENDIAN 0
#define FLOAT_WORDS_BIG_ENDIAN 0
#define BITS_BIG_ENDIAN 0

/* アラインメントは厳しくない ???????????????*/
#define STRICT_ALIGNMENT 0

/* 16bit CPU */
#define UNITS_PER_WORD 2
#define POINTER_SIZE 16

//#define PUSH_ARG_SIZE 2
//#define PUSH_ROUNDING 2
#define PARM_BOUNDARY 16
//#define PUSH_ARGS_REVERSED 1
#ifndef IN_LIBGCC2
poly_int64 rl78_push_rounding(poly_int64);
#define PUSH_ROUNDING(BYTES) rl78_push_rounding(BYTES)
#endif

#define STACK_BOUNDARY 16


/* ここが重要 */
#define INT_TYPE_SIZE      16
#define SHORT_TYPE_SIZE    16
#define LONG_TYPE_SIZE     32
#define LONG_LONG_TYPE_SIZE 64

#define POINTER_SIZE       16
#define Pmode              HImode


#define MAX_FIXED_MODE_SIZE 16  /* bit単位 */

#ifndef IN_LIBGCC2
int rl78_regmode_natural_size(machine_mode mode);
#define REGMODE_NATURAL_SIZE(MODE) rl78_regmode_natural_size(MODE)   
//(MODE == QImode ? 1 : UNITS_PER_WORD)
#endif

/* サイズ・差分系の型を 16bit に揃える */

#define SIZE_TYPE      "short unsigned int"
#define PTRDIFF_TYPE   "short int"
#define WCHAR_TYPE_SIZE 16

#if 0
//#define BITS_PER_UNIT 8
#undef UNITS_PER_WORD
#define UNITS_PER_WORD 1

#undef BITS_PER_WORD
#define BITS_PER_WORD 8//(BITS_PER_UNIT * UNITS_PER_WORD)  /* 16 */
#define WORD_REGISTER_OPERATIONS 0
#define PROMOTE_MODE(MODE,UNSIGNEDP,TYPE) do { } while (0)
#else
//#define BITS_PER_UNIT 8
#undef UNITS_PER_WORD
#define UNITS_PER_WORD 2

#undef BITS_PER_WORD
#define BITS_PER_WORD 16//(BITS_PER_UNIT * UNITS_PER_WORD)  /* 16 */
//RL78 は HL の L/H を区別する必要があるので、SUBREG collapse を止める
#define WORD_REGISTER_OPERATIONS 1
#define PROMOTE_MODE(MODE,UNSIGNEDP,TYPE) \
  if (GET_MODE_CLASS (MODE) == MODE_INT \
      && GET_MODE_SIZE (MODE) < 2) \
    (MODE) = HImode;
#endif

#define FUNCTION_BOUNDARY 8

#define BIGGEST_ALIGNMENT 16

#define TRAMPOLINE_SIZE 0

#define MAX_REGS_PER_ADDRESS 1

#define SLOW_BYTE_ACCESS 0

#define DEFAULT_SIGNED_CHAR		0

#define STORE_FLAG_VALUE		1
#define LOAD_EXTEND_OP(MODE)		ZERO_EXTEND

#define HAVE_PRE_DECCREMENT		0
#define HAVE_POST_INCREMENT		0


/* 関数ポインタは 16bit */
#define FUNCTION_MODE HImode

#define STACK_POINTER_OFFSET 0

#define INITIAL_FRAME_ADDRESS_RTX                                             \
  (plus_constant (Pmode, arg_pointer_rtx, -STACK_POINTER_OFFSET))

#define STACK_GROWS_DOWNWARD 1
#define FRAME_GROWS_DOWNWARD 1   /* フレームも下に伸びるなら */
#define ARGS_GROW_DOWNWARD 0
#define FIRST_PARM_OFFSET(FNDECL) 	0//2

//#define STACK_CHECK_MAX_FRAME_SIZE 256

//#define OUTGOING_REG_PARM_STACK_SPACE 0
#define ACCUMULATE_OUTGOING_ARGS 1

/* フレームポインタは使わない → とりあえず SP と同じにしておく */
//#define FRAME_POINTER_REGNUM  STACK_POINTER_REGNUM

/* 引数ポインタも使わない → これも SP と同じにしておく */
//#define ARG_POINTER_REGNUM    STACK_POINTER_REGNUM


/* 引数レジスタは存在しない（全部スタック渡し） */
//#define FUNCTION_ARG_REGNO_P(REGNO) 0//(REGNO==RL78_AX_REG)//(REGNO==RL78_HL_REG || REGNO==RL78_DE_REG || REGNO==RL78_BC_REG/*|| REGNO==RL78_AX_REG*/) //0
#if 1
bool rl78_function_arg_regno_p (int regno);
#define FUNCTION_ARG_REGNO_P(REGNO) rl78_function_arg_regno_p (REGNO)
#else
#define FUNCTION_ARG_REGNO_P(REGNO) (/*REGNO==RL78_BC_REG || REGNO==RL78_DE_REG || */REGNO==RL78_HL_REG)//(REGNO==RL78_DE_REG || REGNO==RL78_BC_REG)
#endif

/* スタックポインタのレジスタ番号（あなたの定義に合わせて） */
#define STACK_POINTER_REGNUM SP_REG
#define FRAME_POINTER_CFA_OFFSET(FNDECL) 0
#if 0
#define ELIMINABLE_REGS \
  { { FRAME_POINTER_REGNUM, STACK_POINTER_REGNUM }, \
    { ARG_POINTER_REGNUM,   STACK_POINTER_REGNUM } }
#undef TARGET_FRAME_POINTER_REQUIRED
#define TARGET_FRAME_POINTER_REQUIRED hook_bool_void_true
#else
#define FRAME_POINTER_REGNUM  (FP_REG)//INVALID_REGNUM
#define ARG_POINTER_REGNUM   (AP_REG)//INVALID_REGNUM
//#define ARG_POINTER_REGNUM VIRTUAL_INCOMING_ARGS_REGNUM
//#define FRAME_POINTER_REGNUM VIRTUAL_STACK_VARS_REGNUM
#define HARD_FRAME_POINTER_REGNUM (SP_REG)//INVALID_REGNUM
//#undef VIRTUAL_INCOMING_ARGS_REGNUM
//#define VIRTUAL_INCOMING_ARGS_REGNUM ARG_POINTER_REGNUM
#if 1
#if 1
#define ELIMINABLE_REGS \
  { { ARG_POINTER_REGNUM,   STACK_POINTER_REGNUM },	\
    { ARG_POINTER_REGNUM,   FRAME_POINTER_REGNUM },	\
    { FRAME_POINTER_REGNUM, STACK_POINTER_REGNUM },     \
    { FRAME_POINTER_REGNUM, HARD_FRAME_POINTER_REGNUM }   \
 }
#if 0
#undef ELIMINABLE_REGS
#define ELIMINABLE_REGS \
  { \
    { ARG_POINTER_REGNUM,   STACK_POINTER_REGNUM },       \
    { FRAME_POINTER_REGNUM, STACK_POINTER_REGNUM },       \
    { VIRTUAL_INCOMING_ARGS_REGNUM, STACK_POINTER_REGNUM }, \
    { VIRTUAL_OUTGOING_ARGS_REGNUM, STACK_POINTER_REGNUM }  \
 }
#endif
#else
#define ELIMINABLE_REGS					\
{{ ARG_POINTER_REGNUM,   STACK_POINTER_REGNUM },	\
 { ARG_POINTER_REGNUM,   FRAME_POINTER_REGNUM },	\
 { FRAME_POINTER_REGNUM, STACK_POINTER_REGNUM }}
#endif
#if 0
#undef ELIMINABLE_REGS
#define ELIMINABLE_REGS \
  { { ARG_POINTER_REGNUM,   STACK_POINTER_REGNUM } }
#endif
#else
#define ELIMINABLE_REGS \
  { { ARG_POINTER_REGNUM,   STACK_POINTER_REGNUM }, \
    { ARG_POINTER_REGNUM,   FRAME_POINTER_REGNUM }, \
    { FRAME_POINTER_REGNUM, STACK_POINTER_REGNUM } }
#endif
#endif
#undef TARGET_FRAME_POINTER_REQUIRED
#define TARGET_FRAME_POINTER_REQUIRED hook_bool_void_false
#define DEFAULT_PCC_STRUCT_RETURN	0
#define EXIT_IGNORE_STACK			0
#define INCOMING_FRAME_SP_OFFSET		2
#define HARD_FRAME_POINTER_IS_FRAME_POINTER 0
#define HARD_FRAME_POINTER_IS_ARG_POINTER 0

int rl78_initial_elimination_offset (int from, int to);
#define INITIAL_ELIMINATION_OFFSET(FROM, TO, OFFSET)		\
  ((OFFSET) = rl78_initial_elimination_offset ((FROM), (TO)))

//#define MAX_RECOG_OPERANDS 30

/* ベースレジスタに使えるクラス */
//#define BASE_REG_CLASS  GENERAL_REGS

/* インデックスレジスタは使わない（RL78 は実質なしでOK） */
//#define INDEX_REG_CLASS NO_REGS

//#define FIRST_PARM_OFFSET(FNDECL) 0

/* 引数処理の初期化 */
#if 1
//struct cumulative_args_t { void *magic; void *p; };
typedef struct {
  int nargs;
  int nbytes;
  int total_args;
} CUMULATIVE_ARGS;
#if 1
extern void rl78_init_cumulative_args(CUMULATIVE_ARGS * CUM, tree, rtx, tree, signed int);
#define INIT_CUMULATIVE_ARGS(CUM, FNTYPE, LIBNAME, FNDECL, N_NAMED_ARGS) \
  do { \
    rl78_init_cumulative_args(&CUM, FNTYPE, LIBNAME, FNDECL, N_NAMED_ARGS);\
    /*(CUM).p = XNEW (CUMULATIVE_ARGS);*/ \
    /*((CUMULATIVE_ARGS*)(CUM).p)->nargs  = 0;*/ \
    /*((CUMULATIVE_ARGS*)(CUM).p)->nbytes = 0;*/ \
  } while (0)
#endif
#if 0
static inline CUMULATIVE_ARGS *
get_cumulative_args (cumulative_args_t cum_v)
{
    return (CUMULATIVE_ARGS *) cum_v.p;
}
#endif
#endif
#if 0
/* 引数の累積状態を保持する構造体 */
typedef struct {
  int nbytes;
  int nargs;
} CUMULATIVE_ARGS;
//#define CUMULATIVE_ARGS struct cum_arg
//struct cum_arg {
//  /*poly_uint64*/int nargs;
//};

#define INIT_CUMULATIVE_ARGS(CUM, FNTYPE, LIBNAME, FNDECL, N_NAMED_ARGS) \
    do { \
        /*CUM.p = XNEW (CUMULATIVE_ARGS);*/ \
        /*((CUMULATIVE_ARGS*) CUM.p)->nbytes = 0;*/ \
    } while (0)
#endif

//void rl78_init_expanders ();
//#undef INIT_EXPANDERS
//#define INIT_EXPANDERS rl78_init_expanders

#if 0    
/* libcall などでモードだけ分かっている場合 rl78.cc */
#define LIBCALL_VALUE(MODE) \
  gen_rtx_REG (MODE, RL78_AX_REG)

/* 戻り値を HL で返せる型かどうか（とりあえず QI/HI だけ真にする） rl78.cc*/
#define FUNCTION_VALUE_REGNO_P(REGNO) \
  ((REGNO) == RL78_AX_REG)

// rl78.cc
#define FUNCTION_VALUE(VALTYPE, FUNC) \
  gen_rtx_REG (TYPE_MODE (VALTYPE), RL78_AX_REG)
#endif

#ifndef IN_LIBGCC2
bool rl78_legitimize_reload_address (rtx *p, machine_mode mode, int opnum, int itype);

/* A C compound statement that attempts to replace X, which is an address
   that needs reloading, with a valid memory address for an operand of
   mode MODE.  WIN is a C statement label elsewhere in the code.  */
#define LEGITIMIZE_RELOAD_ADDRESS(X,MODE,OPNUM,TYPE,IND_LEVELS,WIN)     \
  do {                                                                  \
    if (rl78_legitimize_reload_address (&(X), (MODE), (OPNUM), (TYPE)))   \
      goto WIN;                                                         \
  } while (0)
#endif

#define DEBUGGER_REGNO(REGNO) (REGNO)

#define CASE_VECTOR_MODE VOIDmode

#define REGNO_OK_FOR_INDEX_P(REGNO) 0

#define ASM_OUTPUT_ALIGN(STREAM, LOG) \
  if ((LOG) != 0)		      \
    fprintf (STREAM, "\t.align %d\n", (LOG))

/* アセンブラコメント開始/終了（空でOK） */
#define ASM_APP_ON  ""
#define ASM_APP_OFF ""

/* プロファイラ用コード（とりあえず何もしない） */
#define FUNCTION_PROFILER(FILE, LABELNO)  /* nothing */

#define TARGET_G10	(rl78_cpu_type == CPU_G10)
#define TARGET_G13	(rl78_cpu_type == CPU_G13)
#define TARGET_G14	(rl78_cpu_type == CPU_G14)

#define TARGET_CPU_CPP_BUILTINS()               \
  do                                            \
    {                                           \
      builtin_define ("__RL78__");              \
      builtin_define ("__RL78_64BIT_DOUBLES__");\
      builtin_define ("STACK_SIZE=256");	\
      if (TARGET_G10)				\
	builtin_define ("__RL78_G10__"); 	\
      else if (TARGET_G13)			\
	builtin_define ("__RL78_G13__"); 	\
      else if (TARGET_G14)			\
	builtin_define ("__RL78_G14__"); 	\
    }                                           \
  while (0)


//#define PRINT_OPERAND
//#define PRINT_OPERAND_ADDRESS
#define ASM_SPEC "\
%{mg10:--mg10} \
%{mg13:--mg13} \
%{mg14:--mg14} \
%{mcpu=g10:--mg10} \
%{mcpu=g13:--mg13} \
%{mcpu=g14:--mg14} \
"

#define STARTFILE_SPEC "crt0.o%s"
#define LIB_SPEC " \
--start-group						\
-lc							\
-lsim -lc				                \
%{fprofile-arcs|fprofile-generate|coverage:-lgcov} 	\
--end-group"					   	
#define LINK_SPEC "%{!T*:-T rl78.ld%s}"

//"%{!nocompress:--nocompress}"
#define TEXT_SECTION_ASM_OP "\t.text"
#define DATA_SECTION_ASM_OP "\t.data"
#define BSS_SECTION_ASM_OP  "\t.bss"

#define GLOBAL_ASM_OP "\t.global\t"

#undef  USER_LABEL_PREFIX
#define USER_LABEL_PREFIX	"_"

#define BASE_REG_CLASS  IDX_REGS//HI_REGS //GENERAL_REGS
#define INDEX_REG_CLASS NO_REGS

bool rl78_regno_ok_for_base_p (int regno);
#define REGNO_OK_FOR_BASE_P(REGNO) \
        rl78_regno_ok_for_base_p (REGNO)

bool rl78_regno_ok_for_insn_base_p (int regno, rtx_insn* insn);
#define REGNO_OK_FOR_INSN_BASE_P(NUM, INSN) \
rl78_regno_ok_for_insn_base_p (NUM, INSN)

#if 0
reg_class
rl78_mode_code_base_reg_class (machine_mode mode, addr_space_t as,
                              rtx_code outer_code, rtx_code index_code);
#define MODE_CODE_BASE_REG_CLASS(mode, as, outer_code, index_code)   \
  rl78_mode_code_base_reg_class (mode, as, outer_code, index_code)
#else
enum reg_class rl78_insn_base_reg_class (rtx_insn *insn);
#define INSN_BASE_REG_CLASS(INSN) \
rl78_insn_base_reg_class (INSN)
#endif

rtx
rl78_subreg_lowpart (rtx x);
rtx
rl78_subreg_highpart (rtx x);

#ifndef IN_LIBGCC2
extern bool rl78_legitimate_address_p_ (machine_mode, rtx, bool);
#endif

#define GO_IF_LEGITIMATE_ADDRESS(MODE, X, LABEL) \
  if (rl78_legitimate_address_p_ (MODE, X, reload_completed)) \
    goto LABEL;

//#define DWARF_FRAME_RETURN_COLUMN 0
#define INCOMING_RETURN_ADDR_RTX   gen_rtx_MEM (Pmode, gen_rtx_REG (Pmode, STACK_POINTER_REGNUM))

bool rl78_is_DE_mem_ok(rtx op);
void rl78_is_mem_ok(rtx op);
//bool rl78_call_address_operand (rtx x, machine_mode mode);
bool rl78_ax_address_p (rtx op);
bool rl78_bc_address_p (rtx op);
bool rl78_de_address_p (rtx op);
bool rl78_hl_address_p (rtx op);
bool rl78_sp_address_p (rtx op);
bool rl78_fp_address_p (rtx op);
bool rl78_ap_address_p (rtx op);
bool rl78_va_address_p (rtx op);
bool rl78_symbol_addr_p (rtx op);
bool rl78_address_p (rtx op);
bool rl78_all_addr_p (rtx op);
bool rl78_h_register_p (rtx op);
bool rl78_is_ax_reg (rtx x);
bool rl78_QI_REGS_p (rtx op);
bool rl78_Y_REGS_p (rtx op);
bool rl78_T_REGS_p (rtx op);
bool rl78_register_p (rtx op);
bool rl78_reg_mem_conflict_p (rtx op1, rtx op2);
void rl78_expand_movdi_const (rtx dst, rtx src);
rtx gen_Pmode_MEM (rtx op, int offset);
rtx gen_QImode_MEM (rtx op, int offset);
extern rtx rl78_compare_op0;
extern rtx rl78_compare_op1;
#ifndef IN_LIBGCC2
void rl78_flatten_plus_tree (rtx x, rtx *base_out, HOST_WIDE_INT *disp_out);
//HOST_WIDE_INT my_intval (rtx x);
//#undef INTVAL
//#define INTVAL my_intval
#endif
bool rl78_const_double_zero_p (rtx x);
bool is_next_one_label(rtx_insn *insn);
bool rl78_ax_safe_for_split_p (rtx_insn *insn);
bool rl78_bc_safe_for_split_p (rtx_insn *insn);
void rl78_expand_prologue(void);
void rl78_expand_epilogue (void);

#ifdef IN_LIBGCC2
#define FUNCTION_VALUE(mode, func) NULL_RTX
#define LIBCALL_VALUE(mode) NULL_RTX
#define RETURN_IN_MEMORY(TYPE) true
#define TARGET_EH_RETURN false
#define TARGET_HAVE_NONLOCAL_GOTO false
#undef HARD_REGNO_MODE_OK
#define HARD_REGNO_MODE_OK(regno, mode) \
    (mode == HImode || mode == QImode)
#define TARGET_MODE_REP_EXTENDED rl78_mode_rep_extended
#endif

/* NOTE: defined but zero means dwarf2 debugging, but sjlj EH.  */
#define DWARF2_UNWIND_INFO 0

#endif
