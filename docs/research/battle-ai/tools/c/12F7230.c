
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1412f7230(longlong param_1)

{
  undefined8 *puVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  longlong lVar5;
  longlong lVar6;
  longlong *plVar7;
  int iVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  int iVar11;
  longlong *plStackX_8;
  longlong **pplStackX_20;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined8 uStack_50;
  undefined8 uStack_48;
  
  uStack_48 = 0xfffffffffffffffe;
  iVar11 = 0x7d1;
  iVar8 = 0x7d1;
  plVar10 = (longlong *)0x0;
  do {
    FUN_1412f7780();
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x835);
  plVar7 = (longlong *)(_DAT_142e98bc8 + 0x574290);
  if (plVar7 != (longlong *)(_DAT_142e98bc8 + 0x574f18)) {
    do {
      plStackX_8 = (longlong *)*plVar7;
      if (((plStackX_8 != (longlong *)0x0) &&
          (cVar2 = (**(code **)(*plStackX_8 + 0x48))(), cVar2 != '\0')) &&
         (lVar6 = plStackX_8[6], lVar6 != 0)) {
        puVar1 = *(undefined8 **)(param_1 + 0x488);
        puVar3 = (undefined8 *)puVar1[1];
        puVar9 = puVar1;
        if (*(char *)((longlong)puVar3 + 0x19) == '\0') {
          do {
            if ((longlong *)puVar3[4] < plStackX_8) {
              puVar4 = (undefined8 *)puVar3[2];
            }
            else {
              puVar4 = (undefined8 *)*puVar3;
              puVar9 = puVar3;
            }
            puVar3 = puVar4;
          } while (*(char *)((longlong)puVar4 + 0x19) == '\0');
          if ((puVar9 == puVar1) || (plStackX_8 < (longlong *)puVar9[4])) goto LAB_1412f7343;
        }
        else {
LAB_1412f7343:
          pplStackX_20 = &plStackX_8;
          lVar5 = FUN_1400ae540(param_1 + 0x488,puVar1,&pplStackX_20);
          FUN_1400ae580(param_1 + 0x488,&uStack_58,puVar9,lVar5 + 0x20,lVar5);
          puVar9 = (undefined8 *)CONCAT44(uStack_54,uStack_58);
        }
        puVar9[5] = lVar6;
        FUN_1417114e0(plStackX_8,0);
      }
      plVar7 = plVar7 + 1;
    } while (plVar7 != (longlong *)(_DAT_142e98bc8 + 0x574f18));
  }
  lVar6 = FUN_140014ed0();
  uStack_58 = 0x35;
  uStack_50 = 0;
  plVar7 = (longlong *)
           (**(code **)(**(longlong **)(lVar6 + 0x118) + 0x28))
                     (*(longlong **)(lVar6 + 0x118),0x1c0,&uStack_58);
  plStackX_8 = plVar7;
  if (plVar7 != (longlong *)0x0) {
    FUN_141ede250(plVar7);
    *plVar7 = (longlong)&UNK_142595098;
    *(undefined1 *)((longlong)plVar7 + 0x1a1) = 0;
    plVar7[0x35] = 0;
    plVar7[0x36] = 0;
    plVar7[0x37] = 0;
    plVar10 = plVar7;
  }
  *(longlong **)(param_1 + 0x480) = plVar10;
  FUN_1412f82f0(plVar10);
  (**(code **)(**(longlong **)(param_1 + 0x480) + 0x48))();
  lVar6 = *(longlong *)(param_1 + 0x480);
  lVar5 = *(longlong *)(lVar6 + 0x1b0);
  if ((lVar5 != 0) && (*(int *)(lVar5 + 0x1c8) != 1)) {
    FUN_141697f90(lVar5,0x597,0);
    lVar6 = *(longlong *)(param_1 + 0x480);
  }
  *(undefined4 *)(param_1 + 0x478) = 0;
  plVar10 = *(longlong **)(lVar6 + 0x1b8);
  if (plVar10 != (longlong *)0x0) {
    (**(code **)(*plVar10 + 0x238))(plVar10,0);
  }
  do {
    FUN_1412f7780();
    iVar11 = iVar11 + 1;
  } while (iVar11 < 0x835);
  return 1;
}

