
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141828530(longlong param_1)

{
  undefined8 uVar1;
  longlong *plVar2;
  longlong lVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  undefined4 *puVar7;
  longlong lVar8;
  longlong *plVar9;
  undefined4 auStack_70 [2];
  undefined8 uStack_68;
  undefined *puStack_60;
  longlong lStack_58;
  undefined **ppuStack_28;
  
  *(undefined1 *)(param_1 + 0x2c) = 0;
  puVar7 = *(undefined4 **)(param_1 + 0x18);
  lVar8 = *(longlong *)(*(longlong *)(*(longlong *)(puVar7 + 0x4c) + 0x60) + 0x10);
  if (*(longlong *)(lVar8 + 0x1e8) == 0) {
    lVar4 = FUN_140014ed0();
    auStack_70[0] = 0x35;
    uStack_68 = 0;
    puVar5 = (undefined8 *)
             (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                       (*(longlong **)(lVar4 + 0x118),0x290,auStack_70);
    puVar6 = (undefined8 *)0x0;
    if (puVar5 != (undefined8 *)0x0) {
      uVar1 = *(undefined8 *)(lVar8 + 0x1d8);
      FUN_141ede250(puVar5);
      *(undefined1 *)(puVar5 + 0x34) = 0;
      puVar5[0x35] = 0;
      puVar5[0x36] = 0;
      puVar5[0x37] = 0;
      puVar5[0x38] = 0;
      *(undefined2 *)(puVar5 + 0x39) = 0;
      *puVar5 = &UNK_1425dd7d0;
      puVar5[0x3a] = uVar1;
      puVar5[0x3b] = 0;
      puVar5[0x3c] = 0;
      puVar5[0x3d] = 0;
      puVar5[0x44] = 0;
      puVar5[0x4c] = 0;
      puVar5[0x4d] = 0;
      *(undefined1 *)(puVar5 + 0x4e) = 0;
      *(undefined4 *)((longlong)puVar5 + 0x274) = 0;
      *(undefined2 *)(puVar5 + 0x4f) = 0;
      puVar5[0x50] = 0;
      puVar5[0x51] = 0;
      puVar6 = puVar5;
    }
    *(undefined8 **)(lVar8 + 0x1e8) = puVar6;
    FUN_14156ab40(puVar6);
    puVar7 = *(undefined4 **)(param_1 + 0x18);
  }
  puVar6 = *(undefined8 **)(*(longlong *)(*(longlong *)(puVar7 + 0x4c) + 0x60) + 0x10);
  if (puVar6 == (undefined8 *)0x0) {
    puVar6 = (undefined8 *)0x0;
  }
  lVar8 = puVar6[0x3d];
  *(longlong *)(param_1 + 0x20) = lVar8;
  if (lVar8 == 0) {
    *(undefined4 *)(param_1 + 0x28) = 0xb;
  }
  else {
    *(undefined4 *)(lVar8 + 0x274) = *puVar7;
    (**(code **)(**(longlong **)(param_1 + 0x20) + 0x48))();
    (**(code **)(**(longlong **)(param_1 + 0x20) + 0x108))(*(longlong **)(param_1 + 0x20),0);
    puStack_60 = &UNK_1426967c8;
    ppuStack_28 = &puStack_60;
    lStack_58 = param_1;
    FUN_140010830(*(longlong *)(param_1 + 0x20) + 0x228,&puStack_60);
    if (ppuStack_28 != (undefined **)0x0) {
      (**(code **)(*ppuStack_28 + 0x20))
                (ppuStack_28,
                 CONCAT71((int7)((ulonglong)&puStack_60 >> 8),ppuStack_28 != &puStack_60));
      ppuStack_28 = (undefined **)0x0;
    }
    if (*(longlong *)(_DAT_142e99460 + 0x10) != 0) {
      plVar9 = (longlong *)(*(longlong *)(_DAT_142e99460 + 0x10) + 0x1a0);
      lVar8 = 2;
      do {
        lVar4 = *plVar9;
        plVar2 = *(longlong **)(lVar4 + 0x248);
        if (plVar2 != (longlong *)0x0) {
          (**(code **)(*plVar2 + 0x240))(plVar2,_DAT_142c0a268);
          (**(code **)(**(longlong **)(lVar4 + 0x248) + 0x108))(*(longlong **)(lVar4 + 0x248),0);
          lVar3 = *(longlong *)(lVar4 + 0x250);
          plVar2 = *(longlong **)(lVar3 + 0x10);
          if (plVar2 != (longlong *)0x0) {
            (**(code **)(*plVar2 + 0x108))(plVar2,0);
          }
          *(undefined8 *)(lVar3 + 8) = 0;
        }
        plVar2 = *(longlong **)(lVar4 + 600);
        if (plVar2 != (longlong *)0x0) {
          (**(code **)(*plVar2 + 0x240))(plVar2,_DAT_142c0a268);
          (**(code **)(**(longlong **)(lVar4 + 600) + 0x108))(*(longlong **)(lVar4 + 600),0);
          lVar4 = *(longlong *)(lVar4 + 0x260);
          plVar2 = *(longlong **)(lVar4 + 0x10);
          if (plVar2 != (longlong *)0x0) {
            (**(code **)(*plVar2 + 0x108))(plVar2,0);
          }
          *(undefined8 *)(lVar4 + 8) = 0;
        }
        plVar9 = plVar9 + 1;
        lVar8 = lVar8 + -1;
      } while (lVar8 != 0);
    }
    lVar8 = *(longlong *)
             (*(longlong *)(*(longlong *)(*(longlong *)(param_1 + 0x18) + 0x130) + 0x60) + 0x10);
    if ((lVar8 != 0) && (*(int *)(lVar8 + 0x248) == 0)) {
      FUN_141575310();
    }
    *(undefined4 *)(param_1 + 0x28) = 1;
  }
  return;
}

