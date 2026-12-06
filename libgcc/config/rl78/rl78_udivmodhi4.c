/* Copyright (C) 2000-2026 Free Software Foundation, Inc.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free
Software Foundation; either version 3, or (at your option) any later
version.

GCC is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
for more details.

Under Section 7 of GPL version 3, you are granted additional
permissions described in the GCC Runtime Library Exception, version
3.1, as published by the Free Software Foundation.

You should have received a copy of the GNU General Public License and
a copy of the GCC Runtime Library Exception along with this program;
see the files COPYING3 and COPYING.RUNTIME respectively.  If not, see
<http://www.gnu.org/licenses/>.  */

#if 1
void
__udivmodhi4(unsigned short *retptr,unsigned short num, unsigned short den,unsigned short modwanted)
{
  __asm__ volatile (
		  "\n"
		  ";void\n"
		  ";udivmodhi4(\n"
		  ";unsigned short *retptr,\n"
		  ";unsigned short num,\n"
		  ";unsigned short den,\n"
		  ";unsigned short modwanted)\n"
                  ";return = [sp+0]\n"
                  ";retptr = [sp+2]\t%0\n"
                  ";num    = [sp+4]\t%1\thl\n"
                  ";den    = [sp+6]\t%2\tde\n"
                  ";flag   = [sp+8]\t%3\n\t"
	"movw	ax, %1\n\t"
	"movw	hl, ax	;num\n\t"
	"onew	bc	;bit\n\t"
	"clrw	ax\n\t"
	"movw	%1, ax	;ret\n\t"
	"movw	ax, %2\n\t"
	"movw	de, ax	;den\n\t"
	"cmpw	ax, #0\n\t"
	"bnz	$.loop\n\t"
	"clrw	ax\n\t"
	"movw	hl, ax\n\t"
	"br	$.end\n"
".loop:\n\t"
	"cmpw	ax, hl ; if (de < hl) → C=1\n\t"
	"bc	$.next\n\t"
	"movw	ax, bc\n\t"
	"or	a, x\n\t"
	"bnz	$.next\n\t"
	"mov	a, d\n\t"
	"and	a,#128\n\t"
	"bnz	$.exit\n"
".next:\n\t"
	"shlw	bc, 1\n\t"
	"movw	ax, de\n\t"
	"shlw	ax, 1\n\t"
	"movw	de,ax\n\t"
	"br	$.loop\n"
".exit:\n\t"
	"movw	ax, bc\n\t"
	"or	a, x\n\t"
	"bz	$.end\n"
".loop1:\n\t"
	"movw	ax, hl\n\t"
	"subw	ax, de\n\t"
	"bc	$.skip_carry\n\t"
	"movw	hl, ax\n\t"
	"movw	ax, %1\n\t"
	"xch	a, x\n\t"
	"or	a, c\n\t"
	"xch	a, x\n\t"
	"or	a, b\n\t"
	"movw	%1, ax\n"
".skip_carry:\n\t"
	"movw	ax, de\n\t"
	"shrw	ax, 1\n\t"
	"movw	de, ax\n\t"
	"movw	ax, bc\n\t"
	"shrw	ax, 1\n\t"
	"movw	bc, ax\n\t"
	"bnc	$.loop1\n"
".end:\n\t"
	"movw	ax,hl\n\t"
	"movw	de,ax\n\t"
	"mov	a, %3\n\t"
	"cmp0	a\n\t"
	"movw	ax, %0\n\t"
	"movw	hl, ax\n\t"
	"movw	ax, de\n\t"
	"sknz\n\t"
	"movw	ax, %1\n\t"
	"movw	[hl], ax\n\t"
                  :"=m"(retptr)
                  :"m"(num),
                   "m"(den),
                   "m"(modwanted)
	);
}
#endif
#if 0
void
__udivmodhi4(unsigned short *res, unsigned short num, unsigned short den, short modwanted)
{
  unsigned short bit = 1;
  *res = 0;

  while (den < num && bit && !(den & (1L<<15)))
    {
      den <<=1;
      bit <<=1;
    }
  while (bit)
    {
      if (num >= den)
	{
	  num -= den;
	  *res |= bit;
	}
      bit >>=1;
      den >>=1;
    }
  if (modwanted) *res = num;
}
#endif
#if 0
void
udivmodhi4(unsigned short *res, unsigned short hl, unsigned short de, short modwanted)
{
unsigned short bc = 1;
unsigned short ret;
  ret=0;
  while(1)
  {
    ax = hl;
    if (ax <= de)
    {
      ax = bc;
      if (ax == 0)
      {
        de = ax;
        if ((ax & 0x8000) == 0)break;
      }
    }
    ax = de;
    ax <<= 1;
    de = ax;
    bc <<= 1;
  }
  while(1)
  {
    ax = bc;
    if (!ax) break;
    ax = hl;
    ax -= de;
    if (carry)
    {
    }
    else
    {
       hl = ax;
       ax = ret;
       ax |= bc;
       ret = ax;
    }
    bc >>= 1;
    ax = de;
    ax >>= 1;
    de = ax;
  }
  hl = de
  ax = modwanted;
  if (ax) {ax = de;} else {ax = ret;}
  *res = ax;
}
#endif

