
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141716c00(longlong param_1,uint param_2,short *param_3,char param_4)

{
  ushort uVar1;
  short sVar2;
  longlong *plVar3;
  code *pcVar4;
  char cVar5;
  byte bVar6;
  longlong lVar7;
  undefined8 uVar8;
  longlong *plVar9;
  ulonglong uVar10;
  uint uVar11;
  uint uVar12;
  
  if (4 < param_2) {
    return 0;
  }
  uVar1 = *(ushort *)(param_1 + 0x2b84 + (ulonglong)param_2 * 2);
  if (399 < (ushort)(uVar1 - 1)) {
    return 0;
  }
  if (400 < (ulonglong)uVar1) {
    FUN_140584f70();
    pcVar4 = (code *)swi(3);
    uVar10 = (*pcVar4)();
    return uVar10;
  }
  plVar9 = *(longlong **)(_DAT_142e98bc8 + 0x574290 + (ulonglong)uVar1 * 8);
  if (plVar9 == (longlong *)0x0) {
    return 0;
  }
  cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9);
  if (cVar5 == '\0') {
    return 0;
  }
  bVar6 = FUN_14171cde0(param_1);
  if (bVar6 < 0x20) {
    if (*(int *)(param_1 + 0x16d4) != 0) {
      *(int *)(param_1 + 0x16d4) = *(int *)(param_1 + 0x16d4) + -1;
    }
    return (ulonglong)bVar6;
  }
  if (param_4 != '\0') {
    return 0;
  }
  if (param_3 == (short *)0x0) {
    return 0;
  }
  switch(bVar6) {
  case 0x32:
    FUN_141ebb440(param_3,&UNK_142082800,0x100);
    uVar8 = func_0x000141712500(plVar9);
    FUN_141ebb440(param_3,uVar8,0x100);
    FUN_141ebb440(param_3,&UNK_1420827f0,0x100);
    uVar11 = 0;
    sVar2 = *param_3;
    while (sVar2 != 0) {
      uVar11 = uVar11 + 1;
      param_3 = param_3 + 1;
      sVar2 = *param_3;
    }
    goto code_r0x000141716d2e;
  case 0x33:
    lVar7 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c64390 + 0xc) == '\x01') && (_DAT_142c64390 != 0)) &&
       (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
      lVar7 = (ulonglong)
              *(uint *)(((ulonglong)*(byte *)((longlong)plVar9 + 0xe) + 0x267f) *
                        (ulonglong)*(ushort *)(_DAT_142c64390 + 10) + _DAT_142c64390 +
                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10)) + _DAT_142c64390 +
              (ulonglong)*(uint *)(_DAT_142c64390 + 0x10);
    }
    FUN_141ebb440(param_3,lVar7,0x100);
    uVar11 = 0;
    uVar12 = 0;
    if (*param_3 != 0) {
      do {
        uVar12 = uVar12 + 1;
        param_3 = param_3 + 1;
      } while (*param_3 != 0);
      return (ulonglong)uVar12;
    }
code_r0x000141716d2e:
    return (ulonglong)uVar11;
  case 0x34:
    plVar9 = (longlong *)plVar9[6];
    if ((plVar9 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) {
      FUN_141ebb440(param_3,&UNK_142082820,0x100);
      uVar8 = FUN_141713db0(plVar9);
      FUN_141ebb440(param_3,uVar8,0x100);
      FUN_141ebb440(param_3,&UNK_142082810,0x100);
      return (ulonglong)*(ushort *)(plVar9 + 1);
    }
    break;
  case 0x35:
    plVar9 = (longlong *)plVar9[6];
    if (plVar9 != (longlong *)0x0) {
      cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9);
      if (cVar5 == '\0') {
        plVar9 = (longlong *)0x0;
      }
      else {
        plVar9 = (longlong *)plVar9[3];
      }
      if ((plVar9 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) {
        FUN_14178f0f0(param_3,0x100,plVar9[0x18],plVar9[0x17],1,1);
        return (ulonglong)*(byte *)(plVar9 + 1);
      }
    }
    break;
  case 0x36:
    plVar9 = (longlong *)plVar9[6];
    if (plVar9 != (longlong *)0x0) {
      cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9);
      if (cVar5 == '\0') {
        plVar9 = (longlong *)0x0;
      }
      else {
        plVar9 = (longlong *)plVar9[3];
      }
      if ((plVar9 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) {
        plVar3 = (longlong *)plVar9[0x18];
        if ((plVar3 != (longlong *)0x0) &&
           (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) {
          FUN_141ebb440(param_3,&UNK_142082840,0x100);
          uVar8 = FUN_141713db0(plVar3);
          FUN_141ebb440(param_3,uVar8,0x100);
          FUN_141ebb440(param_3,&UNK_142082830,0x100);
        }
        return (ulonglong)*(byte *)(plVar9 + 1);
      }
    }
    break;
  case 0x37:
    plVar9 = (longlong *)plVar9[6];
    if ((((plVar9 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) &&
        (plVar9 = (longlong *)FUN_1417100c0(plVar9), plVar9 != (longlong *)0x0)) &&
       (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar5 != '\0')) {
      FUN_14178f2c0(param_3);
      return ((longlong)plVar9 - *(longlong *)(_DAT_142e98bc8 + 0x554be0)) / 0x60 & 0xff;
    }
  }
  return 0;
}

