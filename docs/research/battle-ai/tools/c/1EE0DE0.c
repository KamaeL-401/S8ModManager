
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ee0de0(longlong *param_1,undefined4 param_2,undefined4 param_3,longlong *param_4,
                  longlong param_5,undefined8 param_6,int param_7)

{
  undefined8 uVar1;
  undefined1 auVar2 [16];
  int iVar3;
  longlong lVar4;
  ulonglong uVar5;
  longlong lVar6;
  undefined8 **ppuVar7;
  undefined8 uVar8;
  uint uVar9;
  undefined4 *puVar11;
  undefined8 *puVar12;
  int iVar13;
  uint uVar14;
  longlong *plVar15;
  undefined1 auStack_238 [32];
  code *pcStack_218;
  undefined8 **ppuStack_208;
  undefined4 uStack_1f8;
  undefined8 **ppuStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 *puStack_1d8;
  undefined8 uStack_1d0;
  undefined4 uStack_1c8;
  longlong lStack_1c0;
  undefined8 uStack_1b8;
  undefined8 uStack_1a8;
  undefined4 uStack_1a0;
  undefined8 uStack_198;
  undefined8 uStack_190;
  undefined8 uStack_188;
  undefined1 auStack_180 [64];
  undefined1 auStack_140 [264];
  ulonglong uStack_38;
  ulonglong uVar10;
  ulonglong uVar16;
  
  uStack_1b8 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_238;
  uStack_1f8 = param_3;
  uStack_1c8 = param_2;
  if ((param_7 == 0) && (*(int *)((longlong)param_1 + 0x134) != 0)) {
    (**(code **)(*param_1 + 0x1b0))();
    goto LAB_141ee12e6;
  }
  uVar8 = *(undefined8 *)(_DAT_142e99c98 + 400);
  plVar15 = param_4;
  FUN_1401751a0(param_1,param_4);
  if (param_4 != (longlong *)0x0) {
    (**(code **)(*plVar15 + 0x130))(param_4,param_1);
    (**(code **)(*param_1 + 0x80))(param_1,*(undefined4 *)((longlong)param_4 + 0x14));
  }
  uVar5 = 0;
  if (*(longlong *)(_DAT_142e9a748 + 0x20) == 0) {
    lVar6 = 0;
  }
  else {
    lVar6 = *(longlong *)(*(longlong *)(_DAT_142e9a748 + 0x20) + 0x20);
  }
  uVar1 = *(undefined8 *)(_DAT_142e9a748 + 0x90);
  lVar4 = FUN_14015d4a0(uVar1,uVar8);
  if (lVar4 != 0) {
    uStack_1a8 = 0;
    uStack_1a0 = 0;
    uStack_198 = 0;
    uStack_190 = 0;
    uStack_188 = 0;
    pcStack_218 = _guard_check_icall;
    FUN_141228d34(auStack_180,8,8,&UNK_1400e1e80);
    pcStack_218 = _guard_check_icall;
    FUN_141228d34(auStack_140,0x20,8,&UNK_140174120);
    iVar13 = 1;
    uVar10 = uVar5;
    uVar16 = uVar5;
    do {
      uVar14 = (uint)uVar16;
      if (*(char *)(uVar10 + param_5) == '\0') break;
      iVar13 = iVar13 * 0x1f;
      uVar14 = uVar14 + *(char *)(uVar10 + param_5) * iVar13;
      uVar16 = (ulonglong)uVar14;
      uVar9 = (int)uVar10 + 1;
      uVar10 = (ulonglong)uVar9;
    } while (uVar9 != 0xffffffff);
    if (*(uint *)(lVar6 + 0x18) != 0) {
      do {
        if (*(uint *)(*(longlong *)(lVar6 + 0xa8) + uVar5 * 4) == uVar14) {
          iVar13 = *(int *)(*(longlong *)(lVar6 + 0xb8) + uVar5 * 4);
          if (iVar13 != 0) {
            ppuStack_1f0 = &puStack_1d8;
            puStack_1d8 = (undefined8 *)0x8ffffffff;
            uStack_1d0 = 0;
            ppuStack_208 = &puStack_1d8;
            pcStack_218 = (code *)&uStack_1a8;
            lVar6 = FUN_140b18ce0(uVar8,0,uVar1,iVar13);
            if (param_7 != 0) {
              if (_DAT_1434c9a20 < 300) {
                *(longlong *)((longlong)_DAT_1434c9a20 * 0x10 + 0x1434c8760) = lVar6;
                *(undefined8 *)((longlong)_DAT_1434c9a20 * 0x10 + 0x1434c8768) = 0;
                _DAT_1434c9a20 = _DAT_1434c9a20 + 1;
              }
              goto LAB_141ee1192;
            }
            FUN_141804db0(uVar8);
            if (*(longlong *)(lVar6 + 0x20) != 0) goto LAB_141ee1192;
            if (_DAT_142ea6858 == 0) {
              lStack_1c0 = 0;
              lVar4 = 0;
            }
            else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
              iVar3 = FUN_14125eb40();
              lStack_1c0 = (longlong)iVar3;
              lVar4 = *(longlong *)(lVar6 + 0x20);
            }
            else {
              QueryPerformanceCounter(&lStack_1c0);
              lVar4 = *(longlong *)(lVar6 + 0x20);
            }
            uVar5 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
            param_3 = uStack_1f8;
            goto joined_r0x000141ee1080;
          }
          break;
        }
        uVar9 = (int)uVar5 + 1;
        uVar5 = (ulonglong)uVar9;
      } while (uVar9 < *(uint *)(lVar6 + 0x18));
    }
    FUN_141228da4(auStack_140,0x20,8,_guard_check_icall);
    FUN_141228da4(auStack_180,8,8,_guard_check_icall);
    goto LAB_141ee12e6;
  }
