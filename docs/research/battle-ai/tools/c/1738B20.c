
/* WARNING: Removing unreachable block (ram,0x000141738b98) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141738b20(longlong param_1,undefined8 param_2,undefined8 param_3,char param_4)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  int iVar5;
  longlong *plVar6;
  longlong *plVar7;
  char cVar8;
  byte bVar9;
  uint uVar10;
  ulonglong uVar11;
  longlong lVar12;
  longlong lVar13;
  int iVar14;
  uint uVar15;
  undefined8 uVar16;
  uint uVar17;
  short *psVar18;
  short sVar19;
  byte *pbVar20;
  undefined8 uStackX_10;
  undefined8 uStackX_18;
  longlong lStack_a8;
  longlong lStack_a0;
  longlong lStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined4 uStack_80;
  undefined2 uStack_7c;
  undefined1 uStack_7a;
  undefined4 uStack_78;
  undefined1 uStack_74;
  longlong alStack_70 [6];
  undefined8 uStack_40;
  
  uStack_40 = 0xfffffffffffffffe;
  plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if ((plVar6 != (longlong *)0x0) &&
     (uStackX_10 = param_2, uStackX_18 = param_3, cVar8 = (**(code **)(*plVar6 + 0x48))(plVar6),
     cVar8 != '\0')) {
    lVar12 = *(longlong *)(param_1 + 0x40);
    uVar17 = 0;
    psVar18 = (short *)(lVar12 + 0xc);
    do {
      cVar8 = (char)psVar18[-1];
      sVar19 = 0;
      if (uVar17 < 3) {
        sVar19 = *psVar18;
      }
      iVar14 = (int)sVar19;
      if (cVar8 == '\x01') {
        if (sVar19 < 1) {
          iVar5 = (int)plVar6[0x60];
          if (iVar5 < -iVar14) {
            iVar14 = -iVar5;
          }
          *(int *)(plVar6 + 0x60) = iVar5 + iVar14;
        }
        else {
          uVar15 = iVar14 + (int)plVar6[0x60];
          if (99999 < uVar15) {
            uVar15 = 99999;
          }
          *(uint *)(plVar6 + 0x60) = uVar15;
        }
      }
      else if (cVar8 == '\x02') {
        FUN_14175bac0(plVar6,0,0,-iVar14);
      }
      else if (cVar8 == '\x03') {
        if (sVar19 < 1) {
          iVar14 = iVar14 + (uint)*(byte *)((longlong)plVar6 + 0xed);
          if (iVar14 < 1) {
            iVar14 = 0;
          }
          bVar9 = (byte)iVar14;
        }
        else {
          iVar14 = iVar14 + (uint)*(byte *)((longlong)plVar6 + 0xed);
          bVar9 = 0xf;
          if (iVar14 < 0xf) {
            bVar9 = (byte)iVar14;
          }
        }
        if (0xf < bVar9) {
          bVar9 = 0xf;
        }
        *(byte *)((longlong)plVar6 + 0xed) = bVar9;
      }
      lVar13 = 0;
      uVar17 = uVar17 + 1;
      psVar18 = psVar18 + 2;
    } while (uVar17 < 3);
    bVar9 = *(byte *)(param_1 + 0x20);
    if (param_4 == '\0') {
      uVar17 = 0;
      pbVar20 = (byte *)(lVar12 + 0x1a);
      do {
        bVar1 = pbVar20[-4];
        if (0xd < (byte)(bVar1 - 1)) goto LAB_141738e02;
        uStackX_18 = CONCAT44(uStackX_18._4_4_,(uint)*pbVar20);
        iVar14 = 2;
        if (bVar9 == 1) {
LAB_141738cb9:
          iVar14 = 1;
        }
        else if (2 < bVar9) {
          if (bVar9 < 5) {
            iVar14 = 3;
          }
          else if (bVar9 == 10) goto LAB_141738cb9;
        }
        bVar2 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
        sVar19 = *(short *)(_DAT_142e98bc8 + 0x72d0);
        uVar4 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
        bVar3 = *(byte *)((longlong)plVar6 + 0xee);
        uVar15 = (uint)lVar13;
        plVar7 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
        if ((iVar14 == 1) || (iVar14 == 2)) {
          if (plVar7 != (longlong *)0x0) {
            cVar8 = (**(code **)(*plVar7 + 0x48))(plVar7);
            lVar13 = 0;
            if (cVar8 != '\0') {
              uVar15 = (uint)*(ushort *)(plVar7 + 1);
              goto LAB_141738d3b;
            }
          }
          uVar15 = (uint)lVar13;
        }
LAB_141738d3b:
        uVar15 = (uint)(ushort)((bVar2 - 1) + sVar19 * 0xc) + (uint)uVar4 + (uint)bVar3 + uVar15;
        uVar10 = (uVar15 & 0xf) + 1;
        uVar11 = (ulonglong)uVar10;
        if (uVar10 != 0) {
          do {
            uVar15 = uVar15 * 0x693d4b5 + 0xd6faaf49;
            uVar15 = uVar15 * 0x10000 | uVar15 >> 0x10;
            uVar11 = uVar11 - 1;
          } while (uVar11 != 0);
        }
        uVar15 = uVar15 * 0x41c64e6d + 0x3039;
        if ((uint)uStackX_18 < (uVar15 * 0x10000 & 0x7fffffff | uVar15 >> 0x10) % 100)
        goto LAB_141738e02;
        uVar15 = (uint)*(short *)(pbVar20 + -2);
        switch(bVar1) {
        case 1:
          func_0x0001417103a0(plVar6,uVar15);
          goto LAB_141738e02;
        case 2:
          FUN_14175bac0(plVar6,0,0,uVar15);
          goto code_r0x000141738dff;
        case 3:
          func_0x0001416f64a0(plVar6,uVar15);
          goto code_r0x000141738dff;
        case 4:
          uVar16 = 0x140000001;
          break;
        case 5:
          uVar16 = 0x140000002;
          break;
        case 6:
          uVar16 = 0x140000003;
          break;
        case 7:
          uVar16 = 0x140000004;
          break;
        case 8:
          uVar16 = 0x140000005;
          break;
        default:
          goto LAB_141738e02;
        case 0xe:
          uStack_90 = _DAT_1427b2810;
          uStack_88 = _UNK_1427b2818;
          uStack_80 = 0x10000;
          uStack_7c = 0;
          uStack_7a = 0;
          uStack_78 = (undefined4)lVar13;
          uStack_74 = 0;
          alStack_70[3] = 0;
          alStack_70[4] = 0;
          lStack_a8 = lVar13;
          lStack_a0 = lVar13;
          lStack_98 = lVar13;
          alStack_70[5] = lVar13;
          FUN_140033f50(alStack_70 + 3,0,&uStackX_10);
          lVar12 = FUN_1400b5b30(&lStack_a8,alStack_70 + 3);
          *(uint *)(lVar12 + 0x18) = uVar15 >> 0x1f;
          *(undefined4 *)(lVar12 + 0x1c) = 1;
          *(undefined4 *)(lVar12 + 0x20) = 3;
          *(undefined4 *)(lVar12 + 0x24) = 1;
          *(undefined2 *)(lVar12 + 0x28) = 0x101;
          *(undefined1 *)(lVar12 + 0x2a) = 1;
          alStack_70[0] = 0;
          alStack_70[1] = 0;
          alStack_70[2] = 0;
          FUN_1417ace20(&lStack_a8,plVar6,alStack_70,0,0);
          lVar12 = alStack_70[0];
          if (alStack_70[0] != 0) {
            lVar13 = FUN_140014ed0();
            (**(code **)(**(longlong **)(lVar13 + 0x28) + 0x58))
                      (*(longlong **)(lVar13 + 0x28),lVar12);
            alStack_70[0] = 0;
            alStack_70[1] = 0;
            alStack_70[2] = 0;
          }
          lVar12 = alStack_70[3];
          if (alStack_70[3] != 0) {
            lVar13 = FUN_140014ed0();
            (**(code **)(**(longlong **)(lVar13 + 0x28) + 0x58))
                      (*(longlong **)(lVar13 + 0x28),lVar12);
          }
          lVar12 = lStack_a8;
          if (lStack_a8 == 0) goto code_r0x000141738dff;
          lVar13 = FUN_140014ed0();
          (**(code **)(**(longlong **)(lVar13 + 0x28) + 0x58))(*(longlong **)(lVar13 + 0x28),lVar12)
          ;
          lStack_a8 = 0;
          lStack_a0 = 0;
          lVar13 = 0;
          lStack_98 = 0;
          goto LAB_141738e02;
        }
        FUN_14179e1b0(plVar6,uVar16,uVar15,0,lVar13,1,0,0);
code_r0x000141738dff:
        lVar13 = 0;
LAB_141738e02:
        uVar17 = uVar17 + 1;
        pbVar20 = pbVar20 + 6;
      } while (uVar17 < 5);
    }
  }
  return;
}

