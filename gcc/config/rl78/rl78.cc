#define IN_TARGET_CODE 1

#include "config.h"
#include "system.h"
#include "coretypes.h"
#include "backend.h"
#include "target.h"
#include "rtl.h"
#include "tree.h"
#include "df.h"
#include "memmodel.h"
#include "tm_p.h"
#include "stringpool.h"
#include "attribs.h"
#include "optabs.h"
#include "regs.h"
#include "emit-rtl.h"
#include "recog.h"
#include "diagnostic-core.h"
#include "alias.h"
#include "stor-layout.h"
#include "varasm.h"
#include "calls.h"
#include "conditions.h"
#include "output.h"
#include "insn-attr.h"
#include "flags.h"
#include "explow.h"
#include "expr.h"
#include "tm-constrs.h"
#include "builtins.h"

/* This file should be included last.  */
#include "target-def.h"

//#define FUNC_DUMP
//#define PRINT_OPERAND_DEBUG
//#define LEGITIMATE_ADDR_DEBUG
//#define LEGITIMIZE_ADDR_DEBUG

//int rl78_has_mul;

static int total_args;
static int stack_uses;

static HOST_WIDE_INT saved_regs_size;
static HOST_WIDE_INT locals_size;
static HOST_WIDE_INT outgoing_size;
static HOST_WIDE_INT spill_size;
static HOST_WIDE_INT total_frame_size;
static HOST_WIDE_INT min_offset = 0;
static bool hl_push=false;

static bool stack_over = true;

rtx rl78_compare_op0;
rtx rl78_compare_op1;

rtx
rl78_subreg_lowpart (rtx hi)
{
    return gen_rtx_SUBREG (QImode, hi, 0);
}

rtx
rl78_subreg_highpart (rtx hi)
{
    return gen_rtx_SUBREG (QImode, hi, 1);
}

rtx
gen_Pmode_MEM (rtx op, int offset)
{
rtx reg;
rtx off;
rtx ret;
//debug_rtx(op);
  if (REG_P (op)) gcc_unreachable();
  if (SYMBOL_REF_P (op))
  {
  rtx new_plus = plus_constant (Pmode, op, offset);
  //debug_rtx(new_plus);
  rtx new_mem = gen_rtx_MEM(Pmode, new_plus);
  //debug_rtx(new_mem);
    return new_mem;
  //rtx new_const = gen_rtx_CONST(HImode, new_plus);
  //debug_rtx(new_const);
  //gcc_unreachable();
  }
  else
  if (!MEM_P (op)) gcc_unreachable();
rtx x0 = XEXP (op, 0);
//debug_rtx(x0);
  if (GET_CODE (x0) == CONST)
  {
  rtx x1 = XEXP (x0, 0);
  //debug_rtx(x1);
     reg = XEXP (x1, 0);
     off = XEXP (x1, 1);
     if (!CONST_INT_P (off)) gcc_unreachable();
     offset += INTVAL (off);
  }
  else
  if (GET_CODE (x0) == PLUS)
  {
     reg = XEXP (x0, 0);
     off = XEXP (x0, 1);
     if (!CONST_INT_P (off)) gcc_unreachable();
     offset += INTVAL (off);
     rtx new_plus = plus_constant (Pmode, reg, offset);
#if 1
     rtx new_mem = gen_rtx_MEM(Pmode, new_plus);
#else
     rtx new_const = gen_rtx_CONST(HImode, new_plus);
     rtx new_mem = gen_rtx_MEM(Pmode, new_const);
#endif
     return new_mem;
  }
  else
  if (REG_P (x0))
  {
    reg = x0;
    offset += 0;
  }
  else
  if (SYMBOL_REF_P (x0))
  {
    reg = x0;
    offset += 0;
  }
  else
  if (CONST_INT_P (x0))
  {
    reg = x0;
    offset += 0;
  }
  else
    gcc_unreachable();
  ret = plus_constant (Pmode, reg, offset);
//debug_rtx(ret);
  ret = gen_rtx_MEM (Pmode, ret);
//debug_rtx(ret);
  return ret;
}

rtx
gen_QImode_MEM (rtx op, int offset)
{
rtx reg;
rtx off;
rtx ret;
//debug_rtx(op);
  if (REG_P (op)) gcc_unreachable();
  if (!MEM_P (op)) gcc_unreachable();
rtx x0 = XEXP (op, 0);
//debug_rtx(x0);
  if (GET_CODE (x0) == CONST)
  {
  rtx x1 = XEXP (x0, 0);
  //debug_rtx(x1);
     reg = XEXP (x1, 0);
     off = XEXP (x1, 1);
     if (!CONST_INT_P (off)) gcc_unreachable();
     offset += INTVAL (off);
  //debug_rtx(reg);
  //debug_rtx(off);
     gcc_unreachable();
  }
  else
  if (GET_CODE (x0) == PLUS)
  {
     reg = XEXP (x0, 0);
     off = XEXP (x0, 1);
     if (!CONST_INT_P (off)) gcc_unreachable();
     offset += INTVAL (off);
     rtx new_plus = plus_constant (Pmode, reg, offset);
#if 1
     rtx new_mem = gen_rtx_MEM(QImode, new_plus);
#else
     rtx new_const = gen_rtx_CONST(HImode, new_plus);
     rtx new_mem = gen_rtx_MEM(Pmode, new_const);
#endif
     return new_mem;
  }
  else
  if (REG_P (x0))
  {
    reg = x0;
    offset += 0;
  }
  else
  if (SYMBOL_REF_P (x0))
  {
    reg = x0;
    offset += 0;
  }
  else
  if (CONST_INT_P (x0))
  {
    reg = x0;
    offset += 0;
  }
  else
    gcc_unreachable();
  ret = plus_constant (Pmode, reg, offset);
//debug_rtx(ret);
  ret = gen_rtx_MEM (QImode, ret);
//debug_rtx(ret);
  return ret;
}

#if 0
static
char *
GET_MODE_NAME(int mode)
{
#if 0
   char ret[256]={0};
    ret [0]=0;
    strcpy(ret, mode_name [mode]);
    strcat(ret,"mode");
  return ret;
#else
   if (mode == BImode) return "BImode";
   if (mode == QImode) return "QImode";
   if (mode == HImode) return "HImode";
   if (mode == SImode) return "SImode";
   if (mode == DImode) return "DImode";
   if (mode == VOIDmode) return "VOIDmode";
   return "??mode";
#endif
}
#endif

void
rl78_is_mem_ok(rtx op)
{
rtx addr = XEXP (op, 0);
#if 0//rtx_dump
  debug_rtx(op);
  debug_rtx(addr);
#endif

  if (REG_P (addr))
    ;
  else
  if (SYMBOL_REF_P (addr))
    ;
  else
  if (CONST_INT_P (addr))
    ;
  else
  if (GET_CODE (addr) == CONST)
  {
  rtx plus = XEXP (addr, 0);
#if 0//rtx_dump
  debug_rtx(plus);
#endif
    if (GET_CODE (plus) != PLUS) gcc_unreachable();
    ;
  }
  else
  if (GET_CODE (addr) == PLUS)
  {
  rtx reg = XEXP (addr, 0);
#if 0//rtx_dump
  debug_rtx(reg);
#endif
    if (SYMBOL_REF_P (reg))
      ;
    else
    if (CONST_INT_P (reg))
    ;
    else
    if (!REG_P (reg)) gcc_unreachable();
    ;
  }
  else
    gcc_unreachable();
}

bool
rl78_is_DE_mem_ok(rtx op)
{
     rtx addr = XEXP (op, 0);

     /* (mem (plus (reg DE) (const_int))) を禁止 */
     if (GET_CODE (addr) == PLUS
         && REG_P (XEXP (addr, 0))
         && REGNO (XEXP (addr, 0)) == DE_REG
         && CONST_INT_P (XEXP (addr, 1)))
       return false;

     return true;
}

//#define REG_DEBUG

 static const char *const names[] = REGISTER_NAMES;

static const char *
low_reg (rtx x)
{
  //static const char *const names[] = REGISTER_NAMES;

  gcc_assert (REG_P (x));
#ifdef REG_DEBUG
fprintf(stderr,"%s REGNO=%d\n",__FUNCTION__,REGNO(x));
debug_rtx(x);
#endif
  return names[REGNO (x) - AX_REG];
}

static const char *
high_reg (rtx x)
{
  //static const char *const names[] = REGISTER_NAMES;

  gcc_assert (REG_P (x));
#ifdef REG_DEBUG  
fprintf(stderr,"%s REGNO=%d %d\n",__FUNCTION__,REGNO(x),REGNO(x)-AX_REG);
debug_rtx(x);
#endif
  return names[REGNO (x) - AX_REG + 1 ];
}

static const char *
word_lowreg (rtx x)
{
  //static const char *const names[] = REGISTER_NAMES;

#ifdef REG_DEBUG 
debug_rtx(x);
fprintf(stderr,"%s REGNO=%d\n",__FUNCTION__,REGNO(x));
#endif
  gcc_assert (REG_P (x));
  return names[REGNO (x)];
}

static const char *const rl78_reg_names[] = {"ax","AX","bc","BC","de","DE","hl","HL","sp","SP","psw","CC","hl","fp","sp","AP"};

static const char *
word_reg (rtx x)
{
  gcc_assert (REG_P (x));
#ifdef REG_DEBUG
fprintf(stderr,"%s REGNO=%d\n",__FUNCTION__,REGNO(x));
debug_rtx(x);
#endif
  if (GET_MODE (x) == QImode) return names[REGNO (x)];
  return rl78_reg_names[REGNO (x) - AX_REG];
}

void check_intval( HOST_WIDE_INT val)
{
        fprintf(stderr,"%ld\n",val);
}

static void
rl78_print_operand (FILE *file, rtx x, int code)
{
#ifdef PRINT_OPERAND_DEBUG
fprintf(stderr,"rl78_printf_operand|%c|",code>' '?code:' ');debug_rtx(x);
#endif
    if (code=='I')
    {
      fprintf(file,"%ld",INTVAL(x));
      return;
    }
    if (code == 'r')
    {
      if (MEM_P (x))
      {
      rtx addr =XEXP (x, 0);
        if (REG_P (addr))
        {
          fprintf(file,"%s",word_reg(addr));
        }
        else
        if (GET_CODE (addr) == PLUS)
        {
        rtx y0 = XEXP (addr, 0);
          if (REG_P (y0))
          {
            fprintf(file,"%s",word_reg(y0));
          }
        }
      }
      return;
    }
    if (code=='L')
    {
      switch(GET_CODE(x))
      {
      case REG:
	  fprintf(file,"%s",low_reg(x));break;
      case CONST_INT:
          fprintf(file,"#%ld",INTVAL(x) & 0xff);break;
      case SYMBOL_REF:
          fprintf(file,"#");
          output_addr_const (file, x);
          break;
          
      case MEM:
        {
        rtx addr = XEXP (x, 0);
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(addr);gcc_unreachable();
#endif
          rl78_print_operand (file, addr, 0);
	}
	break;
      default:
          break;
      }
      return;
    }
    if (code=='H')
    {
      switch(GET_CODE(x))
      {
      case REG:
	  fprintf(file,"%s",high_reg(x));break;
      case CONST_INT:
          fprintf(file,"#%ld", (INTVAL(x) >> 8) & 0xff);break;
      default:
          break;
      case SYMBOL_REF:
          fprintf(file,"#hi8(");
          output_addr_const (file, x);
          fprintf(file,")");
          break;
      }
     return;
    }
    if (code=='x')
    {
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(x);
#endif
      if (CONST_INT_P (x))
      {
	fprintf(file,"#%ld",INTVAL(x));
	return;
      }
      if (CONST_DOUBLE_P (x))
      {
      REAL_VALUE_TYPE rv = *CONST_DOUBLE_REAL_VALUE (x);
      char buf[64];
        real_to_decimal (buf, &rv, sizeof(buf), 0, 1);
        fprintf(file,"%s",buf);
	return;
      }
      if (MEM_P (x))
      {
        rtx addr = XEXP (x, 0);
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(addr);
#endif
         if (REG_P (addr))
         {
           fprintf(file,"%s",word_lowreg(addr));
           return;
         }
         if (SYMBOL_REF_P (addr))
         {
           fprintf(file,"!");
           output_addr_const (file, addr);
           return;
         }
         if (GET_CODE (addr) != PLUS ) {debug_rtx(x);gcc_unreachable();}
      rtx reg = XEXP (addr, 0);
      rtx off = XEXP (addr, 1);
         if (!REG_P (reg)) {debug_rtx(x);gcc_unreachable();}
         if (!CONST_INT_P (off)) gcc_unreachable();
         fprintf (file,"%s+%ld",word_lowreg(reg),INTVAL (off));
         return;
      }
      if (REG_P (x))
      {
        fprintf(file,"%s",word_lowreg(x));
        return;
      }
    }
    if (code=='B')
    {
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(x);
#endif
      if (MEM_P (x))
      {
       rtx addr = XEXP (x, 0);
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(addr);
#endif
        if (REG_P (addr))
        {
          if (REGNO (addr) == BC_REG)
          {
            fprintf(file,"[%s]",word_reg(addr));
          }
          else
            fprintf(file,"[%s+0]",word_reg(addr));
          return;
        }
        if(SYMBOL_REF_P (addr))
        {
          fprintf(file,"!");
          output_addr_const (file, addr);
          return;
        }
        if (GET_CODE (addr) == CONST)
        {
          rtx y  = XEXP (addr, 0);
          rtx y1 = XEXP (y, 0);
          rtx y2 = XEXP (y, 1);
            if (SYMBOL_REF_P (y1))
            {
              fprintf(file,"!");
              output_addr_const (file, y1);
            }
            if (CONST_INT_P (y2))
            {
              if (INTVAL (y2) < 0)
                fprintf(file,"%ld",INTVAL(y2));
              else
                fprintf(file,"+%ld",INTVAL(y2));
            }
          return;
        }
        if (GET_CODE (addr) == PLUS)
        {
          rtx y1 = XEXP (addr, 0);
          rtx y2 = XEXP (addr, 1);
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(y1);
debug_rtx(y2);
#endif
            if (REG_P (y1))
            {
              fprintf(file,"[");
            }
            if (SYMBOL_REF_P (y1))
            {
              fprintf(file,"!");
              output_addr_const (file, y1);
            }
            if (REG_P (y1))
            {
              fprintf(file,"%s",word_reg(y1));
            }
            if (CONST_INT_P (y2))
            {
              fprintf(file,"+%ld",INTVAL(y2));
            }
            if (REG_P (y1))
            {
              fprintf(file,"]");
            }
          return;
        }
        gcc_unreachable();
      }
    }
    if (code=='A')
    {
      if (SYMBOL_REF_P (x) || LABEL_REF_P (x))
      {
           fprintf(file,"#");//fprintf(file,"#_");
           output_addr_const (file, x);
//debug_rtx(x);
//gcc_unreachable();
           //fprintf(file,")");
           return;
      }
        if (GET_CODE (x) == CONST)
        {
          rtx y  = XEXP (x, 0);
          rtx y1 = XEXP (y, 0);
          rtx y2 = XEXP (y, 1);
            if (SYMBOL_REF_P (y1))
            {
              fprintf(file,"#");//fprintf(file,"#_");
              output_addr_const (file, y1);
            }
            if (CONST_INT_P (y2))
            {
              if (INTVAL (y2) < 0)
                fprintf(file,"%ld",INTVAL(y2));
              else
                fprintf(file,"+%ld",INTVAL(y2));
            }
          return;
        }
    }
    switch(GET_CODE(x))
    {
    case SYMBOL_REF:
    case LABEL_REF:
           //fprintf(file,"!");
           output_addr_const (file, x);break;
    case SUBREG:
      {
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(x);
#endif
      rtx inner = SUBREG_REG (x);
      int off = SUBREG_BYTE (x);
      const char *name;
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(inner);
#endif
        if (REG_P (inner))
        {
          if (off) name = high_reg (inner); else name = low_reg (inner);
          fprintf(file,"%s", name);
          break;
        }
        if (SYMBOL_REF_P (inner))
        {
          if(off)
          { 
            name = "hi8"; 
            
            fprintf(file,"hi8");
            output_addr_const (file, inner);
            fprintf(file,")");
          }
          else
          {
            name = "lo8";
            fprintf(file,"#");
            output_addr_const (file, inner);
            //fprintf(file,"&255");
          }
          break;
        }
      }
      break;
    case REG:
      {
        //if (GET_MODE (x) == QImode) fprintf(file,"%s",names[REGNO (x)]);
        /*if (GET_MODE (x) == HImode) */fprintf(file,"%s",word_reg(x));
      }
      break;
    case CONST_INT:
        //if (INTVAL (x) > 0x7fff) gcc_unreachable();
        fprintf(file,"#");
        fprintf(file,HOST_WIDE_INT_PRINT_DEC,(HOST_WIDE_INT)INTVAL(x));
        if (INTVAL(x) == 39814)
        {
          int i=0;
        check_intval (INTVAL(x));
          i++;
        check_intval (INTVAL(x)+i);
        }
        break;
    case CONST:
        {
        rtx y = XEXP (x, 0);
          if (GET_CODE (y) == PLUS)
          {
          rtx y1 = XEXP (y, 0);
          rtx y2 = XEXP (y, 1);
            if (SYMBOL_REF_P (y1))
            {
              //fprintf(file,"!");
              output_addr_const (file, y1);
            }
            if (CONST_INT_P (y2))
            {
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(y2);
#endif
              fprintf(file,"+%ld",INTVAL(y2));
            }
          }
        }
        break;
    case PLUS:
       {
           rtx x1 = XEXP (x, 0);
           rtx x2 = XEXP (x, 1);
#ifdef PRINT_OPERAND_DEBUG
fprintf(stderr,"PLUS ");
#endif
              if (REG_P (x1) && REGNO (x1) == BC_REG)
              {
                 fprintf(file,"%ld[bc]",INTVAL(x2));
                 break;
              }
              if (SYMBOL_REF_P (x1))
              {
                fprintf(file,"!");
                output_addr_const (file, x1);
                fprintf(file,"+%ld",INTVAL(x2));
                return;
              }
              //fprintf(file,"+++");
              //fprintf(file,"[");
#ifdef PRINT_OPERAND_DEBUG
              debug_rtx(x1);
#endif
              switch(GET_CODE(x1))
              {
              default:break;
              case REG:fprintf(file,"%s",word_reg(x1));break;
              }
#ifdef PRINT_OPERAND_DEBUG
              debug_rtx(x2);
#endif
              switch(GET_CODE(x2))
              {
              default: break;
              case CONST_INT:fprintf(file,"+%ld",INTVAL(x2));break;
              }
              //fprintf(file,"]");
              //fprintf(file,"+++");
         //gcc_unreachable();
       }
       break;
    case MEM:
       rtx addr = XEXP (x, 0);
#ifdef PRINT_OPERAND_DEBUG
debug_rtx(addr);
#endif
       switch(GET_CODE(addr))
       {
       default:
           fprintf(file,"!");
           output_addr_const (file, addr);break;
       case CONST_INT:
	   fprintf(file,"!%ld",(INTVAL(addr) & 0xffff) | 0xf0000);break;
       case REG:
           fprintf(file,"[%s]",word_reg(addr));break;
       case PLUS:
           {
           rtx x1 = XEXP (addr, 0);
           rtx x2 = XEXP (addr, 1);
#ifdef PRINT_OPERAND_DEBUG
fprintf(stderr,"PLUS ");
#endif
              if (REG_P (x1) && REGNO (x1) == BC_REG)
              {
                 fprintf(file,"%ld[bc]",INTVAL(x2));
                 break;
              }
              if (SYMBOL_REF_P (x1))
              {
                fprintf(file,"!");
                output_addr_const (file, x1);
                fprintf(file,"+%ld",INTVAL(x2));
                return;
              }
              fprintf(file,"[");
#ifdef PRINT_OPERAND_DEBUG
              debug_rtx(x1);
#endif
              switch(GET_CODE(x1))
              {
              default:break;
              case REG:fprintf(file,"%s",word_reg(x1));break;
              }
#ifdef PRINT_OPERAND_DEBUG
              debug_rtx(x2);
#endif
              switch(GET_CODE(x2))
              {
              default: break;
              case CONST_INT:
                fprintf(file,"+%ld",INTVAL (x2));
                if (INTVAL (x2) > 255)
                {
                  debug_rtx (x);
                  //gcc_unreachable();
                }
                if (INTVAL (x2) < 0)
                {
                  debug_rtx (x);
                  gcc_unreachable();
                }
                break;
              }
              fprintf(file,"]");
           }
           break;
       }
       break;
    }

}

