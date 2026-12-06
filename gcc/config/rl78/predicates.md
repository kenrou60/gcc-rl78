(define_predicate "rl78_hl_operand"
  (match_code "reg")
{
  /* 疑似レジスタは OK（expand〜reload 中は全部これ） */
  if (REGNO (op) >= FIRST_PSEUDO_REGISTER)
    return true;

  /* ハードレジスタなら HL だけ許可 */
  return REGNO (op) == RL78_HL_REGNUM;
})

