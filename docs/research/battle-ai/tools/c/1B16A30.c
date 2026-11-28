
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b16a30(longlong param_1,int param_2,int param_3,undefined4 param_4)

{
  longlong lVar1;
  longlong *plVar2;
  code *pcVar3;
  char cVar4;
  ushort uVar5;
  int iVar6;
  longlong lVar7;
  longlong *plVar8;
  longlong *plVar9;
  longlong lVar10;
  longlong *plVar11;
  longlong *plVar12;
  uint uVar13;
  undefined8 *puVar14;
  uint uVar15;
  uint uVar16;
  ushort *puVar17;
  undefined8 *puVar18;
  uint uStackX_18;
  longlong lStack_b8;
  undefined8 *puStack_b0;
  uint uStack_a8;
  longlong *plStack_a0;
  longlong *plStack_98;
  longlong *plStack_90;
  longlong lStack_88;
  ulonglong uStack_80;
  undefined4 auStack_78 [2];
  undefined8 uStack_70;
  undefined4 auStack_68 [2];
  undefined8 uStack_60;
  undefined4 auStack_58 [2];
  undefined8 uStack_50;
  undefined8 uStack_48;
  
  uStack_48 = 0xfffffffffffffffe;
  plVar9 = (longlong *)0x0;
  plStack_a0 = (longlong *)0x0;
  if (param_2 != 0) {
    lVar7 = FUN_140014ed0();
    auStack_78[0] = 0x37;
    uStack_70 = 0;
    lVar7 = (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x28))
                      (*(longlong **)(lVar7 + 0x28),0x471c0,auStack_78);
    plVar8 = plVar9;
    if (lVar7 != 0) {
      plVar8 = (longlong *)func_0x0001417b7510(lVar7);
    }
    *(undefined4 *)(plVar8 + 0x8e37) = 1;
    *(longlong **)(_DAT_142e98bc8 + 0x1ed4c0) = plVar8;
    plStack_a0 = plVar8;
  }
  plVar8 = *(longlong **)(param_1 + 0x10);
  if (*(longlong **)(param_1 + 0x10) == (longlong *)0x0) {
    lVar7 = FUN_140014ed0();
    auStack_68[0] = 0x37;
    uStack_60 = 0;
    plVar8 = (longlong *)
             (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x28))
                       (*(longlong **)(lVar7 + 0x28),0x18,auStack_68);
    if (plVar8 != (longlong *)0x0) {
      *plVar8 = 0;
      plVar8[1] = 0;
      plVar8[2] = 0;
      plVar9 = plVar8;
    }
    *(longlong **)(param_1 + 0x10) = plVar9;
    plVar8 = plVar9;
  }
  if (param_3 != 0) {
    plVar9 = (longlong *)*plVar8;
    if (plVar9 != (longlong *)plVar8[1]) {
      do {
        lVar7 = *plVar9;
        if (lVar7 != 0) {
          plVar8 = *(longlong **)(lVar7 + 8);
          if (plVar8 != *(longlong **)(lVar7 + 0x10)) {
            do {
              puVar14 = (undefined8 *)*plVar8;
              if (puVar14 != (undefined8 *)0x0) {
                (**(code **)*puVar14)(puVar14,1);
              }
              plVar8 = plVar8 + 1;
            } while (plVar8 != *(longlong **)(lVar7 + 0x10));
          }
          *(undefined8 *)(lVar7 + 0x10) = *(undefined8 *)(lVar7 + 8);
          lVar1 = *(longlong *)(lVar7 + 8);
          if (lVar1 != 0) {
            lVar10 = FUN_140014ed0();
            (**(code **)(**(longlong **)(lVar10 + 0x28) + 0x58))
                      (*(longlong **)(lVar10 + 0x28),lVar1);
            *(undefined8 *)(lVar7 + 8) = 0;
            *(undefined8 *)(lVar7 + 0x10) = 0;
            *(undefined8 *)(lVar7 + 0x18) = 0;
          }
          func_0x000141228704(lVar7,0x20);
        }
        plVar9 = plVar9 + 1;
        plVar8 = *(longlong **)(param_1 + 0x10);
      } while (plVar9 != (longlong *)plVar8[1]);
      plVar9 = (longlong *)*plVar8;
    }
    plVar8[1] = (longlong)plVar9;
    if (param_2 == 0) goto LAB_141b17031;
  }
  puVar14 = (undefined8 *)0x0;
  plVar9 = *(longlong **)(param_1 + 0x10);
  if ((*(longlong **)(param_1 + 0x18))[1] - **(longlong **)(param_1 + 0x18) >> 3 !=
      plVar9[1] - *plVar9 >> 3) {
    *(undefined4 *)(param_1 + 0xb8) = 1;
    *(undefined4 *)(param_1 + 0xbc) = param_4;
    uStackX_18 = 0;
    puVar18 = puVar14;
    if (*plVar9 != plVar9[1]) {
      puVar18 = *(undefined8 **)(plVar9[1] + -8);
    }
    uVar16 = (uint)(puVar18 == (undefined8 *)0x0);
    uStack_a8 = (uint)(puVar18 == (undefined8 *)0x0);
    plVar9 = (longlong *)(_DAT_142e98bc8 + 0x5839a0);
    puStack_b0 = puVar18;
    for (plVar8 = (longlong *)(_DAT_142e98bc8 + 0x583038); plVar8 != plVar9; plVar8 = plVar8 + 1) {
      plVar11 = (longlong *)0x0;
      plVar2 = (longlong *)*plVar8;
      if (((plVar2 != (longlong *)0x0) &&
          (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 != '\0')) &&
         ((char)plVar2[0xb] != '\0')) {
        if (*(char *)((longlong)plVar2 + 0xc) == '\0') {
LAB_141b16cd6:
          uVar5 = 0;
        }
        else {
          uVar5 = *(ushort *)((longlong)plVar2 + 0x4a);
          if (uVar5 == 0) {
            FUN_1416f2a80(plVar2);
            uVar5 = *(ushort *)((longlong)plVar2 + 0x4a);
          }
          if (0x4af < (ushort)(uVar5 - 1)) goto LAB_141b16cd6;
          if (0x4b0 < (ulonglong)uVar5) {
            FUN_140584f70();
            pcVar3 = (code *)swi(3);
            (*pcVar3)();
            return;
          }
          plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar5 * 8);
          if ((plVar11 == (longlong *)0x0) ||
             (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 == '\0')) goto LAB_141b16cd6;
          uVar5 = *(ushort *)(plVar11 + 1);
        }
        if ((0x47e < uVar5) && (uVar5 < 0x4b1)) {
          if ((plVar11 == (longlong *)0x0) ||
             (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 == '\0')) {
            uVar5 = 0;
          }
          else {
            uVar5 = *(ushort *)(plVar11 + 1);
          }
          uVar15 = uVar5 - 0x1c3;
          lVar7 = FUN_1405b14a0();
          if ((uVar15 < 0x7fffffff) &&
             (uVar13 = (int)uVar15 >> 0x1f & 0x3f, iVar6 = uVar15 + uVar13,
             (*(ulonglong *)(lVar7 + 0x510 + (ulonglong)(uint)(iVar6 >> 6) * 8) &
             1L << (((byte)iVar6 & 0x3f) - (char)uVar13 & 0x3f)) == 0)) goto LAB_141b16ff3;
        }
        if ((param_2 == 0) && (5 < (int)puVar14)) break;
        if (uVar16 == 0) {
          if ((puVar18 != (undefined8 *)0x0) && ((longlong *)*puVar18 == plVar2)) {
            uStack_a8 = 1;
            uVar16 = 1;
          }
        }
        else {
          lVar7 = FUN_140014ed0();
          auStack_58[0] = 0x37;
          uStack_50 = 0;
          plVar11 = (longlong *)
                    (**(code **)(**(longlong **)(lVar7 + 0x28) + 0x28))
                              (*(longlong **)(lVar7 + 0x28),0x20,auStack_58);
          if (plVar11 == (longlong *)0x0) {
            plStack_98 = (longlong *)0x0;
            plVar11 = (longlong *)0x0;
          }
          else {
            *plVar11 = 0;
            plVar12 = plVar11 + 1;
            plStack_98 = plVar11;
            plStack_90 = plVar11;
            func_0x00014001af60();
            if ((ulonglong)(plVar12[2] - *plVar12 >> 3) < 0xb) {
              FUN_140648a90();
            }
          }
          *plVar11 = (longlong)plVar2;
          plStack_90 = plVar11;
          FUN_141b87ef0(plVar2,0,0);
          FUN_1416f2b40(plVar2);
          iVar6 = FUN_141b13140();
          lStack_b8 = FUN_141b13010();
          if (iVar6 == 2) {
            *(undefined4 *)(lStack_b8 + 0x54) = 2;
          }
          else if ((*(int *)(lStack_b8 + 0x54) == 2) && (iVar6 == 0)) {
            *(undefined4 *)(lStack_b8 + 0x54) = 0;
          }
          uVar16 = 0;
          plVar12 = (longlong *)plVar11[2];
          if ((longlong *)plVar11[3] == plVar12) {
            FUN_140033f50(plVar11 + 1,plVar12,&lStack_b8);
          }
          else {
            *plVar12 = lStack_b8;
            plVar11[2] = plVar11[2] + 8;
          }
          uStack_80 = (ulonglong)*(byte *)(plVar2 + 0xb);
          plVar12 = plVar11;
          if (uStack_80 != 0) {
            lStack_b8 = 0;
            puVar17 = (ushort *)((longlong)plVar2 + 0x4a);
            do {
              if (*(char *)((longlong)plVar2 + 0xc) != '\0') {
                if (*(short *)((longlong)plVar2 + 0x4a) == 0) {
                  FUN_1416f2a80(plVar2);
                }
                if ((uVar16 < 7) && (uVar5 = *puVar17, (ushort)(uVar5 - 1) < 0x4b0)) {
                  if (0x4b0 < (ulonglong)uVar5) {
                    FUN_140584f70();
                    pcVar3 = (code *)swi(3);
                    (*pcVar3)();
                    return;
                  }
                  plVar12 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar5 * 8);
                  if ((plVar12 != (longlong *)0x0) &&
                     (cVar4 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar4 != '\0')) {
                    iVar6 = FUN_141b13140();
                    lStack_88 = FUN_141b13010();
                    if (iVar6 == 2) {
                      *(undefined4 *)(lStack_88 + 0x54) = 2;
                    }
                    else if ((*(int *)(lStack_88 + 0x54) == 2) && (iVar6 == 0)) {
                      *(undefined4 *)(lStack_88 + 0x54) = 0;
                    }
                    plVar12 = (longlong *)plVar11[2];
                    if ((longlong *)plVar11[3] == plVar12) {
                      FUN_140033f50(plVar11 + 1,plVar12,&lStack_88);
                    }
                    else {
                      *plVar12 = lStack_88;
                      plVar11[2] = plVar11[2] + 8;
                    }
                  }
                }
              }
              uVar16 = uVar16 + 1;
              lStack_b8 = lStack_b8 + 1;
              puVar17 = puVar17 + 1;
              plVar12 = plStack_98;
            } while (lStack_b8 < (longlong)uStack_80);
          }
          FUN_141b13f90(plVar12);
          FUN_141b13ef0(plVar12);
          lVar7 = *(longlong *)(param_1 + 0x10);
          puVar14 = *(undefined8 **)(lVar7 + 8);
          if (*(undefined8 **)(lVar7 + 0x10) == puVar14) {
            FUN_140033f50(lVar7,puVar14,&plStack_90);
          }
          else {
            *puVar14 = plVar12;
            *(longlong *)(lVar7 + 8) = *(longlong *)(lVar7 + 8) + 8;
          }
          uStackX_18 = uStackX_18 + 1;
          puVar14 = (undefined8 *)(ulonglong)uStackX_18;
          puVar18 = puStack_b0;
          uVar16 = uStack_a8;
        }
      }
LAB_141b16ff3:
    }
    *(undefined8 *)(param_1 + 0xb8) = 0;
  }
  if (param_2 != 0) {
    *(undefined8 *)(_DAT_142e98bc8 + 0x1ed4c0) = 0;
  }
LAB_141b17031:
  if (plStack_a0 != (longlong *)0x0) {
    *(undefined4 *)(plStack_a0 + 0x8e37) = 0;
    func_0x000141228704(plStack_a0,0x471c0);
  }
  return;
}

