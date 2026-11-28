
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141604c60(longlong param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  longlong *plVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  int *piVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  longlong lVar9;
  longlong *plVar10;
  int iVar11;
  undefined8 uVar12;
  int *piVar13;
  undefined1 auStack_f8 [32];
  undefined8 *puStack_d8;
  ulonglong uStack_d0;
  undefined4 uStack_c8;
  ulonglong uStack_c0;
  longlong *plStack_b8;
  undefined4 auStack_b0 [2];
  undefined8 uStack_a8;
  undefined1 auStack_a0 [8];
  undefined *puStack_98;
  longlong lStack_90;
  undefined **ppuStack_60;
  undefined8 uStack_58;
  int aiStack_50 [4];
  ulonglong uStack_40;
  
  uStack_58 = 0xfffffffffffffffe;
  uStack_40 = _DAT_142c03448 ^ (ulonglong)auStack_f8;
  lVar6 = FUN_140014ed0();
  aiStack_50[0] = 0x37;
  puVar8 = (undefined8 *)0x0;
  aiStack_50[2] = 0;
  aiStack_50[3] = 0;
  puVar7 = (undefined8 *)
           (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x28))
                     (*(longlong **)(lVar6 + 0x28),8,aiStack_50);
  if (puVar7 != (undefined8 *)0x0) {
    *puVar7 = &UNK_1425e5968;
    puVar8 = puVar7;
  }
  puStack_d8 = puVar8;
  FUN_1416311e0(param_1,0,0,param_4);
  FUN_141d17320(param_1,_DAT_14219eda0,0x687);
  FUN_141d17320(param_1,_DAT_14219eda8,0x688);
  FUN_141d17320(param_1,_DAT_14219edb0,0x689);
  plVar1 = (longlong *)(param_1 + 0x140);
  iVar11 = *(int *)(param_1 + 0x150);
  if ((((0x2b < iVar11) &&
       (lVar6 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0x158), lVar6 != 0)) &&
      (iVar2 = *(int *)(*plVar1 + 0x1020), 1 < iVar2)) && ((iVar2 < 5 || (iVar2 - 7U < 2)))) {
    uStack_c8 = CONCAT31(uStack_c8._1_3_,1);
    uStack_d0 = uStack_d0 & 0xffffffff00000000;
    puStack_d8 = (undefined8 *)CONCAT44(puStack_d8._4_4_,1);
    FUN_141d122d0(lVar6,0x28b,param_1,1);
    iVar11 = *(int *)(param_1 + 0x150);
  }
  if (((0x2c < iVar11) &&
      (lVar6 = *(longlong *)(*(longlong *)(param_1 + 0x148) + 0x160), lVar6 != 0)) &&
     ((iVar11 = *(int *)(*plVar1 + 0x1080), 1 < iVar11 && ((iVar11 < 5 || (iVar11 - 7U < 2)))))) {
    uStack_c8 = CONCAT31(uStack_c8._1_3_,1);
    uStack_d0 = uStack_d0 & 0xffffffff00000000;
    puStack_d8 = (undefined8 *)CONCAT44(puStack_d8._4_4_,1);
    FUN_141d122d0(lVar6,0x28c,param_1,1);
  }
  aiStack_50[0] = 0x2d;
  aiStack_50[1] = 0x2e;
  aiStack_50[2] = 0x2f;
  *(undefined8 *)(param_1 + 0x2c0) = 0;
  *(undefined8 *)(param_1 + 0x2c8) = 0;
  piVar13 = aiStack_50;
  puVar8 = (undefined8 *)(param_1 + 0x1d0);
  lVar6 = 3;
  do {
    iVar11 = *piVar13;
    FUN_141d17570(plVar1,auStack_a0,iVar11);
    lVar9 = FUN_140014ed0();
    auStack_b0[0] = 0x35;
    uStack_a8 = 0;
    plVar10 = (longlong *)
              (**(code **)(**(longlong **)(lVar9 + 0x118) + 0x28))
                        (*(longlong **)(lVar9 + 0x118),0x1a0,auStack_b0);
    plStack_b8 = plVar10;
    if (plVar10 != (longlong *)0x0) {
      FUN_141ede250(plVar10);
      *plVar10 = (longlong)&UNK_1425e5a00;
    }
    uStack_d0 = 0;
    *puVar8 = plVar10;
    uStack_c8 = 0;
    puStack_d8 = (undefined8 *)&UNK_142001cb8;
    uStack_c0 = uStack_d0;
    FUN_141ee0de0(plVar10,0,0,param_1);
    FUN_141d17320(plVar10,_DAT_14219ec18,0x634);
    (**(code **)(*plVar10 + 0x108))(plVar10,0);
    *(uint *)(plVar10 + 8) = *(uint *)(plVar10 + 8) | 8;
    puStack_d8 = (undefined8 *)CONCAT44(puStack_d8._4_4_,1);
    FUN_141d16aa0(plVar1,iVar11,*puVar8,0x14);
    lVar9 = FUN_141d15440(plVar1,iVar11);
    if (lVar9 == 0) {
      if (((-1 < iVar11) && (iVar11 < *(int *)(param_1 + 0x150))) &&
         (*(longlong *)(param_1 + 0x180) != 0)) {
        puVar4 = *(uint **)(*(longlong *)(param_1 + 0x180) + 8);
        if ((puVar4 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141604f3f:
          puVar7 = (undefined8 *)0x0;
        }
        else {
          uVar3 = *puVar4;
          if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar3)) goto LAB_141604f3f;
          puVar7 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar3 * 8);
        }
        for (; puVar7 != (undefined8 *)0x0; puVar7 = (undefined8 *)puVar7[1]) {
          piVar5 = (int *)*puVar7;
          if ((piVar5 != (int *)0x0) && (*piVar5 == iVar11)) {
            lVar9 = *(longlong *)(piVar5 + 2);
            goto LAB_141604f60;
          }
        }
      }
      lVar9 = 0;
    }