#undef  TARGET_PRINT_OPERAND
#define TARGET_PRINT_OPERAND		rl78_print_operand

/* Implements TARGET_PRINT_OPERAND_PUNCT_VALID_P.  */

//static bool
//rl78_print_operand_punct_valid_p (unsigned char code)
//{
//  return (code == '#');
//}

/* Output assembly language output for the address ADDR to FILE.  */

static void
rl78_print_operand_address (FILE *file, machine_mode mode, rtx addr)
{
#ifdef FUNC_DUMP
fprintf(stderr,"rl78_print_operand_address|%d|",mode);debug_rtx(addr);
#endif
}

#undef TARGET_PRINT_OPERAND_ADDRESS
#define TARGET_PRINT_OPERAND_ADDRESS rl78_print_operand_address
 
#define ARGS_ALL_STACK

bool rl78_function_arg_regno_p (int regno)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d\n",__FUNCTION__,regno);
#endif
  return 
	 //(regno == SP_REG) ||
         0;
}

static rtx
rl78_function_arg (cumulative_args_t cum_v,
                   const function_arg_info &arg)
{
#if 1
  CUMULATIVE_ARGS *cum = get_cumulative_args (cum_v);
#ifdef FUNC_DUMP
fprintf(stderr,"***%s %s %d %d\n",__FUNCTION__,GET_MODE_NAME(arg.mode),cum->nbytes,cum->nargs);
#endif
  /* 終端マーカーなら何も返さない */
  if (arg.mode == VOIDmode || arg.type == NULL_TREE)
    return NULL_RTX;
 machine_mode mode=arg.mode;//HImode;
#ifndef ARGS_ALL_STACK
 if (mode == HImode)
 {
   if(cum->nargs==0) return gen_rtx_REG (mode, BC_REG);
   if(cum->nargs==1) return gen_rtx_REG (mode, DE_REG);
   if(cum->nargs==2) return gen_rtx_REG (mode, HL_REG);
 }
 else if(mode ==QImode)
 {
   if(cum->nargs==0) return gen_rtx_REG (mode, C_REG);
   if(cum->nargs==1) return gen_rtx_REG (mode, E_REG);
   if(cum->nargs==2) return gen_rtx_REG (mode, L_REG);
 }
#endif
 //if(cum->nargs==3) return gen_rtx_REG (mode, HL_REG);
#endif
#if 0
  /* それ以降はスタック渡し：SP + nbytes */
  poly_uint16 size = GET_MODE_SIZE (mode);
  unsigned HOST_WIDE_INT csize;

  if (!size.is_constant ())
    gcc_unreachable ();

  csize = size.to_constant ();

  /* ここでは「すでに積まれている」と仮定して、位置だけ教える */
  HOST_WIDE_INT off = cum->nbytes;
  rtx addr;
  //if (off)
    addr = gen_rtx_PLUS (arg.mode/*Pmode*/, stack_pointer_rtx, GEN_INT (off));
  //else
  // addr = stack_pointer_rtx;
debug_rtx(addr);
  rtx ret = gen_rtx_MEM (mode, addr);
debug_rtx(ret);
  //return ret;
#endif
  return NULL_RTX;  /* ここから先はスタック渡し */
}

#if 1
//typedef struct {
//  int nbytes;
//} CUMULATIVE_ARGS;

static void
rl78_function_arg_advance (cumulative_args_t cum_v,
                           const function_arg_info &arg)
{
  CUMULATIVE_ARGS *cum = get_cumulative_args (cum_v);

  poly_uint16 size = GET_MODE_SIZE (arg.mode);
  unsigned HOST_WIDE_INT csize;

  csize = size.to_constant ();
#if 0
  fprintf (stderr, "%s mode=%s size=%u %d %d\n",
           __FUNCTION__, GET_MODE_NAME (arg.mode),
           (unsigned)csize,cum->nargs,cum->nbytes);
#endif
  /* 終端マーカーなら何もしない（nargs / nbytes を進めない） */
  if (arg.mode == VOIDmode || arg.type == NULL_TREE)
    return;
  if (!size.is_constant ())
    gcc_unreachable ();   /* RL78 ならまず来ない前提でいい */

  cum->nargs ++;
#ifndef ARGS_ALL_STACK
  /* レジスタ渡し2個分はスタックを消費しない */
  if (arg.mode == HImode && cum->nargs == 0) return;
  if (arg.mode == HImode && cum->nargs == 1) return;
  if (arg.mode == HImode && cum->nargs == 2) return;
  if (arg.mode == QImode && cum->nargs == 0) return;
  if (arg.mode == QImode && cum->nargs == 1) return;
  if (arg.mode == QImode && cum->nargs == 2) return;
#endif
  /* ここで「引数は全部 16bit 単位」を反映する */
  if (csize < 2)
    csize = 2;

  cum->nbytes += (int)csize;
#if 0
  fprintf (stderr, "###%s mode=%s size=%u %d %d\n",
           __FUNCTION__, GET_MODE_NAME (arg.mode),
           (unsigned)csize,cum->nargs,cum->nbytes);
#endif
}
#else
static void
rl78_function_arg_advance (cumulative_args_t cum_v,
                           const function_arg_info &arg)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s\n",__FUNCTION__);
#endif
#if 0
    CUMULATIVE_ARGS *cum = (CUMULATIVE_ARGS *)cum_v.p;
    cum->nargs++;
#endif
}
#endif

pad_direction
rl78_function_arg_padding (machine_mode mode, const_tree type)
{
pad_direction ret;
  ret = default_function_arg_padding (mode, type);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d\n",__FUNCTION__,ret);
#endif
return ret;
}

#undef TARGET_FUNCTION_ARG_PADDING
#define TARGET_FUNCTION_ARG_PADDING rl78_function_arg_padding

unsigned int
rl78_function_arg_boundary (machine_mode mode, const_tree type)
{
unsigned int ret;
  ret = default_function_arg_boundary (mode, type);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d\n",__FUNCTION__,ret);
#endif
return ret;
}

#undef TARGET_FUNCTION_ARG_BOUNDARY
#define TARGET_FUNCTION_ARG_BOUNDARY rl78_function_arg_boundary

void
rl78_init_cumulative_args (CUMULATIVE_ARGS *cum,
                           tree fntype,
                           rtx libname,
                           tree fndecl,
                           int n_named_args)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s\n",__FUNCTION__);
#endif
  cum->nbytes=0;
  cum->nargs=0;
  
    total_args=crtl->outgoing_args_size;
    stack_uses=crtl->outgoing_args_size;
#if 0
    /* 総引数数を計算 */
    int count = 0;

    if (fntype && TYPE_ARG_TYPES(fntype))
    {
        tree arg;
        for (arg = TYPE_ARG_TYPES(fntype);
             arg && TREE_VALUE(arg) != void_type_node;
             arg = TREE_CHAIN(arg))
        {
            count++;
        }
    }

    cum->total_args = count;
    total_args=count;
    stack_uses=count;
#ifndef ARGS_ALL_STACK
  switch (count)
  {
  case 0: stack_uses = 0;break;
  case 1: stack_uses = 0;break;
  case 2: stack_uses = 0;break;
  case 3: stack_uses = 0;break;
  default:
    stack_uses = count - 3;break;
  }
#endif
  //stack_uses += 4+3;
  //stack_uses++;
  stack_uses++;//PC
#endif
}


static bool
_rl78_hard_regno_mode_ok (unsigned REGNO, machine_mode MODE)
{
 //if (!(MODE == HImode || MODE == QImode)) return false;
 if (MODE == DImode || MODE == DFmode || MODE == DCmode)
 {
      if (REGNO == AX_REG) return true;
      //if (REGNO == BC_REG) return true;
   return false;
 }
 if (MODE == SImode || MODE == SFmode || MODE == SCmode || MODE == CHImode)
 {
      if (REGNO == BCAX_REG) return true;
      if (REGNO == HLDE_REG) return true;
      if (REGNO == MDBL_REG) return true;
      if (REGNO == MDHL_REG) return true;
    return false;
 }
 if (MODE == HImode)
 {
      if (REGNO == X_REG) return false;
      if (REGNO == B_REG) return false;
      if (REGNO == D_REG) return false;
      if (REGNO == H_REG) return false;
      if (REGNO == AP_REG) return false;//true;
      if (REGNO == FP_REG) return false;//true;
      if (REGNO == SP_REG) return false;
      /* HImode OK な実レジスタだけ true */
      return (REGNO == AX_REG || //REGNO == (AX_REG + 1) || 
              REGNO == BC_REG || //REGNO == (BC_REG + 1) ||
              REGNO == DE_REG || //REGNO == (DE_REG + 1) || 
              REGNO == HL_REG || //REGNO == (HL_REG + 1) ||
              REGNO == PSW_REG ||
              REGNO == SP_REG //|| REGNO == (SP_REG + 1)
              );
}
 if (MODE == QImode)
 {
      if (REGNO == SP_REG) return false;
      if (REGNO == PSW_REG) return false;
#if 1
      if (REGNO == AX_REG) return true;
      if (REGNO == (AX_REG + 1)) return true;
      if (REGNO == BC_REG) return true;
      if (REGNO == (BC_REG + 1)) return true;
      if (REGNO == DE_REG) return true;
      if (REGNO == (DE_REG + 1)) return true;
      if (REGNO == HL_REG) return true;
      if (REGNO == (HL_REG + 1)) return true;
#else
      if (REGNO == AX_REG) return true;
      if (REGNO == BC_REG) return true;
      if (REGNO == DE_REG) return false;
      if (REGNO == HL_REG) return false;
#endif
      /* 8bit 汎用レジスタは全部 OK */
      return (REGNO == A_REG || REGNO == X_REG ||
              REGNO == B_REG || REGNO == C_REG ||
              REGNO == D_REG || REGNO == E_REG ||
              REGNO == H_REG || REGNO == L_REG);
 }
 return false;
}

static bool
rl78_hard_regno_mode_ok (unsigned regno, machine_mode mode)
{
bool ret = _rl78_hard_regno_mode_ok (regno, mode);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s regno=%d %s\n",__FUNCTION__,GET_MODE_NAME(mode),regno,ret? "true":"false");
#endif
return ret;
}

bool
rl78_regno_ok_for_base_p (int regno)
{
   if (regno == SP_REG) return true;
   if (regno == AP_REG) return true;
   if (regno == FP_REG) return true;
   //if (regno == AX_REG) return true;
   if (regno == BC_REG) return true;
   if (regno == DE_REG) return true;
   if (regno == HL_REG) return true;
   if (regno == VIRTUAL_INCOMING_ARGS_REGNUM) return true;
   if (regno == VIRTUAL_OUTGOING_ARGS_REGNUM) return true;
   return false;
}

static unsigned int
_rl78_hard_regno_nregs (unsigned int REGNO, machine_mode MODE)
{
#ifdef FUNC_DUMP
//fprintf(stderr,"%s %s %s\n",__FUNCTION__,GET_MODE_NAME(MODE),rl78_reg_names[REGNO]);
#endif
 //if (!(MODE == HImode || MODE == QImode)) return 1;
 if (MODE == DImode || MODE == DFmode|| MODE == DCmode)
 {
   return 8;
 }
 if (MODE == SImode || MODE == SFmode || MODE == SCmode || MODE == CHImode)
 {
   return 4;
 }
 if (MODE == HImode)
 {
 int ret=2;
   if (REGNO == SP_REG) return ret;
   if (REGNO == AP_REG) return ret;
   if (REGNO == FP_REG) return ret;
   if (REGNO == PSW_REG) return ret;
   if (REGNO == AX_REG) return ret;
   if (REGNO == BC_REG) return ret;
   if (REGNO == DE_REG) return ret;
   if (REGNO == HL_REG) return ret;
   return 1;
 }
 if (MODE == QImode)
 {
   if (REGNO == A_REG) return 1;
   if (REGNO == X_REG) return 1;
   if (REGNO == B_REG) return 1;
   if (REGNO == C_REG) return 1;
   if (REGNO == D_REG) return 1;
   if (REGNO == E_REG) return 1;
   if (REGNO == H_REG) return 1;
   if (REGNO == L_REG) return 1;
   return 1;
 }
  /* 16bit レジスタしかないので、HI までしか載せない */
 if (GET_MODE_SIZE (MODE) > 2)
   return 1;  /* このモードはレジスタに載せない */
 if (REGNO >= FIRST_PSEUDO_REGISTER)
   return 1;
 return GET_MODE_SIZE (MODE);
 return //((MODE) == HImode && (REGNO) == A_REG ? 2 : 1);
 ((MODE) == HImode && \
   (REGNO == A_REG || REGNO == C_REG || REGNO == E_REG || REGNO == L_REG) \
   ? 2 : 1)
   ;
  if (REGNO == PSW_REG)
    return 1;
  /* 16bit レジスタしかないので、HI までしか載せない */
  if (GET_MODE_SIZE (MODE) > 2)
    return 0;  /* このモードはレジスタに載せない */

  return 1;    /* QI / HI は1レジスタ */
}

static unsigned int
rl78_hard_regno_nregs (unsigned int REGNO, machine_mode MODE)
{
unsigned int ret = _rl78_hard_regno_nregs (REGNO, MODE);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %s %d\n",__FUNCTION__,GET_MODE_NAME(MODE),rl78_reg_names[REGNO],ret);
#endif
return ret;
}

int
rl78_hard_regno_rename_ok (unsigned int old_reg,
			    unsigned int new_reg)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %s\n",__FUNCTION__,rl78_reg_names[old_reg],rl78_reg_names[new_reg]);
#endif
return 0;
}

int rl78_regmode_natural_size(machine_mode mode)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %d\n",__FUNCTION__,GET_MODE_NAME(mode),mode);
#endif
    if (mode == DCmode || mode == DFmode || mode == DImode )
        return 2;//8;   /* 64bit double */
    if (mode == SCmode || mode == SFmode || mode == SImode )
        return 2;//4;   /* 32bit double */
    if (mode == QImode) return 2;
    return UNITS_PER_WORD;
}

bool
rl78_cannot_subreg_collapse (machine_mode outer, machine_mode inner)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s out=%s in=%s\n",__FUNCTION__,GET_MODE_NAME(outer),GET_MODE_NAME(inner));
#endif
    /* DFmode は collapse すると無限ループするので禁止 */
    if (outer == DFmode || inner == DFmode)
        return true;
        
    if (outer == DCmode || inner == DCmode)
        return true;

    if (outer == SFmode || inner == SFmode)
        return true;

    if (outer == SCmode || inner == SCmode)
        return true;
        
    if (outer == CHImode || inner == CHImode)
        return true;

    return false;
}

const char *
pointer_name(int no)
{
  if (no <= SP_REG) return names[no];
  if (no == VIRTUAL_INCOMING_ARGS_REGNUM) return "VIRTUAL_INCOMING_ARGS_REGNUM";
  if (no == VIRTUAL_OUTGOING_ARGS_REGNUM) return "VIRTUAL_OUTGOING_ARGS_REGNUM";
  if (no == VIRTUAL_STACK_VARS_REGNUM) return "VIRTUAL_STACK_VARS_REGNUM";
  if (no == AP_REG) return "AP";
  if (no == FP_REG) return "FP";
  
  return NULL;
}


int
_rl78_initial_elimination_offset (int from, int to)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s STACK_POINTER_REGNUM=%d HARD_FRAME_POINTER_REGNUM=%d FRAME_POINTER_REGNUM=%d ARG_POINTER_REGNUM=%d\n"
         ,__FUNCTION__,STACK_POINTER_REGNUM,HARD_FRAME_POINTER_REGNUM,FRAME_POINTER_REGNUM,ARG_POINTER_REGNUM);
#endif
#if 0
  switch (from)
    {
    case ARG_POINTER_REGNUM:
      /* arg_pointer → sp */
      return 2;  /* 引数は SP+2 から始まる */

    case VIRTUAL_INCOMING_ARGS_REGNUM:
      /* virtual-incoming-args → arg_pointer */
      return 0;  /* AP がそのまま引数ベースなら 0 */

    default:
      gcc_unreachable ();
    }
