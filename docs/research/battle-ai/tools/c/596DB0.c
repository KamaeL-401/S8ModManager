
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_140596db0(longlong param_1,undefined8 *param_2)

{
  undefined1 auVar1 [16];
  int iVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined4 *puVar7;
  undefined8 *puVar8;
  uint uVar9;
  undefined8 *puVar10;
  undefined4 auStackX_10 [6];
  undefined4 auStack_80 [2];
  undefined8 uStack_78;
  undefined *puStack_70;
  longlong lStack_68;
  undefined **ppuStack_38;
  
  lVar3 = FUN_14000f0b0();
  lVar3 = *(longlong *)(lVar3 + 0x48);
  auStackX_10[0] = 0xffffffff;
  puVar7 = auStackX_10;
  param_2[2] = puVar7;
  if (lVar3 != 0) {
    puVar10 = (undefined8 *)0x0;
    puVar6 = puVar10;
    if (param_1 != 0) {
      auVar1._8_8_ = 0;
      auVar1._0_8_ = (longlong)*(int *)(param_2 + 1);
      uVar4 = SUB168(ZEXT816(8) * auVar1,0);
      if (SUB168(ZEXT816(8) * auVar1,8) != 0) {
        uVar4 = 0xffffffffffffffff;
      }
      lVar5 = FUN_140014ed0();
      auStack_80[0] = 0x37;
      uStack_78 = 0;
      puVar6 = (undefined8 *)
               (**(code **)(**(longlong **)(lVar5 + 0x28) + 0x28))
                         (*(longlong **)(lVar5 + 0x28),uVar4,auStack_80);
      if (0 < *(int *)(param_2 + 1)) {
        puVar8 = puVar6;
        do {
          *puVar8 = *(undefined8 *)((param_1 - (longlong)puVar6) + (longlong)puVar8);
          uVar9 = (int)puVar10 + 1;
          puVar10 = (undefined8 *)(ulonglong)uVar9;
          puVar8 = puVar8 + 1;
        } while ((int)uVar9 < *(int *)(param_2 + 1));
      }
      *param_2 = puVar6;
    }
    FUN_1417d9bf0();
    puStack_70 = &UNK_142689fe0;
    ppuStack_38 = &puStack_70;
    lStack_68 = lVar3;
    uVar4 = FUN_14000f0b0();
    FUN_14059e2d0(uVar4);
    iVar2 = FUN_141568a40(_DAT_142e99738 + 0x140);
    if (iVar2 == 0) {
      FUN_141565f40(_DAT_142e99738 + 0x140,0xf6,0,0,1);
    }
    lVar3 = *(longlong *)(lVar3 + 0x50);
    if (lVar3 != 0) {
      LOCK();
      *(undefined4 *)(lVar3 + 0x70) = 1;
      UNLOCK();
      SetEvent(*(undefined8 *)(lVar3 + 0x60));
      WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar3 + 8) + 0x20),0xffffffff);
    }
    if ((param_1 != 0) && (puVar6 != (undefined8 *)0x0)) {
      lVar3 = FUN_140014ed0();
      (**(code **)(**(longlong **)(lVar3 + 0x28) + 0x58))(*(longlong **)(lVar3 + 0x28),puVar6);
    }
    puVar7 = (undefined4 *)param_2[2];
  }
  return *puVar7;
}

