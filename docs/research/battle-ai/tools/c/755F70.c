
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140755f70(longlong *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined8 uVar2;
  longlong lVar3;
  uint uVar4;
  undefined1 *puVar5;
  undefined *puVar6;
  undefined1 auStack_868 [32];
  int iStack_848;
  undefined1 auStack_838 [2048];
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_868;
  lVar3 = (longlong)param_2;
  if (param_4 < 0) {
    param_4 = param_3;
  }
  *(int *)(param_1 + lVar3 + 0x55) = (int)param_1[lVar3 + 0x51];
  *(undefined4 *)((longlong)param_1 + lVar3 * 8 + 0x2ac) =
       *(undefined4 *)((longlong)param_1 + lVar3 * 8 + 0x28c);
  if (-1 < *(int *)((longlong)param_1 + 0x274)) {
    iVar1 = param_4;
    if (param_3 < param_4) {
      iVar1 = param_3;
    }
    *(int *)((longlong)param_1 + lVar3 * 8 + 0x28c) = iVar1;
  }
  *(int *)(param_1 + lVar3 + 0x51) = param_3;
  *(undefined4 *)(param_1 + 0x5d) = 0;
  *(int *)(param_1 + lVar3 + 0x55) = (int)param_1[lVar3 + 0x51];
  *(undefined4 *)((longlong)param_1 + lVar3 * 8 + 0x2ac) =
       *(undefined4 *)((longlong)param_1 + lVar3 * 8 + 0x28c);
  iVar1 = (**(code **)(*param_1 + 0x248))(param_1);
  if (iVar1 < 0) goto LAB_1407561a1;
  if ((param_4 < 0) || (param_4 == param_3)) {
    FUN_14124e4c0(auStack_838,0,0x800);
    puVar5 = auStack_838;
    for (lVar3 = 0x800; lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    uVar2 = FUN_140014c70();
    puVar6 = &UNK_1420bd6ac;
    iStack_848 = param_3;
LAB_140756176:
    FUN_140014c50(uVar2,auStack_838,0x800,puVar6);
  }
  else {
    FUN_14124e4c0(auStack_838,0,0x800);
    puVar5 = auStack_838;
    for (lVar3 = 0x800; lVar3 != 0; lVar3 = lVar3 + -1) {
      *puVar5 = 0;
      puVar5 = puVar5 + 1;
    }
    if (*(int *)((longlong)param_1 + 0x2ec) == 0) {
      lVar3 = param_1[0x5e];
      uVar2 = FUN_140014c70();
      if ((char)lVar3 == '\0') {
        if (param_4 < param_3) {
          puVar6 = &UNK_1420bd0b8;
          uVar4 = param_4 - param_3 >> 0x1f;
          iStack_848 = (param_4 - param_3 ^ uVar4) - uVar4;
        }
        else {
          puVar6 = &UNK_1420bd0d0;
          uVar4 = param_3 - param_4 >> 0x1f;
          iStack_848 = (param_3 - param_4 ^ uVar4) - uVar4;
        }
      }
      else if (param_4 < param_3) {
        puVar6 = &UNK_1420bd088;
        uVar4 = param_3 - param_4 >> 0x1f;
        iStack_848 = (param_3 - param_4 ^ uVar4) - uVar4;
      }
      else {
        puVar6 = &UNK_1420bd0a0;
        uVar4 = param_4 - param_3 >> 0x1f;
        iStack_848 = (param_4 - param_3 ^ uVar4) - uVar4;
      }
      goto LAB_140756176;
    }
    if (*(int *)((longlong)param_1 + 0x2ec) == 1) {
      lVar3 = param_1[0x5e];
      uVar2 = FUN_140014c70();
      if ((char)lVar3 == '\0') {
        if (param_4 < param_3) {
          puVar6 = &UNK_1420bd118;
          iStack_848 = param_4;
        }
        else {
          puVar6 = &UNK_1420bd698;
          iStack_848 = param_3;
        }
      }
      else {
        puVar6 = &UNK_1420bd0e8;
        iStack_848 = param_3;
        if (param_3 <= param_4) {
          puVar6 = &UNK_1420bd100;
        }
      }
      goto LAB_140756176;
    }
  }
  FUN_141d17190(param_1 + 0x28,iVar1,auStack_838,1);
LAB_1407561a1:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_868);
  return;
}