#else
#if 1
  int frame = get_frame_size();
      outgoing_size   = crtl->outgoing_args_size;
  if (STACK_POINTER_REGNUM != FRAME_POINTER_REGNUM)
  if (frame_pointer_needed)
  {
    //saved_regs_size = 2;
  }

  /* VIRTUAL FP → SP */
  if (from == FRAME_POINTER_REGNUM && to == STACK_POINTER_REGNUM)
    {
//fprintf(stderr,"VIRTUAL FP → SP saved %d local %d frame %d outgoing %d\n", saved_regs_size/* + locals_size*/,locals_size,frame,outgoing_size);
      return frame + outgoing_size /*+ locals_size*/;//saved_regs_size + locals_size + outgoing_size;
    }

  /* VIRTUAL FP → AP (HARD FP) */
  if (from == FRAME_POINTER_REGNUM && to == HARD_FRAME_POINTER_REGNUM)
    return 0;/* AP と VIRTUAL FP の差分。多くの場合 0 */

  /* ARG → SP など必要なら追加 */
  if (from == ARG_POINTER_REGNUM && to == STACK_POINTER_REGNUM)
    {
      HOST_WIDE_INT offset = 4 /*+ 4*/ + saved_regs_size  + frame + outgoing_size;  /* 例えば戻りアドレス 4 バイト分など */
//fprintf(stderr,"VIRTUAL AP → SP saved %d local %d frame %d outgoing %d\n", saved_regs_size/* + locals_size*/,locals_size,frame,outgoing_size);
      stack_over = false;
      return offset;
    }

#endif
  return 0;
#endif
#if 0
int rv = 0; /* as if arg to arg */
int frame = get_frame_size();
int framesize_regs = saved_regs_size + frame + crtl->outgoing_args_size;
  switch (to)
    {
    case STACK_POINTER_REGNUM:
      rv += crtl->outgoing_args_size;//cfun->machine->framesize_outgoing;
      rv += frame;//cfun->machine->framesize_locals;
      /* Fall through.  */
    case FRAME_POINTER_REGNUM:
      rv += framesize_regs;//cfun->machine->framesize_regs;
      rv += 2;
      break;
    default:
      gcc_unreachable ();
    }

  switch (from)
    {
    case FRAME_POINTER_REGNUM:
      rv -= 2;
      rv -= framesize_regs;//cfun->machine->framesize_regs;
    case ARG_POINTER_REGNUM:
      break;
    default:
      gcc_unreachable ();
    }

  return rv;
#endif
}


/* Implement TARGET_LEGITIMIZE_ADDRESS_DISPLACEMENT.  */
static bool
rl78_legitimize_address_displacement (rtx *offset1, rtx *offset2,
                                    poly_int64 orig_offset,
                                    machine_mode mode)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %ld %s ",__FUNCTION__,orig_offset.to_constant(),GET_MODE_NAME(mode));
debug_rtx(*offset1);
debug_rtx(*offset2);
#endif
return false;
}

#undef TARGET_LEGITIMIZE_ADDRESS_DISPLACEMENT
#define TARGET_LEGITIMIZE_ADDRESS_DISPLACEMENT \
  rl78_legitimize_address_displacement

int
rl78_initial_elimination_offset (int from, int to)
{
int ret = _rl78_initial_elimination_offset (from, to);
#ifdef FUNC_DUMP
fprintf(stderr,"%s from=%s to=%s frame %d %d %d %d\n",__FUNCTION__,pointer_name(from),pointer_name(to), get_frame_size(),saved_regs_size + locals_size + outgoing_size, stack_uses * UNITS_PER_WORD,ret);
#endif
  return ret;
}

bool
_rl78_can_eliminate (int from, int to)
{
  if (from == FRAME_POINTER_REGNUM && to == STACK_POINTER_REGNUM) return true;
  //if (from == STACK_POINTER_REGNUM && to == ARG_POINTER_REGNUM) return false;
  if (from == ARG_POINTER_REGNUM && to == STACK_POINTER_REGNUM) return true;
  if (from == VIRTUAL_INCOMING_ARGS_REGNUM && to == ARG_POINTER_REGNUM) return true;
  if (from == VIRTUAL_OUTGOING_ARGS_REGNUM && to == ARG_POINTER_REGNUM) return true;
  return true;//false;
  if (from == to && to > AX_REG) return true;
  if (from == DE_REG && to == HL_REG) return true;
  if (from == DE_REG && to == SP_REG) return true;
  if (from == HL_REG && to == SP_REG) return true;
  return false;  // 一旦全部禁止
}

bool
rl78_can_eliminate (int from, int to)
{
bool ret = _rl78_can_eliminate (from, to);
#ifdef FUNC_DUMP
fprintf(stderr,"%s from=%s to=%s %d\n",__FUNCTION__,pointer_name(from),pointer_name(to),ret);
#endif
  return ret;  // 一旦全部禁止
}


static unsigned char
_rl78_class_max_nregs (reg_class_t c, machine_mode mode)
{
  int n = 0;
  if (!(mode == HImode || mode ==QImode)) return 0;
  n = (GET_MODE_SIZE (mode) + 1) / 2;  /* 8bit レジスタ単位 */
#if 0
fprintf(stderr,"%s %s %s %d\n",__FUNCTION__,reg_class_names[c],GET_MODE_NAME(mode),n);
#endif

  switch (c)
    {
    case QI_REGS:
    case A_REGS:
    case X_REGS:
    case B_REGS:
    case C_REGS:
    case D_REGS:
    case E_REGS:
    case H_REGS:
    case L_REGS:
    case Y_REGS:
      return (mode == QImode ? 1 : 0);

    case AX_REGS:
    case BC_REGS:
    case DE_REGS:
    case HL_REGS:
    case SP_REGS:
    case FP_REGS:
    case AP_REGS:
    case HI_REGS:
    case T_REGS:
    case IDX_REGS:
    case PSW_REGS:
      return (mode == HImode ? 2 : 1);

    case GENERAL_REGS:
    case ALL_REGS:
      return (mode == HImode ? 2 : 1);//n;  /* QI→1, HI→2 */

    default:
      return 1;
    case NO_REGS:
      return 1;
    }
}

static unsigned char
rl78_class_max_nregs (reg_class_t c, machine_mode mode)
{
unsigned char ret = _rl78_class_max_nregs (c, mode);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %s %d\n",__FUNCTION__,reg_class_names[c],GET_MODE_NAME(mode),ret);
#endif
  return ret;
}

void
rl78_cpu_cpp_builtins (/*cpp_reader *pfile*/)
{
  /* 何も定義しない最低構成 */
}




static bool
rl78_function_value_regno_p (unsigned int regno)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %d\n",__FUNCTION__,regno<FIRST_PSEUDO_REGISTER ? names[regno]:"pseudo",regno);
#endif

  //return regno == AX_REG;
    /* 16bit 戻り値は AX */
    if (regno == AX_REG)
        return true;
#if 0
    /* 32bit 戻り値は AX + BC の 2レジスタ */
    if (regno == AX_REG || regno == BC_REG)
        return true;
        
    if (regno == DE_REG || regno == HL_REG)
        return true;
#endif
  return false;
}

static fixed_size_mode
rl78_get_reg_raw_mode (int regno)
{
machine_mode ret;
  ret = default_get_reg_raw_mode (regno);
  //fprintf(stderr,"%s %s\n",__FUNCTION__,GET_MODE_NAME (ret));
  if (regno == AX_REG)
    ret = HImode;
  return as_a<fixed_size_mode> (ret);
}

static rtx
rl78_libcall_value (machine_mode mode, const_rtx fun)
{
#if 1
  rtx sp = gen_rtx_REG (Pmode, SP_REG);
  return gen_rtx_MEM (mode, plus_constant (Pmode, sp, 0));
#else
  return gen_rtx_REG (mode, AX_REG);
#endif
}

/* 戻り値レジスタ: とりあえず全部 A に寄せる */

#define VALUE_STACK

static rtx
rl78_function_value (const_tree valtype,
                     const_tree fn_decl_or_type,
                     bool outgoing)
{
  machine_mode mode = TYPE_MODE (valtype);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %d %d\n",__FUNCTION__,GET_MODE_NAME(mode),mode,outgoing);
#endif
  if (mode == HImode || mode == CQImode)   return gen_rtx_REG (mode, AX_REG);
  if (mode == QImode)   return gen_rtx_REG (mode, A_REG);
#ifdef  VALUE_STACK
  return gen_rtx_MEM (mode, gen_rtx_SCRATCH (Pmode));
#else
  if (mode == SImode)
  {
    /* 32bit → HI×2 のレジスタペア */
    rtx lo = gen_rtx_REG (HImode, AX_REG);
    rtx hi = gen_rtx_REG (HImode, BC_REG);

     return gen_rtx_PARALLEL (SImode,
          gen_rtvec (2,
              gen_rtx_EXPR_LIST (VOIDmode, lo, const0_rtx),
              gen_rtx_EXPR_LIST (VOIDmode, hi, const1_rtx)));
  }
  if (mode ==SFmode)
  {
    /* 32bit → HI×2 のレジスタペア */
    rtx lo = gen_rtx_REG (HImode, AX_REG);
    rtx hi = gen_rtx_REG (HImode, BC_REG);

     return gen_rtx_PARALLEL (SFmode,
          gen_rtvec (2,
              gen_rtx_EXPR_LIST (VOIDmode, lo, const0_rtx),
              gen_rtx_EXPR_LIST (VOIDmode, hi, const1_rtx)));
  }
  /* ★ DImode（double）はレジスタで返さない：libcall_value に任せる */
  if (mode == DImode)
  {
    rtx r0 = gen_rtx_REG (HImode, AX_REG);
    rtx r1 = gen_rtx_REG (HImode, BC_REG);
    rtx r2 = gen_rtx_REG (HImode, DE_REG);
    rtx r3 = gen_rtx_REG (HImode, HL_REG);

    return gen_rtx_PARALLEL (DFmode,
             gen_rtvec (4,
                 gen_rtx_EXPR_LIST (VOIDmode, r0, const0_rtx),
                 gen_rtx_EXPR_LIST (VOIDmode, r1, const1_rtx),
                 gen_rtx_EXPR_LIST (VOIDmode, r2, GEN_INT (2)),
                 gen_rtx_EXPR_LIST (VOIDmode, r3, GEN_INT (3))));
  }
  if (mode == DFmode)
  {
    rtx r0 = gen_rtx_REG (HImode, AX_REG);
    rtx r1 = gen_rtx_REG (HImode, BC_REG);
    rtx r2 = gen_rtx_REG (HImode, DE_REG);
    rtx r3 = gen_rtx_REG (HImode, HL_REG);

    return gen_rtx_PARALLEL (DFmode,
             gen_rtvec (4,
                 gen_rtx_EXPR_LIST (VOIDmode, r0, const0_rtx),
                 gen_rtx_EXPR_LIST (VOIDmode, r1, const1_rtx),
                 gen_rtx_EXPR_LIST (VOIDmode, r2, GEN_INT (2)),
                 gen_rtx_EXPR_LIST (VOIDmode, r3, GEN_INT (3))));
  }
  if (mode >= 27    )   return gen_rtx_REG (mode, AX_REG);
  //if (mode == DImode)   return gen_rtx_REG (mode, AX_REG);
  gcc_unreachable();
#endif
}

static bool
rl78_return_in_memory (const_tree type, const_tree fndecl)
{
    machine_mode mode = TYPE_MODE (type);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %d %d\n",__FUNCTION__,GET_MODE_NAME(mode),GET_MODE_SIZE (mode),mode);
#endif
#ifndef VALUE_STACK
    /* ★ DFmode は絶対にメモリ返しにしない */
    if (mode == DCmode || mode == DFmode || mode == SCmode || mode == SFmode || mode == DImode || mode == SImode)
        return false;
#else
    if (mode == DCmode || 
        mode == DFmode || 
        mode == SCmode || 
        mode == SFmode || 
        mode == DImode || 
        mode == CHImode || 
        mode == CSImode || 
        mode == CDImode || 
        mode == SImode)
        return true;
#endif
    /* 他はデフォルトに任せる */
#if 1
bool ret = default_return_in_memory (type, fndecl);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s default %d\n",__FUNCTION__,GET_MODE_NAME(mode), ret);
#endif
  return ret;

#else
    return default_return_in_memory (type, fndecl);
#endif
}

static int
rl78_mode_rep_extended (scalar_int_mode mode, scalar_int_mode rep_mode)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s\n",__FUNCTION__,GET_MODE_NAME(mode));
#endif
  /* 32bit は 16bit × 2 ワードとして扱う */
  if (mode == SImode && rep_mode == HImode)
    return 1;

  /* 64bit も 16bit ワードの繰り返しとして扱う */
  if (mode == DImode && rep_mode == HImode)
    return 1;

  return 0;
}

static bool
rl78_can_change_mode_class (machine_mode from,
                            machine_mode to,
                            reg_class_t rclass)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %sto%s %d %d %s\n",__FUNCTION__,GET_MODE_NAME(from),GET_MODE_NAME(to),from,to,reg_class_names[rclass]);
#endif
  //if(from == HImode && to == QImode   && rclass == HI_REGS) return false; 
  /* DC/DF/SF/DI/SI が絡むモード変換は全部禁止 */
  if (from == DCmode || to == DCmode)
    return false;
  if (from == DFmode || to == DFmode)
    return false;
  if (from == SCmode || to == SCmode)
    return false;
  if (from == SFmode || to == SFmode)
    return false;
  if (from == DImode || to == DImode)
    return false;
  if (from == SImode || to == SImode)
    return false;
  //if(from == SImode && to == HImode   && rclass == HI_REGS ) return true; 
  //if(from == SFmode && to == HImode   && rclass == HI_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == SP_REGS ) return false; 
  if(from == HImode && to == QImode   && rclass == QI_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == AX_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == BC_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == DE_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == HL_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == HI_REGS ) return true; 
  if(from == HImode && to == QImode   && rclass == NO_REGS ) return false; 
  if(from == HImode && to == QImode   && rclass == FP_REGS ) return false; 
  if(from == HImode && to == QImode   && rclass == AP_REGS ) return false; 
  if(from == HImode && to == QImode   && rclass == PSW_REGS) return false; 
  if(from == QImode && to == HImode   && rclass == A_REGS  ) return true; 
  if(from == QImode && to == HImode   && rclass == QI_REGS ) return true; 
  if(from == QImode && to == HImode   && rclass == HI_REGS ) return true; 
  if(from == QImode && to == HImode   && rclass == NO_REGS ) return false; 
  if(from == QImode && to == QImode   && rclass == A_REGS  ) return true; 
  if(from == QImode && to == QImode   && rclass == QI_REGS ) return true; 
  if(from == HImode && to == DImode   && rclass == HI_REGS ) return true;//false; 
  if(from == HImode && to == DImode   && rclass == SP_REGS ) return true;//false; 
  if(from == HImode && to == DImode   && rclass == FP_REGS ) return true;//false; 
  if(from == HImode && to == DImode   && rclass == AP_REGS ) return true;//false; 
  if(from == HImode && to == DImode   && rclass == PSW_REGS) return false; 
  if(from == HImode && to == VOIDmode && rclass == AP_REGS ) return false; 
  if(from == HImode && to == VOIDmode && rclass == SP_REGS ) return true;//false; 
  if(from == HImode && to == VOIDmode && rclass == HL_REGS ) return false; 
  if(from == HImode && to == VOIDmode && rclass == HI_REGS ) return true;//false; 
  if(from == HImode && to == VOIDmode && rclass == AX_REGS ) return false; 
  if(from == QImode && to == VOIDmode && rclass == QI_REGS ) return false; 
  if(from == CCmode && to == HImode   && rclass == PSW_REGS) return false;
  if(from == HImode && to == HImode   && rclass == FP_REGS ) return true;//false; 
  if(from == HImode && to == HImode   && rclass == HI_REGS ) return true;//false; 
  gcc_unreachable();
  if(from == HImode && to == QImode && rclass ==GENERAL_REGS) return true; 
  return false;
}

static machine_mode
rl78_cc_mode (rtx x ATTRIBUTE_UNUSED, rtx y ATTRIBUTE_UNUSED)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s ",__FUNCTION__);
debug_rtx(x);
debug_rtx(y);
#endif
    return QImode;
}


#if 1
bool 
rl78_addr_mentions_sp(rtx x)
{
    if (x == stack_pointer_rtx)
        return true;

    if (GET_CODE(x) == PLUS || GET_CODE(x) == MINUS)
        return rl78_addr_mentions_sp(XEXP(x,0)) ||
               rl78_addr_mentions_sp(XEXP(x,1));

    return false;
}
#else
static bool
rl78_addr_mentions_sp (rtx x)
{
  if (!x)
    return false;

  /* SP レジスタなら即 true */
  if (REG_P (x) && REGNO (x) == STACK_POINTER_REGNUM)
    return true;

  const char *fmt = GET_RTX_FORMAT (GET_CODE (x));
  const int len = GET_RTX_LENGTH (GET_CODE (x));

  for (int i = 0; i < len; i++)
    {
      /* 'e' = rtx フィールド, 'E' = rtx vector */
      if (fmt[i] == 'e')
        {
          rtx op = XEXP (x, i);
          if (op && rl78_addr_mentions_sp (op))
            return true;
        }
      else if (fmt[i] == 'E')
        {
          rtvec vec = XVEC (x, i);
          int veclen = GET_NUM_ELEM (vec);
          for (int j = 0; j < veclen; j++)
            {
              rtx op = RTVEC_ELT (vec, j);
              if (op && rl78_addr_mentions_sp (op))
                return true;
            }
        }
    }

  return false;
}
#endif


