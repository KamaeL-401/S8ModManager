
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417afc10(longlong *param_1,longlong *param_2,int param_3,char param_4,undefined8 param_5,
                  char param_6,char param_7,char param_8,char param_9)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  int iVar6;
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
  if (cVar2 == '\0') goto LAB_1417b0087;
  if ((param_2 != (longlong *)0x0) &&
     (cVar2 = (**(code **)(*param_2 + 0x48))(param_2), cVar2 != '\0')) {
    param_3 = -(uint)*(ushort *)(param_2 + 2);
  }
  if (param_3 == 0) goto LAB_1417b0087;
  uVar1 = *(uint *)(param_1 + 0x60);
  if (param_3 < 1) {
    iVar6 = -uVar1;
    if (-param_3 <= (int)uVar1) {
      iVar6 = param_3;
    }
    uVar3 = iVar6 + uVar1;
  }
  else {
    uVar3 = uVar1 + param_3;
    if (99999 < uVar3) {
      uVar3 = 99999;
    }
  }
  *(uint *)(param_1 + 0x60) = uVar3;
  if (((param_4 != '\0') && (cVar2 = (**(code **)(*param_1 + 0x48))(param_1), cVar2 != '\0')) &&
     (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c65d70 = uVar3 - uVar1;
    _DAT_142c6719a = 0;
    _DAT_142c65d74 = 0;
    _DAT_142c65d7c = 0;
    if ((int)uVar1 < (int)uVar3) {
      uVar5 = 0x3a9c3;
    }
    else {
      if ((int)uVar1 <= (int)uVar3) goto LAB_1417afd4a;
      uVar5 = 0x3a9c4;
    }
    uVar5 = FUN_14171cec0(&DAT_142c64650,uVar5);
    FUN_14000fd60(uVar5,0,0);
  }
LAB_1417afd4a:
  if ((param_6 != '\0') && (uVar3 != uVar1)) {
    FUN_14124e4c0(auStack_2d2,0,0x80);
    uStack_250 = 0;
    FUN_14124e4c0(auStack_24c,0,0x208);
    uStack_2d4 = (undefined2)param_1[1];
    uStack_44 = 0xffffffff;
    uStack_2d8 = 1;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c65d70 = uVar3 - uVar1;
    uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,((int)uVar3 <= (int)uVar1) + 0x3aa16);
    uVar4 = FUN_140014c70();
    uStack_2e8 = uVar5;
    FUN_140014c50(uVar4,auStack_24c,0x208,&UNK_142082c7c);
    FUN_141389590(0x142edbb60,&uStack_2d8,1);
  }
  if ((param_7 != '\0') && (uVar3 != uVar1)) {
    FUN_14124e4c0(auStack_2d2,0,0x80);
    uStack_250 = 0;
    FUN_14124e4c0(auStack_24c,0,0x208);
    uStack_44 = 0xffffffff;
    uStack_2d8 = 1;
    uStack_2d4 = 0x13d5;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c65d70 = uVar3 - uVar1;
    uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aabc);
    uVar4 = FUN_140014c70();
    uStack_2e8 = uVar5;
    FUN_140014c50(uVar4,auStack_24c,0x208,&UNK_142082cac);
    FUN_141389590(0x142edbb60,&uStack_2d8,1);
  }
  if ((param_8 != '\0') && (uVar3 != uVar1)) {
    FUN_14124e4c0(auStack_2d2,0,0x80);
    uStack_250 = 0;
    FUN_14124e4c0(auStack_24c,0,0x208);
    uStack_44 = 0xffffffff;
    uStack_2d8 = 1;
    uStack_2d4 = 0x13d5;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c65d70 = uVar3 - uVar1;
    uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aabd);
    uVar4 = FUN_140014c70();
    uStack_2e8 = uVar5;
    FUN_140014c50(uVar4,auStack_24c,0x208,&UNK_142082ca4);
    FUN_141389590(0x142edbb60,&uStack_2d8,1);
  }
  if ((param_9 != '\0') && (uVar3 != uVar1)) {
    FUN_14124e4c0(auStack_2d2,0,0x80);
    uStack_250 = 0;
    FUN_14124e4c0(auStack_24c,0,0x208);
    uStack_44 = 0xffffffff;
    uStack_2d8 = 1;
    uStack_2d4 = 0x13d5;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    _DAT_142c65d70 = uVar3 - uVar1;
    uVar5 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aac2);
    uVar4 = FUN_140014c70();
    uStack_2e8 = uVar5;
    FUN_140014c50(uVar4,auStack_24c,0x208,&UNK_142082c04);
    FUN_141389590(0x142edbb60,&uStack_2d8,1);
  }
LAB_1417b0087:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_308);
  return;
}