LAB_141604f60:
    FUN_141ed4f50(*(undefined8 *)(param_1 + 0x158),iVar11,lVar9);
    puVar8 = puVar8 + 1;
    piVar13 = piVar13 + 1;
    lVar6 = lVar6 + -1;
    if (lVar6 == 0) {
      puStack_98 = &UNK_1425dcf40;
      ppuStack_60 = &puStack_98;
      lStack_90 = param_1;
      FUN_14000ef40(param_1,0x7ffffffb,&puStack_98);
      puStack_98 = &UNK_1425dcf78;
      ppuStack_60 = &puStack_98;
      lStack_90 = param_1;
      FUN_14000ef40(param_1,0x7ffffffc,&puStack_98);
      puStack_98 = &UNK_1425dced0;
      ppuStack_60 = &puStack_98;
      lStack_90 = param_1;
      FUN_14000ef40(param_1,0x7ffffffe,&puStack_98);
      *(undefined4 *)(param_1 + 0x2b0) = 0;
      *(undefined1 *)(param_1 + 0x2b4) = 0;
      *(undefined1 *)(param_1 + 700) = 0;
      FUN_141d17320(param_1,_DAT_14219ed70,0x135);
      FUN_141d17320(param_1,_DAT_14219ed78,0x136);
      FUN_141d17320(param_1,_DAT_14219ed80,0x137);
      FUN_141d17320(param_1,_DAT_14219ed98,0x406);
      FUN_141d17320(param_1,_DAT_14219edb8,0x64b);
      FUN_141d17320(param_1,_DAT_14219edc0,0x64c);
      FUN_141d17320(param_1,_DAT_14219edc8,0x64d);
      FUN_141d17320(param_1,_DAT_14219edd0,0x64e);
      FUN_141d17320(param_1,_DAT_14219edd8,0x64f);
      FUN_141d17320(param_1,_DAT_14219ede0,0x650);
      FUN_141d17320(param_1,_DAT_14219ede8,0x651);
      FUN_141d17320(param_1,_DAT_14219edf0,0x652);
      FUN_141d17320(param_1,_DAT_14219edf8,0x653);
      FUN_141d17320(param_1,_DAT_14219ee00,0x654);
      FUN_141d17320(param_1,_DAT_14219ee08,0x655);
      lVar6 = FUN_140014ed0();
      auStack_b0[0] = 0x35;
      puVar8 = (undefined8 *)0x0;
      uStack_a8 = 0;
      puVar7 = (undefined8 *)
               (**(code **)(**(longlong **)(lVar6 + 0x118) + 0x28))
                         (*(longlong **)(lVar6 + 0x118),0x220,auStack_b0);
      plStack_b8 = puVar7;
      if (puVar7 != (undefined8 *)0x0) {
        FUN_141ede250(puVar7);
        *puVar7 = &UNK_142603e70;
        *(undefined1 *)((longlong)puVar7 + 0x1a5) = 0;
        puVar8 = puVar7;
      }
      *(undefined8 **)(param_1 + 0x1e8) = puVar8;
      *(undefined4 *)(puVar8 + 0x34) = 0x10101;
      *(undefined1 *)((longlong)puVar8 + 0x1a4) = 0;
      *(undefined1 *)(puVar8 + 0x43) = 0;
      uStack_c0 = 0;
      uStack_c8 = 0;
      uStack_d0 = 0;
      puStack_d8 = (undefined8 *)&UNK_142006300;
      FUN_141ee0de0(puVar8,0,0,param_1);
      if (*(char *)((longlong)puVar8 + 0x1a4) != '\0') {
        *(undefined1 *)(puVar8 + 0x43) = 1;
      }
      lVar6 = *(longlong *)(param_1 + 0x1e8);
      if (*(char *)(lVar6 + 0x1a0) == '\0') {
        FUN_141d17320(lVar6,_DAT_1421a1cb8,0x378);
        uVar12 = _DAT_1421a1cc0;
      }
      else {
        FUN_141d17320(lVar6,_DAT_1421a1cd0,0x378);
        uVar12 = _DAT_1421a1cc8;
      }
      FUN_141d17320(lVar6,uVar12,0x37b);
      puVar4 = (uint *)(*(longlong *)(param_1 + 0x1e8) + 0x40);
      *puVar4 = *puVar4 | 8;
      if (0x30 < *(int *)(param_1 + 0x150)) {
        puStack_d8 = (undefined8 *)CONCAT44(puStack_d8._4_4_,1);
        FUN_141d16aa0(plVar1,0x30,*(undefined8 *)(param_1 + 0x1e8));
      }
      (**(code **)(**(longlong **)(param_1 + 0x1e8) + 0x108))(*(longlong **)(param_1 + 0x1e8),0);
      FUN_1412286e0(uStack_40 ^ (ulonglong)auStack_f8);
      return;
    }
  } while( true );
}

