
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_141461470(longlong param_1,longlong *param_2,int *param_3,short param_4)

{
  longlong *plVar1;
  longlong *plVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  char cVar5;
  int iVar6;
  longlong lVar7;
  uint uVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  uint *puVar12;
  undefined8 uStackX_10;
  undefined8 uStackX_18;
  short sStackX_20;
  undefined *puStack_50;
  uint *puStack_48;
  
  sStackX_20 = param_4;
  if (((param_3 != (int *)0x0) && (*(longlong **)(_DAT_142e98bc8 + 0xe0) == param_2)) &&
     (lVar7 = FUN_140685840(), *(int *)(lVar7 + 0x3198) <= *param_3)) {
    return (longlong *)0x0;
  }
  puStack_50 = &UNK_142578a30;
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection();
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_48 = (uint *)0x0;
  }
  else {
    puStack_48 = (uint *)FUN_140011170();
  }
  puVar12 = puStack_48;
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection();
  }
  plVar11 = (longlong *)0x0;
  if ((puVar12 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection();
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_48 = (uint *)0x0;
    }
    else {
      puStack_48 = (uint *)FUN_140011170();
    }
    puVar12 = puStack_48;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection();
    }
  }
  uStackX_10 = 0;
  if ((*(uint **)(param_1 + 8) == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_1414615d8:
    uStackX_18 = 0;
  }
  else {
    uVar8 = **(uint **)(param_1 + 8);
    if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar8)) goto LAB_1414615d8;
    uStackX_18 = *(undefined8 *)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
  }
  FUN_140030340(&puStack_50,&uStackX_18,&uStackX_10);
  if ((puVar12 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar12 < _DAT_1434c8660)) {
      plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar12 * 8);
      goto joined_r0x000141461631;
    }
  }
  plVar10 = (longlong *)0x0;
joined_r0x000141461631:
  for (; plVar10 != (longlong *)0x0; plVar10 = (longlong *)plVar10[1]) {
    plVar9 = (longlong *)*plVar10;
    if ((*(byte *)(plVar9 + 100) & 1) == 0) {
      cVar5 = FUN_141933340(plVar9,&uStackX_10,0xffff,0);
      if (cVar5 == '\0') {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (*(uint **)(param_1 + 8) == (uint *)0x0) {
          uVar8 = 0x14000;
        }
        else {
          uVar8 = **(uint **)(param_1 + 8);
        }
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar8)) {
          puVar4 = (undefined8 *)0x0;
        }
        else {
          puVar4 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
        }
        while (puVar4 != (undefined8 *)0x0) {
          if ((longlong *)*puVar4 == plVar9) {
            puVar3 = (undefined8 *)puVar4[1];
            FUN_140010dd0(0x1434c8620,puVar4,uVar8);
            puVar4 = puVar3;
          }
          else {
            puVar4 = (undefined8 *)puVar4[1];
          }
        }
        goto LAB_1414616c6;
      }
      if ((299 < (ushort)(param_4 - 1U)) || (iVar6 = FUN_14170c080(plVar9,param_4), iVar6 != 0))
      goto LAB_141461765;
      if ((plVar11 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar5 == '\0')) {
        plVar11 = plVar9;
      }
    }
    else {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (*(uint **)(param_1 + 8) == (uint *)0x0) {
        uVar8 = 0x14000;
      }
      else {
        uVar8 = **(uint **)(param_1 + 8);
      }
      if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar8)) {
        plVar2 = (longlong *)0x0;
      }
      else {
        plVar2 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
      }
      while (plVar2 != (longlong *)0x0) {
        if ((longlong *)*plVar2 == plVar9) {
          plVar1 = (longlong *)plVar2[1];
          FUN_140010dd0(0x1434c8620,plVar2,uVar8);
          plVar2 = plVar1;
        }
        else {
          plVar2 = (longlong *)plVar2[1];
        }
      }
LAB_1414616c6:
      param_4 = sStackX_20;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
        param_4 = sStackX_20;
      }
    }
  }
  plVar9 = plVar11;
  if (((((*(longlong **)(_DAT_142e98bc8 + 0xe0) != param_2) && ((*(byte *)(param_2 + 100) & 1) == 0)
        ) && (cVar5 = FUN_141933340(param_2,&uStackX_10,0xffff,0), cVar5 != '\0')) &&
      ((plVar9 = param_2, (ushort)(param_4 - 1U) < 300 &&
       (iVar6 = FUN_14170c080(param_2,param_4), iVar6 == 0)))) &&
     ((plVar11 == (longlong *)0x0 ||
      (cVar5 = (**(code **)(*plVar11 + 0x48))(plVar11), plVar9 = plVar11, cVar5 == '\0')))) {
    plVar9 = param_2;
  }
LAB_141461765:
  if ((puVar12 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    FUN_140015010(0x1434c8620,*puVar12);
    FUN_140015180(0x1434c8668,puVar12);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  return plVar9;
}

