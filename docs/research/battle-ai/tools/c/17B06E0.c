
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_1417b06e0(longlong *param_1)

{
  ushort uVar1;
  longlong *plVar2;
  int iVar3;
  char cVar4;
  char cVar5;
  uint uVar6;
  longlong lVar7;
  longlong *plVar8;
  int iVar9;
  longlong *plVar10;
  int iVar11;
  longlong *plVar12;
  int iVar13;
  
  if ((param_1 == (longlong *)0x0) || (cVar4 = (**(code **)(*param_1 + 0x48))(), cVar4 == '\0')) {
    return (longlong *)0x0;
  }
  cVar4 = (**(code **)(*param_1 + 0x48))(param_1);
  if ((cVar4 != '\0') &&
     (((ushort)((short)param_1[1] + 0xec13U) < 100 || ((ushort)((short)param_1[1] - 0x7d1U) < 100)))
     ) {
    return (longlong *)0x270f;
  }
  lVar7 = FUN_1417ea330();
  cVar4 = func_0x0001417ea420(lVar7 + 8,6);
  plVar12 = (longlong *)param_1[2];
  if ((((plVar12 == (longlong *)0x0) ||
       (cVar5 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar5 == '\0')) ||
      ((byte)((char)plVar12[1] - 0xcU) < 3)) &&
     ((cVar5 = FUN_1417b7ca0(param_1), cVar5 == '\0' && (cVar4 != '\x02')))) {
    return (longlong *)(ulonglong)*(ushort *)((longlong)param_1 + 0x36);
  }
  uVar1 = *(ushort *)((longlong)param_1 + 0x36);
  plVar12 = (longlong *)0x0;
  iVar11 = 0;
  iVar13 = iVar11;
  if ((char)param_1[7] == '\x01') {
    lVar7 = FUN_140685840();
    iVar13 = *(int *)(lVar7 + 0x2d60);
  }
  plVar8 = plVar12;
  plVar10 = plVar12;
  iVar3 = iVar11;
  if ((*(uint **)(_DAT_142e98bc8 + 0x60) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar6 = **(uint **)(_DAT_142e98bc8 + 0x60);
    if ((_DAT_1434c8630 != 0) && (uVar6 < _DAT_1434c8660)) {
      plVar8 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar6 * 8);
    }
  }
  for (; plVar8 != (longlong *)0x0; plVar8 = (longlong *)plVar8[1]) {
    plVar2 = (longlong *)*plVar8;
    if ((((plVar2 != (longlong *)0x0) &&
         (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) &&
        ((longlong *)plVar2[6] == param_1)) &&
       ((*(char *)((longlong)plVar2 + 0x24) == '\x02' &&
        ((uint)plVar10 < (uint)*(byte *)((longlong)plVar2 + 0x25))))) {
      plVar10 = (longlong *)(ulonglong)(uint)*(byte *)((longlong)plVar2 + 0x25);
    }
    iVar3 = (int)plVar10;
  }
  iVar9 = iVar11;
  if (*(char *)((longlong)param_1 + 0x309) != '\0') {
    lVar7 = FUN_140685840();
    iVar9 = *(int *)(lVar7 + 0x2d64);
  }
  if (cVar4 == '\x01') {
    lVar7 = FUN_140685840();
    iVar11 = *(int *)(lVar7 + 0x2d68);
  }
  else if (cVar4 == '\x03') {
    lVar7 = FUN_140685840();
    iVar11 = *(int *)(lVar7 + 0x2d6c);
  }
  uVar6 = (uint)uVar1 + iVar11 + iVar9 + iVar3 + iVar13 + 1;
  plVar8 = (longlong *)(ulonglong)uVar6;
  if ((int)uVar6 < 1) {
    plVar8 = plVar12;
  }
  return plVar8;
}

