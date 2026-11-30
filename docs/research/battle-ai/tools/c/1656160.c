
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141656160(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                       longlong param_5)

{
  uint *puVar1;
  longlong lVar2;
  code *pcVar3;
  float fVar4;
  longlong lVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  longlong lVar11;
  ulonglong uVar12;
  longlong *plVar13;
  longlong *plVar14;
  ulonglong uVar15;
  longlong lVar16;
  uint uVar17;
  ulonglong uVar18;
  undefined8 uVar19;
  undefined *puVar20;
  undefined4 uVar21;
  undefined4 auStack_d0 [2];
  undefined8 uStack_c8;
  undefined **ppuStack_c0;
  undefined *puStack_b8;
  longlong lStack_b0;
  undefined **ppuStack_80;
  undefined1 auStack_78 [56];
  undefined8 uStack_40;
  undefined8 uStack_38;
  
  lVar5 = param_5;
  uStack_38 = 0xfffffffffffffffe;
  puVar20 = &UNK_142006c40;
  iVar7 = FUN_141ee0de0(param_1,param_2,param_3,param_4,&UNK_142006c40,0,0,0);
  uVar17 = 1;
  uVar15 = 1;
  do {
    uVar12 = uVar15 & 0xff;
    iVar8 = (int)uVar12;
    FUN_141d17320(param_1,*(undefined8 *)(&UNK_1421a1098 + uVar12 * 8),iVar8 + 0xd97);
    FUN_141d17320(param_1,*(undefined8 *)(&DAT_1421a1240 + uVar12 * 8),iVar8 + 0xdcc);
    uVar19 = FUN_141d17320(param_1,*(undefined8 *)(&DAT_1421a1240 + uVar12 * 8),iVar8 + 0xdcc);
    iVar8 = FUN_1416541f0(uVar19,uVar15 & 0xff);
    lVar16 = (longlong)iVar8;
    if ((-1 < iVar8) && (iVar8 < *(int *)(param_1 + 0x150))) {
      plVar9 = (longlong *)FUN_141d15440(param_1 + 0x140);
      if (plVar9 == (longlong *)0x0) {
        plVar9 = (longlong *)func_0x000141d15980(param_1 + 0x140);
      }
      plVar14 = *(longlong **)(*(longlong *)(param_1 + 0x148) + lVar16 * 8);
      if ((plVar14 != (longlong *)0x0) &&
         ((puVar10 = (undefined8 *)(**(code **)(*plVar14 + 0x88))(plVar14,0,0),
          *(char *)((longlong)plVar14 + 0x112) != '\x01' ||
          (lVar16 = (**(code **)*puVar10)(puVar10), lVar16 != 0)))) {
        *(uint *)((longlong)plVar14 + 0x104) = *(uint *)((longlong)plVar14 + 0x104) | 0x40;
      }
      if (plVar9 != (longlong *)0x0) {
        (**(code **)(*plVar9 + 0x108))(plVar9,0);
      }
    }
    uVar17 = uVar17 + 1;
    uVar15 = (ulonglong)uVar17;
  } while (uVar17 != 0x34);
  uVar15 = 1;
  FUN_141d17320(param_1,_DAT_1421a1238,0xdcb);
  FUN_141d17320(param_1,_DAT_1421a1240,0xdcc);
  FUN_141d17320(param_1,_DAT_1421a13e0,0xe00);
  cVar6 = *(char *)(param_5 + 6);
  *(char *)(param_1 + 0x21b) = cVar6;
  if (cVar6 == '\0') {
    uVar12 = 1;
    do {
      *(undefined8 *)(param_1 + 0x2f0 + (uVar12 & 0xff) * 8) = 0;
      uVar17 = (int)uVar12 + 1;
      uVar12 = (ulonglong)uVar17;
    } while (uVar17 != 0x34);
  }
  else {
    uVar17 = 1;
    uVar12 = 1;
    do {
      uVar18 = uVar12 & 0xff;
      lVar16 = FUN_140014ed0();
      auStack_d0[0] = 0x35;
      lVar11 = 0;
      uStack_c8 = 0;
      lVar16 = (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                         (*(longlong **)(lVar16 + 0x118),0x208,auStack_d0);
      if (lVar16 != 0) {
        lVar11 = FUN_141539110(lVar16);
      }
      plVar9 = (longlong *)(param_1 + 0x2f0 + uVar18 * 8);
      *plVar9 = lVar11;
      FUN_141538690(lVar11,*(undefined4 *)(uVar18 * 0x10 + 0x142c11870),
                    *(undefined4 *)(uVar18 * 0x10 + 0x142c11874),param_1);
      uVar21 = (undefined4)((ulonglong)puVar20 >> 0x20);
      if ((byte)((char)uVar12 - 1U) < 0x33) {
        if (0x33 < (uVar12 & 0xff)) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          uVar15 = (*pcVar3)();
          return uVar15;
        }
        if (*(longlong *)(_DAT_142e98bc8 + 0x546808 + (uVar12 & 0xff) * 8) != 0) {
          FUN_141538610(*plVar9);
          puVar20 = (undefined *)CONCAT44(uVar21,1);
          FUN_141d16aa0(param_1 + 0x140,(int)uVar18 + 0xd4,*plVar9,0x14,puVar20);
          puStack_b8 = &DAT_1425f3740;
          ppuStack_80 = &puStack_b8;
          lVar16 = *plVar9;
          ppuStack_c0 = (undefined **)auStack_78;
          uStack_40 = 0;
          lStack_b0 = param_1;
          uStack_40 = (*_DAT_1425f3740)(&puStack_b8,auStack_78);
          FUN_141eddc90(lVar16 + 0x78,0x7ffffffb,auStack_78);
          if (ppuStack_80 != (undefined **)0x0) {
            (**(code **)(*ppuStack_80 + 0x20))
                      (ppuStack_80,
                       CONCAT71((int7)((ulonglong)&puStack_b8 >> 8),ppuStack_80 != &puStack_b8));
          }
          puStack_b8 = &DAT_1425f3708;
          ppuStack_80 = &puStack_b8;
          ppuStack_c0 = &puStack_b8;
          lVar16 = *plVar9;
          uStack_40 = 0;
          lStack_b0 = param_1;
          uStack_40 = (*_DAT_1425f3708)(&puStack_b8,auStack_78);
          FUN_141eddc90(lVar16 + 0x78,0x7ffffffc,auStack_78);
          if (ppuStack_80 != (undefined **)0x0) {
            (**(code **)(*ppuStack_80 + 0x20))
                      (ppuStack_80,
                       CONCAT71((int7)((ulonglong)&puStack_b8 >> 8),ppuStack_80 != &puStack_b8));
          }
          puStack_b8 = &DAT_1425f32a8;
          ppuStack_80 = &puStack_b8;
          ppuStack_c0 = &puStack_b8;
          lVar16 = *plVar9;
          uStack_40 = 0;
          lStack_b0 = param_1;
          uStack_40 = (*_DAT_1425f32a8)(&puStack_b8,auStack_78);
          FUN_141eddc90(lVar16 + 0x78,0x7ffffffd,auStack_78);
          if (ppuStack_80 != (undefined **)0x0) {
            (**(code **)(*ppuStack_80 + 0x20))
                      (ppuStack_80,
                       CONCAT71((int7)((ulonglong)&puStack_b8 >> 8),ppuStack_80 != &puStack_b8));
          }
          puStack_b8 = &DAT_1425f3270;
          ppuStack_80 = &puStack_b8;
          ppuStack_c0 = &puStack_b8;
          lVar16 = *plVar9;
          uStack_40 = 0;
          lStack_b0 = param_1;
          uStack_40 = (*_DAT_1425f3270)(&puStack_b8,auStack_78);
          FUN_141eddc90(lVar16 + 0x78,0x7ffffffe,auStack_78);
          if (ppuStack_80 != (undefined **)0x0) {
            (**(code **)(*ppuStack_80 + 0x20))
                      (ppuStack_80,
                       CONCAT71((int7)((ulonglong)&puStack_b8 >> 8),ppuStack_80 != &puStack_b8));
          }
          lVar16 = *plVar9;
          *(undefined4 *)(lVar16 + 0x8c) = 1;
          *(int *)(lVar16 + 0x88) = (int)uVar18 + -1;
        }
      }
      uVar17 = uVar17 + 1;
      uVar12 = (ulonglong)uVar17;
    } while (uVar17 != 0x34);
  }
  fVar4 = _DAT_1427aa724;
  lVar16 = *(longlong *)(param_1 + 0x148);
  lVar11 = *(longlong *)(lVar16 + 8);
  if (lVar11 != 0) {
    *(int *)(param_1 + 0x1f0) =
         (int)(*(float *)(*(longlong *)(lVar11 + 0xe8) + 0x30) -
              (float)(int)((uint)(*(byte *)(lVar11 + 0x10c) >> 4) * (int)*(short *)(lVar11 + 0xf0))
              * *(float *)(lVar11 + 0xf4) * _DAT_1427aa724);
    uVar17 = _DAT_1427b87e0;
    *(int *)(param_1 + 500) =
         (int)(float)((uint)((float)(int)(((int)*(char *)(lVar11 + 0x10c) & 0xfU) *
                                         (int)*(short *)(lVar11 + 0xf2)) * *(float *)(lVar11 + 0xf8)
                             * fVar4 + *(float *)(*(longlong *)(lVar11 + 0xe8) + 0x34)) ^
                     _DAT_1427b87e0);
    *(int *)(param_1 + 0x1f8) = (int)*(short *)(lVar11 + 0xf0);
    *(int *)(param_1 + 0x1fc) = (int)(short)((uint)*(undefined4 *)(lVar11 + 0xf0) >> 0x10);
    *(undefined8 *)(param_1 + 0x200) = *(undefined8 *)(param_1 + 0x1f0);
    *(undefined8 *)(param_1 + 0x208) = *(undefined8 *)(param_1 + 0x1f8);
    if ((*(char *)(param_5 + 3) != '\0') && (lVar2 = *(longlong *)(lVar16 + 0x18), lVar2 != 0)) {
      *(int *)(param_1 + 0x200) =
           (int)(*(float *)(*(longlong *)(lVar2 + 0xe8) + 0x30) -
                (float)(int)((uint)(*(byte *)(lVar2 + 0x10c) >> 4) * (int)*(short *)(lVar2 + 0xf0))
                * *(float *)(lVar2 + 0xf4) * fVar4);
      lVar2 = *(longlong *)(lVar16 + 0x18);
      *(int *)(param_1 + 0x204) =
           (int)(float)((uint)((float)(int)(((int)*(char *)(lVar2 + 0x10c) & 0xfU) *
                                           (int)*(short *)(lVar2 + 0xf2)) * *(float *)(lVar2 + 0xf8)
                               * fVar4 + *(float *)(*(longlong *)(lVar2 + 0xe8) + 0x34)) ^ uVar17);
      *(int *)(param_1 + 0x208) = (int)*(short *)(*(longlong *)(lVar16 + 0x18) + 0xf0);
      *(int *)(param_1 + 0x20c) =
           (int)(short)((uint)*(undefined4 *)(*(longlong *)(lVar16 + 0x18) + 0xf0) >> 0x10);
      FUN_141d12640(lVar11);
      FUN_141d161a0(lVar11,*(undefined4 *)(param_1 + 0x208),*(undefined4 *)(param_1 + 0x20c),1);
    }
  }
  lVar16 = FUN_140014ed0();
  auStack_d0[0] = 0x35;
  plVar9 = (longlong *)0x0;
  uStack_c8 = 0;
  plVar13 = (longlong *)
            (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                      (*(longlong **)(lVar16 + 0x118),0x1b0,auStack_d0);
  plVar14 = plVar9;
  if (plVar13 != (longlong *)0x0) {
    FUN_141ede250(plVar13);
    *plVar13 = (longlong)&UNK_142578168;
    plVar13[0x34] = 0;
    plVar14 = plVar13;
  }
  *(longlong **)(param_1 + 0x490) = plVar14;
  (**(code **)(*plVar14 + 0x30))(plVar14,0);
  (**(code **)(**(longlong **)(param_1 + 0x490) + 0x80))(*(longlong **)(param_1 + 0x490),6);
  lVar16 = FUN_140014ed0();
  auStack_d0[0] = 0x37;
  uStack_c8 = 0;
  plVar13 = (longlong *)
            (**(code **)(**(longlong **)(lVar16 + 0x28) + 0x28))
                      (*(longlong **)(lVar16 + 0x28),0x98,auStack_d0);
  plVar14 = plVar9;
  if (plVar13 != (longlong *)0x0) {
    FUN_1400161d0(plVar13);
    *plVar13 = (longlong)&UNK_1425f7af0;
    plVar13[0x12] = 0;
    FUN_141ef5e60(plVar13);
    plVar14 = plVar13;
  }
  *(longlong **)(param_1 + 0x498) = plVar14;
  lVar16 = *(longlong *)(param_1 + 0x490);
  plVar14[2] = lVar16;
  if (lVar16 != 0) {
    *(uint *)(lVar16 + 0x40) = *(uint *)(lVar16 + 0x40) | 8;
    plVar13 = (longlong *)plVar14[2];
    if (plVar13 != (longlong *)0x0) {
      (**(code **)(*plVar13 + 0x108))(plVar13,0);
    }
  }
  plVar14[1] = 0;
  lVar16 = *(longlong *)(param_1 + 0x498);
  *(longlong *)(lVar16 + 0x90) = param_1;
  plVar14 = *(longlong **)(lVar16 + 0x10);
  if (plVar14 != (longlong *)0x0) {
    (**(code **)(*plVar14 + 0x108))(plVar14,0);
  }
  *(undefined8 *)(lVar16 + 8) = 0;
  if ((_DAT_142e99c98 == 0) || (cVar6 = *(char *)(_DAT_142e99c98 + 0x188), cVar6 == -1)) {
    cVar6 = FUN_1416ac280();
  }
  uVar21 = (undefined4)((ulonglong)puVar20 >> 0x20);
  iVar8 = _DAT_142c2f890;
  if (cVar6 == '\x01') {
    iVar8 = _DAT_142c2f040;
  }
  *(int *)(*(longlong *)(param_1 + 0x498) + 0x88) = iVar8 + -0xe;
  if (*(char *)(param_1 + 0x21b) != '\0') {
    do {
      FUN_141ef5f40(*(undefined8 *)(param_1 + 0x498),
                    *(undefined8 *)(param_1 + 0x2f0 + (uVar15 & 0xff) * 8));
      uVar21 = (undefined4)((ulonglong)puVar20 >> 0x20);
      uVar17 = (int)uVar15 + 1;
      uVar15 = (ulonglong)uVar17;
    } while (uVar17 != 0x34);
  }
  lVar16 = FUN_140014ed0();
  auStack_d0[0] = 0x35;
  uStack_c8 = 0;
  plVar13 = (longlong *)
            (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                      (*(longlong **)(lVar16 + 0x118),0x1a0,auStack_d0);
  plVar14 = plVar9;
  if (plVar13 != (longlong *)0x0) {
    FUN_141ede250(plVar13);
    *plVar13 = (longlong)&UNK_1425d84a8;
    plVar14 = plVar13;
  }
  *(longlong **)(param_1 + 0x4a0) = plVar14;
  FUN_1415321d0(plVar14,_DAT_142c11880,_DAT_142c11884,param_1);
  (**(code **)(**(longlong **)(param_1 + 0x4a0) + 0x80))(*(longlong **)(param_1 + 0x4a0),6);
  if (lVar11 != 0) {
    param_5 = CONCAT44((int)(short)((uint)*(undefined4 *)(lVar11 + 0xf0) >> 0x10),
                       (int)(short)*(undefined4 *)(lVar11 + 0xf0));
    *(longlong *)(param_1 + 0x4a8) = param_5;
    param_5 = CONCAT44((int)(short)((uint)*(undefined4 *)(lVar11 + 0xf0) >> 0x10),
                       (int)(short)*(undefined4 *)(lVar11 + 0xf0));
    *(longlong *)(param_1 + 0x4b0) = param_5;
    *(undefined8 *)(param_1 + 0x4b8) = 0;
  }
  lVar16 = FUN_140014ed0();
  auStack_d0[0] = 0x35;
  uStack_c8 = 0;
  plVar13 = (longlong *)
            (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                      (*(longlong **)(lVar16 + 0x118),0x90,auStack_d0);
  plVar14 = plVar9;
  if (plVar13 != (longlong *)0x0) {
    FUN_14124e4c0(plVar13,0,0x90);
    FUN_141ed6c70(plVar13);
    *plVar13 = (longlong)&UNK_1425c1988;
    plVar14 = plVar13;
  }
  *(longlong **)(param_1 + 0x4d0) = plVar14;
  (**(code **)(*plVar14 + 0x1a0))
            (plVar14,*(undefined4 *)(param_1 + 0x4b8),*(undefined4 *)(param_1 + 0x4bc),
             *(undefined4 *)(param_1 + 0x4a8),CONCAT44(uVar21,*(undefined4 *)(param_1 + 0x4ac)),
             param_1);
  puVar1 = (uint *)(*(longlong *)(param_1 + 0x4d0) + 0x40);
  *puVar1 = *puVar1 | 8;
  lVar16 = FUN_140014ed0();
  auStack_d0[0] = 0x35;
  uStack_c8 = 0;
  plVar14 = (longlong *)
            (**(code **)(**(longlong **)(lVar16 + 0x118) + 0x28))
                      (*(longlong **)(lVar16 + 0x118),0x1a8,auStack_d0);
  if (plVar14 != (longlong *)0x0) {
    FUN_141ede250(plVar14);
    *plVar14 = (longlong)&UNK_1425d86e8;
    *(undefined4 *)(plVar14 + 0x34) = 0;
    plVar9 = plVar14;
  }
  *(longlong **)(param_1 + 0x4f8) = plVar9;
  FUN_1415323b0(plVar9);
  puVar1 = (uint *)(*(longlong *)(param_1 + 0x4f8) + 0x40);
  *puVar1 = *puVar1 | 8;
  FUN_141655a60(param_1,lVar5);
  return (ulonglong)(iVar7 != 0);
}

