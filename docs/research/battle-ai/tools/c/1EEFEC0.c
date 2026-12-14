
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141eefec0(undefined4 param_1,longlong param_2)

{
  short *psVar1;
  longlong lVar2;
  ulonglong uVar3;
  bool bVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 uVar8;
  int *in_RCX;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined4 extraout_XMM0_Da;
  undefined1 auStack_868 [32];
  longlong lStack_848;
  longlong lStack_838;
  undefined8 uStack_82a;
  undefined2 auStack_810 [1012];
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_868;
  if (in_RCX[6] != 0) {
    lVar7 = *(longlong *)(_DAT_142e99c98 + 400);
    if ((*(int *)(*(longlong *)(lVar7 + 0xf0) + 0xdf8) != 6) &&
       (lVar6 = FUN_14076bdd0(in_RCX,lVar7,0xe17f5c21), lVar6 != 0)) {
      lVar2 = *(longlong *)(lVar6 + 0x20);
      if ((lVar2 != 0) && (*(longlong *)(lVar2 + 0x6ab8) != 0)) {
        *(undefined4 *)(lVar2 + 0x19cc) = 0xfffffffe;
      }
      FUN_14012c590(lVar6,0,lVar7);
    }
    in_RCX[4] = 4;
    in_RCX[6] = 0;
    goto LAB_141ef03c2;
  }
  iVar5 = in_RCX[4];
  lVar7 = *(longlong *)(_DAT_142e99c98 + 400);
  if (iVar5 == 0) {
    if ((*in_RCX == 0) || (iVar5 = FUN_141ee43e0(in_RCX), iVar5 == 0)) goto LAB_141ef03c2;
  }
  else {
    if (iVar5 == 1) {
      if (in_RCX[5] < 1) {
        bVar4 = false;
        lVar6 = FUN_14076bdd0(0,lVar7,0xe17f5c21);
        if (lVar6 != 0) {
          lVar2 = *(longlong *)(lVar6 + 0x20);
          if ((lVar2 != 0) && (*(longlong *)(lVar2 + 0x6ab8) != 0)) {
            *(undefined4 *)(lVar2 + 0x19cc) = 0xfffffffc;
            bVar4 = true;
          }
          FUN_14012c590(lVar6,0,lVar7);
          if (bVar4) {
            in_RCX[4] = in_RCX[4] + 1;
            if (_DAT_142ea6858 == 0) {
              lStack_838 = 0;
            }
            else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
              iVar5 = FUN_14125eb40();
              lStack_838 = (longlong)iVar5;
            }
            else {
              QueryPerformanceCounter(&lStack_838);
            }
            *(ulonglong *)(in_RCX + 0xc) =
                 (ulonglong)(lStack_838 * 1000) / *(ulonglong *)(_DAT_142ea6858 + 0x18);
            goto LAB_141ef03c2;
          }
        }
        if ((_DAT_142ea6688 == 0) && (_DAT_142ea6688 = 1, _DAT_142ea6690 == 0)) {
          FUN_14124e4c0((longlong)&uStack_82a + 2,0,0x800);
          lStack_848 = (longlong)&uStack_82a + 2;
          iVar5 = SHGetFolderPathW(0,5,0);
          if (-1 < iVar5) {
            puVar9 = &uStack_82a;
            do {
              psVar1 = (short *)((longlong)puVar9 + 2);
              puVar9 = (undefined8 *)((longlong)puVar9 + 2);
            } while (*psVar1 != 0);
            *(undefined4 *)puVar9 = _DAT_142009284;
            puVar9 = &uStack_82a;
            do {
              puVar10 = puVar9;
              puVar9 = (undefined8 *)((longlong)puVar10 + 2);
            } while (*(short *)((longlong)puVar10 + 2) != 0);
            *(undefined8 *)((longlong)puVar10 + 2) = _DAT_1420a6da0;
            *(undefined8 *)((longlong)puVar10 + 10) = _UNK_1420a6da8;
            *(undefined4 *)((longlong)puVar10 + 0x12) = _DAT_1420a6db0;
            puVar9 = &uStack_82a;
            do {
              psVar1 = (short *)((longlong)puVar9 + 2);
              puVar9 = (undefined8 *)((longlong)puVar9 + 2);
            } while (*psVar1 != 0);
            *(undefined4 *)puVar9 = _DAT_142009244;
            puVar9 = &uStack_82a;
            do {
              puVar10 = puVar9;
              puVar9 = (undefined8 *)((longlong)puVar10 + 2);
            } while (*(short *)((longlong)puVar10 + 2) != 0);
            *(undefined8 *)((longlong)puVar10 + 2) = _DAT_1420a6e28;
            *(undefined4 *)((longlong)puVar10 + 10) = _DAT_1420a6e30;
            puVar9 = &uStack_82a;
            do {
              psVar1 = (short *)((longlong)puVar9 + 2);
              puVar9 = (undefined8 *)((longlong)puVar9 + 2);
            } while (*psVar1 != 0);
            *(undefined4 *)puVar9 = _DAT_1420092d4;
            puVar9 = &uStack_82a;
            do {
              puVar10 = puVar9;
              puVar9 = (undefined8 *)((longlong)puVar10 + 2);
            } while (*(short *)((longlong)puVar10 + 2) != 0);
            *(undefined4 *)((longlong)puVar10 + 2) = _DAT_1420a6e08;
            *(undefined4 *)((longlong)puVar10 + 6) = _UNK_1420a6e0c;
            *(undefined4 *)((longlong)puVar10 + 10) = _UNK_1420a6e10;
            *(undefined4 *)((longlong)puVar10 + 0xe) = _UNK_1420a6e14;
            _DAT_142ea6690 = 0;
            *(undefined8 *)((longlong)puVar10 + 0x12) = _DAT_1420a6e18;
            *(undefined2 *)((longlong)puVar10 + 0x1a) = _DAT_1420a6e20;
            _DAT_142ea6690 = func_0x00014125da88((longlong)&uStack_82a + 2,&UNK_1420a6de0);
          }
        }
        uVar8 = FUN_141eeecd0(in_RCX);
        FUN_141d1b340(0x142c778b8,&UNK_1420debb0,uVar8);
        FUN_141ee42b0(in_RCX);
      }
      else {
        in_RCX[5] = in_RCX[5] + -1;
      }
      goto LAB_141ef03c2;
    }
    if (iVar5 == 2) {
      *(undefined4 *)(param_2 + 0x19d8) = 0x8bac7b6d;
      iVar5 = *(int *)(*(longlong *)(lVar7 + 0xf0) + 0xdf8);
      if (iVar5 == 6) {
        in_RCX[4] = 4;
        goto LAB_141ef03c2;
      }
      if (iVar5 == 0) {
        if (_DAT_142ea6858 == 0) {
          lStack_838 = 0;
        }
        else if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
          iVar5 = FUN_14125eb40();
          lStack_838 = (longlong)iVar5;
        }
        else {
          QueryPerformanceCounter(&lStack_838);
        }
        lVar7 = _DAT_142ea6858;
        uVar3 = *(ulonglong *)(_DAT_142ea6858 + 0x18);
        if (20000 < (ulonglong)(lStack_838 * 1000) / uVar3 - *(longlong *)(in_RCX + 0xc)) {
          in_RCX[4] = 4;
          lVar7 = FUN_14000f740(lVar7,(ulonglong)(lStack_838 * 1000) % uVar3);
          if ((*(int *)(lVar7 + 8) == 4) || (lVar7 = FUN_14000f740(), *(uint *)(lVar7 + 8) < 2)) {
            uVar8 = FUN_14000f740();
            FUN_141d16d20(uVar8);
          }
          goto LAB_141ef03c2;
        }
      }
      if (*(int *)(*(longlong *)(*(longlong *)(_DAT_142e99c98 + 400) + 0xf0) + 0xdf8) != 2)
      goto LAB_141ef03c2;
    }
    else {
      if (iVar5 != 3) {
        if ((iVar5 == 4) && (in_RCX[10] == 0)) {
          FUN_141ee42b0(in_RCX);
        }
        goto LAB_141ef03c2;
      }
      if (in_RCX[7] != 0) {
        lVar6 = FUN_14076bdd0(0,lVar7,0xe17f5c21);
        param_1 = extraout_XMM0_Da;
        if (lVar6 != 0) {
          lVar2 = *(longlong *)(lVar6 + 0x20);
          if ((lVar2 != 0) && (*(longlong *)(lVar2 + 0x6ab8) != 0)) {
            *(undefined4 *)(lVar2 + 0x19cc) = 0xfffffffd;
          }
          param_1 = FUN_14012c590(lVar6,0,lVar7);
        }
        in_RCX[9] = 1;
        in_RCX[7] = 0;
      }
      if (in_RCX[8] != 0) {
        if (in_RCX[9] != 0) {
          lVar6 = FUN_14076bdd0(param_1,lVar7,0xe17f5c21);
          if (lVar6 != 0) {
            lVar2 = *(longlong *)(lVar6 + 0x20);
            if ((lVar2 != 0) && (*(longlong *)(lVar2 + 0x6ab8) != 0)) {
              *(undefined4 *)(lVar2 + 0x19cc) = 0xfffffffc;
            }
            FUN_14012c590(lVar6,0,lVar7);
          }
          in_RCX[9] = 0;
        }
        in_RCX[8] = 0;
      }
      lVar7 = _DAT_142e99c98;
      *(undefined4 *)(param_2 + 0x19d8) = 0x8bac7b6d;
      if (*(int *)(*(longlong *)(*(longlong *)(lVar7 + 400) + 0xf0) + 0xdf8) != 6)
      goto LAB_141ef03c2;
    }
  }
  in_RCX[4] = in_RCX[4] + 1;
LAB_141ef03c2:
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_868);
  return;
}

