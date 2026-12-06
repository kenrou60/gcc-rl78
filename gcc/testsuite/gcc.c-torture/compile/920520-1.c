/* { dg-do compile } */
/* { dg-skip-if "" { pdp11-*-* rl78-*-* } } */
/* { dg-additional-options "-std=gnu89" } */

f(){asm("%0"::"r"(1.5F));}g(){asm("%0"::"r"(1.5));}
