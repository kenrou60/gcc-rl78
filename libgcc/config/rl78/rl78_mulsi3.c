union SI
{
unsigned long  si;
unsigned short hi[2];
unsigned char  qi[4];
};

void
__mulsi3 (unsigned long *retptr, unsigned long a, union SI b)
{

  unsigned short bit=32;

  for (bit/*=32*/; b.si && bit; bit--)
    {
      if (b.qi[0] & 1)
        *retptr += a;
      a <<= 1;
      b.si >>= 1;
    }
}

