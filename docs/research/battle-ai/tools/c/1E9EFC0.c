
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_141e9efc0(longlong param_1,longlong *param_2)

{
  longlong *plVar1;
  uint *puVar2;
  char cVar3;
  uint uVar4;
  longlong lVar5;
  longlong lVar6;
  ulonglong uVar7;
  uint uVar8;
  longlong *plVar9;
  longlong *plVar11;
  undefined *puStack_40;
  uint *puStack_38;
  longlong *plVar10;
  
  lVar5 = _DAT_142e98bc8;
  plVar1 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  plVar10 = (longlong *)0x0;
  plVar9 = (longlong *)0x0;
  plVar11 = plVar10;
  if ((plVar1 != (longlong *)0x0) && (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0'))
  {
    plVar11 = *(longlong **)(*(longlong *)(lVar5 + 0xe0) + 0x20);
  }
  puStack_40 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_38 = (uint *)0x0;
  }
  else {
    puStack_38 = (uint *)FUN_140011170(0x1434c8668);
  }
  puVar2 = puStack_38;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  uVar8 = 0x14000;
  if ((plVar1 == (longlong *)0x0) || (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 == '\0'))
  {
LAB_141e9f135:
    if ((plVar11 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar3 != '\0')) {
      if (puVar2 != (uint *)0x0) {
        uVar8 = *puVar2;
      }
      lVar5 = *(longlong *)(_DAT_1434c8648 + (ulonglong)uVar8 * 8);
      lVar6 = FUN_140685840();
      uVar7 = *(int *)(lVar6 + 0x26c) * lVar5;
      if (*(uint *)((longlong)plVar11 + 0xbc) <= uVar7 &&
          uVar7 - *(uint *)((longlong)plVar11 + 0xbc) != 0) {
        if (*param_2 == 0) goto LAB_141e9f1c9;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          lVar5 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
          *param_2 = (ulonglong)
                     *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xafb + lVar5) + lVar5;
          goto LAB_141e9f1c9;
        }
        goto LAB_141e9f1b7;
      }
    }
    plVar9 = (longlong *)0x1;
  }
  else {
    FUN_141e89560(plVar1[4],&puStack_40,0,param_1 + 0x2e8,0);
    if (puVar2 == (uint *)0x0) {
      uVar4 = 0x14000;
    }
    else {
      uVar4 = *puVar2;
    }
    uVar7 = *(ulonglong *)(_DAT_1434c8648 + (ulonglong)uVar4 * 8);
    lVar5 = FUN_140685840();
    if (uVar7 <= (ulonglong)(longlong)*(int *)(lVar5 + 0x3b38)) goto LAB_141e9f135;
    plVar9 = plVar10;
    if (*param_2 == 0) goto LAB_141e9f1c9;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar5 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      *param_2 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xafc + lVar5) +
                 lVar5;
      goto LAB_141e9f1c9;
    }
LAB_141e9f1b7:
    *param_2 = _DAT_142c0a268;
    plVar9 = plVar10;
  }
LAB_141e9f1c9:
  if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar2);
    FUN_140015180(0x1434c8668,puVar2);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return plVar9;
}

