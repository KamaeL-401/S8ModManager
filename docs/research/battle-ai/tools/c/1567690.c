
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_141567690(longlong *param_1)

{
  uint uVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  int *piVar9;
  undefined4 *puVar10;
  undefined8 *puVar11;
  undefined4 uVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined4 uStack_60;
  undefined8 uStack_58;
  float fStack_30;
  
  uVar1 = *(uint *)((longlong)param_1 + 0x14);
  if (0x22 < uVar1) {
    return false;
  }
  bVar13 = false;
  *(uint *)((longlong)param_1 + 0xc) = uVar1;
  *(undefined4 *)((longlong)param_1 + 0x14) = 0xffffffff;
  if (uVar1 == 0xffffffff) {
    return false;
  }
  uVar12 = 0;
  lVar6 = FUN_1417ea330();
  cVar4 = func_0x0001417ea420(lVar6 + 8,0x24);
  if ((char)param_1[3] == '\x02') {
    bVar14 = true;
  }
  else {
    bVar14 = cVar4 == '\0';
    if ((char)param_1[3] == '\x01') {
      bVar14 = bVar13;
    }
  }
  bVar15 = false;
  if (_DAT_142e99728 == (longlong *)0x0) goto LAB_14156779f;
  puVar2 = (undefined8 *)*_DAT_142e99728;
  puVar7 = puVar2;
  puVar11 = (undefined8 *)puVar2[1];
  if (*(char *)((longlong)puVar2[1] + 0x19) == '\0') {
    do {
      puVar8 = puVar11;
      if (*(int *)((longlong)puVar8 + 0x1c) < *(int *)((longlong)param_1 + 0xc)) {
        puVar11 = (undefined8 *)puVar8[2];
        puVar8 = puVar7;
      }
      else {
        puVar11 = (undefined8 *)*puVar8;
      }
      puVar7 = puVar8;
    } while (*(char *)((longlong)puVar11 + 0x19) == '\0');
    if ((puVar8 == puVar2) ||
       (*(int *)((longlong)param_1 + 0xc) < *(int *)((longlong)puVar8 + 0x1c))) goto LAB_141567751;
  }
  else {
LAB_141567751:
    puVar8 = puVar2;
  }
  if (puVar2 == puVar8) {
    piVar9 = (int *)0x142c7f440;
  }
  else {
    piVar9 = (int *)(puVar8 + 4);
  }
  if ((*piVar9 == 0) && ((uint)piVar9[1] < 0x23)) {
    lVar6 = (longlong)piVar9[1] * 0xc;
    puVar10 = (undefined4 *)(lVar6 + 0x142c67484);
    if (bVar14 == false) {
      puVar10 = (undefined4 *)(lVar6 + 0x142c67634);
    }
    uVar12 = *puVar10;
  }
LAB_14156779f:
  if ((int)param_1[0x18] != 0) {
    plVar3 = *(longlong **)(*param_1 + 0x38);
    if (plVar3 != (longlong *)0x0) {
      (**(code **)(*plVar3 + 0x4a8))(plVar3,(int)param_1[0x18],0);
    }
    *(undefined4 *)(param_1 + 0x18) = 0;
  }
  if (*param_1 != 0) {
    puVar2 = *(undefined8 **)(*param_1 + 0x38);
    if (puVar2 != (undefined8 *)0x0) {
      iVar5 = (**(code **)*puVar2)();
      bVar15 = iVar5 == 0;
    }
    if (bVar15) {
      FUN_14124e4c0(&uStack_88,0,0x80);
      uStack_7c = *(undefined4 *)((longlong)param_1 + 0x1c);
      uStack_60 = *(undefined4 *)((longlong)param_1 + 0xbc);
      uStack_74 = *(undefined4 *)((longlong)param_1 + 0xdc);
      fStack_30 = *(float *)((longlong)param_1 + 0xcc) / _DAT_1427aade4;
      uStack_88 = 0x62;
      uStack_80 = 1;
      uStack_70 = 0;
      uStack_68 = 0;
      uStack_58 = 0;
      uStack_78 = _DAT_142756574;
      plVar3 = *(longlong **)(*param_1 + 0x38);
      if (plVar3 != (longlong *)0x0) {
        uStack_84 = uVar12;
        (**(code **)(*plVar3 + 0x3a8))(plVar3,&uStack_88,param_1 + 0x18);
      }
      bVar13 = true;
    }
  }
  return bVar13;
}

