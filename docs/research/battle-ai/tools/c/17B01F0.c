
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417b01f0(longlong *param_1,int param_2,char param_3,undefined8 *param_4,char param_5,
                  char param_6,char param_7)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  uint uVar6;
  longlong lVar7;
  undefined *puVar8;
  ulonglong uVar9;
  undefined1 auStack_308 [32];
  undefined8 uStack_2e8;
  undefined4 uStack_2d8;
  undefined2 uStack_2d4;
  undefined1 auStack_2d2 [130];
  undefined4 uStack_250;
  undefined1 auStack_24c [520];
  undefined4 uStack_44;
  ulonglong uStack_38;
  
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_308;
  cVar2 = (**(code **)(*param_1 + 0x48))();
  if ((cVar2 == '\0') || (param_2 == 0)) goto LAB_1417b0559;
  uVar1 = *(uint *)((longlong)param_1 + 0xc4);
  uVar9 = (ulonglong)uVar1;
  lVar7 = (longlong)param_2 + uVar9;
  if ((param_6 == '\0') && ((int)param_1[0x20] < lVar7)) {
    lVar7 = (longlong)(int)param_1[0x20];
  }
  if (lVar7 < 1000000) {
    if (lVar7 < 0) {
      lVar7 = 0;
    }
  }
  else {
    lVar7 = 999999;
  }
  uVar6 = (uint)lVar7;
  uVar3 = uVar6;
  if (999999 < uVar6) {
    uVar3 = 999999;
  }
  *(uint *)((longlong)param_1 + 0xc4) = uVar3;
  if ((param_3 != '\0') && (cVar2 = FUN_1417abb60(param_1), cVar2 != '\0')) {
    if ((longlong)uVar9 < lVar7) {
      FUN_141720240(&DAT_142c64650);
      uVar5 = 0x1389c;
    }
    else {
      if ((longlong)uVar9 <= lVar7) goto LAB_1417b0332;
      FUN_141720240(&DAT_142c64650);
      uVar5 = 0x1389d;
    }
    DAT_142c671c0 = (undefined1)param_1[1];
    _DAT_142c65d74 = uVar6 - uVar1;
    _DAT_142c65d78 = 0;
    _DAT_142c65d80 = 0;
    _DAT_142c65d70 = uVar6;
    uVar5 = FUN_14171cec0(&DAT_142c64650,uVar5);
    if (param_4 == (undefined8 *)0x0) {
      FUN_14000fd60(uVar5,0,0);
    }
    else {
      FUN_141d1b4a0(*param_4,uVar5);
    }
  }
LAB_1417b0332:
  if (param_5 != '\0') {
    if ((longlong)uVar9 < lVar7) {
      FUN_14124e4c0(auStack_2d2,0,0x80);
      uStack_250 = 0;
      FUN_14124e4c0(auStack_24c,0,0x208);
      uStack_44 = 0xffffffff;
      uStack_2d8 = 1;
      uStack_2d4 = 0;
      FUN_141720240(&DAT_142c64650);
      DAT_142c671c0 = (undefined1)param_1[1];
      _DAT_142c65d70 = uVar6 - uVar1;
      uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x9c75);
      uVar4 = FUN_140014c70();
      puVar8 = &UNK_142010964;
    }
    else {
      if ((longlong)uVar9 <= lVar7) goto LAB_1417b048c;
      FUN_14124e4c0(auStack_2d2,0,0x80);
      uStack_250 = 0;
      FUN_14124e4c0(auStack_24c,0,0x208);
      uStack_44 = 0xffffffff;
      uStack_2d8 = 1;
      uStack_2d4 = 0;
      FUN_141720240(&DAT_142c64650);
      DAT_142c671c0 = (undefined1)param_1[1];
      _DAT_142c65d70 = uVar6 - uVar1;
      uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x9c76);
      uVar4 = FUN_140014c70();
      puVar8 = &UNK_142010a44;
    }
    uStack_2e8 = uVar5;
    FUN_140014c50(uVar4,auStack_24c,0x208,puVar8);
    FUN_141389590(0x142edbb60,&uStack_2d8,1);
  }
LAB_1417b048c:
  if (param_7 != '\0') {
    FUN_14124e4c0(auStack_2d2,0,0x80);
    uStack_250 = 0;
    FUN_14124e4c0(auStack_24c,0,0x208);
    uStack_44 = 0xffffffff;
    uStack_2d8 = 1;
    uStack_2d4 = 0;
    FUN_141720240(&DAT_142c64650);
    DAT_142c671c0 = (undefined1)param_1[1];
    _DAT_142c65d70 = uVar6 - uVar1;
    uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x9c75);
    uVar4 = FUN_140014c70();
    uStack_2e8 = uVar5;
    FUN_140014c50(uVar4,auStack_24c,0x208,&UNK_1420109ec);
    FUN_141389590(0x142edbb60,&uStack_2d8,1);
  }
LAB_1417b0559:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_308);
  return;
}

