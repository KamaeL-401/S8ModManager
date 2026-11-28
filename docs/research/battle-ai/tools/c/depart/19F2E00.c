
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419f2e00(longlong param_1,longlong *param_2)

{
  undefined8 *puVar1;
  int iVar2;
  char cVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong lVar7;
  longlong *plVar8;
  longlong *plVar9;
  ushort uVar10;
  int iVar11;
  int iVar12;
  int iStack_34;
  
  plVar9 = (longlong *)0x0;
  iVar11 = 0;
  iStack_34 = 0;
  puVar1 = (undefined8 *)*param_2;
  plVar8 = plVar9;
  iVar12 = iVar11;
  if (param_2[1] - (longlong)puVar1 >> 4 != 0) {
    plVar8 = (longlong *)*puVar1;
    iVar12 = *(int *)(puVar1 + 1);
    iStack_34 = *(int *)((longlong)puVar1 + 0xc);
  }
  iVar2 = iStack_34;
  if ((plVar8 == (longlong *)0x0) || (cVar3 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar3 == '\0'))
  {
    lVar7 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar7 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar7 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar7) +
              lVar7;
    }
    FUN_141d17190(param_1 + 0x140,10,lVar7,1);
    lVar7 = 0;
  }
  else {
    if ((*(char *)(plVar8[2] + 8) == '\b') || (*(char *)(plVar8[2] + 8) == '\t')) {
      lVar7 = FUN_14170dbe0(plVar8[3]);
    }
    else {
      uVar10 = *(short *)(plVar8[4] + 10) + 0x2342;
      lVar7 = _DAT_142c0a268;
      if ((((uVar10 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
          (_DAT_142c64390 != 0)) && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
        lVar7 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
        lVar7 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar10 + lVar7) +
                lVar7;
      }
    }
    FUN_141d17190(param_1 + 0x140,10,lVar7,1);
    lVar7 = plVar8[3];
  }
  lVar6 = param_1 + 0x140;
  (**(code **)(**(longlong **)(param_1 + 0x248) + 0x238))(*(longlong **)(param_1 + 0x248),lVar7);
  iStack_34 = 0;
  lVar7 = *param_2;
  if (1 < (ulonglong)(param_2[1] - lVar7 >> 4)) {
    plVar9 = *(longlong **)(lVar7 + 0x10);
    iVar11 = *(int *)(lVar7 + 0x18);
    iStack_34 = *(int *)(lVar7 + 0x1c);
  }
  if ((plVar9 == (longlong *)0x0) || (cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar3 == '\0'))
  {
    lVar7 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar7 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar7 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd7 + lVar7) +
              lVar7;
    }
    FUN_141d17190(lVar6,0xd,lVar7,1);
    lVar7 = 0;
  }
  else {
    if ((*(char *)(plVar9[2] + 8) == '\b') || (*(char *)(plVar9[2] + 8) == '\t')) {
      lVar7 = FUN_14170dbe0(plVar9[3]);
    }
    else {
      uVar10 = *(short *)(plVar9[4] + 10) + 0x2342;
      lVar7 = _DAT_142c0a268;
      if (((uVar10 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
         ((_DAT_142c64390 != 0 && (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
        lVar7 = (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
        lVar7 = (ulonglong)
                *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar10 + lVar7) +
                lVar7;
      }
    }
    FUN_141d17190(lVar6,0xd,lVar7,1);
    lVar7 = plVar9[3];
  }
  (**(code **)(**(longlong **)(param_1 + 0x250) + 0x238))(*(longlong **)(param_1 + 0x250),lVar7);
  uVar4 = FUN_1417f4470();
  uVar4 = FUN_140014490(uVar4);
  uVar5 = FUN_140014c70();
  FUN_140014c50(uVar5,uVar4,0x2000,&UNK_1420a6e3c,iVar12 + iVar11);
  FUN_141d17190(lVar6,8,uVar4);
  uVar4 = FUN_1417f4470();
  uVar4 = FUN_140014490(uVar4);
  uVar5 = FUN_140014c70();
  FUN_140014c50(uVar5,uVar4,0x2000,&UNK_1420a6e3c,iVar2 + iStack_34);
  FUN_141d17190(lVar6,9,uVar4);
  lVar7 = *param_2;
  if (lVar7 != 0) {
    lVar6 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x58))(*(longlong **)(lVar6 + 0x28),lVar7);
    *param_2 = 0;
    param_2[1] = 0;
    param_2[2] = 0;
  }
  return;
}

