
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141894520(longlong *param_1)

{
  uint *puVar1;
  uint uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  longlong lVar6;
  longlong *plVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  undefined4 auStack_40 [2];
  undefined8 uStack_38;
  
  uVar9 = 0xfffffffffffffffe;
  plVar7 = param_1 + 0x34;
  lVar6 = 2;
  puVar5 = (undefined8 *)0x0;
  do {
    lVar3 = FUN_140014ed0();
    auStack_40[0] = 0x35;
    uStack_38 = 0;
    puVar4 = (undefined8 *)
             (**(code **)(**(longlong **)(lVar3 + 0x118) + 0x28))
                       (*(longlong **)(lVar3 + 0x118),0x1a0,auStack_40);
    puVar8 = puVar5;
    if (puVar4 != (undefined8 *)0x0) {
      FUN_141ede250(puVar4);
      *puVar4 = &UNK_1425b3528;
      puVar8 = puVar4;
    }
    *plVar7 = (longlong)puVar8;
    FUN_141ee0de0(puVar8,0,0,0,&UNK_141ff5b70,0,0,0,uVar9);
    FUN_141d17320(puVar8,_DAT_142169de0,0xb9b);
    (**(code **)(*(longlong *)*plVar7 + 0x108))((longlong *)*plVar7,0);
    lVar3 = *plVar7;
    puVar1 = (uint *)(lVar3 + 0x40);
    *puVar1 = *puVar1 | 0x8000;
    puVar1 = *(uint **)(lVar3 + 0x68);
    puVar8 = puVar5;
    if ((puVar1 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar2 = *puVar1;
      if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
        puVar8 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      }
    }
    for (; puVar8 != (undefined8 *)0x0; puVar8 = (undefined8 *)puVar8[1]) {
      FUN_141ed8dc0(*puVar8,1);
    }
    (**(code **)(*(longlong *)*plVar7 + 0x80))((longlong *)*plVar7,1);
    plVar7 = plVar7 + 1;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  *(undefined2 *)(param_1 + 0x38) = 0;
  (**(code **)(*param_1 + 0x80))(param_1,1);
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 0x8000;
  if (((uint *)param_1[0xd] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar2 = *(uint *)param_1[0xd];
    if ((_DAT_1434c8630 != 0) && (puVar5 = (undefined8 *)0x0, uVar2 < _DAT_1434c8660)) {
      puVar5 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
    }
  }
  for (; puVar5 != (undefined8 *)0x0; puVar5 = (undefined8 *)puVar5[1]) {
    FUN_141ed8dc0(*puVar5,1);
  }
  return 1;
}