LAB_141ee11db:
  *(undefined4 *)((longlong)param_1 + 300) = uStack_1c8;
  *(undefined4 *)(param_1 + 0x26) = param_3;
  *(undefined4 *)((longlong)param_1 + 0x134) = 1;
  if (param_7 == 0) {
    (**(code **)(*param_1 + 0x1b0))(param_1);
  }
  lVar6 = param_1[0x23];
  if (lVar6 != 0) {
    lVar4 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar4 + 0x28) + 0x58))(*(longlong **)(lVar4 + 0x28),lVar6);
    param_1[0x23] = 0;
  }
  uVar14 = (**(code **)(*param_1 + 0x210))(param_1);
  puVar12 = (undefined8 *)CONCAT44(0,uVar14);
  auVar2._8_8_ = 0;
  auVar2._0_8_ = puVar12;
  uVar8 = SUB168(ZEXT816(0x40) * auVar2,0);
  if (SUB168(ZEXT816(0x40) * auVar2,8) != 0) {
    uVar8 = 0xffffffffffffffff;
  }
  puStack_1d8 = puVar12;
  lVar6 = FUN_140014ed0();
  uStack_1e8._0_4_ = 0x37;
  uStack_1e0 = 0;
  ppuStack_1f0 = (undefined8 **)
                 (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x28))
                           (*(longlong **)(lVar6 + 0x28),uVar8,&uStack_1e8);
  ppuVar7 = (undefined8 **)0x0;
  if ((ppuStack_1f0 != (undefined8 **)0x0) && (ppuVar7 = ppuStack_1f0, puVar12 != (undefined8 *)0x0)
     ) {
    puVar11 = (undefined4 *)((longlong)ppuStack_1f0 + 0xc);
    do {
      *(undefined8 *)(puVar11 + -3) = 0;
      puVar11[-1] = 0xffffffff;
      *puVar11 = 0;
      *(undefined8 *)(puVar11 + 1) = 0;
      *(undefined2 *)(puVar11 + 3) = 0x100;
      puVar11[4] = 0;
      *(undefined1 *)(puVar11 + 5) = 1;
      puVar11[6] = 0;
      *(undefined1 *)(puVar11 + 7) = 0;
      *(undefined8 *)(puVar11 + 9) = 0;
      puVar11[0xb] = 0;
      puVar11 = puVar11 + 0x10;
      puVar12 = (undefined8 *)((longlong)puVar12 + -1);
    } while (puVar12 != (undefined8 *)0x0);
  }
  param_1[0x23] = (longlong)ppuVar7;
LAB_141ee12e6:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_238);
  return;
joined_r0x000141ee1080:
  uStack_1f8 = param_3;
  if (lVar4 != 0) goto LAB_141ee1192;
  if (_DAT_142ea6858 == 0) {
    ppuVar7 = (undefined8 **)0x0;
  }
  else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
    iVar3 = FUN_14125eb40();
    ppuVar7 = (undefined8 **)(longlong)iVar3;
  }
  else {
    QueryPerformanceCounter(&ppuStack_1f0);
    ppuVar7 = ppuStack_1f0;
  }
  param_3 = uStack_1f8;
  if (1999 < (ulonglong)((longlong)ppuVar7 * 1000) / *(ulonglong *)(_DAT_142ea6858 + 0x18) -
             (ulonglong)(lStack_1c0 * 1000) / uVar5) goto LAB_141ee1192;
  Sleep(1);
  FUN_14012c590(lVar6,0,uVar8);
  puStack_1d8 = &uStack_1e8;
  uStack_1e8._0_4_ = 0xffffffff;
  uStack_1e8._4_4_ = 8;
  uStack_1e0 = 0;
  ppuStack_208 = (undefined8 **)&uStack_1e8;
  pcStack_218 = (code *)&uStack_1a8;
  lVar6 = FUN_140b18ce0(uVar8,0,uVar1,iVar13);
  FUN_141804db0(uVar8);
  lVar4 = *(longlong *)(lVar6 + 0x20);
  param_3 = uStack_1f8;
  goto joined_r0x000141ee1080;
LAB_141ee1192:
  param_1[0x12] = lVar6;
  param_1[0x13] = *(longlong *)(lVar6 + 0x20);
  FUN_141228da4(auStack_140,0x20,8,_guard_check_icall);
  FUN_141228da4(auStack_180,8,8,_guard_check_icall);
  goto LAB_141ee11db;
}

