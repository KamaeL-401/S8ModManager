
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_14000f740(void)

{
  longlong unaff_GS_OFFSET;
  
  if (*(int *)(**(longlong **)(unaff_GS_OFFSET + 0x58) + 4) < _DAT_142e98be8) {
    FUN_141228924(&DAT_142e98be8);
    if (_DAT_142e98be8 == -1) {
      _DAT_142e98bd8 = 0;
      _DAT_142e98be0 = 6;
      FUN_141228cf0(FUN_141fa7b80);
      FUN_1412288c4(&DAT_142e98be8);
      return &DAT_142e98bd8;
    }
  }
  return &DAT_142e98bd8;
}

