
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14175cbd0(longlong *param_1,byte param_2,undefined4 param_3,char param_4,char param_5,
                  undefined8 *param_6,char param_7,char param_8,char param_9)

{
  uint uVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  longlong lVar9;
  undefined8 uVar10;
  short *psVar11;
  undefined8 uVar12;
  char cVar13;
  int iVar14;
  undefined *puVar15;
  uint uVar16;
  bool bVar17;
  bool bVar18;
  undefined1 auStack_358 [32];
  undefined8 uStack_338;
  char cStack_328;
  undefined4 uStack_324;
  undefined8 uStack_320;
  undefined8 uStack_318;
  char cStack_310;
  undefined8 *puStack_308;
  undefined4 uStack_2f8;
  undefined2 uStack_2f4;
  undefined1 auStack_2f2 [130];
  undefined4 uStack_270;
  undefined1 auStack_26c [520];
  undefined4 uStack_64;
  ushort auStack_5a [9];
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_358;
  puStack_308 = param_6;
  cStack_328 = param_4;
  if ((param_1 == (longlong *)0x0) || (cVar4 = (**(code **)(*param_1 + 0x48))(), cVar4 == '\0'))
  goto LAB_14175d226;
  cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
  if (cVar4 == '\0') {
    bVar17 = false;
  }
  else {
    bVar17 = param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
  }
  plVar2 = (longlong *)param_1[3];
  if ((((plVar2 == (longlong *)0x0) ||
       (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 == '\0')) ||
      (plVar3 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar3 == (longlong *)0x0)) ||
     (cVar4 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar4 == '\0')) {
    bVar18 = false;
  }
  else {
    bVar18 = plVar2 == (longlong *)plVar3[3];
  }
  lVar9 = FUN_1417ea330();
  cVar4 = func_0x0001417ea420(lVar9 + 8,0x74);
  lVar9 = FUN_1417ea330();
  cVar5 = func_0x0001417ea420(lVar9 + 8,0x75);
  lVar9 = FUN_1417ea330();
  cVar6 = func_0x0001417ea420(lVar9 + 8,0x76);
  if ((!bVar17) && (param_9 == '\0')) {
    cVar13 = cVar6;
    if (bVar18) {
      cVar13 = cVar5;
    }
    if (cVar13 == '\0') goto LAB_14175d226;
  }
  cStack_310 = param_9;
  uStack_320 = 0;
  uStack_318 = 0;
  if ((!bVar17) && (cVar4 = cVar6, bVar18)) {
    cVar4 = cVar5;
  }
  uStack_338 = CONCAT71(uStack_338._1_7_,cVar4);
  FUN_14175d260(&uStack_320,param_1,param_2,param_3);
  if ((uint)uStack_320 == 0) goto LAB_14175d226;
  if ((byte)(param_2 - 1) < 5) {
    bVar7 = *(byte *)((ulonglong)param_2 + 0xa9 + (longlong)param_1);
  }
  else {
    bVar7 = 0;
  }
  iVar14 = uStack_320._4_4_;
  uVar16 = (uint)bVar7;
  uVar1 = uStack_320._4_4_ + uVar16;
  if ((byte)(param_2 - 1) < 5) {
    *(char *)((longlong)param_1 + (ulonglong)param_2 + 0xa9) = (char)uVar1;
  }
  if ((byte)(param_2 - 1) < 5) {
    uVar8 = 9999;
    if (uStack_318._4_2_ < 10000) {
      uVar8 = uStack_318._4_2_;
    }
    *(ushort *)((longlong)param_1 + (ulonglong)param_2 * 2 + 0xae) = uVar8;
  }
  if (((uint)uStack_320 == uVar16) && (uVar16 == uVar1)) goto LAB_14175d226;
  if ((cStack_328 != '\0') && (cVar4 = FUN_1417b0580(param_1), cVar4 != '\0')) {
    FUN_141720240(&DAT_142c64650);
    auStack_5a[1] = 0x3a9;
    auStack_5a[2] = 0x3aa;
    auStack_5a[5] = 0x3ad;
    auStack_5a[3] = 0x3ab;
    auStack_5a[4] = 0x3ac;
    uVar10 = FUN_1417f4470();
    psVar11 = (short *)FUN_140014490(uVar10);
    lVar9 = _DAT_142c0a268;
    if ((((auStack_5a[param_2] < 0xd8e) && (*(char *)(_DAT_142c643a0 + 0xc) == '\x01')) &&
        (_DAT_142c643a0 != 0)) && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar9 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * (ulonglong)auStack_5a[param_2]
                        + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    FUN_14171fea0(&DAT_142c64650,lVar9,0);
    _DAT_142c65d70 = (int)uStack_318;
    if (param_8 == '\0') {
      if (param_7 == '\0') {
        uVar10 = FUN_14171cec0(&DAT_142c64650,0x13892);
        uVar12 = FUN_140014c70();
        puVar15 = &UNK_1420112ec;
      }
      else {
        _DAT_142c67198 = (undefined2)param_1[1];
        _DAT_142c6719a = 0;
        uVar10 = FUN_14171cec0(&DAT_142c64650,0x222ec);
        uVar12 = FUN_140014c70();
        puVar15 = &UNK_142011304;
      }
      uStack_338 = uVar10;
      FUN_140014c50(uVar12,psVar11,0x2000,puVar15);
    }
    if (uVar16 != uVar1) {
      if (param_8 == '\0') {
        uStack_324 = 10;
        FUN_141ebb440(psVar11,&uStack_324,2);
      }
      FUN_141720240(&DAT_142c64650);
      uVar10 = FUN_1417987d0(param_2);
      FUN_14171fea0(&DAT_142c64650,uVar10,0);
      _DAT_142c65d70 = uVar1 - uVar16;
      _DAT_142c65d7c = 0;
      if (param_7 == '\0') {
        uStack_338 = CONCAT44(uStack_338._4_4_,1);
        _DAT_142c65d74 = uVar16;
        _DAT_142c65d78 = uVar1;
        FUN_141565f40(_DAT_142e99738 + 0x140,2,0,0);
        uVar10 = 0x138d7;
      }
      else {
        _DAT_142c67198 = (undefined2)param_1[1];
        uVar10 = 0x222ed;
        _DAT_142c6719a = 0;
        _DAT_142c65d74 = uVar16;
        _DAT_142c65d78 = uVar1;
      }
      uVar10 = FUN_14171cec0(&DAT_142c64650,uVar10);
      FUN_141ebb440(psVar11,uVar10,0x1000);
    }
    if (puStack_308 == (undefined8 *)0x0) {
      if ((psVar11 != (short *)0x0) && (*psVar11 != 0)) {
        FUN_14000fd60(psVar11,0,0);
      }
    }
    else {
      FUN_141d1b4a0(*puStack_308,psVar11);
    }
    iVar14 = uStack_320._4_4_;
  }
  if (param_5 == '\0') goto LAB_14175d226;
  if (param_8 == '\0') {
    if (param_9 != '\0') {
      uVar10 = 0x3d;
      if (uVar16 != uVar1) {
        uVar10 = 2;
      }
      goto LAB_14175d039;
    }
  }
  else if (uVar16 == uVar1) {
    uVar10 = 0x3d;
LAB_14175d039:
    uStack_338 = CONCAT44(uStack_338._4_4_,1);
    FUN_141565f40(_DAT_142e99738 + 0x140,uVar10,0,0);
  }
  FUN_14124e4c0(auStack_2f2,0,0x80);
  uStack_270 = 0;
  FUN_14124e4c0(auStack_26c,0,0x208);
  uStack_2f4 = (undefined2)param_1[1];
  uStack_64 = 0xffffffff;
  uStack_2f8 = 1;
  FUN_141720240(&DAT_142c64650);
  _DAT_142c67198 = (undefined2)param_1[1];
  uVar10 = FUN_1417987d0(param_2);
  FUN_14171fea0(&DAT_142c64650,uVar10,0);
  _DAT_142c65d70 = (int)uStack_318;
  uVar10 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3a9db);
  uVar12 = FUN_140014c70();
  uStack_338 = uVar10;
  FUN_140014c50(uVar12,auStack_26c,0x208,&UNK_142011344);
  FUN_141389590(0x142edbb60,&uStack_2f8,1);
  if ((iVar14 != 0) && (param_8 == '\0')) {
    FUN_14124e4c0(auStack_2f2,0,0x80);
    uStack_270 = 0;
    FUN_14124e4c0(auStack_26c,0,0x208);
    uStack_2f4 = (undefined2)param_1[1];
    uStack_64 = 0xffffffff;
    uStack_2f8 = 1;
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = (undefined2)param_1[1];
    uVar10 = FUN_1417987d0(param_2);
    FUN_14171fea0(&DAT_142c64650,uVar10,0);
    _DAT_142c65d7c = 0;
    _DAT_142c65d70 = iVar14;
    _DAT_142c65d74 = uVar16;
    _DAT_142c65d78 = uVar1;
    uVar10 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x3aa68);
    uVar12 = FUN_140014c70();
    uStack_338 = uVar10;
    FUN_140014c50(uVar12,auStack_26c,0x208,&UNK_142011324);
    FUN_141389590(0x142edbb60,&uStack_2f8,1);
  }
LAB_14175d226:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_358);
  return;
}

