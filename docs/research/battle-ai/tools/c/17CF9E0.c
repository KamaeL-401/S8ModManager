
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417cf9e0(longlong *param_1)

{
  undefined4 uVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 in_stack_00000028;
  longlong in_stack_00000030;
  undefined1 auStack_88 [32];
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined4 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 *puStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined4 uStack_28;
  ulonglong uStack_20;
  
  uStack_48 = 0xfffffffffffffffe;
  uStack_20 = _DAT_142c03448 ^ (ulonglong)auStack_88;
  uStack_50 = 0;
  uStack_58 = 0;
  uStack_60 = 0;
  puStack_68 = &UNK_142084230;
  FUN_141ee0de0(param_1,0,0);
  lVar2 = FUN_140014ed0();
  uStack_38 = CONCAT44(uStack_38._4_4_,0x35);
  uStack_30 = 0;
  puVar3 = (undefined8 *)
           (**(code **)(**(longlong **)(lVar2 + 0x118) + 0x28))
                     (*(longlong **)(lVar2 + 0x118),0x1c0,&uStack_38);
  puVar4 = (undefined8 *)0x0;
  puStack_40 = puVar3;
  if (puVar3 != (undefined8 *)0x0) {
    FUN_141ede250(puVar3);
    *puVar3 = &UNK_142691bb8;
    puVar5 = puVar3 + 0x34;
    for (lVar2 = 0x20; puVar4 = puVar3, lVar2 != 0; lVar2 = lVar2 + -1) {
      *(undefined1 *)puVar5 = 0;
      puVar5 = (undefined8 *)((longlong)puVar5 + 1);
    }
  }
  param_1[0x34] = (longlong)puVar4;
  FUN_1417cf5f0(puVar4);
  FUN_1417cf3a0(param_1[0x34],in_stack_00000028,in_stack_00000030);
  (**(code **)(*param_1 + 0x1e0))(param_1,*(undefined4 *)(param_1[0x34] + 0x2c));
  if (in_stack_00000030 - 2U < 3) {
    uStack_38 = _DAT_1427b2c20;
    uStack_30 = _UNK_1427b2c28;
    uStack_28 = 4;
    uVar1 = *(undefined4 *)((longlong)&uStack_38 + in_stack_00000030 * 4);
    puStack_68 = (undefined *)CONCAT44(puStack_68._4_4_,1);
    FUN_141d16aa0(param_1 + 0x28,uVar1,param_1[0x34],0x14);
    lVar2 = FUN_141d15440(param_1 + 0x28,uVar1);
    if (lVar2 == 0) {
      lVar2 = func_0x000141d15980(param_1 + 0x28);
    }
    FUN_141ed4f50(param_1[0x2b],uVar1,lVar2);
  }
  FUN_1412286e0(uStack_20 ^ (ulonglong)auStack_88);
  return;
}

