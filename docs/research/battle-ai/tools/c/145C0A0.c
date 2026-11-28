
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14145c0a0(undefined8 param_1,longlong param_2)

{
  int iVar1;
  int iVar2;
  char cVar3;
  longlong lVar4;
  longlong lVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined1 auStack_2e8 [32];
  undefined8 uStack_2c8;
  undefined4 uStack_2b8;
  undefined2 uStack_2b4;
  undefined1 auStack_2b2 [130];
  undefined4 uStack_230;
  undefined1 auStack_22c [520];
  undefined4 uStack_24;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_2e8;
  if (*(char *)(param_2 + 0xe9) != '\0') {
    iVar1 = *(int *)(param_2 + 0xf8);
    lVar4 = FUN_140685840();
    iVar2 = *(int *)(param_2 + 0xc4);
    if ((int)((uint)(*(int *)(lVar4 + 0x3b70) * iVar1) / 100) < iVar2) {
      lVar4 = 0;
      if (*(char *)(param_2 + 0xe9) != '\0') {
        *(undefined1 *)(param_2 + 0xe9) = 0;
        *(undefined4 *)(param_2 + 0xf8) = 0;
        *(undefined8 *)(param_2 + 0xf0) = 0;
        *(undefined2 *)(param_2 + 0xfc) = 0;
        *(undefined1 *)(param_2 + 0xfe) = 0;
      }
      lVar5 = FUN_140685840();
      f_1710FC0(param_2,-((uint)(*(int *)(lVar5 + 0x3b74) * iVar2) / 100));
      FUN_14124e4c0(auStack_2b2,0,0x80);
      uStack_230 = 0;
      FUN_14124e4c0(auStack_22c,0,0x208);
      uStack_24 = 0xffffffff;
      uStack_2b4 = 0x1394;
      uStack_2b8 = 1;
      FUN_141720240(&DAT_142c64650);
      if ((*(longlong **)(param_2 + 0x90) != (longlong *)0x0) &&
         (cVar3 = (**(code **)(**(longlong **)(param_2 + 0x90) + 0x48))(), cVar3 != '\0')) {
        lVar4 = *(longlong *)(*(longlong *)(param_2 + 0x90) + 0x10);
      }
      DAT_142c671ac = *(undefined1 *)(lVar4 + 8);
      DAT_142c671c0 = *(undefined1 *)(param_2 + 8);
      uVar6 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x1d5bf);
      uVar7 = FUN_140014c70();
      uStack_2c8 = uVar6;
      FUN_140014c50(uVar7,auStack_22c,0x208,&UNK_141ff6e80);
      FUN_141389590(0x142edbb60,&uStack_2b8,1);
    }
  }
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_2e8);
  return;
}