static  bool flatten_plus_tree_flag;
static  int flatten_plus_const_cnt;
static  int flatten_plus_reg_cnt;
static  int flatten_plus_plus_cnt;
static  int flatten_plus_other_cnt;
static  int flatten_plus_mult_cnt;
static  int flatten_plus_minus_cnt;
void
_rl78_flatten_plus_tree (rtx x, rtx *base_out, HOST_WIDE_INT *disp_out)
{
#ifdef LEGITIMATE_ADDR_DEBUG
debug_rtx(x);
#endif
    if (GET_CODE (x) == PLUS)
    {
        _rl78_flatten_plus_tree (XEXP (x, 0), base_out, disp_out);
        _rl78_flatten_plus_tree (XEXP (x, 1), base_out, disp_out);
        flatten_plus_plus_cnt++;
        return;
    }

    if (GET_CODE (x) == MINUS)
    {
        _rl78_flatten_plus_tree (XEXP (x, 0), base_out, disp_out);
        _rl78_flatten_plus_tree (XEXP (x, 1), base_out, disp_out);
        flatten_plus_minus_cnt++;
        return;
    }

    if (GET_CODE (x) == SUBREG)
    {
#ifdef LEGITIMATE_ADDR_DEBUG
      fprintf(stderr, "\n*** SUBREG FOUND ***\n");
      debug_rtx(x);
#endif
        _rl78_flatten_plus_tree (XEXP (x, 0), base_out, disp_out);
        //gcc_unreachable();
        return;
    }

    if (GET_CODE (x) == MULT)
    {
#ifdef LEGITIMATE_ADDR_DEBUG
      fprintf(stderr, "\n*** MULT FOUND ***\n");
      debug_rtx(x);
#endif
      *base_out = x;
       _rl78_flatten_plus_tree (XEXP (x, 0), base_out, disp_out);
       _rl78_flatten_plus_tree (XEXP (x, 1), base_out, disp_out);
       flatten_plus_mult_cnt++;
       if (GET_CODE (XEXP (x, 0)) == PLUS)
       {
       rtx x0 = XEXP (x, 0);
         if (REG_P  (XEXP (x0, 0)))
         {
           flatten_plus_reg_cnt--;
           //gcc_unreachable();
         }
       }
      //flatten_plus_tree_flag = true;
      //gcc_unreachable();
      return;
    }
    if (GET_CODE (x) == AND)
    {
#ifdef LEGITIMATE_ADDR_DEBUG
      fprintf(stderr, "\n*** AND FOUND ***\n");
      debug_rtx(x);
#endif
      *base_out = x;
      flatten_plus_tree_flag = true;//gcc_unreachable();
      return;
    }
    
    if (GET_CODE (x) == UMOD)
    {
#ifdef LEGITIMATE_ADDR_DEBUG
      fprintf(stderr, "\n*** UMOD FOUND ***\n");
      debug_rtx(x);
#endif
      *base_out = x;
      flatten_plus_tree_flag = true;gcc_unreachable();
      return;
    }
    
    if (GET_CODE (x) == MEM)
    {
#ifdef LEGITIMATE_ADDR_DEBUG
      fprintf(stderr, "\n*** MEM FOUND ***\n");
      debug_rtx(x);
#endif
      *base_out = x;
      flatten_plus_tree_flag = true;//gcc_unreachable();
      return;
    }
    
    if (/*GET_CODE (x) == MULT ||*/ GET_CODE (x) == AND  || GET_CODE (x) == XOR  || GET_CODE (x) == NOT  || GET_CODE (x) == UMOD  || GET_CODE (x) == UDIV || MEM_P (x) || SUBREG_P (x))
    {
      //fprintf(stderr, "\n*** MULT FOUND ***\n");
      //debug_rtx(x);
      *base_out = x;
      flatten_plus_tree_flag = true;//gcc_unreachable();
      return;
    }
    
    if (GET_CODE (x) == CONST)
    {
        *base_out = x;
        //gcc_unreachable();
#ifdef LEGITIMATE_ADDR_DEBUG
       fprintf(stderr, "\n*** CONST FOUND ***\n");
       debug_rtx(x);
#endif
       _rl78_flatten_plus_tree (XEXP (x, 0), base_out, disp_out);
       //_rl78_flatten_plus_tree (XEXP (x, 1), base_out, disp_out);
#ifdef FUNC_DUMP
fprintf(stderr,"%s tree %d plus %d reg %d const %d mult %d other%d\n"
,__FUNCTION__,flatten_plus_tree_flag,flatten_plus_plus_cnt,flatten_plus_reg_cnt,flatten_plus_const_cnt,flatten_plus_mult_cnt,flatten_plus_other_cnt);
#endif
       flatten_plus_plus_cnt--;
       flatten_plus_const_cnt--;
       return;
    }

    if (GET_CODE (x) == SYMBOL_REF || GET_CODE (x) == LABEL_REF)
    {
        *base_out = x;
        //gcc_unreachable();
        return;
    }

    if (REG_P (x))
    {
        *base_out = x;
        flatten_plus_reg_cnt++;
#ifdef LEGITIMATE_ADDR_DEBUG
      fprintf(stderr, "\n*** REG FOUND ***\n");
      debug_rtx(x);
#endif
        return;
    }

    if (CONST_INT_P (x))
    {
        *disp_out += INTVAL (x);
        flatten_plus_const_cnt++;
        return;
    }

    /* 仮想レジスタや他の形は base として扱う */
    *base_out = x;
    flatten_plus_other_cnt++;
}

void
rl78_flatten_plus_tree (rtx x, rtx *base_out, HOST_WIDE_INT *disp_out)
{
  flatten_plus_tree_flag = false;
  flatten_plus_const_cnt = 0;
  flatten_plus_reg_cnt = 0;
  flatten_plus_plus_cnt = 0;
  flatten_plus_minus_cnt = 0;
  flatten_plus_mult_cnt = 0;
  flatten_plus_other_cnt = 0;
  _rl78_flatten_plus_tree (x, base_out, disp_out);
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s %d plus %d minus %d reg %d const %d mult %d other %d\n"
,__FUNCTION__,flatten_plus_tree_flag,flatten_plus_plus_cnt,flatten_plus_minus_cnt,flatten_plus_reg_cnt,flatten_plus_const_cnt,flatten_plus_mult_cnt,flatten_plus_other_cnt);
#endif
}

bool
rl78_legitimate_address_p__ (machine_mode mode, rtx x, bool strict)
{
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s strict=%d ",__FUNCTION__,strict);
debug_rtx(x);
#endif
    rtx base = NULL;
    HOST_WIDE_INT disp = 0;
//if(rl78_addr_mentions_sp(x)) return false;
  //if (mode == DImode) return false;
  //if (mode == SImode) return false;
  switch (GET_CODE (x))
    {
    case CONST_INT:
//debug_rtx(x);
//gcc_unreachable();
      return true;
    case REG:
#if 1
  {
    int regno = REGNO (x);

    if (regno == AX_REG) return true;
    /* strict でない or 疑似レジスタなら、とりあえず全部 OK。
       実際に HL/SP に落とすのは reload の仕事。 */
    if (!strict || regno >= FIRST_PSEUDO_REGISTER)
      return true;

    /* strict かつハードレジスタなら、ベースに使えるレジスタだけ許可。 */
    if (REGNO_OK_FOR_BASE_P (regno) || regno == SP_REG)
      return true;
//gcc_unreachable();
    return false;
  }
#else
      /* HL, X, SP など。とりあえず全部許す */
      if (mode == SImode) return true;
      if (mode == QImode)
      {
        int regno = REGNO(x);
        if (regno >= FIRST_PSEUDO_REGISTER) return true;
        if (regno==A_REG) return true;
        if (regno==X_REG) return true;
        if (regno==B_REG) return true;
        if (regno==C_REG) return true;
        if (regno==D_REG) return true;
        if (regno==E_REG) return true;
        if (regno==H_REG) return true;
        if (regno==L_REG) return true;
      }
      if (mode == HImode)
      {
        int regno = REGNO(x);
        if (regno >= FIRST_PSEUDO_REGISTER) return true;
        if (regno==AX_REG) return true;
        if (regno==BC_REG) return true;
        if (regno==DE_REG) return true;
        if (regno==HL_REG) return true;
      }
      return false;
#endif
    case UMOD:
    case UDIV:
      gcc_unreachable();
      return false;
    case MULT:
#if 1
      /* flatten して base + disp にする */
      rl78_flatten_plus_tree (x, &base, &disp);
      
      /* flatten 後のアドレスを作り直す */
      //addr = gen_rtx_PLUS (mode, base, gen_int_mode (disp, mode));

      if (base == NULL)
        return false;  // flatten できないアドレスはそのまま不合法扱い
      //gcc_unreachable();
      /* ここから判定（返り値は bool） */
      if (flatten_plus_tree_flag)
      {
        //gcc_unreachable();
        return false;
      }
      if (flatten_plus_mult_cnt)
      {
        //gcc_unreachable();
        if (flatten_plus_plus_cnt > 1)
        {
          return false;
        }
        if (flatten_plus_reg_cnt > 1)
        {
          //gcc_unreachable();
          return false;
        }
        //gcc_unreachable();
        return true;//false;
      }
      if (flatten_plus_const_cnt > 1)
      {
        return false;
      }
      if (flatten_plus_plus_cnt > 1)
      {
        return false;
      }
      if (flatten_plus_reg_cnt > 1)
      {
        //gcc_unreachable();
        return false;
      }
#endif
//gcc_unreachable();
      return false;
    case SUBREG:
#if 1
      rl78_flatten_plus_tree (x, &base, &disp);
      //debug_rtx(base);
      if (base == NULL)
        return false;  // flatten できないアドレスはそのまま不合法扱い
      /* ここから判定（返り値は bool） */
      if (flatten_plus_tree_flag)
      {
        //gcc_unreachable();
        return false;
      }
      //gcc_unreachable();
      return true;
#endif
    case MINUS:
    case PLUS:
#if 1
    {
      rtx op0 = XEXP (x, 0);
      rtx op1 = XEXP (x, 1);

      if (MEM_P (op0) || MEM_P (op1))
        return false;

      /* flatten して base + disp にする */
      rl78_flatten_plus_tree (x, &base, &disp);

      /* flatten 後のアドレスを作り直す */
      //addr = gen_rtx_PLUS (mode, base, gen_int_mode (disp, mode));

      if (base == NULL)
        return false;  // flatten できないアドレスはそのまま不合法扱い
      /* ここから判定（返り値は bool） */
      if (flatten_plus_tree_flag)
      {
        //gcc_unreachable();
        return false;
      }
      if (flatten_plus_mult_cnt)
      {
        //gcc_unreachable();
        if (flatten_plus_plus_cnt > 1)
        {
          return false;
        }
        if (flatten_plus_minus_cnt > 1)
        {
          return false;
        }
        if (flatten_plus_reg_cnt > 1)
        {
          //gcc_unreachable();
          return false;
        }
        if (flatten_plus_other_cnt)
          return false;//gcc_unreachable();
        return true;//false;
      }
      if (flatten_plus_const_cnt > 1)
      {
        return false;
      }
      if (flatten_plus_plus_cnt > 1)
      {
        //debug_rtx(x);
        //gcc_unreachable();
        return false;
      }
      if (flatten_plus_minus_cnt > 1)
      {
        return false;
      }
      if (flatten_plus_reg_cnt > 1)
      {
        //gcc_unreachable();
        return false;
      }
      if (REG_P (base))
      {
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"REGNO=%d off%ld min%ld out%ld frame %ld ",REGNO (base),disp,min_offset,crtl->outgoing_args_size,get_frame_size());debug_rtx(base);
#endif
        int regno = REGNO (base);
        if (regno == VIRTUAL_STACK_VARS_REGNUM)
          return false;
        if (regno == SP_REG && stack_over)
        {
           if (disp >=0 && disp < 256) return true;
           //gcc_unreachable();
          return false;
        }
        if (regno == BC_REG)
        {
          return true;
        }
        if (disp > 255)
        {
	  //fprintf(stderr,"255 over\n");
	  //if (disp < 4*1024) return true;
	  return false;
        }
        ///* HL/BC/SP/AX のどれを許すかは RL78 の仕様次第 */
          //if (RL78_VALID_BASE_REG_P (REGNO (base)))
          if (disp >= 0 && disp <=255)
            return true;
        if (regno == FP_REG)// || regno == AP_REG || regno == SP_REG/* && strict == 0*/)
        {
           if (min_offset > disp) 
           {
             min_offset = disp;
             if (strict == 0) locals_size = - min_offset;
           }
           if (disp >= - get_frame_size ()) return true;
           return false;//true;
        }
        if (1)//regno == FP_REG || regno == AP_REG || regno == SP_REG/* && strict == 0*/)
        {
           if (min_offset > disp) 
           {
             min_offset = disp;
             if (strict == 0) locals_size = - min_offset;
           }
           //if (disp >= - get_frame_size ()) return true;
           return false;//true;
        }
        //if (strict == 0) return true;
        return false;
      }
      if (SYMBOL_REF_P (base))
      {
        return true;
      }
      if (LABEL_REF_P (base))
      {
        gcc_unreachable();
        return true;
      }
      return false;
    }
#else
      {
        rtx base = XEXP (x, 0);
        rtx off  = XEXP (x, 1);

        if (REG_P(base))
        if (REGNO(base) == SP_REG || REGNO (base) == FP_REG || REGNO (base) == AP_REG)
        {
          HOST_WIDE_INT val = INTVAL(off);
          if (val >= 0 && val <= 255)
            return true;
          return false;   /* ← ここで確実に弾く */
        }
        if (GET_CODE (base) == PLUS)
        {
        rtx x0 = XEXP (base, 0);
           if (REG_P (x0)) return true;
           if (GET_CODE (x0) == PLUS)
           {
           rtx x1 = XEXP (x0, 0);
              if (REG_P (x1)) return true;
              if (GET_CODE (x1) == PLUS)
              {
              rtx x2 = XEXP (x1, 0);
                if (REG_P (x2)) return true;
                debug_rtx(base);
                //if (GET_CODE (x2) == PLUS)
                {
                   gcc_unreachable();
                }
                return false;
              }
              return false;
           }
           return false;
        }
        if (!CONST_INT_P (off))
          return false;

        HOST_WIDE_INT val = INTVAL (off);

        /* base, off の順番が逆のパターンも許す */
        if (!REG_P (base))
          {
            if (REG_P (off) && CONST_INT_P (base))
              {
                rtx tmp = base;
                base = off;
                off  = tmp;
                val = INTVAL (off);
              }
            else
              return false;
          }

        int regno = REGNO (base);
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"###REGNO=%d off%ld ",regno,val);debug_rtx(x);
#endif
        /* SP + disp: 0〜255 だけ許可（負オフセット禁止） */
        if (regno == AX_REG) return false;//2026/07/08true;
        if (regno == SP_REG || regno == VIRTUAL_INCOMING_ARGS_REGNUM)
        {
          if (val > 255) gcc_unreachbale();
          if (val>=0 && val<=255) return true;
          //if (val<0 && val>=-255) return true;
          return false;
        }

        /* HL / X + disp: とりあえず -128〜127 くらいに絞る（実機仕様に合わせて調整） */
#ifdef MEM_BC_OK
        if (regno == BC_REG) return (val>=0 && val <65536);
#endif
        if (REGNO_OK_FOR_BASE_P(regno))//
          return (val>=0 && val<=255);//(val >= -128 && val <= 127);

        return false;
      }
#endif
      break;
    case SYMBOL_REF:
    case LABEL_REF:
      /* 絶対アドレス参照は OK */
      if (!strict)
        return true;
      return true;//false;
    case CONST:
        {
        rtx plus = XEXP (x, 0);
#ifdef LEGITIMATE_ADDR_DEBUG
             debug_rtx(plus);
#endif
             if (GET_CODE (plus) == PLUS)
             {
             rtx base = XEXP (plus, 0);
             rtx off  = XEXP (plus, 1);
#ifdef LEGITIMATE_ADDR_DEBUG
                  debug_rtx(base);
                  debug_rtx(off);
#endif
                  if (GET_CODE (base) == SYMBOL_REF)
                  if (CONST_INT_P (off))
                  {
                  //int val = INTVAL(off);
                      //if (val>=0 && val<=255)
                          return true;
                      //return false;
                  }   	 
             }
        }
        break;
    case MEM:
#if 1
    {//gcc_unreachable();
//debug_rtx(x);
    rtx x1 = XEXP (x, 0);
        if (SYMBOL_REF_P (x1))
        {
          return true;
        }
        if (GET_CODE (x1) == CONST)
        {
          return true;
        }
        if (REG_P (x1))
        {
          return true;
        }
        if (GET_CODE (x1) == PLUS)
        {
        rtx reg = XEXP (x1, 0);
        rtx off = XEXP (x1, 1);
          if (REG_P (reg))
          {
            if (CONST_INT_P (off))
            {
              //if (INTVAL (off) < 0) return false;
            }
            return true;
          }     
        }
//debug_rtx(x);
//gcc_unreachable();
        return false;
#if 0
     rtx x1 = XEXP (x, 0);
        if (MEM_P (x1))
        {
          debug_rtx(x1);   
          //gcc_unreachable();
          return false;
        }
        if (rl78_addr_mentions_sp(x1))
          return false;
       //if(optimize) return false;
        switch(GET_CODE(x1))
        {
        case REG:
          {
            if (REGNO (x1) == AX_REG) return false;//2026/07/08true;
            return true;
          }
        case SYMBOL_REF: return true;
        case PLUS:
#if 1
   {
    rtx base = NULL;
    HOST_WIDE_INT disp = 0;

      /* flatten して base + disp にする */
      rl78_flatten_plus_tree (x1, &base, &disp);

      /* flatten 後のアドレスを作り直す */
      //addr = gen_rtx_PLUS (mode, base, gen_int_mode (disp, mode));

      if (base == NULL)
        return false;  // flatten できないアドレスはそのまま不合法扱い

      /* ここから判定（返り値は bool） */
      if (flatten_plus_tree_flag)
      {
        //gcc_unreachable();
        return false;
      }
      if (flatten_plus_const_cnt > 1)
      {
        return false;
      }
      if (flatten_plus_plus_cnt > 1)
      {
        return false;
      }
      if (flatten_plus_reg_cnt > 1)
      {
        gcc_unreachable();
        return false;
      }
      if (REG_P (base))
      {
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"##REGNO=%d off%ld ",REGNO (base),disp);debug_rtx(base);
#endif
        int regno = REGNO (base);
        if (regno == BC_REG)
        {
           if (disp >=0) return true;
           gcc_unreachable();
          return false;
        }
        ///* HL/BC/SP/AX のどれを許すかは RL78 の仕様次第 */
          //if (RL78_VALID_BASE_REG_P (REGNO (base)))
        
        if (disp >= 0 && disp <=255)
          return true;
        //gcc_unreachable ();
      }

      return false;
    }
#else
          {
            rtx base = XEXP (x1, 0);
            rtx off  = XEXP (x1, 1);
            int regno = -1;
#ifdef LEGITIMATE_ADDR_DEBUG
                  debug_rtx(base);
                  debug_rtx(off);
#endif
             if (GET_CODE (base) == PLUS)
            {
            rtx x0 = XEXP (base, 0);
              if (REG_P (x0)) return true;
              if (GET_CODE (x0) == PLUS)
              {
              rtx x1 = XEXP (x0, 0);
                if (REG_P (x1)) return true;
                if (GET_CODE (x1) == PLUS)
                {
                rtx x2 = XEXP (x1,0);
                  if(REG_P (x2)) return true;
                  fputc('4',stderr);debug_rtx(base);
                  //if (GET_CODE (x2) == PLUS)
                  {
                    gcc_unreachable();
                  }
                  return false;
                }
                return false;
              }
              return false;
           }
              if(REG_P (base)) regno = REGNO (base);
              if (regno == BC_REG/* || regno == SP_REG || regno == FP_REG || regno == AP_REG*/)
              {
                  if (CONST_INT_P(off))
                  {
                  int val = INTVAL(off);
                      if (val>=0 && val<=65535)
                          return true;
                      return false;
                  }   	 
              }
              if (GET_CODE(base) == SYMBOL_REF) return true;
              if (regno == AX_REG) return false;
              if (regno != -1)
                  if (CONST_INT_P(off))
                  {
                  int val = INTVAL(off);
                      if (val>=0 && val<=255)
                          return true;
                      return false;
                  }   	 
         }
#endif
         break;
       default:break;
       }
