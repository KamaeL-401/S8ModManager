
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1416e0ca0(longlong param_1,undefined4 param_2)

{
  longlong *plVar1;
  longlong *plVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  undefined8 uVar7;
  longlong lVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  uint uVar11;
  longlong *plVar13;
  ulonglong uVar14;
  longlong *plVar15;
  ulonglong uVar16;
  bool bVar17;
  undefined1 auStack_d8 [48];
  longlong *plStack_a8;
  longlong *plStack_a0;
  undefined8 uStack_98;
  longlong lStack_90;
  undefined8 uStack_88;
  undefined *puStack_80;
  longlong lStack_78;
  int iStack_70;
  undefined1 uStack_68;
  undefined7 uStack_67;
  undefined8 uStack_58;
  ulonglong uStack_50;
  ulonglong uStack_48;
  undefined1 *puVar12;
  
  uStack_88 = 0xfffffffffffffffe;
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_d8;
  puStack_80 = &UNK_142693888;
  uStack_58 = _DAT_1427b1d80;
  uStack_50 = _UNK_1427b1d88;
  uStack_68 = 0;
  lStack_78 = -1;
  puVar12 = (undefined1 *)0x0;
  iStack_70 = 0;
  uVar7 = FUN_1417f4470();
  uVar7 = FUN_140014490(uVar7);
  FUN_14012e560(uVar7,&UNK_142080050,param_2);
  iVar5 = FUN_1417f3920(&puStack_80,uVar7,1);
  if (iVar5 == 0) {
    *(undefined4 *)(param_1 + 8) = 1;
  }
  else {
    uVar6 = (**(code **)(puStack_80 + 0x38))(&puStack_80,0,1);
    (**(code **)(puStack_80 + 0x38))(&puStack_80,0,2);
    (**(code **)(puStack_80 + 0x38))(&puStack_80,uVar6,0);
    lVar8 = FUN_140014ed0();
    plStack_a0 = (longlong *)CONCAT44(plStack_a0._4_4_,0x37);
    uStack_98 = 0;
    puVar9 = (undefined1 *)
             (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x28))
                       (*(longlong **)(lVar8 + 0x28),0x90,&plStack_a0);
    puVar10 = puVar12;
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
    cVar3 = FUN_1417f3d30(puVar10,&puStack_80,1,1);
    if (cVar3 != '\0') {
      lVar8 = 0x546808;
      do {
        cVar3 = FUN_1416ba710(*(undefined8 *)(lVar8 + _DAT_142e98bc8),
                              *(undefined8 *)(param_1 + 0x10));
        if (cVar3 == '\0') {
          *(undefined4 *)(param_1 + 8) = 4;
          break;
        }
        uVar11 = (int)puVar12 + 1;
        puVar12 = (undefined1 *)(ulonglong)uVar11;
        lVar8 = lVar8 + 8;
      } while (uVar11 < 0x34);
    }
    lVar8 = *(longlong *)(param_1 + 0x10);
    if (lVar8 != 0) {
      FUN_1417f3c50(lVar8);
      func_0x000141228704(lVar8,0x90);
      *(undefined8 *)(param_1 + 0x10) = 0;
    }
  }
  lStack_90 = _DAT_142e98bc8;
  if (_DAT_142e98bc8 != 0) {
    plVar13 = (longlong *)(_DAT_142e98bc8 + 0x546808);
    bVar17 = _DAT_142e98bc8 == _DAT_142e98bc8 + 0x1a0;
    lVar8 = _DAT_142e98bc8;
    while (uVar14 = 0, plStack_a8 = plVar13, !bVar17) {
      plVar1 = (longlong *)*plVar13;
      plStack_a0 = plVar13;
      if ((plVar1 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
        plVar15 = plVar1 + 4;
        uVar16 = uVar14;
        do {
          plVar13 = (longlong *)*plVar15;
          if ((plVar13 != (longlong *)0x0) &&
             (cVar3 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar3 != '\0')) {
            cVar3 = *(char *)(uVar16 + 0x50 + (longlong)plVar1);
            uVar11 = 0;
            plVar13 = plVar13 + 4;
            while ((((5 < uVar11 || (plVar2 = (longlong *)*plVar13, plVar2 == (longlong *)0x0)) ||
                    (cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar4 == '\0')) ||
                   ((char)plVar2[1] != (char)plVar1[1]))) {
              uVar11 = uVar11 + 1;
              plVar13 = plVar13 + 1;
              if (5 < uVar11) goto LAB_1416e0f70;
            }
            if (*(char *)(uVar16 + 0x50 + (longlong)plVar2) != cVar3) goto LAB_1416e0f70;
          }
          uVar11 = (int)uVar14 + 1;
          uVar14 = (ulonglong)uVar11;
          uVar16 = uVar16 + 1;
          plVar15 = plVar15 + 1;
          plVar13 = plStack_a8;
          lVar8 = lStack_90;
        } while (uVar11 < 6);
      }
      plVar13 = plVar13 + 1;
      bVar17 = plStack_a0 == (longlong *)(lVar8 + 0x5469a0);
    }
  }
LAB_1416e0f70:
  puStack_80 = &UNK_142693888;
  if ((lStack_78 != -1) && (iStack_70 != 0)) {
    FUN_1417f3f60(&puStack_80);
  }
  if (0xf < uStack_50) {
    uVar7 = CONCAT71(uStack_67,uStack_68);
    lVar8 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x58))(*(longlong **)(lVar8 + 0x28),uVar7);
  }
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_d8);
  return;
}

