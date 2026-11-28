
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_141b48190(longlong param_1)

{
  longlong lVar1;
  uint uVar2;
  uint uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  int aiStackX_8 [2];
  int aiStackX_10 [2];
  
  uVar3 = 0;
  if (*(uint **)(_DAT_142e9c960 + 0x3a8) == (uint *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = **(uint **)(_DAT_142e9c960 + 0x3a8);
  }
  lVar4 = _DAT_142e9c960 + 0x220 + (ulonglong)uVar2 * 0x58;
  if (lVar4 != 0) {
    *(int *)(lVar4 + 8) = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 8);
    *(undefined1 *)(lVar4 + 0x3a) = 0;
  }
  lVar1 = *(longlong *)(param_1 + 0x28);
  aiStackX_10[0] = 0;
  if (lVar1 != 0) {
    puVar5 = (undefined8 *)&UNK_14209e6c0;
    aiStackX_8[0] = 0;
    do {
      lVar1 = (*(code *)*puVar5)(lVar1,aiStackX_10,aiStackX_8,1);
      if (aiStackX_8[0] != 0) break;
      uVar3 = uVar3 + 1;
      puVar5 = puVar5 + 1;
    } while (uVar3 < 0xe6);
  }
  if (lVar4 != 0) {
    *(int *)(lVar4 + 8) = *(int *)(param_1 + 0xc) + *(int *)(param_1 + 8);
    *(undefined1 *)(lVar4 + 0x3a) = 0;
  }
  return (aiStackX_10[0] != 0) - 1;
}