#endif
     }
     return false;
#endif
  default:
      return false;
  }
  return false;
}

bool
rl78_legitimate_address_p_ (machine_mode mode, rtx addr, bool strict)
{
  bool ret = rl78_legitimate_address_p__ (mode, addr, strict);
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s %s %d ",__FUNCTION__, GET_MODE_NAME(mode), ret);debug_rtx(addr);
#endif
 return ret;
}

bool
rl78_legitimate_address_p (machine_mode mode, rtx addr, bool strict, code_helper ATTRIBUTE_UNUSED)
{
  bool ret = rl78_legitimate_address_p_ (mode, addr, strict);
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s %d ",__FUNCTION__, ret);
#endif
 return ret;
}

/* Attempt to replace *p, which is an address that needs reloading, with
   a valid memory address for an operand of mode MODE.
   Like for sh_legitimize_address, for the SH we try to get a normal form
   of the address.  That will allow inheritance of the address reloads.  */
bool
rl78_legitimize_reload_address (rtx *p, machine_mode mode, int opnum, int itype)
{
  //enum reload_type type = (enum reload_type) itype;
  const int mode_sz = GET_MODE_SIZE (mode);
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s %d ",__FUNCTION__);
debug_rtx(*p);
#endif

#if 0
  if (sh_lra_p ())
    return false;

  if (GET_CODE (*p) == PLUS && CONST_INT_P (XEXP (*p, 1))
      && MAYBE_BASE_REGISTER_RTX_P (XEXP (*p, 0), true))
    {
      const HOST_WIDE_INT offset = INTVAL (XEXP (*p, 1));
      struct disp_adjust adj = sh_find_mov_disp_adjust (mode, offset);

      if (TARGET_SH2A && mode == DFmode && (offset & 0x7))
	{
	  push_reload (*p, NULL_RTX, p, NULL,
		       BASE_REG_CLASS, Pmode, VOIDmode, 0, 0, opnum, type);
	  return true;
	}

      if (TARGET_SH2E && mode == SFmode)
	{
	  *p = copy_rtx (*p);
	  push_reload (*p, NULL_RTX, p, NULL,
		       BASE_REG_CLASS, Pmode, VOIDmode, 0, 0, opnum, type);
	  return true;
	}

      /* FIXME: Do not allow to legitimize QImode and HImode displacement
	 moves because then reload has a problem figuring the constraint
	 that the move insn target/source reg must be R0.
	 Or maybe some handling is wrong in sh_secondary_reload for this
	 to work properly? */
      if ((mode_sz == 4 || mode_sz == 8)
	  && ! (TARGET_SH4 && mode == DFmode)
	  && adj.offset_adjust != NULL_RTX && adj.mov_disp != NULL_RTX)
	{
	  rtx sum = gen_rtx_PLUS (Pmode, XEXP (*p, 0), adj.offset_adjust);
	  *p = gen_rtx_PLUS (Pmode, sum, adj.mov_disp);
	  push_reload (sum, NULL_RTX, &XEXP (*p, 0), NULL,
		       BASE_REG_CLASS, Pmode, VOIDmode, 0, 0, opnum, type);
	  return true;
	}
    }

  /* We must re-recognize what we created before.  */
  if (GET_CODE (*p) == PLUS
      && (mode_sz == 4 || mode_sz == 8)
      && GET_CODE (XEXP (*p, 0)) == PLUS
      && CONST_INT_P (XEXP (XEXP (*p, 0), 1))
      && MAYBE_BASE_REGISTER_RTX_P (XEXP (XEXP (*p, 0), 0), true)
      && CONST_INT_P (XEXP (*p, 1))
      && ! (TARGET_SH2E && mode == SFmode))
    {
      /* Because this address is so complex, we know it must have
	 been created by LEGITIMIZE_RELOAD_ADDRESS before; thus,
	 it is already unshared, and needs no further unsharing.  */
      push_reload (XEXP (*p, 0), NULL_RTX, &XEXP (*p, 0), NULL,
		   BASE_REG_CLASS, Pmode, VOIDmode, 0, 0, opnum, type);
      return true;
    }
#endif
  return false;
}

static rtx
rl78_legitimize_address (rtx x, rtx orig_x, machine_mode mode)
{
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s %s ",__FUNCTION__, GET_MODE_NAME(mode));
debug_rtx(x);
debug_rtx(orig_x);
#endif
    /* mem(mem(...)) → tmp = mem(...); return tmp; */
    if (MEM_P (x))
    {
        rtx inner = XEXP (x, 0);
gcc_unreachable();

        if (MEM_P (inner))
        {
            rtx tmp = gen_reg_rtx (Pmode);
            emit_move_insn (tmp, inner);
            gcc_unreachable();
            return tmp;
        }
    }
rtx base = NULL;
HOST_WIDE_INT disp = 0;

    rl78_flatten_plus_tree (x, &base, &disp);
      if (flatten_plus_mult_cnt > 1)
      {
		return x;
      }
      if (flatten_plus_const_cnt > 1)
      {
        return x;
      }
      if (flatten_plus_plus_cnt > 1)
      {
        //debug_rtx(x);
        //gcc_unreachable();
        return x;
      }
      if (flatten_plus_minus_cnt > 1)
      {
        return x;
      }
      if (flatten_plus_reg_cnt > 1)
      {
        //gcc_unreachable();
        return x;
      }

    if (GET_CODE (x) == PLUS)
    {
    rtx reg = XEXP (x, 0);
    rtx off = XEXP (x, 1);
#ifdef LEGITIMIZE_ADDR_DEBUG
        debug_rtx(reg);
        debug_rtx(off);
#endif
     if(REG_P (reg))
      {
      int regno = REGNO (reg);
        if (CONST_INT_P (off))
        {
	  if (INTVAL (off) < 0)//regno == VIRTUAL_STACK_VARS_REGNUM || regno == FP_REG)
	  {
          rtx tmp = gen_reg_rtx (Pmode);
            emit_insn (gen_addhi3 (tmp, reg, off));
            return tmp;
            //gcc_unreachable();
          }
          if (INTVAL (off) > 255)
          {
          rtx bc = gen_rtx_REG (HImode, BC_REG);
          rtx new_plus = gen_rtx_PLUS (Pmode, bc, off);//plus_constant (Pmode, bc, off);
#ifdef LEGITIMIZE_ADDR_DEBUG
        debug_rtx(reg);
        debug_rtx(off);
#endif
            emit_move_insn (bc, reg);
            //debug_rtx(new_plus);
            //gcc_unreachable();
            return new_plus;
          }
        }
      }
      else
      if (GET_CODE (reg) == MULT)
        {
      //rtx ax = gen_rtx_REG (HImode, AX_REG);
      rtx m0 = XEXP (reg, 0);
      rtx m1 = XEXP (reg, 1);
#ifdef LEGITIMIZE_ADDR_DEBUG
        debug_rtx(m0);
        debug_rtx(m1);
#endif
        bool neg = false;
        int c = INTVAL (m1);
        rtx res = gen_reg_rtx (Pmode);
        rtx shlw = gen_reg_rtx (Pmode);
          if (c < 0)
          {
             c = -c;
             neg = true;
          }
          emit_move_insn (res, const0_rtx);
          for (int bit = 0; c; bit++, c >>= 1)
          if (c & 1)
            {
               emit_insn (gen_ashlhi3 (shlw, m0, GEN_INT (bit)));
               emit_insn (gen_addhi3 (res, res, shlw));
            }
          
          if (neg)
            emit_insn (gen_subhi3 (res, off, res));
          else
            emit_insn (gen_addhi3 (res, res, off));
        rtx new_plus = res;
#ifdef LEGITIMIZE_ADDR_DEBUG
          debug_rtx(new_plus);
#endif
        //gcc_unreachable();
          return new_plus;
        }
      else
      if (GET_CODE (reg) == PLUS)
      {
#ifdef LEGITIMIZE_ADDR_DEBUG
        debug_rtx(reg);
#endif
      rtx p0 = XEXP (reg, 0);
      rtx p1 = XEXP (reg, 1);
#ifdef LEGITIMIZE_ADDR_DEBUG
        debug_rtx(p0);
        debug_rtx(p1);
#endif
        if (GET_CODE (p0) == MULT)
        {
        rtx m0 = XEXP (p0, 0);
        rtx m1 = XEXP (p0, 1);
#ifdef LEGITIMIZE_ADDR_DEBUG
          debug_rtx(m0);
          debug_rtx(m1);
#endif
        bool neg = false;
        int c = INTVAL (m1);
        rtx res = gen_reg_rtx (Pmode);
        rtx shlw = gen_reg_rtx (Pmode);
          if (c < 0)
          {
             c = -c;
             neg = true;
          }
          emit_move_insn (res, const0_rtx);
          for (int bit = 0; c; bit++, c >>= 1)
          if (c & 1)
            {
               emit_insn (gen_ashlhi3 (shlw, m0, GEN_INT (bit)));
               emit_insn (gen_addhi3 (res, res, shlw));
            }
          
          if (neg)
            emit_insn (gen_subhi3 (res, p1, res));
          else
            emit_insn (gen_addhi3 (res, res, p1));
        rtx new_plus = gen_rtx_PLUS (Pmode, res, off);
#ifdef LEGITIMIZE_ADDR_DEBUG
          debug_rtx(new_plus);
#endif
        //gcc_unreachable();
        return new_plus;
        }
        if (REG_P (p0))
        {
        rtx tmp = gen_reg_rtx (Pmode);
          emit_insn (gen_addhi3 (tmp, p0, p1));
          emit_insn (gen_addhi3 (tmp, reg, off));
          return tmp;
        }
       gcc_unreachable();
      }
    }
    return x;
}

/* In the name of slightly smaller debug output, and to cater to
   general assembler lossage, recognize various UNSPEC sequences
   and turn them back into a direct symbol reference.  */
static rtx
rl78_delegitimize_address (rtx orig_x)
{
#ifdef LEGITIMATE_ADDR_DEBUG
fprintf(stderr,"%s ",__FUNCTION__);
debug_rtx(orig_x);
#endif
return orig_x;
}

//#define DEBUG_ADDRESS

static
bool
_rl78_index_address_p (rtx op,int *noreg)
{
    *noreg=-1;
    if(REG_P (op))
    {
    int regno =REGNO(op);
    if (regno == STACK_POINTER_REGNUM) return true;
    if (regno == FRAME_POINTER_REGNUM) return true;
    if (regno == ARG_POINTER_REGNUM  ) return true;
    if (regno >= FIRST_PSEUDO_REGISTER/* && !reload_completed*/) return true;
    }
    if (!MEM_P(op)) return false;
    rtx addr = XEXP (op, 0);
#ifdef DEBUG_ADDRESS
debug_rtx(op);
debug_rtx(addr);
#endif
//if (! rl78_legitimate_address_p_ (GET_MODE (op), addr, false))
//  return false;
#if 1
int regno;
  if (SYMBOL_REF_P (addr)) return true;
  if (REG_P(addr))
  {
     regno =REGNO(addr);
     *noreg=regno; 
    /* 関数ポインタ用のベースレジスタを弾く*/
    if (regno == AX_REG)
        return false;
    //if (regno >= FIRST_PSEUDO_REGISTER/* && !reload_completed*/) return true;
    //if (regno == SP_REG) return true;
    if (regno == STACK_POINTER_REGNUM) return true;
    if (regno == FRAME_POINTER_REGNUM) return true;
    if (regno == ARG_POINTER_REGNUM  ) return true;
    if (regno == VIRTUAL_INCOMING_ARGS_REGNUM) return true;
    if (regno == VIRTUAL_OUTGOING_ARGS_REGNUM) return true;
    if (REGNO_OK_FOR_BASE_P(regno)) return true;
    return false;
  }
  if (GET_CODE (addr) == CONST)
  {
  rtx y = XEXP (addr, 0);
    if (GET_CODE (y) == PLUS)
    {
    rtx y0 = XEXP (y, 0);
    rtx y1 = XEXP (y, 1);
      if (SYMBOL_REF_P (y0))
      {
        if (CONST_INT_P (y1))
          return true;
      }
    }
  }
  if (GET_CODE (addr) != PLUS) return false;
  rtx reg = XEXP(addr,0);
  rtx off = XEXP(addr,1);
#ifdef DEBUG_ADDRESS
debug_rtx(reg);
debug_rtx(off);
#endif
   if (!REG_P(reg)) return false;
   if (GET_CODE (reg) == PLUS) gcc_unreachable();//return false;
   if (reload_completed) if (!(INTVAL(off)>=0 && INTVAL(off)<=255)) return false;
    regno = REGNO(reg);
    *noreg=regno;
    if (regno == AX_REG)
        return false;
    if (regno >= FIRST_PSEUDO_REGISTER/* && !reload_completed*/) return true;
    if (regno == STACK_POINTER_REGNUM) return true;
    if (regno == FRAME_POINTER_REGNUM) return true;
    if (regno == ARG_POINTER_REGNUM  ) return true;
    if (regno == VIRTUAL_INCOMING_ARGS_REGNUM) return true;
    if (regno == VIRTUAL_OUTGOING_ARGS_REGNUM) return true;
    if (REGNO_OK_FOR_BASE_P(regno)) return true;
#endif
  return false;
}

static
bool
rl78_index_address_p (rtx op,int *noreg)
{
bool ret = _rl78_index_address_p(op,noreg);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d ",__FUNCTION__,ret);
debug_rtx(op);
#endif
return ret;
}

#if 1
bool rl78_ax_address_p (rtx op)
{
bool ret;
int regno;
#ifdef MEM_BC_OK
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == AX_REG) return false;//true;
     ret=false;
  }
  return ret;
#else
  return false;
#endif
}
#endif

bool rl78_bc_address_p (rtx op)
{
bool ret;
int regno;
#ifdef MEM_BC_OK
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == BC_REG) return true;
     ret=false;
  }
  return ret;
#else
  return false;
#endif
}

bool rl78_de_address_p (rtx op)
{
bool ret;
int regno;
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == DE_REG)
     if (REGNO_OK_FOR_BASE_P(regno)) return true;
     ret=false;
  }
  return ret;
}

bool rl78_hl_address_p (rtx op)
{
bool ret;
int regno;
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == HL_REG)
     if (REGNO_OK_FOR_BASE_P(regno)) return true;
     ret=false;
  }
  return ret;
}

bool rl78_sp_address_p (rtx op)
{
bool ret;
int regno;
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == SP_REG)
     /*if (REGNO_OK_FOR_BASE_P(regno))*/ return true;
     ret=false;
  }
  return ret;
}

bool rl78_fp_address_p (rtx op)
{
bool ret;
int regno;
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == FP_REG)
     /*if (REGNO_OK_FOR_BASE_P(regno))*/ return true;
     ret=false;
  }
  return ret;
}

bool rl78_ap_address_p (rtx op)
{
bool ret;
int regno;
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == AP_REG)
     /*if (REGNO_OK_FOR_BASE_P(regno))*/ return true;
     ret=false;
  }
  return ret;
}

bool rl78_va_address_p (rtx op)
{
bool ret;
int regno;
  ret = rl78_index_address_p (op, &regno);
  if (ret && regno != -1)
  {
     if (regno >= FIRST_PSEUDO_REGISTER) return true;
     if (regno == VIRTUAL_INCOMING_ARGS_REGNUM)
     /*if (REGNO_OK_FOR_BASE_P(regno))*/ return true;
     ret=false;
  }
  return ret;
}

bool rl78_address_p (rtx x)
{
  if (SYMBOL_REF_P(x) || LABEL_REF_P (x)) return true;
  if (GET_CODE (x) == CONST)
  {
  rtx y = XEXP (x, 0);
  //debug_rtx(addr);
  //debug_rtx(y);
    if (GET_CODE (y) == PLUS)
    {
    rtx y0 = XEXP (y, 0);
    rtx y1 = XEXP (y, 1);
      if (SYMBOL_REF_P (y0))
      {
//debug_rtx(y0);
        if (CONST_INT_P (y1))
          return true;
      }
    }
  }
  return false;    
}

bool rl78_symbol_addr_p (rtx x)
{
    if (!MEM_P(x)) return false;
    rtx addr = XEXP (x, 0);
//debug_rtx(addr);
    if (SYMBOL_REF_P (addr)) return true;
  if (GET_CODE (addr) == PLUS)
  {
    rtx y0 = XEXP (addr, 0);
    rtx y1 = XEXP (addr, 1);
      if (SYMBOL_REF_P (y0))
      {
//debug_rtx(y0);
        if (CONST_INT_P (y1))
          return true;
      }
  }
  else
  if (GET_CODE (addr) == CONST)
  {
  rtx y = XEXP (addr, 0);
  //debug_rtx(addr);
  //debug_rtx(y);
    if (GET_CODE (y) == PLUS)
    {
    rtx y0 = XEXP (y, 0);
    rtx y1 = XEXP (y, 1);
      if (SYMBOL_REF_P (y0))
      {
//debug_rtx(y0);
        if (CONST_INT_P (y1))
          return true;
      }
    }
  }
  return false;    
}

bool rl78_h_register_p (rtx x)
{
//debug_rtx(x);
    if (!REG_P(x)) return false;
int regno = REGNO(x);
    if (regno >= FIRST_PSEUDO_REGISTER) return true;
    if (regno == SP_REG) return true;
    if (regno == FP_REG) return true;
    if (regno == AP_REG) return true;
    if (regno == AX_REG) return true;
    if (regno == BC_REG) return true;
    if (regno == DE_REG) return true;
    if (regno == HL_REG) return true;
    return false;
}

bool rl78_QI_REGS_p (rtx x)
{
    if (!REG_P(x)) return false;
    if (SUBREG_P(x)) return true;
int regno = REGNO(x);
    if (regno >= FIRST_PSEUDO_REGISTER) return true;
    if (regno == X_REG) return true;
    if (regno == A_REG) return true;
    if (regno == C_REG) return true;
    if (regno == B_REG) return true;
    if (regno == E_REG) return true;
    if (regno == D_REG) return true;
    if (regno == L_REG) return true;
    if (regno == H_REG) return true;
    return false;
}

