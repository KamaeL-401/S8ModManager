
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1414a5020(longlong param_1,longlong *param_2,longlong *param_3,byte param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  bool bVar8;
  uint *puVar9;
  char cVar10;
  int iVar11;
  int iVar12;
  ulonglong in_RAX;
  longlong *plVar13;
  longlong lVar14;
  longlong lVar15;
  longlong lVar16;
  ulonglong uVar17;
  uint uStackX_10;
  undefined *puStack_70;
  uint *puStack_68;
  longlong *plStack_60;
  longlong *plStack_58;
  undefined2 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  
  uStackX_10 = 0;
  if ((param_2 == (longlong *)0x0) || (param_3 == (longlong *)0x0)) {
    return in_RAX & 0xffffffffffffff00;
  }
  lVar14 = param_3[3];
  if (param_2[3] == 0) {
    uVar17 = (ulonglong)param_2 & 0xffffffffffffff00;
  }
  else {
    uVar17 = (ulonglong)*(byte *)(param_2[3] + 8);
  }
  if (lVar14 == 0) {
    cVar10 = '\0';
  }
  else {
    cVar10 = *(char *)(lVar14 + 8);
  }
  if ((0x77 < (byte)((char)uVar17 - 1U)) || ((char)uVar17 != cVar10)) {
    uStack_50 = 1;
    uStack_48 = 0;
    uStack_40 = 0;
    plStack_60 = param_2;
    plStack_58 = param_3;
    cVar10 = FUN_14178f7d0(&plStack_60,uVar17,param_3,param_4,0xfffffffffffffffe);
    if (((cVar10 == '\0') && (cVar10 = FUN_1417b6aa0(param_2,param_3,0), cVar10 != '\x04')) &&
       (((((cVar10 = (**(code **)(*param_2 + 0x48))(param_2), cVar10 == '\0' ||
           (cVar10 = (**(code **)(*param_3 + 0x48))(param_3), cVar10 == '\0')) ||
          (plVar13 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,param_2,param_3),
          plVar13 == (longlong *)0x0)) ||
         ((cVar10 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar10 == '\0' ||
          ((char)plVar13[3] != '\x02')))) || ((*(byte *)((longlong)plVar13 + 0x19) & 1) != 0)))) {
      bVar4 = false;
      goto LAB_1414a5128;
    }
  }
  bVar4 = true;
LAB_1414a5128:
  bVar5 = false;
  puStack_70 = &UNK_14258c038;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  plVar13 = (longlong *)0x0;
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_68 = (uint *)0x0;
  }
  else {
    puStack_68 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar9 = puStack_68;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_1417b6b40(param_3,&puStack_70,0);
  if ((puVar9 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (plVar13 = (longlong *)0x0, *puVar9 < _DAT_1434c8660)) {
      plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar9 * 8);
    }
  }
  for (; plVar13 != (longlong *)0x0; plVar13 = (longlong *)plVar13[1]) {
    if (*(char *)(*plVar13 + 0xe) == '\x01') {
      bVar5 = true;
    }
  }
  if ((lVar14 == 0) ||
     (((*(char *)(lVar14 + 0x1e0) == '\0' && ((*(byte *)(lVar14 + 0x288) & 4) == 0)) ||
      (iVar11 = FUN_141712da0(lVar14), 2 < iVar11)))) {
    bVar6 = false;
  }
  else {
    bVar6 = true;
  }
  if ((*(char *)(param_1 + 0x14) == '\0') ||
     (((cVar10 = (**(code **)(*param_3 + 0x48))(param_3), cVar10 != '\0' &&
       (((((longlong *)param_3[2] == (longlong *)0x0 ||
          (cVar10 = (**(code **)(*(longlong *)param_3[2] + 0x48))(), cVar10 == '\0')) ||
         (*(char *)(param_3[2] + 8) != '\r')) &&
        ((*(longlong **)(_DAT_142e98bc8 + 0x1ee2b8) != (longlong *)0x0 &&
         (lVar14 = func_0x000141e3ff30(*(longlong *)
                                        (**(longlong **)(_DAT_142e98bc8 + 0x1ee2b8) + 0x50) + 0x108,
                                       param_3), lVar14 != 0)))))) &&
      (cVar10 = FUN_141e301c0(lVar14), cVar10 == '\0')))) {
    bVar7 = false;
  }
  else {
    bVar7 = true;
  }
  cVar10 = (**(code **)(*param_3 + 0x48))(param_3);
  if (cVar10 == '\0') {
    bVar8 = false;
  }
  else if (((ushort)((short)param_3[1] + 0xec13U) < 100) ||
          ((cVar10 = (**(code **)(*param_3 + 0x48))(param_3), cVar10 != '\0' &&
           ((ushort)((short)param_3[1] + 0xeffbU) < 0x37)))) {
    bVar8 = true;
  }
  else {
    bVar8 = false;
  }
  lVar14 = FUN_1417ea330();
  cVar10 = func_0x0001417ea420(lVar14 + 8,7);
  if (((((cVar10 == '\0') && (*(char *)(param_1 + 0x13) == '\0')) &&
       (*(char *)(*(longlong *)(param_1 + 8) + 0x18) != '\0')) && ((!bVar4 && (!bVar5)))) &&
     ((!bVar6 && ((bVar7 && (!bVar8)))))) {
    if (*(char *)(*(longlong *)(param_1 + 8) + 0x1a) == '\0') {
      cVar10 = *(char *)(param_1 + 0x15);
    }
    else {
      cVar10 = *(char *)(param_1 + 0x16);
    }
    if (cVar10 != '\0') {
      lVar14 = FUN_140685840();
      bVar1 = *(byte *)((longlong)param_3 + 0x62);
      lVar15 = FUN_140685840();
      lVar16 = FUN_140685840();
      iVar11 = *(int *)(lVar14 + 0x2094);
      iVar2 = *(int *)(lVar15 + 0x2098);
      iVar3 = *(int *)(lVar16 + 0x209c);
      iVar12 = FUN_1414a9950(param_1,100);
      uStackX_10 = (uint)(iVar12 < (int)((float)(int)(iVar11 - (uint)bVar1) / (float)iVar2 +
                                        (float)(int)(iVar3 * (uint)param_4)));
    }
  }
  if ((puVar9 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar9);
    FUN_140015180(0x1434c8668,puVar9);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return (ulonglong)uStackX_10;
}

