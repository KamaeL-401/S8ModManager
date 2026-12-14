
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void FUN_1419793d0(longlong param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong lVar8;
  undefined1 uVar9;
  ulonglong uVar10;
  uint uVar11;
  undefined1 auStack_1a8 [32];
  longlong lStack_188;
  undefined1 *puStack_180;
  undefined1 *puStack_178;
  undefined1 uStack_170;
  undefined1 *puStack_168;
  longlong lStack_160;
  undefined4 uStack_158;
  undefined1 *puStack_150;
  undefined1 auStack_148 [56];
  undefined8 uStack_110;
  undefined1 auStack_108 [56];
  undefined8 uStack_d0;
  undefined8 uStack_c8;
  undefined *puStack_b8;
  longlong lStack_b0;
  longlong lStack_a8;
  undefined **ppuStack_80;
  undefined *puStack_78;
  longlong lStack_70;
  longlong lStack_68;
  undefined **ppuStack_40;
  ulonglong uStack_38;
  ulonglong uVar12;
  
  uStack_c8 = 0xfffffffffffffffe;
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_1a8;
  FUN_1400b1bc0();
  if ((*(byte *)(_DAT_142e98bc8 + 0x192f70) & 8) == 0) {
    lVar6 = FUN_1417ea330();
    uVar11 = (uint)*(undefined8 *)(_DAT_142e98bc8 + 0x192f70);
    uVar12 = (ulonglong)(uVar11 & 2);
    uVar10 = (ulonglong)(uVar11 & 4);
    cVar4 = func_0x0001417ea420(lVar6 + 8,10);
    if ((cVar4 != '\0') || ((uVar12 != 0 && (uVar10 != 0)))) goto LAB_141979464;
  }
  else {
LAB_141979464:
    puVar7 = (undefined8 *)FUN_1400b1bc0();
    cVar4 = FUN_140159400(*puVar7);
    lVar6 = _DAT_142e99460;
    if (cVar4 == '\0') {
      lVar8 = FUN_140685840();
      uVar1 = *(undefined4 *)(lVar8 + 0x254);
      lVar8 = FUN_140685840();
      uVar2 = *(undefined4 *)(lVar8 + 600);
      lVar8 = FUN_140685840();
      uVar3 = *(undefined4 *)(lVar8 + 0xb24);
      lVar8 = FUN_140685840();
      uStack_158 = *(undefined4 *)(lVar8 + 0xb28);
      puStack_78 = &UNK_1426a5130;
      lStack_70 = param_1;
      lStack_68 = lVar6;
      ppuStack_40 = &puStack_78;
      lStack_160 = lVar6;
      puStack_b8 = &UNK_1426a5168;
      lStack_b0 = param_1;
      lStack_a8 = lVar6;
      ppuStack_80 = &puStack_b8;
      uVar9 = 0;
      lVar8 = *(longlong *)(lVar6 + 0x10);
      if ((((lVar8 != 0) &&
           (lVar8 = *(longlong *)(lVar8 + 0x1a0 + (longlong)*(int *)(lVar8 + 0x21c) * 8), lVar8 != 0
           )) && ((*(int *)(lVar8 + 0x3c8) == 2 || (*(int *)(lVar8 + 0x3c8) == 7)))) &&
         (uVar9 = 1, lVar8 != 0)) {
        *(undefined4 *)(lVar8 + 0x3c8) = 1;
      }
      puStack_150 = auStack_148;
      puStack_168 = auStack_108;
      uStack_110 = 0;
      if (&puStack_b8 != (undefined **)0x0) {
        uStack_110 = (*_UNK_1426a5168)(&puStack_b8,auStack_148);
      }
      uStack_d0 = 0;
      if (ppuStack_40 != (undefined **)0x0) {
        uStack_d0 = (**(code **)*ppuStack_40)(ppuStack_40,auStack_108);
      }
      lStack_188 = param_1 + 0x31;
      puStack_178 = auStack_148;
      puStack_180 = auStack_108;
      uStack_170 = uVar9;
      FUN_141d08470(puStack_180,uVar1,uVar2,param_1 + 0x20);
      if (ppuStack_80 != (undefined **)0x0) {
        (**(code **)(*ppuStack_80 + 0x20))
                  (ppuStack_80,
                   CONCAT71((int7)((ulonglong)&puStack_b8 >> 8),ppuStack_80 != &puStack_b8));
        ppuStack_80 = (undefined **)0x0;
      }
      if (ppuStack_40 != (undefined **)0x0) {
        (**(code **)(*ppuStack_40 + 0x20))
                  (ppuStack_40,
                   CONCAT71((int7)((ulonglong)&puStack_78 >> 8),ppuStack_40 != &puStack_78));
      }
      puStack_b8 = &UNK_1426a51a0;
      lStack_b0 = param_1;
      lStack_a8 = lVar6;
      ppuStack_80 = &puStack_b8;
      lStack_160 = lVar6;
      puStack_78 = &UNK_1426a51d8;
      lStack_70 = param_1;
      lStack_68 = lVar6;
      ppuStack_40 = &puStack_78;
      lVar6 = *(longlong *)(lVar6 + 0x10);
      uVar9 = 0;
      if ((((lVar6 != 0) &&
           (lVar6 = *(longlong *)(lVar6 + 0x1a0 + (longlong)*(int *)(lVar6 + 0x21c) * 8), lVar6 != 0
           )) && (uVar9 = 0, *(int *)(lVar6 + 0x3c8) - 3U < 3)) && (uVar9 = 1, lVar6 != 0)) {
        *(undefined4 *)(lVar6 + 0x3c8) = 1;
      }
      puStack_168 = auStack_108;
      puStack_150 = auStack_148;
      uStack_d0 = 0;
      if (&puStack_78 != (undefined **)0x0) {
        uStack_d0 = (*_UNK_1426a51d8)(&puStack_78,auStack_108);
      }
      uStack_110 = 0;
      if (ppuStack_80 != (undefined **)0x0) {
        uStack_110 = (**(code **)*ppuStack_80)(ppuStack_80,auStack_148);
      }
      lStack_188 = param_1 + 0x33;
      puStack_178 = auStack_108;
      puStack_180 = auStack_148;
      uStack_170 = uVar9;
      FUN_141d08470(puStack_180,uVar3,uStack_158,param_1 + 0x28);
      if (ppuStack_40 != (undefined **)0x0) {
        (**(code **)(*ppuStack_40 + 0x20))
                  (ppuStack_40,
                   CONCAT71((int7)((ulonglong)&puStack_78 >> 8),ppuStack_40 != &puStack_78));
        ppuStack_40 = (undefined **)0x0;
      }
      if (ppuStack_80 != (undefined **)0x0) {
        (**(code **)(*ppuStack_80 + 0x20))
                  (ppuStack_80,
                   CONCAT71((int7)((ulonglong)&puStack_b8 >> 8),ppuStack_80 != &puStack_b8));
      }
      goto LAB_14197978a;
    }
  }
  if ((_DAT_142e99460 != 0) &&
     (lVar6 = *(longlong *)(_DAT_142e99460 + 0x18), ((byte)*(undefined4 *)(lVar6 + 0x40) & 3) == 3))
  {
    lVar8 = _DAT_142e99460;
    if (*(longlong *)(lVar6 + 8) != 0) {
      uVar11 = *(uint *)(lVar6 + 0x10);
      if (uVar11 == 0xffffffff) {
        iVar5 = FUN_141ede760();
        uVar11 = (uint)(iVar5 != 0);
        *(uint *)(lVar6 + 0x10) = uVar11;
      }
      if (uVar11 == 0) goto LAB_14197978a;
    }
    FUN_141d09410(lVar8);
  }
LAB_14197978a:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_1a8);
  return;
}

