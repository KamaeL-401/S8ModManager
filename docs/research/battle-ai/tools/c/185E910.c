
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14185e910(longlong param_1)

{
  longlong lVar1;
  undefined1 auStack_88 [32];
  undefined8 uStack_68;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined **ppuStack_20;
  ulonglong uStack_18;
  
  uStack_68 = 0xfffffffffffffffe;
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_88;
  FUN_141388c90(0x142edbb60);
  FUN_14185bc50(*(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x68),
                *(undefined8 *)(**(longlong **)(param_1 + 0x18) + 0x60));
  FUN_1400eca90(*(undefined8 *)(param_1 + 0x10),5);
  lVar1 = FUN_14000f0b0();
  uStack_50 = *(undefined8 *)(lVar1 + 0x48);
  puStack_58 = &UNK_142699478;
  ppuStack_20 = &puStack_58;
  FUN_1400b1bc0();
  FUN_14150fd70();
  if (ppuStack_20 != (undefined **)0x0) {
    (**(code **)(*ppuStack_20 + 0x20))
              (ppuStack_20,CONCAT71((int7)((ulonglong)&puStack_58 >> 8),ppuStack_20 != &puStack_58))
    ;
  }
  FUN_141389340(0x142edbb60);
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_88);
  return;
}

