
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ca1990(longlong *param_1,undefined8 param_2)

{
  uint *puVar1;
  char cVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  uint uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong *plVar11;
  longlong *plStackX_8;
  
  lVar5 = _DAT_142ea65b8;
  puVar8 = (undefined8 *)0x0;
  if (0 < _DAT_142ea6684) {
    _DAT_142ea6684 = _DAT_142ea6684 + -1;
    if (_DAT_142ea6684 < 0) {
      _DAT_142ea6684 = 0;
    }
    else if (0 < _DAT_142ea6684) goto LAB_141ca19f8;
  }
  if (_DAT_142ea65b8 != 0) {
    if ((_DAT_142ea65b8 != -0x110) && ((*(uint *)(_DAT_142ea65b8 + 300) & 8) == 0)) {
      *(uint *)(_DAT_142ea65b8 + 300) = *(uint *)(_DAT_142ea65b8 + 300) & 0xfffffffd;
    }
    if (lVar5 != -0x110) {
      puVar1 = (uint *)(lVar5 + 300);
      *puVar1 = *puVar1 & 0xfffffffb;
    }
  }
LAB_141ca19f8:
  plVar10 = (longlong *)param_1[0x90];
  if (plVar10 != (longlong *)0x0) {
    uVar4 = FUN_14000f410();
    iVar3 = FUN_141ec1f90(uVar4,plVar10);
    if (iVar3 != 0) {
      (**(code **)(*plVar10 + 0x50))(plVar10);
    }
    (**(code **)(*plVar10 + 0x38))(plVar10,param_2);
    puVar7 = (undefined8 *)param_1[0x90];
    if (puVar7 != (undefined8 *)0x0) {
      (**(code **)*puVar7)(puVar7,1);
      param_1[0x90] = 0;
    }
  }
  plVar10 = (longlong *)param_1[0x92];
  if (plVar10 != (longlong *)0x0) {
    lVar5 = FUN_14000f410();
    if (plVar10 != (longlong *)0x0) {
      plStackX_8 = plVar10;
      FUN_14001c5a0(lVar5 + 0x5b0,&plStackX_8);
    }
    plVar10 = (longlong *)param_1[0x92];
    uVar4 = FUN_14000f410();
    iVar3 = FUN_141ec1f90(uVar4,plVar10);
    if (iVar3 != 0) {
      (**(code **)(*plVar10 + 0x50))(plVar10);
    }
    (**(code **)(*plVar10 + 0x38))(plVar10,param_2);
    puVar7 = (undefined8 *)param_1[0x92];
    if (puVar7 != (undefined8 *)0x0) {
      (**(code **)*puVar7)(puVar7,1);
      param_1[0x92] = 0;
    }
  }
  plVar10 = (longlong *)param_1[0x8f];
  if (plVar10 != (longlong *)0x0) {
    uVar4 = FUN_14000f410();
    iVar3 = FUN_141ec1f90(uVar4,plVar10);
    if (iVar3 != 0) {
      (**(code **)(*plVar10 + 0x50))(plVar10);
    }
    (**(code **)(*plVar10 + 0x38))(plVar10,param_2);
    puVar7 = (undefined8 *)param_1[0x8f];
    if (puVar7 != (undefined8 *)0x0) {
      (**(code **)*puVar7)(puVar7,1);
      param_1[0x8f] = 0;
    }
  }
  cVar2 = (**(code **)(*param_1 + 0xa0))(param_1);
  if (cVar2 != '\0') {
    lVar5 = FUN_14000f410();
    *(undefined1 *)(lVar5 + 0x5fc) = 0;
    uVar4 = FUN_14000f410();
    FUN_141ed2d40(uVar4,1);
  }
  puVar7 = puVar8;
  plVar10 = _DAT_14350a4b8;
  plVar11 = _DAT_14350a4b8;
  if (_DAT_14350a4b8 != (longlong *)0x0) {
    do {
      lVar5 = *plVar11;
      if (lVar5 != 0) {
        *(uint *)(lVar5 + 0x40) = *(uint *)(lVar5 + 0x40) | 0x4000;
        puVar9 = puVar8;
        if ((*(uint **)(lVar5 + 0x68) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar6 = **(uint **)(lVar5 + 0x68);
          if ((_DAT_1434c8630 != 0) && (uVar6 < _DAT_1434c8660)) {
            puVar9 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar6 * 8);
          }
        }
        for (; puVar9 != (undefined8 *)0x0; puVar9 = (undefined8 *)puVar9[1]) {
          FUN_1416384a0(plVar10,*puVar9);
        }
      }
      uVar6 = (int)puVar7 + 1;
      puVar7 = (undefined8 *)(ulonglong)uVar6;
      plVar11 = plVar11 + 1;
    } while (uVar6 < 2);
  }
  plVar10 = (longlong *)param_1[9];
  if (plVar10 != (longlong *)0x0) {
    plStackX_8 = param_1;
    (**(code **)(*plVar10 + 0x10))(plVar10,&plStackX_8);
  }
  return;
}

