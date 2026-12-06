void __udivmoddi4(unsigned long long *retptr,unsigned long long num, unsigned long long den,unsigned short modwanted);

void
__udivdi3(unsigned long long *retptr,unsigned long long num, unsigned long long den)
{
  __asm__ volatile (
                  "\n"
                  ";void\n"
                  ";udivhi3(\n"
                  ";unsigned long long *retptr,\n"
                  ";unsigned long long num,\n"
                  ";unsigned long long den)\n"
                  ";return = [sp+2]\n"
                  ";retptr = %0\n"
                  ";num    = %1\t\n"
                  ";den    = %2\t\n"
                  :"=m"(retptr)
                  :"m"(num),"m"(den)
		  );

  __udivmoddi4(retptr, num, den, 0);
}

