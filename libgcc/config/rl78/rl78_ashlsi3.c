
union SI
{
unsigned long  si;
unsigned short hi[2];
unsigned char  qi[4];
};

void
__ashlsi3 (unsigned long *retptr, union SI u, unsigned char b)
{
  __asm__ volatile (
                  "\n"
                  ";void\n"
                  ";ashlsi3(\n"
                  ";unsigned long *retptr,\n"
		  ";unsigned long u\n"
                  ";unsigned char b)\n"
                  ";return    = [sp+?]\n"
                  ";retptr    = %0\n"
                  ";u         = %1\n"
                  ";b         = %2\n"
		  ";u.hi[0]   = %3\n"
		  ";u.hi[1]   = %4\n"
		"\t"
        "movw	ax, %2\n\t"
        "movw	hl, ax\n\t"
	"movw	ax, %4\n\t"
	"movw	bc, ax\n\t"
	"movw	ax, %3\n\t"
	"dec	l\n\t"
	"bz	$.once\n\t"
	"inc	l\n\t"
	"bz	$.exit\n\t"
	"dec	l\n"
"1:\n\t"
	"shlw	ax, 1\n\t"
	"rolwc	bc, 1\n\t"
	"dec	l\n\t"
	"bnz	$1b\n"
".once:\n\t"
	"shlw	ax, 1\n\t"
	"rolwc	bc, 1\n"
".exit:\n\t"
	"xchw	ax, hl\n\t"
        "movw	ax, %0\n\t"
        "movw	de, ax\n\t"
	"xchw	ax, hl\n\t"
	"movw	[de], ax\n\t"
	"movw	ax, bc\n\t"
	"movw	[de+2], ax\n\t"
	
                  :"=m"(retptr)
                  :"m"(u),"m"(b),"m"(u.hi[0]),"m"(u.hi[1])
                  );

}

