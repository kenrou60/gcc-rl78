
void
__subdi3(unsigned long long *retptr,unsigned long long a,unsigned long long b)
{
  __asm__ volatile (
                  ";__subdi(unsigned long long *retptr,unsigned long long a,unsigned long long b)\n\t"
		  ";return = [sp]\n\t"
		  ";retptr = [sp+2]\t%0\n\t"
                  ";a      = [sp+4]\t%1\n\t"
                  ";b      = [sp+12]\t%2\n\t"
	"movw	ax, %0\n\t"
	"movw	de, ax\n\t"
        "movw	ax, [de]\n\t"
	"movw	de, ax\n\t"
        "movw	hl, sp\n\t"
	"movw	ax, [sp+4]\n\t"
	"subw	ax, [hl+12]\n\t"
	"movw	[de], ax\n\t"

	"movw	ax, [sp+6]\n\t"
	"sknc\n\t"
	"decw	ax\n\t"
	"subw	ax, [hl+14]\n\t"
        "movw	[de+2], ax\n\t"

        "movw   ax, [sp+8]\n\t"
        "sknc\n\t"
        "decw   ax\n\t"
        "subw   ax, [hl+16]\n\t"
        "movw   [de+4], ax\n\t"
 
        "movw   ax, [sp+10]\n\t"
        "sknc\n\t"
        "decw   ax\n\t"
        "subw   ax, [hl+18]\n\t"
        "movw   [de+6], ax\n\t"

                  :"=m"(retptr)
                  :"m"(a),"m"(b)
                   );
}
