
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141619460(longlong *param_1,uint *param_2)

{
  uint uVar1;
  undefined8 uVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *puVar6;
  uint *puVar7;
  undefined *puVar8;
  longlong lVar9;
  undefined8 *puVar10;
  longlong lVar11;
  undefined1 auStack_c8 [32];
  undefined *puStack_a8;
  undefined8 *puStack_98;
  undefined4 auStack_90 [2];
  uint *puStack_88;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined4 uStack_68;
  undefined8 uStack_60;
  uint uStack_58;
  undefined4 uStack_54;
  undefined8 uStack_50;
  undefined8 uStack_48;
  ulonglong uStack_40;
  ulonglong uStack_38;
  
  uStack_60 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_c8;
  lVar5 = *(longlong *)(param_2 + 2);
  param_1[0x40] = *(longlong *)param_2;
  param_1[0x41] = lVar5;
  puVar10 = (undefined8 *)0x0;
  *(undefined4 *)(param_1 + 0x47) = 0;
  (**(code **)(*param_1 + 0x308))();
  if (param_2[2] == 0) {
    FUN_1417e87e0(0x142c67260,*param_2);
  }
  else {
    lVar5 = FUN_140014ed0();
    uStack_58 = 0x35;
    uStack_50 = 0;
    puStack_98 = (undefined8 *)
                 (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                           (*(longlong **)(lVar5 + 0x118),0x1d8,&uStack_58);
    puVar6 = puVar10;
    if (puStack_98 != (undefined8 *)0x0) {
      puVar6 = (undefined8 *)FUN_141698330(puStack_98);
    }
    param_1[0x49] = (longlong)puVar6;
    FUN_1416983a0(puVar6,0);
    FUN_141697c00(param_1[0x49],param_1);
    *(uint *)(param_1[0x49] + 0x1c0) = *(uint *)(param_1[0x49] + 0x1c0) & 0xfffffffe;
    *(uint *)(param_1[0x49] + 0x1c0) = *(uint *)(param_1[0x49] + 0x1c0) & 0xfffffffb;
    *(uint *)(param_1[0x49] + 0x1c0) = *(uint *)(param_1[0x49] + 0x1c0) & 0xfffffffd;
    *(undefined1 *)(param_1[0x49] + 0x1cd) = 1;
    FUN_141697f90(param_1[0x49],0,0);
  }
  uVar1 = *param_2;
  puVar7 = (uint *)FUN_140172990();
  lVar5 = FUN_1417ea330();
  iVar4 = func_0x0001417ea420(lVar5 + 8,0x1a);
  if (iVar4 != 0) {
    if ((puVar7[4] & 0xfffffffb) != 0) {
      FUN_141ee42b0(puVar7);
    }
    puVar7[6] = 0;
    puVar7[7] = 0;
    puVar7[8] = 0;
    puVar7[9] = 0;
    if (uVar1 < 0xf) {
      *puVar7 = uVar1;
    }
  }
  iVar4 = (int)param_1[0x40];
  lVar5 = (longlong)iVar4;
  if ((iVar4 - 6U & 0xfffffff7) == 0) {
    lVar5 = FUN_140014ed0();
    uStack_58 = 0x37;
    uStack_50 = 0;
    puVar6 = (undefined8 *)
             (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x28))
                       (*(longlong **)(lVar5 + 0x28),0x238,&uStack_58);
    puStack_98 = puVar6;
    if (puVar6 != (undefined8 *)0x0) {
      *puVar6 = 0;
      puVar6[1] = 0;
      FUN_141ede250(puVar6 + 2);
      puVar6[0x36] = 0;
      puVar6[0x38] = 0;
      puVar6[0x39] = &UNK_1426931e0;
      puVar6[0x3a] = 0;
      puVar6[0x3b] = 0;
      *(undefined4 *)(puVar6 + 0x3c) = 0xffffffff;
      puVar6[0x3d] = 0;
      puVar6[0x3e] = 0;
      *(undefined4 *)(puVar6 + 0x3f) = 0;
      puStack_a8 = &UNK_1417db080;
      FUN_141228d34(puVar6 + 0x40,0x10,1,&UNK_1417dadf0);
      puVar10 = puVar6;
    }
    param_1[0x48] = (longlong)puVar10;
  }
  else if ((iVar4 < 7) || (iVar4 - 0xcU < 2)) {
    uStack_48 = _DAT_1427b1d80;
    uStack_40 = _UNK_1427b1d88;
    uStack_58 = uStack_58 & 0xffffff00;
    puVar8 = &UNK_1420dec98;
    if (*(int *)(&UNK_1420deef4 + lVar5 * 0x28) != 0) {
      puVar8 = &UNK_1420dec48;
    }
    lVar9 = -1;
    lVar11 = -1;
    do {
      lVar11 = lVar11 + 1;
    } while (puVar8[lVar11] != '\0');
    FUN_140172e20(&uStack_58);
    FUN_1400b0080(&uStack_58,&UNK_141feb994,1);
    lVar11 = FUN_1417ea330();
    cVar3 = func_0x0001417ea420(lVar11 + 8,0x30);
    if (cVar3 == '\x01') {
      lVar5 = *(longlong *)(&UNK_1420036c0 + lVar5 * 8);
      do {
        lVar9 = lVar9 + 1;
      } while (*(char *)(lVar5 + lVar9) != '\0');
    }
    else {
      lVar5 = *(longlong *)(&UNK_142003740 + lVar5 * 8);
      do {
        lVar9 = lVar9 + 1;
      } while (*(char *)(lVar5 + lVar9) != '\0');
    }
    FUN_1400b0080(&uStack_58,lVar5,lVar9);
    puStack_88 = &uStack_58;
    if (0xf < uStack_40) {
      puStack_88 = (uint *)CONCAT44(uStack_54,uStack_58);
    }
    lVar5 = FUN_140014ed0();
    uStack_70 = *(undefined8 *)(lVar5 + 0x100);
    auStack_90[0] = 0xffffffff;
    uStack_80 = 0;
    uStack_7c = 0xffffffff;
    uStack_78 = 0;
    uStack_68 = 0;
    lVar5 = FUN_1417d9ee0(uStack_70,auStack_90,param_1 + 0x43);
    if (0xf < uStack_40) {
      uVar2 = CONCAT44(uStack_54,uStack_58);
      lVar9 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar9 + 0x28) + 0x58))(*(longlong **)(lVar9 + 0x28),uVar2);
    }
    param_1[0x42] = lVar5;
    *(uint *)(param_1 + 0x43) = *(uint *)(param_1 + 0x43) >> 4;
  }
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_c8);
  return;
}

