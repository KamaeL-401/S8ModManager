
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141942210(longlong *param_1,longlong *param_2,longlong *param_3,undefined4 param_4,
                  undefined1 param_5,undefined4 param_6,undefined8 param_7,char param_8,
                  undefined1 param_9)

{
  byte bVar1;
  longlong *plVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  undefined8 uVar6;
  byte bVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined4 extraout_XMM0_Da;
  int aiStackX_8 [2];
  undefined8 in_stack_fffffffffffffe58;
  undefined4 uVar13;
  undefined8 uVar10;
  ulonglong uVar11;
  longlong **pplVar12;
  ulonglong in_stack_fffffffffffffe60;
  undefined2 *puVar14;
  uint uVar15;
  int *piVar16;
  undefined1 auStack_138 [8];
  longlong *plStack_130;
  longlong lStack_128;
  undefined2 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  longlong *plStack_108;
  longlong *plStack_100;
  longlong *plStack_f8;
  undefined1 uStack_c0;
  undefined4 uStack_bc;
  undefined8 uStack_b0;
  undefined4 uStack_a8;
  char cStack_a3;
  undefined1 uStack_a2;
  char cStack_a1;
  undefined1 uStack_9f;
  undefined1 uStack_9e;
  undefined8 uStack_98;
  undefined8 uStack_90;
  char acStack_88 [8];
  undefined1 auStack_80 [8];
  longlong *plStack_78;
  longlong *plStack_50;
  undefined1 uStack_3f;
  undefined8 uStack_38;
  
  uVar13 = (undefined4)((ulonglong)in_stack_fffffffffffffe58 >> 0x20);
  if (param_1 == (longlong *)0x0) {
    return;
  }
  uStack_38 = 0xfffffffffffffffe;
  cVar3 = (**(code **)(*param_1 + 0x48))();
  if (cVar3 == '\0') {
    return;
  }
  if (param_2 == (longlong *)0x0) {
    return;
  }
  cVar3 = (**(code **)(*param_2 + 0x48))(param_2);
  if (cVar3 == '\0') {
    return;
  }
  if (param_3 == (longlong *)0x0) {
    return;
  }
  cVar3 = (**(code **)(*param_3 + 0x48))(param_3);
  if (cVar3 == '\0') {
    return;
  }
  plStack_130 = (longlong *)0x0;
  lStack_128 = 0;
  plStack_130 = (longlong *)FUN_1400b4a00(extraout_XMM0_Da,0,0);
  FUN_1405dfd30(&plStack_108);
  cVar3 = FUN_1417b0580(param_1);
  if ((cVar3 != '\0') && (iVar5 = FUN_141722e10(0x59), iVar5 != 0)) {
    bVar7 = *(byte *)(_DAT_142e98bc8 + 0xea);
    bVar1 = *(byte *)((longlong)param_1 + 0xed);
    FUN_141720240(&DAT_142c64650);
    lVar8 = _DAT_142c0a268;
    if ((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') &&
       ((_DAT_142c643a0 != 0 && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')))) {
      lVar8 = (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
      lVar8 = (ulonglong)*(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x830 + lVar8) +
              lVar8;
    }
    FUN_14171fea0(&DAT_142c64650,lVar8,0);
    _DAT_142c65d70 = (uint)bVar1;
    _DAT_142c65d74 = bVar1 - 1;
    _DAT_142c65d78 = (uint)bVar7;
    _DAT_142c65d7c = bVar7 - 1;
    _DAT_142c65d80 = 0;
    uVar6 = FUN_14171cec0(&DAT_142c64650,0xec05);
    uVar10 = CONCAT44(uVar13,0x7fffffff);
    iVar5 = FUN_140016710(uVar6,0x4d0,0x4ac,0,uVar10,in_stack_fffffffffffffe60 & 0xffffffffffffff00)
    ;
    uVar13 = (undefined4)((ulonglong)uVar10 >> 0x20);
    if (iVar5 == 0) goto LAB_1419427df;
    uStack_3f = 1;
  }
  uStack_120 = 0x1900;
  uStack_118 = 0;
  uStack_110 = 0;
  aiStackX_8[0] = 0;
  (**(code **)(*param_1 + 0x48))(param_1);
  piVar16 = aiStackX_8;
  uVar15 = 0;
  puVar14 = &uStack_120;
  uVar11 = CONCAT44(uVar13,param_6);
  FUN_141940860(param_2,param_3,param_1,param_5,uVar11,param_7,puVar14,0);
  if (((aiStackX_8[0] != 0) && (cVar3 = (**(code **)(*param_3 + 0x48))(param_3), cVar3 != '\0')) &&
     (param_3 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    auStack_80[0] = 0xb;
    plStack_78 = param_3;
    FUN_141740030(auStack_80);
    FUN_14173ecc0(auStack_80);
    if ((plStack_50 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plStack_50 + 0x48))(), cVar3 != '\0')) {
      uStack_120 = 0x101;
    }
  }
  uStack_c0 = param_5;
  uStack_bc = param_6;
  uStack_b0 = param_7;
  cStack_a3 = (char)uStack_120;
  uStack_a2 = uStack_120._1_1_;
  cStack_a1 = param_8;
  uStack_9f = param_9;
  uStack_9e = 3;
  cVar4 = '\0';
  lVar8 = param_1[3];
  plVar9 = *(longlong **)(lVar8 + 0xc0);
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  aiStackX_8[0] = 0x1010101;
  plStack_108 = param_1;
  plStack_100 = param_3;
  plStack_f8 = param_2;
  uStack_a8 = param_4;
  cVar3 = (**(code **)(*param_1 + 0x48))(param_1);
  if (((((cVar3 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
       ((cVar3 = (**(code **)(*param_3 + 0x48))(param_3), cVar3 == '\0' ||
        (param_3 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))) &&
      (((((plVar9 == (longlong *)0x0 ||
          (cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9), cVar3 == '\0')) ||
         (plVar9 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
        ((plVar2 != (longlong *)0x0 &&
         (cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar3 != '\0')))) && (plVar2[3] == lVar8)))
      ) && (((plVar2[4] == param_1[4] && (param_8 == '\0')) &&
            ((bVar7 = *(byte *)(_DAT_142e98bc8 + 0x63bb), lVar8 = FUN_140685840(),
             (int)(uint)bVar7 <= *(int *)(lVar8 + 0x33c) &&
             ((cVar3 = FUN_1417b4570(param_1,plVar2,aiStackX_8), cVar3 == '\0' &&
              ((short)plVar2[0x15] != *(short *)(_DAT_142e98bc8 + 0x72d0))))))))) {
    lVar8 = FUN_141746fd0(aiStackX_8,plVar9,plVar2);
    if (*(int *)(lVar8 + 4) < 2) goto LAB_14194268b;
    cVar4 = FUN_1418ea050(&plStack_108,*(int *)(lVar8 + 4),&plStack_130);
    uVar15 = *(byte *)(_DAT_142e98bc8 + 0x63bb) + 1;
    bVar7 = (byte)uVar15;
    if (7 < uVar15) {
      bVar7 = 7;
    }
    if (7 < bVar7) {
      bVar7 = 7;
    }
    *(byte *)(_DAT_142e98bc8 + 0x63bb) = bVar7;
    if (cVar4 == '\0') {
      if (lStack_128 != 0) {
        uVar11 = uVar11 & 0xffffffffffffff00;
        FUN_1400b3e80(&plStack_130,0,1);
        FUN_1400b4980(&plStack_130);
      }
      FUN_14192a140(param_1,0,0,0,uVar11);
      goto LAB_1419427df;
    }
  }
  else {
LAB_14194268b:
    pplVar12 = &plStack_130;
    FUN_141921420(&plStack_108,auStack_138,acStack_88,aiStackX_8,pplVar12);
    if (((char)aiStackX_8[0] == '\x01') || (acStack_88[0] == '\x01')) {
      if (lStack_128 != 0) {
        FUN_1400b3e80(&plStack_130,0,1);
        FUN_1400b4980(&plStack_130);
      }
      goto LAB_1419427df;
    }
    if (((char)aiStackX_8[0] != '\x02') && (acStack_88[0] != '\x02')) {
      uVar11 = (ulonglong)pplVar12 & 0xffffffff00000000;
      cVar3 = FUN_141929990(param_1,param_3,param_9,&plStack_130,uVar11,auStack_138[0],
                            (ulonglong)puVar14 & 0xffffffffffffff00,uVar15 & 0xffffff00,0,
                            (ulonglong)piVar16 & 0xffffffffffffff00,0,0,param_2,0,0,
                            *(char *)(_DAT_142e98bc8 + 0x7280) != '\0');
      if (cVar3 == '\x01') {
        if (lStack_128 != 0) {
          uVar11 = uVar11 & 0xffffffffffffff00;
          FUN_1400b3e80(&plStack_130,0,1);
          FUN_1400b4980(&plStack_130);
        }
        FUN_14192a140(param_1,0,0,0,uVar11);
        goto LAB_1419427df;
      }
    }
  }
  uStack_98 = uStack_118;
  uStack_90 = uStack_110;
  cVar3 = FUN_1418e7850(&plStack_108,&plStack_130,cVar4);
  cStack_a3 = (cVar3 == '\0') + '\x01';
  FUN_1418e6a90(&plStack_108,cVar4);
LAB_1419427df:
  FUN_1405e8df0(&plStack_108);
  plVar9 = (longlong *)*plStack_130;
  *plStack_130 = (longlong)plStack_130;
  plStack_130[1] = (longlong)plStack_130;
  lStack_128 = 0;
  if (plVar9 != plStack_130) {
    do {
      plVar2 = (longlong *)*plVar9;
      FUN_1400b3de0(plVar9 + 0x40e);
      lVar8 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),plVar9);
      plVar9 = plVar2;
    } while (plVar2 != plStack_130);
  }
  plVar9 = plStack_130;
  lVar8 = FUN_140014ed0();
  (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),plVar9);
  return;
}

