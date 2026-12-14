
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_1416fb850(longlong *param_1,longlong param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  char cVar2;
  undefined1 uVar3;
  ushort auStackX_8 [4];
  undefined8 uVar4;
  undefined *puStack_30;
  undefined8 uStack_28;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  
  uVar4 = 0xfffffffffffffffe;
  auStackX_8[0] = 0;
  if (*(int *)(param_2 + 0x20) == 0) {
    if (param_1[6] != 0) {
      auStackX_8[0] = *(ushort *)(param_1[6] + 8);
    }
    FUN_140015510(param_2,auStackX_8,2,param_4,0xfffffffffffffffe);
  }
  else {
    FUN_140015510(param_2,auStackX_8,2,param_4,0xfffffffffffffffe);
    if (auStackX_8[0] == 0) {
      param_1[6] = 0;
    }
    else if ((ushort)(auStackX_8[0] - 1) < 0x1450) {
      param_1[6] = *(longlong *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)auStackX_8[0] * 8);
    }
    else {
      param_1[6] = 0;
    }
  }
  if (*(char *)(param_2 + 0x8c) == '\0') {
    FUN_140015510(param_2,param_1 + 7,1,param_4,uVar4);
    iVar1 = *(int *)(param_2 + 0x88);
    if (0x38 < iVar1) {
      FUN_140015510(param_2,(longlong)param_1 + 0x39,1,param_4,uVar4);
      iVar1 = *(int *)(param_2 + 0x88);
    }
    if (0x89 < iVar1) {
      uStack_28 = 0x10000;
      uStack_20 = 0;
      puStack_30 = &UNK_142594c78;
      if (*(int *)(param_2 + 0x20) == 1) {
        uStack_1c = 0;
        FUN_1412f5560(&puStack_30,param_2);
        if (((short)uStack_28 != 0) && (*(char *)((longlong)param_1 + 0x24) != '\x03')) {
          FUN_1412f5230(&puStack_30,param_1);
          cVar2 = FUN_1417124c0(param_1);
          if (cVar2 != '\0') {
            *(undefined1 *)((longlong)param_1 + 0x3a) = 1;
          }
        }
      }
      else {
        uStack_1c = 0;
        cVar2 = (**(code **)(*param_1 + 0x48))(param_1);
        uVar3 = 0;
        if (cVar2 != '\0') {
          func_0x0001412f5170(&puStack_30,param_1,1);
          uVar3 = uStack_28._3_1_;
        }
        cVar2 = (**(code **)(*param_1 + 0x48))(param_1);
        if (cVar2 != '\0') {
          cVar2 = FUN_1417124c0(param_1);
          if (cVar2 != '\0') {
            if (*(char *)((longlong)param_1 + 0x3a) == '\0') {
              uVar3 = 0;
            }
            uStack_28._0_4_ = CONCAT13(uVar3,(undefined3)uStack_28);
          }
        }
        FUN_1412f5560(&puStack_30,param_2);
      }
      if (0xb5 < *(int *)(param_2 + 0x88)) {
        FUN_140015510(param_2,(longlong)param_1 + 0x21,1);
      }
    }
  }
  return *(int *)(param_2 + 0x50) == 0;
}