bool rl78_Y_REGS_p (rtx x)
{
    if (!REG_P(x)) return false;
    if (SUBREG_P(x)) return true;
int regno = REGNO(x);
    if (regno >= FIRST_PSEUDO_REGISTER) return true;
    if (regno == X_REG) return true;
    //if (regno == A_REG) return true;
    if (regno == C_REG) return true;
    if (regno == B_REG) return true;
    if (regno == E_REG) return true;
    if (regno == D_REG) return true;
    if (regno == L_REG) return true;
    if (regno == H_REG) return true;
    return false;
}

bool rl78_T_REGS_p (rtx x)
{
    if (!REG_P(x)) return false;
int regno = REGNO(x);
    if (regno >= FIRST_PSEUDO_REGISTER) return true;
    //if (regno == AX_REG) return true;
    if (regno == BC_REG) return true;
    if (regno == DE_REG) return true;
    if (regno == HL_REG) return true;
    return false;
}

bool
rl78_register_p (rtx op)
{
#if 1
    if (GET_CODE (op) ==PLUS)
    {
    rtx reg = XEXP (op, 0);
#if rtx_dump
debug_rtx(op);
debug_rtx(reg);
//gcc_unreachable();
#endif
      if (REG_P (reg))
      {
        if (REGNO(op) == SP_REG) return true;
        if (REGNO(op) == FP_REG) return true;
        if (REGNO(op) == AP_REG) return true;
      }
      return false;
    }
#endif
    if (MEM_P (op)) return false;
    int mode = GET_MODE (op);
    //return REG_P (op) && GET_MODE (op) == HImode;
    if (!REG_P (op)) return false;
    if (REGNO (op) >= FIRST_PSEUDO_REGISTER) if (pseudo_if) return true; else return false;
    if (REGNO(op) == SP_REG) return false;//true;
    if (REGNO(op) == FP_REG) return false;//true;
    if (REGNO(op) == AP_REG) return false;//true;
    if (mode == DFmode) if (rl78_h_register_p (op)) return true;
    if (mode == SFmode) if (rl78_h_register_p (op)) return true;
    if (mode == DCmode) if (rl78_h_register_p (op)) return true;
    if (mode == SCmode) if (rl78_h_register_p (op)) return true;
    if (mode == DImode) if (rl78_h_register_p (op)) return true;
    if (mode == SImode) if (rl78_h_register_p (op)) return true;
    if (mode == HImode) if (rl78_h_register_p (op)) return true;
    if (mode == QImode) if (rl78_QI_REGS_p (op)) return true;
    return true;
}

bool
rl78_is_ax_reg (rtx x)
{
    if (!REG_P(x)) return false;
int regno = REGNO(x);
    if (regno >= FIRST_PSEUDO_REGISTER) return true;
    if (regno == AX_REG) return true;
    return false;
}

bool
rl78_const_double_zero_p (rtx x)
{
    if (GET_CODE (x) != CONST_DOUBLE)
        return false;

//fprintf(stderr,"%s %s\n",__FUNCTION__,GET_MODE_NAME(GET_MODE (x)));

#if 1
  REAL_VALUE_TYPE rv = *CONST_DOUBLE_REAL_VALUE (x);
  long int bits[2];

    real_to_target ((long int*)&bits, &rv, GET_MODE (x)/*DFmode*/);
    if (GET_MODE (x) == DFmode) if (bits[1]) return false;
    if (bits[0]) return false;
#else
    int words = GET_MODE_SIZE (GET_MODE (x)) / 2;  // 16bit 単位
    for (int i = 0; i < words; i++)
        if (CONST_DOUBLE_LOW (x, i) != 0)
            return false;
#endif
    return true;
}

#if 0
bool
rl78_call_address_operand (rtx x, machine_mode mode)
{
    /* 絶対アドレス call !foo */
    if (GET_CODE(x) == SYMBOL_REF)
        return true;

    /* ラベル call !L1 */
    if (GET_CODE(x) == LABEL_REF)
        return true;

    /* レジスタ間接 call ax */
    if (REG_P(x) && REGNO(x) == AX_REG)
        return true;

    /* MEM は絶対に禁止 */
    return false;
}
#endif
#if 0
static bool
rl78_fixed_condition_code_regs (unsigned int regno)
{
  return regno == REG_CC;
}

#undef TARGET_FIXED_CONDITION_CODE_REGS
#define TARGET_FIXED_CONDITION_CODE_REGS rl78_fixed_condition_code_regs

#endif


//#define SKIP_DEBUG

bool
is_next_one_label(rtx_insn *insn)
{
int inst_count = 0;
  rtx_insn *x;
  if (!reload_completed) return false;
#ifdef SKIP_DEBUG
  fprintf(stderr,"############################inst count %d 0 %d",inst_count,reload_completed); debug_rtx(insn);debug_rtx(JUMP_LABEL (insn));
#endif
  x = next_real_insn (insn);
  if (!x)
    return false;
#ifdef SKIP_DEBUG
  fprintf(stderr,"############################inst count %d 1",inst_count);debug_rtx(prev_real_insn(x));debug_rtx(x);  debug_rtx(JUMP_LABEL (insn));
  fprintf(stderr,"############################inst count %d 2\n",inst_count);
#endif
  /* ラベルが出るまで next_insn を進める */
  while (x && !LABEL_P (x))
  {
    if (INSN_P (x))
    {
     inst_count++;
#ifdef SKIP_DEBUG
     debug_rtx(x);
#endif
     if (inst_count > 1) return false;
     if (JUMP_P (x)) return false;
    }
#ifdef SKIP_DEBUG
    else
    {
      fputc('P',stderr);debug_rtx(x);
    }
#endif
    x = next_insn (x);
  }
#ifdef SKIP_DEBUG
  fprintf(stderr,"############################inst count %d ",inst_count);debug_rtx(x);
#endif
  if (inst_count != 1) return false;
  /* ラベルが branch の飛び先と一致するか */
#ifdef SKIP_DEBUG
  debug_rtx(x);
#endif
#ifdef SKIP_DEBUG
  if (x == JUMP_LABEL (insn))
    fprintf(stderr,"############################OK\n");
  else
    fprintf(stderr,"############################NG\n");
#endif
  return x == JUMP_LABEL (insn);
}

static machine_mode
rl78_select_cc_mode (enum rtx_code code, rtx x, rtx y)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s ",__FUNCTION__);
debug_rtx (x);
debug_rtx (y);
#endif
  switch (code)
    {
    case COMPARE:
      /* 比較命令（cmpw 等） → signed/unsigned 両方あり得る */
      /* ここは op0/op1 の型や、後続の分岐パターンで決める */
      return CCmode;  /* まずは CCmode ひとつでも可 */

    case PLUS:
    case MINUS:
      /* 加減算は CY/Z/S/OV を全部更新するので CCmode */
      return CCmode;

    default:
      return CCmode;
    }
}

#undef SELECT_CC_MODE
#define SELECT_CC_MODE rl78_select_cc_mode

#if 0
static bool
rl78_can_compare_p (enum rtx_code code,
                    machine_mode mode,
                    bool unordered_p ATTRIBUTE_UNUSED)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %d",__FUNCTION__,GET_MODE_NAME(mode),code);
#endif
  /* とりあえず整数だけに限定するならこんな感じ */
  if (!INTEGRAL_MODE_P (mode))
    return false;

  /* ネイティブに compare 命令があるのは HImode だけ、という前提 */
  return (mode == HImode);
}

#undef TARGET_CAN_COMPARE_P
#define TARGET_CAN_COMPARE_P rl78_can_compare_p
#endif

static int
rl78_register_move_cost (machine_mode mode,
                         reg_class_t from, reg_class_t to)
{
if (mode==HImode)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s ",__FUNCTION__);
#endif
if (from>=FIRST_PSEUDO_REGISTER)  from=PSW_REG;
if (to>=FIRST_PSEUDO_REGISTER)  to=PSW_REG;
#ifdef FUNC_DUMP
fprintf(stderr,"HI from %s to %s\n",names[from],names[to]);
#endif
#if 0
    if (from == PSW_REGS || to == PSW_REG) return 1000;
    if (to == SP_REG && from !=AX_REG) return 100;
    if (from==BC_REG && from == to) return 50;
    if (from==DE_REG && from == to) return 5;
    if (from==HL_REG && from == to) return 50;
    if (from==DE_REG && to == BC_REG) return 60;
#endif
   return 2;   /* 適当な小さい値（1〜4） */
}
if (mode==QImode)
{
#ifdef FUNC_DUMP
fprintf(stderr,"QI from %d to %d\n",from,to);
#endif
   return 20;
}
    return 50;   /* 適当な小さい値（1〜4） */
}

//#undef TARGET_REGISTER_MOVE_COST
//#define TARGET_REGISTER_MOVE_COST rl78_register_move_cost

static int
rl78_memory_move_cost (machine_mode mode, reg_class_t rclass, bool in)
{
  static const char *const names[] = {
    "ax", "bc", "de", "hl","sp","psw","pc","???"
  };
#if 0
char *mname;
    switch(mode)
    {
    case QImode: mname="QI";
    case HImode: mname="HI";
    case SImode: mname="SI";
    }
#endif
#ifdef FUNC_DUMP
fprintf(stderr,"%s memory %s %d %s\n",__FUNCTION__,GET_MODE_NAME(mode),rclass,in?"in":"out");
#endif
   if(mode==SImode) return 8;
   return 4;
}

//#undef TARGET_MEMORY_MOVE_COST
//#define TARGET_MEMORY_MOVE_COST rl78_memory_move_cost


//#define SECONDARY_RELOAD_DEBUG

static reg_class_t
_rl78_secondary_reload (bool in_p, rtx x,
                       reg_class_t rclass,
                       machine_mode mode,
                       secondary_reload_info *sri)
{
  unsigned regno;

#if 0//def FUNC_DUMP
fprintf(stderr,"%s %d %s %d %s\n",__FUNCTION__,in_p,GET_MODE_NAME(mode),reload_completed,reg_class_names[rclass]);
//debug_rtx(x);
#endif
  /* reg→reg は絶対に触らない */
  if (REG_P (x))
  {
    if (mode == QImode)
    {
      //return QI_REGS;
    }
    if (mode == HImode)
    {
      if(!in_p)
      if(REGNO(x) >= FIRST_PSEUDO_REGISTER)
      if (rclass == HI_REGS)
      {
        return NO_REGS; 
      }
      
    }
    return NO_REGS;
  }
  if (!MEM_P (x))
    return NO_REGS;
  //return NO_REGS;//2026/07/08

  /* reg→mem のときは何もしない */
  if (in_p)
  {
    if (mode == QImode)
    {
      if (rclass!=A_REGS)
        return A_REGS;
    }
    if (mode == HImode)
    {
      if (rclass!=AX_REGS)
        return AX_REGS;
    }
    return NO_REGS;
  }

  /* QImode の mem→reg は A を経由 */
  if (mode == QImode)
  {
    if (rclass!=A_REGS)
    {
       sri->icode = CODE_FOR_movqi;  /* movqi/movhi は後で自動選択される */
       return A_REGS;//A_REGS;
    }
  }

  /* HImode の mem→reg は AX を経由 */
  if (mode == HImode)
  {
    if (rclass!=AX_REGS)
    {
       sri->icode = CODE_FOR_movhi;  /* movqi/movhi は後で自動選択される */
       return AX_REGS;//AX_REGS;
    }
  }

  return NO_REGS;
}

static reg_class_t
rl78_secondary_reload (bool in_p, rtx x,
                       reg_class_t rclass,
                       machine_mode mode,
                       secondary_reload_info *sri)
{
reg_class_t ret;
  ret = _rl78_secondary_reload (in_p, x, rclass, mode, sri);
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d %s %d %s %s\n",__FUNCTION__,in_p,GET_MODE_NAME(mode),reload_completed,reg_class_names[rclass],reg_class_names[ret]);
debug_rtx(x);
#endif
 return ret;
}

#undef  TARGET_SECONDARY_RELOAD
#define TARGET_SECONDARY_RELOAD rl78_secondary_reload

bool
rl78_regno_ok_for_insn_base_p (int regno, rtx_insn* insn)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s ",__FUNCTION__,names[regno]);
debug_rtx(insn);
#endif
  return REGNO_OK_FOR_BASE_P(regno);
}

enum reg_class
rl78_mode_code_base_reg_class (machine_mode mode, addr_space_t as,
                              rtx_code outer_code, rtx_code index_code)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %s %s\n",__FUNCTION__,names[mode],GET_RTX_NAME(outer_code),GET_RTX_NAME(index_code));
#endif
return BASE_REG_CLASS;//GENERAL_REGS;
}

static void
rl78_fix_memmem (rtx_insn *insn)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s\n",__FUNCTION__);
#endif
    //rtx_insn *insn;
if (insn == NULL_RTX) return;
    //for (/*insn = get_insns ()*/; insn; insn = NEXT_INSN (insn))
    {
        rtx body = PATTERN (insn);
        debug_rtx(insn);
        debug_rtx(body);
#if 0
        if (!body) continue;
        if (GET_CODE (body) != SET)
            continue;
#endif

        rtx src = SET_SRC (body);
        fprintf(stderr,"src ");debug_rtx(src);
        if (MEM_P (src))
        {
            rtx addr = XEXP (src, 0);
            fprintf(stderr,"addr ");debug_rtx(addr);
            if (MEM_P (addr))
            {
                /* ここが mem(mem)。応急処置として分解する。 */

                /* 1) 内側の MEM を新しいレジスタにロード */
                rtx tmp = gen_reg_rtx (GET_MODE (addr));  /* HI など */
                fprintf(stderr,"tmp ");debug_rtx(tmp);
                emit_insn_before (gen_move_insn (tmp, addr), insn);

                /* 2) 元の insn を mem(tmp) に書き換える */
                XEXP (src, 0) = tmp;
            }
        }
    }
}

static void
rl78_split_memmem (rtx_insn *insn)
{
 if (insn == NULL_RTX) return;
//   rtx_insn *insn;
#ifdef FUNC_DUMP
fprintf(stderr,"%s\n",__FUNCTION__);
#endif

    for (/*insn = get_insns ()*/; insn; insn = NEXT_INSN (insn))
    {
        //fprintf(stderr,"insn ");debug_rtx (insn);
        if (!INSN_P (insn))
            continue;
        rtx body = PATTERN (insn);
        //fprintf(stderr,"body ");debug_rtx(body);
        if (!body) continue;
        if (GET_CODE (body) != SET)
            continue;

        rtx dst = SET_DEST (body);
        rtx src = SET_SRC (body);

//fprintf(stderr,"dst ");debug_rtx(dst);
//fprintf(stderr,"src ");debug_rtx(src);

        /* 1) ロード側: reg = mem(mem) */
        if (REG_P (dst) && MEM_P (src) && MEM_P (XEXP (src, 0)))
        {
        fprintf(stderr,"insn ");debug_rtx (insn);
            rtx inner = XEXP (src, 0);
            machine_mode mode = GET_MODE (inner);
            rtx tmp = gen_reg_rtx (mode);

            /* ループ用の next を先に保存しておく */
            rtx_insn *next = NEXT_INSN (insn);
        
            rtx_insn *newi = emit_insn_before (gen_move_insn (tmp, inner), insn);

           /* 追加したやつをその場でダンプするのは OK */
            debug_rtx (newi);           

            XEXP (src, 0) = tmp;

        fprintf(stderr,"insn ");debug_rtx (insn);
            /* ループは元の next に進める（追加分はこの周回ではスキップ） */
            insn = next;
//gcc_unreachable();

            continue;
        }

        /* 2) ストア側: mem(mem) = reg */
        if (MEM_P (dst) && MEM_P (XEXP (dst, 0)) && REG_P (src))
        {
            rtx inner = XEXP (dst, 0);
            machine_mode mode = GET_MODE (inner);
            rtx tmp = gen_reg_rtx (mode);

            /* ループ用の next を先に保存しておく */
            rtx_insn *next = NEXT_INSN (insn);
        
            rtx_insn *newi = emit_insn_before (gen_move_insn (tmp, inner), insn);

           /* 追加したやつをその場でダンプするのは OK */
            debug_rtx (newi);           

            XEXP (dst, 0) = tmp;

            /* ループは元の next に進める（追加分はこの周回ではスキップ） */
            insn = next;

           continue;
        }
    }
}

enum reg_class
rl78_insn_base_reg_class (rtx_insn *insn)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s ",__FUNCTION__);
debug_rtx(insn);
#endif
//rl78_split_memmem (insn);
return BASE_REG_CLASS;//GENERAL_REGS;
  if (insn == NULL_RTX) return BASE_REG_CLASS;
  rtx op = PATTERN (insn);
//debug_rtx(op);
  rtx op0,op1;
  rtx addr;
  bool set_flag=false;
  if (GET_CODE (op) == SET) set_flag=true;
  if (GET_CODE (op) == PARALLEL)
  {
    op0 = XVECEXP (op, 0, 0);
    //debug_rtx(op0);
    if (GET_CODE (op0) == SET) set_flag=true;
    op1 = XEXP (op0,0);
    addr = XEXP (op0,1);
  }
  else
  {
    op1 = XEXP (op,0);
    addr = XEXP (op,1);
  }
  if (REG_P (op1))
  {
//fputc('0',stderr);debug_rtx(op1);
      //if (REGNO(op1) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
       //if (REGNO(op1) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
       //if (REGNO(op1) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
       //if (REGNO(op1) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
       //return SPFPAP_REGS;
  }
  else
  if (MEM_P (op1))
  {
    rtx x0 = XEXP (op1, 0);
//fputc('0',stderr);debug_rtx(x0);
     if (REG_P (x0))
     {
         if (REGNO(x0) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x0) == FRAME_POINTER_REGNUM) return BASE_REG_CLASS;//FP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x0) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x0) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
         return BASE_REG_CLASS;
     }
     if (GET_CODE (x0) == PLUS)
     {
     rtx x1 = XEXP (x0, 0);
     rtx x2 = XEXP (x0, 1);
//debug_rtx(x1);
//debug_rtx(x2);
       if (REG_P(x1))
       {
         if (REGNO(x1) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
       }
    }
  }
//fputc('1',stderr);debug_rtx(addr);
  //if (!MEM_P (addr)) return BASE_REG_CLASS;
  if (GET_CODE (addr) == MINUS) set_flag=false;
  rtx x1 = XEXP (addr,0);
