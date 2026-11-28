
/* WARNING: Removing unreachable block (ram,0x000141a9fa40) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141aac970(longlong param_1,longlong *param_2,longlong param_3,longlong param_4)

{
  byte bVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  longlong *plVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  longlong lVar11;
  bool bVar12;
  
  iVar6 = 0;
  if (*(longlong *)(param_1 + 0x308) != param_4) {
    *(longlong *)(param_1 + 0x308) = param_4;
    *(undefined1 *)(param_1 + 0x37a) = 0;
    *(undefined2 *)(param_1 + 0x37c) = 0;
  }
  if (*(longlong **)(param_1 + 0x310) == param_2) goto LAB_141aacc15;
  *(longlong **)(param_1 + 0x310) = param_2;
  plVar8 = (longlong *)param_2[3];
  *(undefined8 *)(param_1 + 800) = 0;
  *(undefined8 *)(param_1 + 0x328) = 0;
  cVar4 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar4 != '\0') {
    if ((plVar8 != (longlong *)0x0) &&
       (cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar4 != '\0')) {
      plVar2 = (longlong *)plVar8[0x18];
      *(longlong **)(param_1 + 800) = plVar2;
      if (((char)plVar8[0x3c] == '\0') &&
         ((((*(byte *)(plVar8 + 0x51) & 4) == 0 && (plVar2 != (longlong *)0x0)) &&
          (cVar4 = (**(code **)(*plVar2 + 0x48))(), cVar4 != '\0')))) {
        if ((*(char *)(_DAT_142e98bc8 + 0x7280) == '\0') &&
           (cVar4 = FUN_140015420(*(undefined8 *)(_DAT_142e98bc8 + 0xe0)), cVar4 == '\0')) {
          lVar11 = *(longlong *)(param_1 + 800);
        }
        else {
          lVar11 = *(longlong *)(param_1 + 0x310);
        }
        plVar8 = (longlong *)FUN_1417b7dc0(*(undefined8 *)(lVar11 + 0x20));
        *(longlong **)(param_1 + 0x328) = plVar8;
        if (((plVar8 == (longlong *)0x0) ||
            (cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar4 == '\0')) ||
           (plVar8 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
          uVar5 = FUN_1419261b0(*(undefined8 *)(param_1 + 0x310),0);
          *(undefined1 *)(param_1 + 0x330) = uVar5;
        }
      }
    }
    if ((*(longlong **)(param_1 + 0x328) == (longlong *)0x0) ||
       (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x328) + 0x48))(), cVar4 == '\0')) {
      *(undefined1 *)(param_1 + 0x330) = 1;
    }
  }
  cVar4 = (**(code **)(*param_2 + 0x48))(param_2);
  if (((cVar4 == '\0') || (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) ||
     (*(char *)(_DAT_142e98bc8 + 0xea) == '\0')) {
    uVar5 = 0;
  }
  else {
    uVar5 = 1;
  }
  *(undefined1 *)(param_1 + 0x378) = uVar5;
  cVar4 = (**(code **)(*param_2 + 0x48))(param_2);
  if (((cVar4 == '\0') || (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) ||
     (((((longlong *)param_2[2] != (longlong *)0x0 &&
        (cVar4 = (**(code **)(*(longlong *)param_2[2] + 0x48))(), cVar4 != '\0')) &&
       ((*(char *)(param_2[2] + 8) == '\x01' || (*(char *)(param_2[2] + 8) == '\b')))) ||
      (((longlong *)param_2[2] != (longlong *)0x0 &&
       ((cVar4 = (**(code **)(*(longlong *)param_2[2] + 0x48))(), cVar4 != '\0' &&
        (*(char *)(param_2[2] + 8) == '\x02')))))))) {
    uVar5 = 1;
  }
  else {
    uVar5 = 0;
  }
  *(undefined1 *)(param_1 + 0x379) = uVar5;
  if (*(char *)(_DAT_142e98bc8 + 0x7280) == '\0') {
    lVar11 = *(longlong *)(_DAT_142e98bc8 + 0xe0);
    plVar8 = *(longlong **)(lVar11 + 0x10);
    if (((plVar8 != (longlong *)0x0) && (cVar4 = (**(code **)(*plVar8 + 0x48))(), cVar4 != '\0')) &&
       (*(char *)(*(longlong *)(lVar11 + 0x10) + 8) == '\x02')) goto LAB_141aacbaf;
    cVar4 = *(char *)(param_1 + 0x379);
  }
  else {
LAB_141aacbaf:
    *(undefined2 *)(param_1 + 0x378) = 0x100;
    cVar4 = '\x01';
  }
  lVar11 = *(longlong *)(param_1 + 0x268);
  lVar3 = *(longlong *)(lVar11 + 0x1a8);
  if (cVar4 == '\0') {
    if (lVar3 != 0) {
      FUN_141676630(lVar3,0x4b2,0x494,0x482);
      lVar11 = *(longlong *)(param_1 + 0x268);
    }
    FUN_14165bb30(lVar11,*(undefined1 *)(param_1 + 0x378),1);
  }
  else if (lVar3 != 0) {
    FUN_141676c00(lVar3,0x494,0x482);
  }
LAB_141aacc15:
  if (*(longlong *)(param_1 + 0x318) != param_3) {
    *(longlong *)(param_1 + 0x318) = param_3;
    if (*(longlong *)(param_1 + 0x240) != 0) {
      FUN_141a58b90(*(longlong *)(param_1 + 0x240),param_3);
    }
    *(undefined1 *)(param_1 + 0x37a) = 0;
  }
  if (*(longlong *)(param_1 + 0x238) != 0) {
    FUN_141a93270(*(longlong *)(param_1 + 0x238),*(undefined8 *)(param_1 + 0x308));
  }
  if (*(longlong *)(param_1 + 0x248) != 0) {
    lVar11 = _DAT_142c0a268;
    if (((*(char *)(*(longlong *)(param_1 + 0x308) + 0x1e0) == '\0') &&
        ((*(byte *)(*(longlong *)(param_1 + 0x308) + 0x288) & 4) == 0)) &&
       (1 < (byte)(*(char *)(*(longlong *)(*(longlong *)(param_1 + 0x310) + 0x10) + 8) - 8U))) {
      uVar9 = 1;
    }
    else {
      if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
         (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
        lVar11 = (ulonglong)
                 *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xd44 +
                           (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                 (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      }
      uVar9 = 0;
    }
    FUN_141a84c30(*(longlong *)(param_1 + 0x248),uVar9,lVar11);
  }
  FUN_141a9faa0(param_1);
  FUN_141720240(&DAT_142c64650);
  DAT_142c671ac = *(undefined1 *)(*(longlong *)(param_1 + 0x308) + 8);
  _DAT_142c67198 = *(undefined2 *)(*(longlong *)(*(longlong *)(param_1 + 0x308) + 0xc0) + 8);
  uVar9 = FUN_14171cec0(&DAT_142c64650,0xeb94);
  uVar10 = FUN_1417f4470();
  uVar10 = FUN_140014490(uVar10);
  FUN_14171f660(uVar9,uVar10);
  FUN_141d17190(*(longlong *)(param_1 + 600) + 0x140,9,uVar10);
  lVar11 = _DAT_142e98bc8;
  plVar8 = *(longlong **)(param_1 + 0x308);
  if ((((char)plVar8[0x3c] == '\0') && ((*(byte *)(plVar8 + 0x51) & 4) == 0)) &&
     (1 < (byte)(*(char *)(*(longlong *)(*(longlong *)(param_1 + 0x310) + 0x10) + 8) - 8U))) {
    if (*(longlong *)(param_1 + 0x248) != 0) {
      iVar6 = *(int *)(*(longlong *)(param_1 + 0x248) + 0x238);
    }
  }
  else {
    iVar6 = 0xc;
  }
  uVar9 = *(undefined8 *)(param_1 + 600);
  if (((*(longlong **)(_DAT_142e98bc8 + 0xe0) != (longlong *)0x0) &&
      (cVar4 = (**(code **)(**(longlong **)(_DAT_142e98bc8 + 0xe0) + 0x48))(), cVar4 != '\0')) &&
     (((plVar2 = *(longlong **)(*(longlong *)(lVar11 + 0xe0) + 0x18), plVar2 != (longlong *)0x0 &&
       ((cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0' && (plVar8 != (longlong *)0x0)
        ))) && (cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar4 != '\0')))) {
    bVar1 = *(byte *)(plVar8 + 1);
    if (*(byte *)(plVar2 + 1) == bVar1) {
      cVar4 = -1;
    }
    else if (bVar1 < 0x79) {
      cVar4 = *(char *)((ulonglong)bVar1 + 0xd0 + (longlong)plVar2);
    }
    else {
      cVar4 = -1;
    }
    iVar6 = cVar4 + iVar6;
    iVar7 = 0;
    if ((-1 < iVar6) && (iVar7 = iVar6, 100 < iVar6)) {
      iVar7 = 100;
    }
    FUN_141a8d140(uVar9,plVar8,(int)cVar4,iVar7);
  }
  lVar11 = FUN_140685840();
  FUN_141a89bb0(*(undefined8 *)(param_1 + 0x260),*(undefined8 *)(param_1 + 0x308),
                *(undefined4 *)(lVar11 + 0x630));
  if (((((*(longlong **)(param_1 + 0x308) != (longlong *)0x0) &&
        (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x308) + 0x48))(), cVar4 != '\0')) &&
       (*(longlong **)(param_1 + 0x310) != (longlong *)0x0)) &&
      ((cVar4 = (**(code **)(**(longlong **)(param_1 + 0x310) + 0x48))(), cVar4 != '\0' &&
       (*(longlong **)(param_1 + 0x318) != (longlong *)0x0)))) &&
     (cVar4 = (**(code **)(**(longlong **)(param_1 + 0x318) + 0x48))(), cVar4 != '\0')) {
    plVar8 = *(longlong **)(param_1 + 0x328);
    if ((plVar8 == (longlong *)0x0) ||
       (cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar4 == '\0')) {
      plVar8 = *(longlong **)(param_1 + 0x310);
    }
    if ((plVar8 == (longlong *)0x0) ||
       (cVar4 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar4 == '\0')) {
      bVar12 = true;
    }
    else {
      bVar12 = plVar8 != *(longlong **)(_DAT_142e98bc8 + 0xe0);
    }
    uVar9 = _DAT_14350a4b8;
    cVar4 = *(char *)(param_1 + 0x37a);
    if (cVar4 != *(char *)(param_1 + 0x37b)) {
      if (cVar4 == '\0') {
        FUN_141720240(&DAT_142c64650);
        _DAT_142c67198 = (undefined2)plVar8[1];
        _DAT_142c6719a = *(undefined2 *)(*(longlong *)(param_1 + 0x310) + 8);
        _DAT_142c6719c = 0;
        _DAT_142c671a0 = 0;
        uVar9 = FUN_14171cec0(&DAT_142c64650,0x428810);
        func_0x00014168f190(_DAT_14350a4b8,bVar12,uVar9,0);
      }
      else {
        uVar10 = FUN_1418d5f10(plVar8,*(undefined8 *)(param_1 + 0x310),
                               *(undefined8 *)(*(longlong *)(param_1 + 0x308) + 0xc0),
                               *(undefined8 *)(param_1 + 0x318),3,cVar4,&stack0x00000008);
        func_0x00014168f190(uVar9,bVar12,uVar10,0);
      }
      *(undefined1 *)(param_1 + 0x37b) = *(undefined1 *)(param_1 + 0x37a);
      *(undefined2 *)(param_1 + 0x37c) = 0;
    }
  }
  return;
}

