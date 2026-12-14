
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong FUN_141798960(longlong param_1,longlong *param_2,undefined8 param_3,undefined1 param_4)

{
  undefined8 uVar1;
  undefined1 auVar2 [16];
  longlong *plVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  char cVar6;
  longlong lVar7;
  longlong *plVar8;
  undefined1 (*pauVar9) [16];
  undefined4 uVar10;
  int iVar11;
  short sVar12;
  uint *puVar13;
  longlong *plVar14;
  longlong *plVar15;
  uint uVar16;
  undefined1 auStack_d8 [4];
  undefined2 uStack_d4;
  undefined1 auStack_d2 [10];
  undefined *puStack_c8;
  uint *puStack_c0;
  undefined8 uStack_b8;
  longlong *plStack_b0;
  longlong *plStack_a8;
  short sStack_a0;
  undefined1 auStack_9c [16];
  undefined8 uStack_8c;
  undefined *puStack_78;
  undefined4 *puStack_70;
  undefined8 uStack_60;
  longlong *plStack_58;
  undefined8 uStack_50;
  
  uStack_50 = 0xfffffffffffffffe;
  puStack_c8 = &UNK_142578a30;
  plVar14 = (longlong *)0x0;
  puStack_c0 = (uint *)0x0;
  FUN_140010d10(&puStack_c8);
  uVar5 = _DAT_1420838c0;
  uVar4 = _UNK_1420838b8;
  uVar1 = _DAT_1420838b0;
  uStack_b8 = 0;
  plStack_b0 = (longlong *)0x0;
  plStack_a8 = (longlong *)0x0;
  sStack_a0 = 0;
  auStack_9c._8_8_ = _UNK_1420838b8;
  auStack_9c._0_8_ = _DAT_1420838b0;
  uStack_8c = _DAT_1420838c0;
  lVar7 = FUN_1417633c0(&puStack_78,param_2,param_3,param_4);
  if ((puStack_c0 == (uint *)0x0) || (puVar13 = puStack_c0, _DAT_1434c8628 == 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (_DAT_1434c86a0 == _DAT_1434c8698) {
      puStack_c0 = (uint *)0x0;
    }
    else {
      puStack_c0 = (uint *)FUN_140011170(0x1434c8668);
    }
    puVar13 = puStack_c0;
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  uStack_60 = 0;
  plStack_58 = plVar14;
  if ((*(uint **)(lVar7 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar16 = **(uint **)(lVar7 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar16 < _DAT_1434c8660)) {
      plStack_58 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar16 * 8);
    }
  }
  FUN_140030340(&puStack_c8,&plStack_58,&uStack_60);
  puStack_78 = &UNK_142578a30;
  uVar16 = 0x14000;
  if ((puStack_70 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
    if (_DAT_142e9a6ec != 0) {
      EnterCriticalSection(0x142e9a720);
    }
    if (puStack_70 == (undefined4 *)0x0) {
      uVar10 = 0x14000;
    }
    else {
      uVar10 = *puStack_70;
    }
    FUN_140015010(0x1434c8620,uVar10);
    FUN_140015180(0x1434c8668,puStack_70);
    if (_DAT_142e9a6ec != 0) {
      LeaveCriticalSection(0x142e9a720);
    }
  }
  puStack_70 = (undefined4 *)0x0;
  if (puVar13 != (uint *)0x0) {
    uVar16 = *puVar13;
  }
  if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar16 * 8) == 0) {
    FUN_1400d9100(param_1,&puStack_c8);
    *(undefined8 *)(param_1 + 0x10) = 0;
    *(undefined8 *)(param_1 + 0x18) = 0;
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined2 *)(param_1 + 0x28) = 0;
    *(undefined8 *)(param_1 + 0x2c) = uVar1;
    *(undefined8 *)(param_1 + 0x34) = uVar4;
    *(undefined8 *)(param_1 + 0x3c) = uVar5;
  }
  else {
    plVar3 = plVar14;
    plVar15 = plStack_b0;
    if ((puVar13 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if ((_DAT_1434c8630 != 0) && (*puVar13 < _DAT_1434c8660)) {
        plVar3 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar13 * 8);
      }
    }
    for (; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[1]) {
      plVar8 = (longlong *)*plVar3;
      if (plVar8 != (longlong *)0x0) {
        uStack_d4 = 0;
        auStack_d2[0] = 0;
        if ((((param_2 == (longlong *)0x0) ||
             (cVar6 = (**(code **)(*param_2 + 0x48))(param_2), cVar6 == '\0')) ||
            (cVar6 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar6 == '\0')) ||
           (((plVar8 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,param_2,plVar8),
             plVar8 == (longlong *)0x0 ||
             (cVar6 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar6 == '\0')) ||
            ((*(byte *)((longlong)plVar8 + 0x19) & 1) != 0)))) {
          auStack_d8[0] = 0;
          if (plVar14 == plVar15) {
            FUN_1405a0f00(&uStack_b8,plVar15,auStack_d8);
            plVar15 = plStack_b0;
            plVar14 = plStack_a8;
          }
          else {
            *(undefined1 *)plVar15 = 0;
            plStack_b0 = (longlong *)((longlong)plVar15 + 1);
            plVar15 = plStack_b0;
          }
        }
        else {
          auStack_d2[0] = (undefined1)plVar8[3];
          uStack_d4 = CONCAT11(uStack_d4._1_1_,1);
          if (plVar14 == plVar15) {
            FUN_1405a0f00(&uStack_b8,plVar15,auStack_d2);
            plVar15 = plStack_b0;
            plVar14 = plStack_a8;
          }
          else {
            *(undefined1 *)plVar15 = auStack_d2[0];
            plStack_b0 = (longlong *)((longlong)plVar15 + 1);
            plVar15 = plStack_b0;
          }
        }
      }
    }
    pauVar9 = (undefined1 (*) [16])FUN_141762f70(&puStack_78,param_2,&puStack_c8,param_4);
    auVar2 = *pauVar9;
    uVar1 = *(undefined8 *)pauVar9[1];
    uStack_8c._0_4_ = (int)uVar1;
    iVar11 = (auVar2._4_4_ + auVar2._12_4_ + (int)uStack_8c + auVar2._8_4_ + auVar2._0_4_) *
             (int)((ulonglong)uVar1 >> 0x20);
    sVar12 = ((short)(iVar11 / 100) + (short)(iVar11 >> 0x1f)) -
             (short)((longlong)iVar11 * 0x51eb851f >> 0x3f);
    sStack_a0 = sVar12;
    auStack_9c = auVar2;
    uStack_8c = uVar1;
    FUN_1400d9100(param_1,&puStack_c8);
    *(undefined8 *)(param_1 + 0x10) = uStack_b8;
    *(longlong **)(param_1 + 0x18) = plStack_b0;
    *(longlong **)(param_1 + 0x20) = plStack_a8;
    *(short *)(param_1 + 0x28) = sVar12;
    *(undefined1 (*) [16])(param_1 + 0x2c) = auVar2;
    *(undefined8 *)(param_1 + 0x3c) = uVar1;
  }
  plStack_a8 = (longlong *)0x0;
  uStack_b8 = 0;
  plStack_b0 = (longlong *)0x0;
  FUN_140129a20(&puStack_c8);
  return param_1;
}

