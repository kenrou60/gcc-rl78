#ifndef RL78_OPTS_H
#define RL78_OPTS_H

enum rl78_cpu_types {
  CPU_GENERIC,
  CPU_G10,
  CPU_G13,
  CPU_G14,
//  CPU_G1E,
//  CPU_G1F,
  /* 必要なだけ増やす */
};

enum rl78_mul_types
{
  MUL_NONE,
  MUL_G13,
  MUL_G14,
//  MUL_UNINIT
};

#endif

