void __udivmodhi4(unsigned short *retptr,unsigned short num, unsigned short den,unsigned short modwanted);

void
__modhi3(short *retptr, short _num, short _den)
{
unsigned short neg;
//short den;
//short num;
  __asm__ volatile (
                  "\n"
                  ";void\n"
                  ";modhi3(\n"
                  ";unsigned short *retptr,\n"
                  ";unsigned short num,\n"
                  ";unsigned short den)\n"
                  ";return = [sp+10]\n"
                  ";retptr = %0\n"
                  ";_num   = %1\t\n"
                  ";_den   = %2\t\n"
		  //";num    = %3\t\n"
		  //";den    = %4\t\n"
		  ";neg    = %5\t\n"
		  "\t"
	"clrw	bc\n\t"	
	"movw	ax, %2\n\t"
	"cmpw	ax, #0\n\t"
	"bz	$.zero_div\n\t"
	"bh	$.den_plus\n\t"
	"movw	de, ax\n\t"
	"clrw	ax\n\t"
	"subw	ax, de\n\t"
	"movw	%2, ax\n\t"
	"oneb	c\n"
".den_plus:\n\t"
	"movw	ax, %1\n\t"
	"cmpw	ax, #0\n\t"
	"bh	$.num_plus\n\t"
	"movw	hl,ax\n\t"
	"clrw	ax\n\t"
	"subw	ax, hl\n\t"
	"movw	%1, ax\n\t"
	"oneb	a\n\t"
	"xor	a, c\n\t"
	"mov	c, a\n"
".num_plus:\n"
".zero_div:\n\t"
	"movw	ax, bc\n\t"
	"movw	%5, ax\n\t"
                  :"=m"(retptr)
                  :"m"(_num),"m"(_den),"m"(_num),"m"(_den),"m"(neg)
		  );

 __udivmodhi4(retptr, _num, _den, 1);

 __asm__ volatile (
		  "\n"
                  ";return = [sp+10]\n"
                  ";retptr = %0\n"
                  //";_num   = %1\t\n"
                  //";_den   = %2\t\n"
                  //";num    = %3\t\n"
                  //";den    = %4\t\n"
                  ";neg    = %5\t\n"
	"\t"
	"movw	ax, %0\n\t"
	"movw	hl, ax\n\t"
	"movw	ax, %5\n\t"
	"cmp0	x\n\t"
	"movw	ax, [hl]\n\t"
	"bz	$.not_neg\n\t"
	"clrw	bc\n\t"
	"xchw	ax, bc\n\t"
	"subw	ax, bc\n\t"
	"movw	[hl], ax\n"
".not_neg:\n\t"
                  :"=m"(retptr)
                  :"m"(_num),"m"(_den),"m"(_num),"m"(_den),"m"(neg)
                  );
}