//fputc('2',stderr);debug_rtx(x1);
     if (REG_P (x1))
     {
#if 0
         if (REGNO(x1) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
         return BASE_REG_CLASS;
 #endif
    }
    if (MEM_P (x1))
    {
      rtx x0 = XEXP (x1, 0);
//fputc('2',stderr);debug_rtx(x0);
       if (REG_P (x0))
       {
           if (REGNO(x0) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x0) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x0) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x0) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
           return BASE_REG_CLASS;
       }
       if (GET_CODE (x0) == PLUS)
       {
       rtx x01 = XEXP (x0, 0);
       rtx x02 = XEXP (x0, 1);
//debug_rtx(x01);
//debug_rtx(x02);
         if (REG_P(x01))
         {
           if (REGNO(x01) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x01) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x01) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x01) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
         }
      }
       return BASE_REG_CLASS;
    }
    if (set_flag) return BASE_REG_CLASS;
  rtx x2 = XEXP (addr, 1);
//fputc('3',stderr);debug_rtx(x2);
    if (MEM_P (x2))
    {
      rtx x0 = XEXP (x2, 0);
//fputc('4',stderr);debug_rtx(x0);
       if (REG_P (x0))
       {
           if (REGNO(x0) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x0) == FRAME_POINTER_REGNUM) return BASE_REG_CLASS;//FP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x0) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x0) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
           return BASE_REG_CLASS;
       }
       if (GET_CODE (x0) == PLUS)
       {
       rtx x01 = XEXP (x0, 0);
       rtx x02 = XEXP (x0, 1);
//debug_rtx(x01);
//debug_rtx(x02);
         if (REG_P(x01))
         {
           if (REGNO(x01) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x01) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x01) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
           if (REGNO(x01) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
         }
      }
       return BASE_REG_CLASS;
    }
#if 0
  if (GET_CODE (x1) != PLUS) return BASE_REG_CLASS;
{
  rtx x1 = XEXP (x1, 0);
  rtx x2 = XEXP (x1, 1);
debug_rtx(x1);
debug_rtx(x2);
       if (REG_P(x1))
       {
         if (REGNO(x1) == STACK_POINTER_REGNUM) return SP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) == FRAME_POINTER_REGNUM) return FP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) == ARG_POINTER_REGNUM  ) return AP_REGS;//BASE_REG_CLASS;//NO_REGS;
         if (REGNO(x1) >= FIRST_PSEUDO_REGISTER) return SPFPAP_REGS;
       }
}
#endif
  return BASE_REG_CLASS;
}

enum reg_class
rl78_regno_reg_class (int regno)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d\n",__FUNCTION__,regno);
#endif
  if (regno >= FIRST_PSEUDO_REGISTER) return NO_REGS;
  if (regno == SP_REG) return SP_REGS;
  if (regno == PSW_REG) return PSW_REGS;
  if (regno == FP_REG) return FP_REGS;
  if (regno == AP_REG) return AP_REGS;
  if (regno == AX_REG) return HI_REGS;
  if (regno == BC_REG) return HI_REGS;
  if (regno == DE_REG) return HI_REGS;
  if (regno == HL_REG) return HI_REGS;
  if (regno == X_REG) return QI_REGS;
  if (regno == A_REG) return QI_REGS;
  if (regno == C_REG) return QI_REGS;
  if (regno == B_REG) return QI_REGS;
  if (regno == E_REG) return QI_REGS;
  if (regno == D_REG) return QI_REGS;
  if (regno == L_REG) return QI_REGS;
  if (regno == H_REG) return QI_REGS;
  return NO_REGS;
}
static int
rl78_register_priority (int regno)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %d\n",__FUNCTION__,regno);
#endif
    /* AX を最優先 */
    if (regno == AX_REG)
        return 200;

    if (regno == HL_REG)
        return 100;

    /* DE は低め */
    if (regno == DE_REG)
        return 80;

    if (regno == BC_REG)
        return 60;

    /* 他は普通 */
    return 40;
}

#undef TARGET_REGISTER_PRIORITY
#define TARGET_REGISTER_PRIORITY rl78_register_priority

// use push
bool
rl78_push_argument (unsigned int)
{
#if 1
  if (ARGS_GROW_DOWNWARD) gcc_unreachable();
  return false;
#else
  if (!ARGS_GROW_DOWNWARD) gcc_unreachable();
  return true; //use push
#endif
}

#undef  PUSH_ARGUMENT
#define PUSH_ARGUMENT rl78_push_argument

poly_int64
rl78_push_rounding (poly_int64 bytes)
{
  poly_int64 ret = ((bytes + PARM_BOUNDARY / 8 - 1) & (-PARM_BOUNDARY / 8));

//  unsigned long int ret = BYTES.to_constant();
//  ret = (((ret) + 1) & (unsigned long int)~1);
//fprintf(stderr,"###########################%ld\n",ret.to_constant());
  return ret;//(poly_int64)ret;//((BYTES+(poly_int64)1)/(poly_int64)2)*(poly_int64)2;
}


bool
rl78_modes_tieable_p (machine_mode mode1, machine_mode mode2)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %s\n",__FUNCTION__, GET_MODE_NAME(mode1), GET_MODE_NAME(mode2));
#endif
  if (mode1 == mode2) return true;
  if (mode1 == HImode && mode2 ==QImode) return true;
  if (mode1 == QImode && mode2 ==HImode) return true;
  return false;
}

/* reg <-> mem で同じハードレジスタを使っていたら false */
bool
_rl78_reg_mem_conflict_p (rtx reg, rtx mem)
{
  if (!REG_P (reg) || !MEM_P (mem))
    return false;

  int r = REGNO (reg);
  //int n = targetm.hard_regno_nregs (r, GET_MODE (reg));  /* QI=1, HI=2 */

#if 1
     rtx x1 = XEXP (mem, 0);
//debug_rtx(x1);
        switch(GET_CODE(x1))
        {
        case REG:
          if (REGNO(x1) == r) return true;
          break;
        case PLUS:
          {
            rtx base = XEXP (x1, 0);
            rtx off  = XEXP (x1, 1);
              if (!REG_P(base)) return false;
              if (REGNO(base) == r) return true;
         }
         break;
       case SYMBOL_REF: return false;
       default:
         return false;
       }
#else
  /* mem の中に reg と重なるハードレジスタがあるか？ */
  for (int i = 0; i < n; i++)
    {
      if (reg_overlap_mentioned_p (gen_rtx_REG (GET_MODE (reg), r + i), mem))
        return true;
    }
#endif
  return false;
}


bool
rl78_reg_mem_conflict_p (rtx op1, rtx op2)
{
//fprintf(stderr,"%s ",__FUNCTION__);
  if (CONST_INT_P (op2)) return false; 
  if (SYMBOL_REF_P (op2)) return false; 
  if (REG_P (op1) && REG_P (op2)) return false;
  if (MEM_P (op1) && MEM_P (op2)) return false;
  if (_rl78_reg_mem_conflict_p (op1, op2)) return true;
  if (_rl78_reg_mem_conflict_p (op2, op1)) return true;
  return false;
}

//#define PUSH_ROUNDING(BYTES) rl78_push_rounding(BYTES)
//(((BYTES) + 1) & (unsigned long int)~1)

#if 0
/* rl78.h or rl78.c あたり */

static bool
rl78_extra_constraint (rtx op, int c)
{
fprintf(stderr,"%s ",__FUNCTION__);
debug_rtx(op);
  switch (c)
    {
    case 'q':  /* 8bit レジスタクラス */
      
      return REG_P(op)
        /*&& REGNO_REG_CLASS(REGNO(op)) == QI_REGS*/;

    default:
      return false;
    }
}

#undef TARGET_EXTRA_CONSTRAINT
#define TARGET_EXTRA_CONSTRAINT rl78_extra_constraint
#endif

static bool
rl78_rtx_costs (rtx x, machine_mode mode, int outer_code, int opno,
                int *total, bool speed)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s %s %d %d %d %d ",__FUNCTION__,GET_MODE_NAME(mode),outer_code,opno,*total,speed);
       debug_rtx(x);
#endif
#if 0
  switch (GET_CODE (x))
    {
    case PLUS:
      // HL に対する +1 は安い
      if (//mode == HImode
          //&&
          CONST_INT_P (XEXP (x, 1))
          && INTVAL (XEXP (x, 1)) == 1
          && REG_P (XEXP (x, 0))
        )
        {
          *total = COSTS_N_INSNS (1);  // 1 命令相当
          return true;
        }
      break;
    default:
      break;

    }
#endif
#if 0
if (1/*INSN_P (x)*/)
  {
    rtx_insn *insn = as_a<rtx_insn *> (x);
    int code = INSN_CODE (insn);

        if (code != CODE_FOR_movhi_mem_reg) return false;
        debug_rtx(x);
        gcc_unreachable();
    if (code == CODE_FOR_xchw_ax_reg)
      {
        *total = COSTS_N_INSNS (10);
        return true;
      }
  }
#endif
  return false; // 他はデフォルト
}

static int
rl78_insn_cost (rtx_insn *insn, bool speed)
{
  rtx x = PATTERN (insn);
#ifdef FUNC_DUMP
fprintf(stderr,"%s speed=%s ",__FUNCTION__,speed?"true":"false");
  debug_rtx(x);
#endif
    int code = INSN_CODE (insn);

    switch (code)
    {
        case CODE_FOR_movhi_mem_reg:
        {
fprintf(stderr,"%d %d ",speed,reload_completed);
            if (!reload_completed) return COSTS_N_INSNS (10);
            //debug_rtx(x);
            rtx reg = XEXP (x, 1);
            //debug_rtx(reg);
            if (REG_P (reg) && REGNO (reg) == AX_REG) return COSTS_N_INSNS (1);
            //gcc_unreachable();
            return COSTS_N_INSNS (10);   // xchw は重い扱いにする
       }
#if 0
        case CODE_FOR_xchw_ax_reg:
            return COSTS_N_INSNS (3);   // xchw は重い扱いにする

        case CODE_FOR_incw_hl:
            return COSTS_N_INSNS (1);   // incw hl は軽い
#endif
        default:
            return 0; // デフォルトは length に任せる
    }
}

static int
rl78_dwarf2_frame_reg_out (int regnum, int *dw_regnum)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s regno=%d\n",__FUNCTION__,regnum);
#endif
  switch (regnum)
    {
    case SP_REG:
      *dw_regnum = SP_REG;
      return 1;

    /* 必要なら他のレジスタも */

    default:
      return 0;
    }
}

static
bool
_rl78_ax_safe_for_split_p (rtx_insn *insn)
{
    /* AX が死んでいるか？ */
    if (find_regno_note (insn, REG_DEAD, AX_REG))
        return true;

    /* AX が未使用か？ */
    if (find_regno_note (insn, REG_UNUSED, AX_REG))
        return true;

    /* GCC12+ の追加 NOTE */
    //if (find_regno_note (insn, REG_DEAD_INSN, AX_REG))
    //    return true;

    //if (find_regno_note (insn, REG_UNUSED_INSN, AX_REG))
    //    return true;

    /* どれにも該当しない → AX は live */
    return false;
}

bool
rl78_ax_safe_for_split_p (rtx_insn *insn)
{
    if (!reload_completed)
      return true;
   return !_rl78_ax_safe_for_split_p (insn);
}

static
bool
_rl78_bc_safe_for_split_p (rtx_insn *insn)
{
    /* AX が死んでいるか？ */
    if (find_regno_note (insn, REG_DEAD, BC_REG))
        return true;

    /* AX が未使用か？ */
    if (find_regno_note (insn, REG_UNUSED, BC_REG))
        return true;

    /* GCC12+ の追加 NOTE */
    //if (find_regno_note (insn, REG_DEAD_INSN, AX_REG))
    //    return true;

    //if (find_regno_note (insn, REG_UNUSED_INSN, AX_REG))
    //    return true;

    /* どれにも該当しない → AX は live */
    return false;
}

bool
rl78_bc_safe_for_split_p (rtx_insn *insn)
{
    if (!reload_completed)
      return true;
   return !_rl78_bc_safe_for_split_p (insn);
}

void
rl78_asm_file_start(void)
{
fputs ("\t.psize 0\n", asm_out_file);
}

static bool
rl78_scalar_mode_supported_p (scalar_mode mode)
{
#if 0
fprintf(stderr,"%s %s\n",__FUNCTION__,GET_MODE_NAME(mode));
#endif
    //if (mode == SImode || mode == DImode || mode == SFmode || mode == DFmode)
    //    return false;   /* ★ double を DFmode として扱わない */

    bool ret = default_scalar_mode_supported_p (mode);
#if 0
fprintf(stderr,"%s %s %s\n",__FUNCTION__,GET_MODE_NAME(mode),ret ? "true":"false");
#endif
  return ret;
}

#undef TARGET_SCALAR_MODE_SUPPORTED_P
#define TARGET_SCALAR_MODE_SUPPORTED_P rl78_scalar_mode_supported_p

void
rl78_init_expanders (void)
{
}

static bool
rl78_have_strub_support_for (tree)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s\n",__FUNCTION__);
#endif
gcc_unreachable();
    return false;
}

static void
rl78_no_unwind_emit (FILE *file, rtx_insn *insn)
{
    /* 何もしない */
}

static
bool
rl78_small_register_classes_for_mode_p (machine_mode mode)
{
#if 0
fprintf (stderr,
         "mode=%s GENERAL=%d\n",
         GET_MODE_NAME(mode),
         reg_class_size[GENERAL_REGS]);
#endif
  return true;
}

static reg_class_t
rl78_ira_change_pseudo_allocno_class (
  int regno,
  reg_class_t rclass,
  reg_class_t best_class)
{
#ifdef FUNC_DUMP
fprintf(stderr,"%s allocno=%d rclass=%s best_class=%s\n",
        __FUNCTION__,
        regno,
        reg_class_names[rclass],
        reg_class_names[best_class]);
#endif
//  if (regno >= FIRST_PSEUDO_REGISTER)
//    return Y_REGS;

  return rclass;
}

static void
rl78_reorg (void)
{
    //rl78_fix_memmem ();
}

struct /*GTY(())*/ machine_function
{
  bool is_interrupt;
  bool is_brk_interrupt;
  bool is_naked;
  bool is_saveall;
  int  vector_number;   /* -1: なし, 0..: ベクタ番号 */
};

#if 0
static struct machine_function *
rl78_mf (void)
{
  if (!cfun->machine)
    {
      cfun->machine = XCNEW (struct machine_function);

      /* 初期化 */
      ((struct machine_function *)cfun->machine)->is_interrupt = false;
      ((struct machine_function *)cfun->machine)->is_brk_interrupt = false;
      ((struct machine_function *)cfun->machine)->is_naked = false;
      ((struct machine_function *)cfun->machine)->is_saveall = false;
      ((struct machine_function *)cfun->machine)->vector_number = -1;
    }

  return (struct machine_function *) cfun->machine;
}

#define rl78_function_is_interrupt()      (rl78_mf()->is_interrupt)
#define rl78_function_is_brk_interrupt()  (rl78_mf()->is_brk_interrupt)
#define rl78_function_is_naked()          (rl78_mf()->is_naked)
#define rl78_function_is_saveall()        (rl78_mf()->is_saveall)
#define rl78_function_vector_number()     (rl78_mf()->vector_number)
#else
static struct machine_function rl78_cf;

static struct machine_function *
rl78_mf (void)
{
static int init = 0;
#ifdef FUNC_DUMP
fprintf(stderr,"%s\n",__FUNCTION__);
#endif
  if(init) return &rl78_cf;
  init =1;
  rl78_cf.is_interrupt     = false;
  rl78_cf.is_brk_interrupt = false;
  rl78_cf.is_naked         = false;
  rl78_cf.is_saveall       = false;
  rl78_cf.vector_number    = -1;
  return &rl78_cf;
}

//#define rl78_function_vector_number()     (rl78_cf.vector_number)
#endif

#define rl78_function_is_interrupt(decl)      (rl78_interrupt_function_p (decl))
#define rl78_function_is_brk_interrupt(decl)  (rl78_brk_interrupt_function_p (decl))
#define rl78_function_is_naked(decl)          (rl78_naked_function_p (decl))
#define rl78_function_is_saveall(decl)        (rl78_saveall_function_p (decl))

/* Returns true if the provided function has the specified attribute.  */
static inline bool
has_func_attr (const_tree decl, const char * func_attr)
{
  if (decl == NULL_TREE)
    decl = current_function_decl;

  return lookup_attribute (func_attr, DECL_ATTRIBUTES (decl)) != NULL_TREE;
}

/* Returns true if the provided function has the "interrupt" attribute.  */
static inline bool
rl78_interrupt_function_p (const_tree decl)
{
  return has_func_attr (decl, "interrupt");
}

/* Returns true if the provided function has the "brk_interrupt" attribute.  */
static inline bool
rl78_brk_interrupt_function_p (const_tree decl)
{
  return has_func_attr (decl, "brk_interrupt");
}

/* Returns true if the provided function has the "saveall" attribute.  */
static inline bool
rl78_saveall_function_p (const_tree decl)
{
  return has_func_attr (decl, "saveall");
}

/* Returns true if the provided function has the "naked" attribute.  */
static inline bool
rl78_naked_function_p (const_tree decl)
{
  return has_func_attr (decl, "naked");
}

/* Handle an attribute requiring a FUNCTION_DECL; arguments as in
   struct attribute_spec.handler.  */
static tree
rl78_handle_fndecl_attribute (tree *node, tree name,
			       tree args ATTRIBUTE_UNUSED,
			       int flags ATTRIBUTE_UNUSED,
			       bool *no_add_attrs)
{
  if (TREE_CODE (*node) != FUNCTION_DECL)
    {
      warning (OPT_Wattributes, "%qE attribute only applies to functions",
	       name);
      *no_add_attrs = true;
    }

  return NULL_TREE;
}

/* Handle an "eightbit_data" attribute; arguments as in
   struct attribute_spec.handler.  */
static tree
rl78_handle_saddr_attribute (tree *node, tree name,
				      tree args ATTRIBUTE_UNUSED,
				      int flags ATTRIBUTE_UNUSED,
				      bool *no_add_attrs)
{
  tree decl = *node;

  if (TREE_STATIC (decl) || DECL_EXTERNAL (decl))
    {
      set_decl_section_name (decl, ".saddr");
    }
  else
    {
      warning (OPT_Wattributes, "%qE attribute ignored",
	       name);
      *no_add_attrs = true;
    }

  return NULL_TREE;
}

static tree
rl78_handle_vector_attribute (tree * node,
			    tree   name,
			    tree   args,
			    int    flags ATTRIBUTE_UNUSED,
			    bool * no_add_attrs)
{
  gcc_assert (DECL_P (* node));
  gcc_assert (args != NULL_TREE);

  if (TREE_CODE (* node) != FUNCTION_DECL)
    {
      warning (OPT_Wattributes, "%qE attribute only applies to functions",
	       name);
      * no_add_attrs = true;
    }

  return NULL_TREE;
}

