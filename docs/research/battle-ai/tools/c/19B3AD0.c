
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419b3ad0(longlong param_1)

{
  uint uVar1;
  undefined4 uVar2;
  longlong lVar3;
  undefined8 *puVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined4 *puVar7;
  longlong *plVar8;
  undefined8 *puVar9;
  undefined8 uVar10;
  longlong *plVar11;
  undefined8 *puStackX_8;
  undefined4 auStack_40 [2];
  undefined8 uStack_38;
  
  puVar9 = (undefined8 *)0x0;
  *(undefined4 *)(param_1 + 0x98) = 0;
  uVar10 = *(undefined8 *)(_DAT_142e98bc8 + 0xe0);
  *(undefined8 *)(param_1 + 0x58) = uVar10;
  FUN_1417aab20(uVar10,param_1 + 0x68,0);
  if (*(uint **)(param_1 + 0x70) == (uint *)0x0) {
    uVar1 = 0x14000;
  }
  else {
    uVar1 = **(uint **)(param_1 + 0x70);
  }
  if (*(longlong *)(_DAT_1434c8630 + (ulonglong)uVar1 * 8) != 0) {
    FUN_14168ca70(_DAT_14350a4b8,0,1,0,1);
    if (*(longlong *)(_DAT_142e99460 + 0x28) != 0) {
      FUN_14163a170(*(longlong *)(_DAT_142e99460 + 0x28));
    }
    plVar11 = *(longlong **)(_DAT_142e99460 + 0x20);
    if (plVar11 != (longlong *)0x0) {
      (**(code **)(*plVar11 + 0x108))(plVar11,0);
    }
    lVar5 = *(longlong *)(*(longlong *)(**(longlong **)(param_1 + 0x18) + 0x60) + 0x10);
    *(undefined8 *)(param_1 + 0x28) = 0;
    if (lVar5 != 0) {
      lVar3 = *(longlong *)(lVar5 + 0x218);
      if (lVar3 == 0) {
        lVar3 = FUN_140014ed0();
        auStack_40[0] = 0x35;
        uStack_38 = 0;
        puVar4 = (undefined8 *)
                 (**(code **)(**(longlong **)(lVar3 + 0x118) + 0x28))
                           (*(longlong **)(lVar3 + 0x118),0x1c0,auStack_40);
        puVar6 = puVar9;
        puStackX_8 = puVar4;
        if (puVar4 != (undefined8 *)0x0) {
          uVar10 = *(undefined8 *)(lVar5 + 0x1a8);
          FUN_141ede250(puVar4);
          *puVar4 = &UNK_1426b0338;
          puVar4[0x35] = uVar10;
          puVar4[0x36] = 0;
          puVar4[0x37] = 0;
          puVar6 = puVar4;
        }
        *(undefined8 **)(lVar5 + 0x218) = puVar6;
        FUN_1419e04e0(puVar6);
        (**(code **)(**(longlong **)(lVar5 + 0x218) + 0x108))(*(longlong **)(lVar5 + 0x218),0);
        (**(code **)(**(longlong **)(lVar5 + 0x218) + 0x48))();
        lVar3 = *(longlong *)(lVar5 + 0x218);
      }
      *(longlong *)(param_1 + 0x28) = lVar3;
    }
    lVar5 = FUN_140014ed0();
    auStack_40[0] = 0x35;
    uStack_38 = 0;
    puVar4 = (undefined8 *)
             (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                       (*(longlong **)(lVar5 + 0x118),0x1f8,auStack_40);
    puVar6 = puVar9;
    puStackX_8 = puVar4;
    if (puVar4 != (undefined8 *)0x0) {
      FUN_141ede250(puVar4);
      *puVar4 = &UNK_1425b0a88;
      puVar4[0x3b] = 0;
      puVar4[0x3c] = 0;
      puVar4[0x3d] = 0;
      puVar4[0x3e] = 0;
      puVar6 = puVar4;
    }
    *(undefined8 **)(param_1 + 0x38) = puVar6;
    if (puVar6 != (undefined8 *)0x0) {
      lVar5 = FUN_140014ed0();
      auStack_40[0] = 0x35;
      uStack_38 = 0;
      puStackX_8 = (undefined8 *)
                   (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                             (*(longlong **)(lVar5 + 0x118),0x1f8,auStack_40);
      puVar6 = puVar9;
      if (puStackX_8 != (undefined8 *)0x0) {
        puVar6 = (undefined8 *)FUN_1413f7130(puStackX_8);
      }
      *(undefined8 **)(param_1 + 0x40) = puVar6;
      if (puVar6 == (undefined8 *)0x0) {
        FUN_1400eca90(**(longlong **)(param_1 + 0x18) + 0x10,3);
        puVar9 = *(undefined8 **)(param_1 + 0x38);
        if (puVar9 != (undefined8 *)0x0) {
          (**(code **)*puVar9)(puVar9,1);
          *(undefined8 *)(param_1 + 0x38) = 0;
        }
        *(undefined4 *)(param_1 + 0x20) = 0;
        return;
      }
      lVar5 = FUN_140014ed0();
      auStack_40[0] = 0x35;
      uStack_38 = 0;
      puStackX_8 = (undefined8 *)
                   (**(code **)(**(longlong **)(lVar5 + 0x118) + 0x28))
                             (*(longlong **)(lVar5 + 0x118),0x1f8,auStack_40);
      puVar6 = puVar9;
      if (puStackX_8 != (undefined8 *)0x0) {
        puVar6 = (undefined8 *)FUN_1413ee980(puStackX_8);
      }
      *(undefined8 **)(param_1 + 0x48) = puVar6;
      if (puVar6 == (undefined8 *)0x0) {
        FUN_1400eca90(**(longlong **)(param_1 + 0x18) + 0x10,3);
        puVar9 = *(undefined8 **)(param_1 + 0x38);
        if (puVar9 != (undefined8 *)0x0) {
          (**(code **)*puVar9)(puVar9,1);
          *(undefined8 *)(param_1 + 0x38) = 0;
        }
        puVar9 = *(undefined8 **)(param_1 + 0x40);
        if (puVar9 != (undefined8 *)0x0) {
          (**(code **)*puVar9)(puVar9,1);
          *(undefined8 *)(param_1 + 0x40) = 0;
        }
        *(undefined4 *)(param_1 + 0x20) = 0;
        return;
      }
      puVar7 = (undefined4 *)FUN_14134e3b0();
      (**(code **)(**(longlong **)(param_1 + 0x38) + 0x238))
                (*(longlong **)(param_1 + 0x38),*puVar7,puVar7[1],0);
      (**(code **)(**(longlong **)(param_1 + 0x38) + 0x108))(*(longlong **)(param_1 + 0x38),0);
      (**(code **)(**(longlong **)(param_1 + 0x38) + 0x80))(*(longlong **)(param_1 + 0x38),3);
      (**(code **)(**(longlong **)(param_1 + 0x38) + 0x48))();
      (**(code **)(**(longlong **)(param_1 + 0x40) + 0x238))
                (*(longlong **)(param_1 + 0x40),*puVar7,puVar7[1],0);
      (**(code **)(**(longlong **)(param_1 + 0x40) + 0x108))(*(longlong **)(param_1 + 0x40),0);
      (**(code **)(**(longlong **)(param_1 + 0x40) + 0x80))(*(longlong **)(param_1 + 0x40),3);
      (**(code **)(**(longlong **)(param_1 + 0x40) + 0x48))();
      (**(code **)(**(longlong **)(param_1 + 0x48) + 0x238))
                (*(longlong **)(param_1 + 0x48),*puVar7,puVar7[1],0);
      (**(code **)(**(longlong **)(param_1 + 0x48) + 0x108))(*(longlong **)(param_1 + 0x48),0);
      (**(code **)(**(longlong **)(param_1 + 0x48) + 0x80))(*(longlong **)(param_1 + 0x48),3);
      (**(code **)(**(longlong **)(param_1 + 0x48) + 0x48))();
      uVar2 = 0xd;
      if (*(longlong *)(param_1 + 0x28) != 0) {
        uVar2 = 1;
      }
      *(undefined4 *)(param_1 + 0x20) = uVar2;
      plVar8 = (longlong *)func_0x000140010ab0(param_1 + 0x68,&puStackX_8);
      plVar11 = (longlong *)*plVar8;
      if (plVar11 != (longlong *)0x0) {
        do {
          if (*plVar11 == *(longlong *)(param_1 + 0x58)) break;
          plVar11 = (longlong *)plVar11[1];
        } while (plVar11 != (longlong *)0x0);
      }
      *plVar8 = (longlong)plVar11;
      if (plVar11 == (longlong *)0x0) {
        if ((*(uint **)(param_1 + 0x70) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar1 = **(uint **)(param_1 + 0x70);
          if ((_DAT_1434c8630 != 0) && (uVar1 < _DAT_1434c8660)) {
            puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar1 * 8);
          }
        }
        *(undefined8 *)(param_1 + 0x60) = *puVar9;
        uVar10 = *(undefined8 *)(param_1 + 0x58);
      }
      else {
        uVar10 = *(undefined8 *)(param_1 + 0x58);
        *(undefined8 *)(param_1 + 0x60) = uVar10;
      }
      FUN_1418e6900(uVar10,param_1 + 0x78);
      plVar11 = *(longlong **)(param_1 + 0x28);
      if (plVar11 != (longlong *)0x0) {
        lVar5 = plVar11[0x37];
        if (lVar5 != 0) {
          *(undefined8 *)(lVar5 + 0x308) = 0;
          *(undefined8 *)(lVar5 + 0x310) = 0;
          *(undefined8 *)(lVar5 + 0x318) = 0;
          if (*(longlong *)(lVar5 + 0x238) != 0) {
            FUN_141a93270(*(longlong *)(lVar5 + 0x238),0);
          }
        }
        (**(code **)(*plVar11 + 0x108))(plVar11,0);
      }
      FUN_1419b3450(param_1,0);
      FUN_141897b30();
      uVar10 = FUN_14000f740();
      FUN_141d14e50(uVar10);
      return;
    }
  }
  FUN_1400eca90(**(longlong **)(param_1 + 0x18) + 0x10,3);
  *(undefined4 *)(param_1 + 0x20) = 0;
  return;
}

