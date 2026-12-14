
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_141b97640(longlong *param_1)

{
  ushort uVar1;
  uint uVar2;
  longlong lVar3;
  code *pcVar4;
  longlong lVar5;
  char cVar6;
  longlong *plVar7;
  longlong *plVar8;
  uint uVar9;
  longlong *plVar10;
  uint uVar11;
  uint uVar12;
  longlong *plVar13;
  bool bVar14;
  
  lVar5 = _DAT_142ea65b8;
  uVar1 = *(ushort *)((longlong)param_1 + 0x24);
  plVar8 = (longlong *)0x0;
  plVar13 = plVar8;
  if ((ushort)(uVar1 - 1) < 0x4b0) {
    if (0x4b0 < (ulonglong)uVar1) {
      FUN_140584f70();
      pcVar4 = (code *)swi(3);
      plVar8 = (longlong *)(*pcVar4)();
      return plVar8;
    }
    plVar13 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar1 * 8);
  }
  *(undefined8 *)(_DAT_142ea65b8 + 0x2058) = *(undefined8 *)(_DAT_142ea65b8 + 0x2050);
  if ((plVar13 != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar6 != '\0')) {
    *(undefined2 *)(lVar5 + 0x1620) = *(undefined2 *)((longlong)param_1 + 0x24);
  }
  FUN_141b9d480();
  uVar12 = *(uint *)((longlong)param_1 + 0xc);
  if (uVar12 < *(uint *)(param_1 + 1)) {
    do {
      lVar3 = *param_1;
      uVar2 = *(uint *)(lVar3 + 4);
      uVar11 = 0;
      if (((uVar12 < uVar2) && (uVar2 != 0)) && (*(longlong *)(lVar3 + 8) != 0)) {
        uVar11 = *(uint *)((ulonglong)*(uint *)(*(longlong *)(lVar3 + 8) + (ulonglong)uVar12 * 4) +
                          *(longlong *)(lVar3 + 0x10));
      }
      plVar7 = plVar8;
      if (((uVar12 < uVar2) && (uVar2 != 0)) && (*(longlong *)(lVar3 + 8) != 0)) {
        plVar7 = (longlong *)
                 (*(longlong *)(lVar3 + 0x10) + 4 +
                 (ulonglong)*(uint *)(*(longlong *)(lVar3 + 8) + (ulonglong)uVar12 * 4));
      }
      plVar10 = plVar8;
      uVar2 = uVar12;
      if (uVar11 != 0) {
        do {
          if (plVar7 == (longlong *)0x0) break;
          plVar7 = (longlong *)FUN_141b97bc0();
          uVar2 = *(uint *)((longlong)param_1 + 0xc);
          if (uVar12 != uVar2) goto LAB_141b97769;
          uVar9 = (int)plVar10 + 1;
          plVar10 = (longlong *)(ulonglong)uVar9;
        } while (uVar9 < uVar11);
      }
      *(uint *)((longlong)param_1 + 0xc) = uVar2 + 1;
      uVar2 = uVar2 + 1;
LAB_141b97769:
      uVar12 = uVar2;
    } while (uVar12 < *(uint *)(param_1 + 1));
  }
  if (plVar13 == (longlong *)0x0) {
    bVar14 = false;
  }
  else {
    cVar6 = (**(code **)(*plVar13 + 0x48))(plVar13);
    if (cVar6 != '\0') {
      *(undefined2 *)(lVar5 + 0x1620) = 0;
    }
    cVar6 = (**(code **)(*plVar13 + 0x48))(plVar13);
    bVar14 = cVar6 != '\0';
  }
  if (bVar14) {
    plVar8 = plVar13;
  }
  return plVar8;
}

