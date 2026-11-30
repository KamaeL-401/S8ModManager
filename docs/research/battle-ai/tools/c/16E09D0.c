
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416e09d0(longlong param_1,undefined4 param_2)

{
  longlong lVar1;
  longlong *plVar2;
  char cVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined8 uVar7;
  longlong lVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  uint uVar11;
  ulonglong uVar12;
  undefined1 *puVar13;
  undefined1 auStack_d8 [48];
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined8 uStack_a0;
  undefined *puStack_98;
  longlong lStack_90;
  int iStack_88;
  undefined1 uStack_80;
  undefined7 uStack_7f;
  undefined8 uStack_70;
  ulonglong uStack_68;
  undefined1 auStack_60 [5];
  undefined2 uStack_5b;
  undefined8 uStack_58;
  ulonglong uStack_40;
  
  uStack_a0 = 0xfffffffffffffffe;
  uStack_40 = _DAT_142c03448 ^ (ulonglong)auStack_d8;
  puStack_98 = &UNK_142693888;
  uStack_70 = _DAT_1427b1d80;
  uStack_68 = _UNK_1427b1d88;
  uStack_80 = 0;
  lStack_90 = -1;
  puVar13 = (undefined1 *)0x0;
  iStack_88 = 0;
  uVar7 = FUN_1417f4470();
  uVar7 = FUN_140014490(uVar7);
  FUN_14012e560(uVar7,&UNK_1420800c0,param_2);
  iVar4 = FUN_1417f3920(&puStack_98,uVar7,1);
  if (iVar4 == 0) {
    *(undefined4 *)(param_1 + 8) = 1;
  }
  else {
    uVar5 = (**(code **)(puStack_98 + 0x38))(&puStack_98,0,1);
    (**(code **)(puStack_98 + 0x38))(&puStack_98,0,2);
    (**(code **)(puStack_98 + 0x38))(&puStack_98,uVar5,0);
    lVar8 = FUN_140014ed0();
    auStack_60._0_4_ = 0x37;
    uStack_58 = 0;
    puVar9 = (undefined1 *)
             (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x28))
                       (*(longlong **)(lVar8 + 0x28),0x90,auStack_60);
    puVar10 = puVar13;
    if (puVar9 != (undefined1 *)0x0) {
      *(undefined8 *)(puVar9 + 0x10) = 0;
      *(undefined8 *)(puVar9 + 0x18) = 0xf;
      *puVar9 = 0;
      *(undefined8 *)(puVar9 + 0x20) = 0;
      *(undefined4 *)(puVar9 + 0x28) = 0;
      *(undefined8 *)(puVar9 + 0x30) = 0;
      *(undefined8 *)(puVar9 + 0x38) = 0;
      *(undefined8 *)(puVar9 + 0x40) = 0;
      *(undefined8 *)(puVar9 + 0x48) = 0;
      *(undefined4 *)(puVar9 + 0x50) = 0;
      *(undefined8 *)(puVar9 + 0x58) = 0;
      *(undefined8 *)(puVar9 + 0x60) = 0;
      *(undefined8 *)(puVar9 + 0x68) = 0;
      *(undefined8 *)(puVar9 + 0x70) = 0;
      *(undefined8 *)(puVar9 + 0x78) = 0;
      *(undefined8 *)(puVar9 + 0x80) = 0;
      *(undefined8 *)(puVar9 + 0x88) = 0;
      puVar10 = puVar9;
    }
    *(undefined1 **)(param_1 + 0x10) = puVar10;
    cVar3 = FUN_1417f3d30(puVar10,&puStack_98,1,1);
    if (cVar3 != '\0') {
      lVar8 = 0x5469a8;
      do {
        lVar1 = *(longlong *)(param_1 + 0x10);
        plVar2 = *(longlong **)(lVar8 + _DAT_142e98bc8);
        if (*(int *)(lVar1 + 0x88) < 0) {
LAB_1416e0bf8:
          *(undefined4 *)(param_1 + 8) = 4;
          break;
        }
        (**(code **)(*plVar2 + 0x50))(plVar2);
        cVar3 = FUN_140015510(lVar1,auStack_60,0x1f);
        if (cVar3 == '\0') goto LAB_1416e0bf8;
        *(undefined1 *)(plVar2 + 1) = auStack_60[0];
        uStack_a8 = 1;
        uStack_a4 = 4;
        uVar6 = 1;
        do {
          uVar11 = (uVar6 & 0xff) - 1;
          uVar12 = (ulonglong)uVar11;
          *(undefined2 *)((longlong)plVar2 + uVar12 * 2 + 10) =
               *(undefined2 *)(auStack_60 + (ulonglong)uVar11 * 8 + 1);
          *(undefined2 *)((longlong)plVar2 + uVar12 * 2 + 0x10) =
               *(undefined2 *)(auStack_60 + uVar12 * 8 + 3);
          *(undefined2 *)((longlong)plVar2 + uVar12 * 2 + 0x1c) = (&uStack_5b)[uVar12 * 4];
          *(undefined2 *)((longlong)plVar2 + uVar12 * 2 + 0x16) =
               *(undefined2 *)(&stack0xffffffffffffffa7 + uVar12 * 8);
          uVar6 = uVar6 + 1;
        } while (uVar6 != 4);
        uVar6 = (int)puVar13 + 1;
        puVar13 = (undefined1 *)(ulonglong)uVar6;
        lVar8 = lVar8 + 8;
      } while (uVar6 < 7);
    }
    lVar8 = *(longlong *)(param_1 + 0x10);
    if (lVar8 != 0) {
      FUN_1417f3c50(lVar8);
      func_0x000141228704(lVar8,0x90);
      *(undefined8 *)(param_1 + 0x10) = 0;
    }
  }
  puStack_98 = &UNK_142693888;
  if ((lStack_90 != -1) && (iStack_88 != 0)) {
    FUN_1417f3f60(&puStack_98);
  }
  if (0xf < uStack_68) {
    uVar7 = CONCAT71(uStack_7f,uStack_80);
    lVar8 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),uVar7);
  }
  FUN_1412286e0(uStack_40 ^ (ulonglong)auStack_d8);
  return;
}

