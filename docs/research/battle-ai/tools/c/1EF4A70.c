
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ef4a70(longlong param_1,undefined8 param_2,int param_3,undefined8 param_4,
                  undefined4 param_5)

{
  int iVar1;
  int *piVar2;
  longlong lVar3;
  int *piVar4;
  longlong lVar5;
  undefined1 auStack_4a8 [32];
  undefined8 uStack_488;
  undefined4 uStack_480;
  int aiStack_468 [4];
  undefined1 auStack_458 [1024];
  ulonglong uStack_58;
  
  uStack_58 = _DAT_142c03448 ^ (ulonglong)auStack_4a8;
  FUN_14124e4c0(auStack_458,0,0x400);
  if (param_3 != 0) {
    if (0 < (longlong)*(int *)(param_1 + 0x30)) {
      lVar5 = 0;
      piVar4 = (int *)0x1434f7350;
      piVar2 = (int *)0x1434f7350;
      lVar3 = lVar5;
      do {
        if (((piVar2[0x56] == 0) && (*piVar2 <= param_3)) && (param_3 <= piVar2[1])) {
          iVar1 = piVar2[0x57];
          aiStack_468[0] = iVar1;
          FUN_141ee5350(piVar2 + -8,auStack_458,param_3,0);
          if ((*(longlong *)(*(longlong *)(param_1 + 8) + (longlong)iVar1 * 8) != 0) ||
             (0x2d < iVar1)) goto LAB_141ef4bc9;
          if (0 < (longlong)*(int *)(param_1 + 0x30)) goto LAB_141ef4b60;
          goto LAB_141ef4b8d;
        }
        lVar3 = lVar3 + 1;
        piVar2 = piVar2 + 100;
      } while (lVar3 < *(int *)(param_1 + 0x30));
    }
    FUN_141eed160(param_1 + 0x30,0x93,aiStack_468,auStack_458);
  }
  goto LAB_141ef4bd9;
  while( true ) {
    lVar5 = lVar5 + 1;
    piVar4 = piVar4 + 100;
    if (*(int *)(param_1 + 0x30) <= lVar5) break;
LAB_141ef4b60:
    if (((piVar4[0x56] == 0) && (*piVar4 < 0x3cc)) && (0x3ca < piVar4[1])) {
      FUN_141ee5350(piVar4 + -8,auStack_458,0x3cb,0);
      goto LAB_141ef4bc9;
    }
  }
LAB_141ef4b8d:
  FUN_141eed160(param_1 + 0x30,0x93,aiStack_468,auStack_458);
LAB_141ef4bc9:
  uStack_480 = param_5;
  uStack_488 = param_4;
  FUN_141eea300();
LAB_141ef4bd9:
  FUN_1412286e0(uStack_58 ^ (ulonglong)auStack_4a8);
  return;
}

