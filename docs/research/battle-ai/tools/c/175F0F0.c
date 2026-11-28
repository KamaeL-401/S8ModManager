
/* WARNING: Removing unreachable block (ram,0x00014175f455) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14175f0f0(longlong *param_1,longlong *param_2)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  int iVar4;
  char cVar5;
  longlong lVar6;
  undefined8 uVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined8 uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  longlong *plVar14;
  byte bVar15;
  longlong *plVar16;
  short *psVar17;
  byte bVar18;
  short sVar19;
  longlong *in_stack_ffffffffffffff28;
  undefined4 uVar20;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined4 auStack_88 [2];
  undefined8 uStack_80;
  undefined *puStack_78;
  longlong lStack_70;
  undefined **ppuStack_40;
  
  if (param_1 != (longlong *)0x0) {
    uStack_90 = 0xfffffffffffffffe;
    cVar5 = (**(code **)(*param_1 + 0x48))();
    if (((((cVar5 != '\0') && ((char)param_1[3] == '\t')) && (param_2 != (longlong *)0x0)) &&
        ((cVar5 = (**(code **)(*param_2 + 0x48))(param_2), cVar5 != '\0' &&
         (plVar9 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar9 != (longlong *)0x0)))) &&
       (cVar5 = (**(code **)(*plVar9 + 0x48))(plVar9), lVar8 = _DAT_142e98bc8, cVar5 != '\0')) {
      lVar6 = FUN_1417ea330();
      if (*(char *)(lVar6 + 0x82) != '\x02') {
        uVar1 = *(ushort *)(param_1 + 1);
        uVar13 = (uint)uVar1;
        if ((*(char *)(lVar6 + 0x82) != '\x01') ||
           (uVar13 = (uint)uVar1, cVar5 = func_0x0001416e9080(lVar8 + 0x72c8,uVar1), cVar5 == '\0'))
        {
          iVar4 = (uVar13 & 0xffff) * 2;
          bVar15 = *(byte *)((longlong)param_1 + 0x82);
          uVar2 = *(undefined2 *)((longlong)param_1 + 0x84);
          uVar3 = *(undefined2 *)((longlong)param_1 + 0x86);
          if (0x40 < bVar15 - 1) {
            bVar15 = 0xd;
          }
          bVar18 = *(byte *)((longlong)param_1 + 0x83);
          if (0x40 < *(byte *)((longlong)param_1 + 0x83) - 1) {
            bVar18 = bVar15;
          }
          FUN_140127430(200,0);
          *(undefined2 *)(_DAT_14350fe70 + 0x28) = 0;
          FUN_141691340();
          FUN_141690e70(_DAT_14350fe70,0x33,bVar15);
          FUN_141690eb0(_DAT_14350fe70);
          FUN_141d11920();
          FUN_140596290(200);
          FUN_141720240(&DAT_142c64650);
          _DAT_142c6719a = (undefined2)plVar9[1];
          _DAT_142c67198 = (undefined2)param_2[1];
          _DAT_142c6719c = 0;
          _DAT_142c671a0 = 0;
          uVar7 = FUN_14171cec0(&DAT_142c64650,iVar4 + 0x10291b);
          plVar14 = param_2;
          FUN_1400af530(0,(short)param_2[1],uVar7,uVar2,param_2,plVar9);
          uVar20 = (undefined4)((ulonglong)plVar14 >> 0x20);
          FUN_140127430(200,0);
          FUN_141565f40(_DAT_142e99738 + 0x140,0x147,0,0,CONCAT44(uVar20,1));
          if (bVar15 != bVar18) {
            FUN_141690e70(_DAT_14350fe70,0x33,bVar18);
            FUN_141d11920();
          }
          cVar5 = FUN_141c67f90();
          if (cVar5 == '\0') {
            lVar6 = FUN_14000f0b0();
            lVar6 = *(longlong *)(lVar6 + 0x48);
            if (lVar6 != 0) {
              puStack_78 = &UNK_142702038;
              ppuStack_40 = &puStack_78;
              lStack_70 = lVar6;
              uVar7 = FUN_14000f0b0();
              FUN_1407466f0(uVar7);
              lVar6 = *(longlong *)(lVar6 + 0x50);
              if (lVar6 != 0) {
                LOCK();
                *(undefined4 *)(lVar6 + 0x70) = 1;
                UNLOCK();
                SetEvent(*(undefined8 *)(lVar6 + 0x60));
                WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x20),0xffffffff);
              }
            }
          }
          FUN_140596290(200);
          FUN_141720240(&DAT_142c64650);
          _DAT_142c6719a = (undefined2)plVar9[1];
          _DAT_142c67198 = (undefined2)param_2[1];
          _DAT_142c6719c = 0;
          _DAT_142c671a0 = 0;
          uVar7 = FUN_14171cec0(&DAT_142c64650,iVar4 + 0x10291c);
          FUN_1400af530(0,(short)param_2[1],uVar7,uVar3,param_2,plVar9);
          FUN_140127430(200,0);
          FUN_141690f90(_DAT_14350fe70);
          FUN_140596290(200);
          in_stack_ffffffffffffff28 = param_2;
        }
      }
      plVar16 = (longlong *)0x0;
      psVar17 = (short *)((longlong)param_1 + 0x7a);
      plVar14 = plVar16;
      do {
        cVar5 = (char)psVar17[-1];
        sVar19 = 0;
        uVar13 = (uint)plVar14;
        if (cVar5 == '\x01') {
          sVar19 = 0;
          if (uVar13 < 2) {
            sVar19 = *psVar17;
          }
          uVar7 = 1;
LAB_14175f4e4:
          in_stack_ffffffffffffff28 =
               (longlong *)((ulonglong)in_stack_ffffffffffffff28 & 0xffffffff00000000);
          FUN_1417b2f20(plVar9,uVar7,0x7c,1,in_stack_ffffffffffffff28,1,(int)sVar19,0,0,0);
        }
        else {
          if (cVar5 == '\x02') {
            sVar19 = 0;
            if (uVar13 < 2) {
              sVar19 = *psVar17;
            }
            uVar7 = 2;
            goto LAB_14175f4e4;
          }
          if (cVar5 == '\x03') {
            sVar19 = 0;
            if (uVar13 < 2) {
              sVar19 = *psVar17;
            }
            uVar7 = 4;
            goto LAB_14175f4e4;
          }
          if (cVar5 == '\x04') {
            if (uVar13 < 2) {
              sVar19 = *psVar17;
            }
            FUN_1417afc10(plVar9,0,(int)sVar19,1);
          }
        }
        plVar14 = (longlong *)(ulonglong)(uVar13 + 1);
        psVar17 = psVar17 + 2;
      } while (uVar13 + 1 < 2);
      FUN_14175bac0(plVar9,0,0,-(uint)*(byte *)(param_1 + 0x10));
      uVar1 = *(ushort *)(param_1 + 1);
      if ((ushort)(uVar1 - 1) < 600) {
        uVar12 = 600;
        uVar11 = uVar1 - 1 >> 3;
        uVar13 = 600;
        if (uVar11 < 0x4b) {
          uVar12 = uVar1 - 1 & 7;
          uVar13 = uVar11;
        }
        *(byte *)((ulonglong)uVar13 + 0x1ebd86 + lVar8) =
             *(byte *)((ulonglong)uVar13 + 0x1ebd86 + lVar8) | (byte)(1 << (uVar12 & 0x1f));
      }
      func_0x00014175f660(param_1);
      lVar8 = FUN_140014ed0();
      auStack_88[0] = 0x37;
      uStack_80 = 0;
      plVar9 = (longlong *)
               (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x28))
                         (*(longlong **)(lVar8 + 0x28),0x38,auStack_88);
      if (plVar9 != (longlong *)0x0) {
        FUN_1400e0e50(plVar9);
        *plVar9 = (longlong)&UNK_1425ae338;
        plVar9[5] = 0;
        *(undefined4 *)(plVar9 + 6) = 0;
        plVar16 = plVar9;
      }
      uStack_98 = 0;
      uVar7 = FUN_14175fd50(param_1,0);
      uVar10 = FUN_1417f4470();
      uVar10 = FUN_140014490(uVar10);
      FUN_14171f660(uVar7,uVar10);
      uStack_98 = uVar10;
      (**(code **)(*plVar16 + 0x28))(plVar16,&uStack_98);
      uVar7 = FUN_140166af0();
      FUN_141b0f4a0(uVar7,plVar16);
      FUN_141b0f620();
    }
  }
  return;
}

