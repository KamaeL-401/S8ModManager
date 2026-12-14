
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b940c0(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  int iVar4;
  uint uVar5;
  ulonglong uVar6;
  uint uVar7;
  uint *puVar8;
  
  puVar8 = *(uint **)(param_1 + 0x2070);
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b93880(param_1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    do {
      iVar4 = FUN_141b93b30(param_1);
    } while (0 < iVar4);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b93e70(param_1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b91950(param_1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b931c0(param_1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b916d0(param_1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b91230(param_1,0);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b91230(param_1,1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    uVar7 = 1;
    uVar5 = 1;
    do {
      do {
        iVar4 = FUN_141b90cb0(param_1,uVar5 & 0xff,0xffffffff);
      } while (iVar4 != 0);
      do {
        iVar4 = FUN_141b90cb0(param_1,uVar5 & 0xff,0);
      } while (iVar4 != 0);
      do {
        iVar4 = FUN_141b90cb0(param_1,uVar5 & 0xff,1);
      } while (iVar4 != 0);
      do {
        iVar4 = FUN_141b90cb0(param_1,uVar5 & 0xff,2);
      } while (iVar4 != 0);
      uVar7 = uVar7 + 1;
      uVar5 = uVar7;
    } while (uVar7 != 6);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) != 0) {
    FUN_141b90840(param_1);
    puVar8 = *(uint **)(param_1 + 0x2070);
  }
  if (puVar8 == (uint *)0x0) {
    uVar6 = 0x14000;
  }
  else {
    uVar6 = (ulonglong)*puVar8;
  }
  if (*(longlong *)(_DAT_1434c8630 + uVar6 * 8) == 0) {
    return;
  }
  if ((puVar8 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puVar8 < _DAT_1434c8660)) {
      plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar8 * 8);
      goto joined_r0x000141b94391;
    }
  }
  plVar3 = (longlong *)0x0;
joined_r0x000141b94391:
  do {
    if (plVar3 == (longlong *)0x0) break;
    lVar1 = *plVar3;
    plVar2 = (longlong *)plVar3[1];
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
      puVar8 = *(uint **)(param_1 + 0x2070);
    }
    if (puVar8 == (uint *)0x0) {
      uVar5 = 0x14000;
    }
    else {
      uVar5 = *puVar8;
    }
    FUN_140010dd0(0x1434c8620,plVar3,uVar5);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
    if (lVar1 != 0) {
      func_0x000141228704(lVar1,0x38);
    }
    puVar8 = *(uint **)(param_1 + 0x2070);
    if (puVar8 == (uint *)0x0) {
      uVar5 = 0x14000;
    }
    else {
      uVar5 = *puVar8;
    }
    plVar3 = plVar2;
  } while (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar5 * 8) != 0);
  FUN_140010a20(param_1 + 0x2068);
  return;
}