#if 0
const char *
rl78_function_section (tree decl, int reloc)
{
  if (rl78_function_vector_number () >= 0)
    {
      static char buf[32];
      sprintf (buf, ".vectors.%d", rl78_function_vector_number ());
      return buf;
    }

  /* 通常のテキストセクション */
  return ".text";
}
#endif

#undef  TARGET_ATTRIBUTE_TABLE
#define TARGET_ATTRIBUTE_TABLE		rl78_attribute_table

/* Table of RL78-specific attributes.  */
TARGET_GNU_ATTRIBUTES (rl78_attribute_table,
{
  /* { name, min_len, max_len, decl_req, type_req, fn_type_req,
       affects_type_identity, handler, exclude } */

  /* 割り込み属性 */
  { "interrupt",       0, 0, true,  false, false, false,
    rl78_handle_fndecl_attribute, NULL },

  { "brk_interrupt",   0, 0, true,  false, false, false,
    rl78_handle_fndecl_attribute, NULL },

  /* プロローグ／エピローグ抑制 */
  { "naked",           0, 0, true,  false, false, false,
    rl78_handle_fndecl_attribute, NULL },

  /* 全レジスタ保存 */
  { "saveall",         0, 0, true,  false, false, false,
    rl78_handle_fndecl_attribute, NULL },

  /* 割り込みベクタ番号指定 */
  { "vector",          1, 1, true,  false, false, false,
    rl78_handle_vector_attribute, NULL },

  /* SADDR 領域配置（変数属性） */
  { "saddr",           0, 0, false, false, false, false,
    rl78_handle_saddr_attribute, NULL }

//  { NULL,              0, 0, false, false, false, false,
//    NULL, NULL }
});

void
rl78_expand_prologue(void)
{
#if rtx_dump
fprintf(stderr,"prologue\n");

   for (int i=0;i<=HL_REG;i++)
   {
     //fprintf(stderr,"%s=%d\n",names[i],df_regs_ever_live_p (i)); 
   }

#endif
tree decl = current_function_decl;
  hl_push = false;
  saved_regs_size = 0;
  
rtx ax = gen_rtx_REG (HImode, AX_REG);
rtx bc = gen_rtx_REG (HImode, BC_REG);
rtx de = gen_rtx_REG (HImode, DE_REG);
rtx hl = gen_rtx_REG (HImode, HL_REG);

  if (rl78_function_is_naked (decl))
    return;

  /* saveall: AX, BC, DE, HL を保存 */
  if (rl78_function_is_saveall (decl))
    {
      /* AX push */
      emit_insn (gen_push (ax));saved_regs_size += 2;
      //emit_cfi_adjust_cfa_offset (2);
      //emit_cfi_offset (AX_REG, -2);

      /* BC push */
      emit_insn (gen_push (bc));saved_regs_size += 2;
      //emit_cfi_adjust_cfa_offset (2);
      //emit_cfi_offset (BC_REG, -4);

      /* DE push */
      emit_insn (gen_push (de));saved_regs_size += 2;
      //emit_cfi_adjust_cfa_offset (2);
      //emit_cfi_offset (DE_REG, -6);

      /* HL push */
      emit_insn (gen_push (hl));saved_regs_size += 2;
      hl_push = true;
      //emit_cfi_adjust_cfa_offset (2);
      //emit_cfi_offset (HL_REG, -8);
    }
  else
  if (rl78_function_is_interrupt(decl) || rl78_function_is_brk_interrupt(decl)) 
   {
     if (df_regs_ever_live_p (AX_REG) || df_regs_ever_live_p (A_REG) || df_regs_ever_live_p (X_REG))
        {
          emit_insn (gen_push (ax));saved_regs_size += 2;
        }
     if (df_regs_ever_live_p (BC_REG) || df_regs_ever_live_p (B_REG) || df_regs_ever_live_p (C_REG))
        {
          emit_insn (gen_push (bc));saved_regs_size += 2;
        }
     if (df_regs_ever_live_p (DE_REG) || df_regs_ever_live_p (D_REG) || df_regs_ever_live_p (E_REG))
        {
          emit_insn (gen_push (de));saved_regs_size += 2;
        }
     if (df_regs_ever_live_p (HL_REG) || df_regs_ever_live_p (H_REG) || df_regs_ever_live_p (L_REG))
        {
          emit_insn (gen_push (hl));saved_regs_size += 2;
          hl_push = true;
        }
   }
rtx sp = gen_rtx_REG (HImode, STACK_POINTER_REGNUM);
rtx fp = gen_rtx_REG (HImode, FRAME_POINTER_REGNUM);
  if (STACK_POINTER_REGNUM != FRAME_POINTER_REGNUM)
  if (frame_pointer_needed)
  {
#if 1
debug_rtx(sp);
debug_rtx(fp);
    emit_move_insn (ax, sp);
    emit_move_insn (fp, ax);
	error ("use -fomit-frame-pointer");
#else
	error ("use -fomit-frame-pointer");
	if (1)//!hl_push)
    {
      emit_insn (gen_push (fp));
      saved_regs_size += 2;
      hl_push = true;
    }
#endif      
  }

  //locals_size = - min_offset;
  min_offset = 0;//rl78_compute_locals_size ();
  spill_size = get_frame_size();
  outgoing_size   = crtl->outgoing_args_size;

  //fprintf(stderr,"locals_size = %d\n",locals_size);
  
  total_frame_size = saved_regs_size /*+ locals_size*/  + outgoing_size + spill_size;
//fprintf(stderr,"prologue locals_size = %d outgoing_size = %d spill_size = %d\n",locals_size,outgoing_size,spill_size);
  if (0)//total_frame_size > 32760)
  {
      error ("total size of local objects %d exceeds maximum 32640",
             total_frame_size);
  }

  if (total_frame_size > 0)
  {
    if(total_frame_size > 255)
      emit_insn (gen_subhi3_sp_256 (GEN_INT (total_frame_size)));
    else
      emit_insn (gen_subhi3_sp (GEN_INT (total_frame_size)));
  }

  if (STACK_POINTER_REGNUM != FRAME_POINTER_REGNUM)
  if (frame_pointer_needed)
  {
    //emit_insn (gen_rl78_movw_rr_rr (fp, sp));//emit_move_insn (fp, sp);
  }
  
}

void
rl78_expand_epilogue (void)
{
#if rtx_dump
fprintf(stderr,"epilogue\n");
#endif
tree decl = current_function_decl;

#if 0
   for (int i=0;i<=HL_REG;i++)
   {
     fprintf(stderr,"%s=%d\n",names[i],df_regs_ever_live_p (i)); 
   }
#endif


  if (rl78_function_is_naked (decl))
    return;

  if (total_frame_size > 0)
  {
    if(total_frame_size > 255)
      emit_insn (gen_addhi3_sp_256 (GEN_INT (total_frame_size)));
    else
      emit_insn (gen_addhi3_sp (GEN_INT (total_frame_size)));
  }

  if (STACK_POINTER_REGNUM != FRAME_POINTER_REGNUM)
  if (frame_pointer_needed)
  {
#if 0
  rtx fp = gen_rtx_REG (HImode, FRAME_POINTER_REGNUM);

    if (1)//hl_push)
    {
      emit_insn (gen_pop (fp));
      hl_push = false;
    }
 #endif
  }


rtx ax = gen_rtx_REG (HImode, AX_REG);
rtx bc = gen_rtx_REG (HImode, BC_REG);
rtx de = gen_rtx_REG (HImode, DE_REG);
rtx hl = gen_rtx_REG (HImode, HL_REG);

  if (rl78_function_is_saveall (decl))
    {
      /* HL pop */
      if (hl_push) 
      {
        emit_insn (gen_pop (hl));
        hl_push = false;
      }
      //emit_cfi_adjust_cfa_offset (-2);

      /* DE pop */
      emit_insn (gen_pop (de));
      //emit_cfi_adjust_cfa_offset (-2);

      /* BC pop */
      emit_insn (gen_pop (bc));
      //emit_cfi_adjust_cfa_offset (-2);

      /* AX pop */
      emit_insn (gen_pop (ax));
      //emit_cfi_adjust_cfa_offset (-2);
    }
  else
  if (rl78_function_is_interrupt(decl) || rl78_function_is_brk_interrupt(decl)) 
    {
#if 0
   for (int i=0;i<=HL_REG;i++)
   {
     fprintf(stderr,"%s=%d\n",names[i],df_regs_ever_live_p (i)); 
   }
#endif

     if (df_regs_ever_live_p (HL_REG) || df_regs_ever_live_p (H_REG) || df_regs_ever_live_p (L_REG))
        {
          if (hl_push) 
          {
            emit_insn (gen_pop (hl));
            hl_push = false;
          }
        }
     if (df_regs_ever_live_p (DE_REG) || df_regs_ever_live_p (D_REG) || df_regs_ever_live_p (E_REG))
        {
          emit_insn (gen_pop (de));
        }
     if (df_regs_ever_live_p (BC_REG) || df_regs_ever_live_p (B_REG) || df_regs_ever_live_p (C_REG))
        {
          emit_insn (gen_pop (bc));
        }
     if (df_regs_ever_live_p (AX_REG) || df_regs_ever_live_p (A_REG) || df_regs_ever_live_p (X_REG))
        {
          emit_insn (gen_pop (ax));
        }
    }
  if (rl78_function_is_interrupt(decl))
    emit_jump_insn (gen_interrupt_return ());
  else
  if (rl78_function_is_interrupt(decl))
    emit_jump_insn (gen_brk_interrupt_return ());
  else
    emit_jump_insn (gen_return ());
}

typedef struct /*GTY(())*/ rl78_stack_offsets
{
  int saved_args;	/* ARG_POINTER_REGNUM.  */
  int frame;		/* ARM_HARD_FRAME_POINTER_REGNUM.  */
  int saved_regs;
  int soft_frame;	/* FRAME_POINTER_REGNUM.  */
  int locals_base;	/* THUMB_HARD_FRAME_POINTER_REGNUM.  */
  int outgoing_args;	/* STACK_POINTER_REGNUM.  */
  unsigned int saved_regs_mask;
}
rl78_stack_offsets;

static void
rl78_compute_frame_layout (void)
{
  struct rl78_stack_offsets *offsets;
  unsigned long func_type;
  int saved;
  int core_saved;
  HOST_WIDE_INT frame_size;
  int i;

  //offsets = &cfun->machine->stack_offsets;

  /* Initially this is the size of the local variables.  It will translated
     into an offset once we have determined the size of preceding data.  */
  frame_size = get_frame_size ();

  /* Space for variadic functions.  */
  //offsets->saved_args = crtl->args.pretend_args_size;

  /* In Thumb mode this is incorrect, but never used.  */
#if 0
  offsets->frame
    = (offsets->saved_args
       /*+ arm_compute_static_chain_stack_bytes ()*/
       + (frame_pointer_needed ? 2 : 0));
#endif
#ifdef FUNC_DUMP
fprintf(stderr,"%s %ld %d %d\n",__FUNCTION__, frame_size,crtl->args.pretend_args_size,(frame_pointer_needed ? 2 : 0));
#endif
}


#include "opts.h"

void
rl78_option_override (void)
{
  /* CPU に応じて capability を設定 */
  switch (rl78_cpu_type)
    {
    case CPU_G10:
      rl78_has_mul = 0;   /* G10 は MUL 無し */
      break;

    case CPU_G13:
      rl78_has_mul = 1;   /* G13 は MULU のみ */
      break;

    case CPU_G14:
      rl78_has_mul  = 1;
      rl78_has_mulh = 1;   /* G14 は MULH/MULHU あり */
      break;

    default:
      rl78_has_mul = 1;
      //rl78_has_mulh = 1;
      break;
    }
  /* ほかの設定があればそのまま残して… */

  /* RTL DSE はまだ RL78 の call 形式と噛み合っていないので殺す */
  //flag_dse = 0;   /* dse1/dse2 を無効化 */
  if (!optimize)
  {
    //optimize=1;//SET_OPTION_IF_UNSET (&global_options, &global_options_set, optimize, 1);
    //gcc_unreachable();
  }
  //fprintf(stderr,"reg_class_size %d\n",reg_class_size[GENERAL_REGS]);
  
  if (!OPTION_SET_P (flag_omit_frame_pointer))
    flag_omit_frame_pointer = 1;

//struct machine_function *mf = rl78_mf();
}

#undef TARGET_SMALL_REGISTER_CLASSES_FOR_MODE_P
#define TARGET_SMALL_REGISTER_CLASSES_FOR_MODE_P rl78_small_register_classes_for_mode_p //hook_bool_mode_true

#undef TARGET_MACHINE_DEPENDENT_REORG
#define TARGET_MACHINE_DEPENDENT_REORG rl78_reorg


#undef LEGITIMIZE_RELOAD_ADDRESS
#define LEGITIMIZE_RELOAD_ADDRESS rl78_legitimize_reload_address 

#if 1
#undef TARGET_ASM_UNWIND_EMIT
#define TARGET_ASM_UNWIND_EMIT rl78_no_unwind_emit

#undef TARGET_HAVE_STRUB_SUPPORT_FOR
#define TARGET_HAVE_STRUB_SUPPORT_FOR rl78_have_strub_support_for

#undef TARGET_EXCEPT_UNWIND_INFO
#define TARGET_EXCEPT_UNWIND_INFO sjlj_except_unwind_info  /* か、DW2_UNWIND_NONE 相当 */

#undef TARGET_UNWIND_TABLES_DEFAULT
#define TARGET_UNWIND_TABLES_DEFAULT false

#undef TARGET_EH_RETURN
#define TARGET_EH_RETURN false
#endif

#undef TARGET_RETURN_IN_MEMORY
#define TARGET_RETURN_IN_MEMORY rl78_return_in_memory

#undef TARGET_ASM_FILE_START
#define TARGET_ASM_FILE_START rl78_asm_file_start

#undef DWARF2_FRAME_REG_OUT
#define DWARF2_FRAME_REG_OUT rl78_dwarf2_frame_reg_out

#undef TARGET_OPTION_OVERRIDE
#define TARGET_OPTION_OVERRIDE rl78_option_override

//#undef TARGET_RTX_COSTS
//#define TARGET_RTX_COSTS rl78_rtx_costs

//#undef TARGET_INSN_COST
//#define TARGET_INSN_COST rl78_insn_cost

#undef TARGET_MODES_TIEABLE_P
#define TARGET_MODES_TIEABLE_P rl78_modes_tieable_p

#undef TARGET_CAN_ELIMINATE
#define TARGET_CAN_ELIMINATE rl78_can_eliminate 

#undef TARGET_LEGITIMATE_ADDRESS_P
#define TARGET_LEGITIMATE_ADDRESS_P rl78_legitimate_address_p

#undef TARGET_LEGITIMIZE_ADDRESS
#define TARGET_LEGITIMIZE_ADDRESS rl78_legitimize_address

#undef TARGET_DELEGITIMIZE_ADDRESS
#define TARGET_DELEGITIMIZE_ADDRESS rl78_delegitimize_address
//#undef TARGET_LRA_P
//#define TARGET_LRA_P  hook_bool_void_false

#undef TARGET_CUSTOM_FUNCTION_DESCRIPTORS
#define TARGET_CUSTOM_FUNCTION_DESCRIPTORS 0

#undef TARGET_CC_MODE
#define TARGET_CC_MODE rl78_cc_mode

#undef  TARGET_FUNCTION_ARG
#define TARGET_FUNCTION_ARG rl78_function_arg

#undef  TARGET_FUNCTION_ARG_ADVANCE
#define TARGET_FUNCTION_ARG_ADVANCE rl78_function_arg_advance

#undef TARGET_CAN_CHANGE_MODE_CLASS
#define TARGET_CAN_CHANGE_MODE_CLASS rl78_can_change_mode_class

#undef TARGET_MODE_REP_EXTENDED
#define TARGET_MODE_REP_EXTENDED rl78_mode_rep_extended

/* フック登録 */

#undef TARGET_FUNCTION_VALUE
#define TARGET_FUNCTION_VALUE rl78_function_value

#undef TARGET_FUNCTION_VALUE_REGNO_P
#define TARGET_FUNCTION_VALUE_REGNO_P rl78_function_value_regno_p

#undef TARGET_GET_RAW_RESULT_MODE
#define TARGET_GET_RAW_RESULT_MODE rl78_get_reg_raw_mode

#undef TARGET_LIBCALL_VALUE
#define TARGET_LIBCALL_VALUE rl78_libcall_value

#undef TARGET_LEGITIMATE_ADDRESS_P
#define TARGET_LEGITIMATE_ADDRESS_P rl78_legitimate_address_p

//#undef TARGET_CPU_CPP_BUILTINS
//#define TARGET_CPU_CPP_BUILTINS rl78_cpu_cpp_builtins

#ifndef IN_LIBGCC2
#undef  TARGET_HARD_REGNO_MODE_OK
#define TARGET_HARD_REGNO_MODE_OK rl78_hard_regno_mode_ok
#endif

#undef  TARGET_HARD_REGNO_NREGS
#define TARGET_HARD_REGNO_NREGS rl78_hard_regno_nregs

#undef TARGET_CLASS_MAX_NREGS
#define TARGET_CLASS_MAX_NREGS rl78_class_max_nregs

#undef TARGET_IRA_CHANGE_PSEUDO_ALLOCNO_CLASS
#define TARGET_IRA_CHANGE_PSEUDO_ALLOCNO_CLASS rl78_ira_change_pseudo_allocno_class

//#undef TARGET_INIT_CUMULATIVE_ARGS
//#define TARGET_INIT_CUMULATIVE_ARGS rl78_init_cumulative_args

#undef TARGET_FUNCTION_ARG
#define TARGET_FUNCTION_ARG rl78_function_arg

//#undef TARGET_CALLER_SAVE
//#define TARGET_CALLER_SAVE false

#undef TARGET_CANNOT_SUBREG_CLOBBER
#define TARGET_CANNOT_SUBREG_CLOBBER rl78_cannot_subreg_collapse

//#undef  TARGET_SETJMP_PRESERVES_NONVOLATILE_REGS_P
//#define TARGET_SETJMP_PRESERVES_NONVOLATILE_REGS_P hook_bool_void_true

#undef TARGET_COMPUTE_FRAME_LAYOUT
#define TARGET_COMPUTE_FRAME_LAYOUT rl78_compute_frame_layout

/* 最後に TARGET_INITIALIZER */
struct gcc_target targetm = TARGET_INITIALIZER;



