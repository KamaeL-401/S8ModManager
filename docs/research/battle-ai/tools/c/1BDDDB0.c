
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bdddb0(longlong param_1,undefined8 param_2)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  undefined2 *puVar4;
  undefined8 *puVar5;
  code *pcVar6;
  int iVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  longlong *plVar11;
  uint uVar12;
  longlong lVar13;
  int *piVar14;
  undefined8 *puVar15;
  longlong lStackX_8;
  undefined *puStack_50;
  longlong *plStack_48;
  longlong lStack_40;
  char cStack_38;
  
  FUN_1416ad3d0(param_1 + 0xb10);
  FUN_1416b0170(param_1 + 0x9a0);
  (**(code **)(*(longlong *)(param_1 + 0x898) + 8))();
  (**(code **)(*(longlong *)(param_1 + 0x4b0) + 8))();
  plVar11 = _DAT_14350fe70;
  puVar15 = (undefined8 *)0x0;
  if (_DAT_14350fe70 != (longlong *)0x0) {
    lVar13 = *_DAT_14350fe70;
    if (lVar13 != 0) {
      uVar8 = FUN_14000f410();
      iVar7 = FUN_141ec1f90(uVar8,lVar13);
      if (iVar7 != 0) {
        (**(code **)(*(longlong *)*plVar11 + 0x50))();
      }
      (**(code **)(*(longlong *)*plVar11 + 0x38))
                ((longlong *)*plVar11,*(undefined8 *)(_DAT_142e99c98 + 400));
      puVar10 = (undefined8 *)*plVar11;
      if (puVar10 != (undefined8 *)0x0) {
        (**(code **)*puVar10)(puVar10,1);
        *plVar11 = 0;
      }
    }
    lVar13 = 2;
    do {
      plVar11 = plVar11 + 1;
      lVar1 = *plVar11;
      if (lVar1 != 0) {
        uVar8 = FUN_14000f410();
        iVar7 = FUN_141ec1f90(uVar8,lVar1);
        if (iVar7 != 0) {
          (**(code **)(*(longlong *)*plVar11 + 0x50))();
        }
        uVar8 = *(undefined8 *)(_DAT_142e99c98 + 400);
        plVar2 = (longlong *)*plVar11;
        uVar9 = FUN_14000f410();
        iVar7 = FUN_141ec1f90(uVar9,plVar2);
        if (iVar7 != 0) {
          (**(code **)(*plVar2 + 0x50))(plVar2);
        }
        (**(code **)(*plVar2 + 0x38))(plVar2,uVar8);
        puVar10 = (undefined8 *)*plVar11;
        if (puVar10 != (undefined8 *)0x0) {
          (**(code **)*puVar10)(puVar10,1);
          *plVar11 = 0;
        }
      }
      lVar13 = lVar13 + -1;
    } while (lVar13 != 0);
    if (_DAT_14350fe70 != (longlong *)0x0) {
      func_0x000141228704(_DAT_14350fe70,0x30);
      _DAT_14350fe70 = (longlong *)0x0;
    }
  }
  plVar11 = _DAT_143510118;
  if (_DAT_143510118 != (longlong *)0x0) {
    plVar2 = (longlong *)*_DAT_143510118;
    if (plVar2 != (longlong *)0x0) {
      uVar8 = *(undefined8 *)(_DAT_142e99c98 + 400);
      uVar9 = FUN_14000f410();
      iVar7 = FUN_141ec1f90(uVar9,plVar2);
      if (iVar7 != 0) {
        (**(code **)(*plVar2 + 0x50))(plVar2);
      }
      (**(code **)(*plVar2 + 0x38))(plVar2,uVar8);
      plVar3 = (longlong *)plVar2[0x3a];
      if (plVar3 != (longlong *)0x0) {
        uVar8 = *(undefined8 *)(_DAT_142e99c98 + 400);
        uVar9 = FUN_14000f410();
        iVar7 = FUN_141ec1f90(uVar9,plVar3);
        if (iVar7 != 0) {
          (**(code **)(*plVar3 + 0x50))(plVar3);
        }
        (**(code **)(*plVar3 + 0x38))(plVar3,uVar8);
        puVar10 = (undefined8 *)plVar2[0x3a];
        if (puVar10 != (undefined8 *)0x0) {
          (**(code **)*puVar10)(puVar10,1);
          plVar2[0x3a] = 0;
        }
      }
      puVar10 = (undefined8 *)*plVar11;
      if (puVar10 != (undefined8 *)0x0) {
        (**(code **)*puVar10)(puVar10,1);
        *plVar11 = 0;
      }
    }
    if (_DAT_143510118 != (longlong *)0x0) {
      func_0x000141228704(_DAT_143510118,0x20);
      _DAT_143510118 = (longlong *)0x0;
    }
  }
  puVar10 = (undefined8 *)FUN_1400b1bc0();
  puVar4 = (undefined2 *)*puVar10;
  if (puVar4 != (undefined2 *)0x0) {
    *puVar4 = 0;
    *(undefined4 *)(puVar4 + 1) = 0xffff0000;
    *(undefined8 *)(puVar4 + 4) = 0;
  }
  puVar10 = puVar15;
  plVar11 = _DAT_14350a4b8;
  if (_DAT_14350a4b8 != (longlong *)0x0) {
    do {
      plVar2 = (longlong *)*plVar11;
      if (plVar2 != (longlong *)0x0) {
        uVar8 = *(undefined8 *)(_DAT_142e99c98 + 400);
        uVar9 = FUN_14000f410();
        iVar7 = FUN_141ec1f90(uVar9,plVar2);
        if (iVar7 != 0) {
          (**(code **)(*plVar2 + 0x50))(plVar2);
        }
        (**(code **)(*plVar2 + 0x38))(plVar2,uVar8);
        puVar5 = (undefined8 *)*plVar11;
        if (puVar5 != (undefined8 *)0x0) {
          (**(code **)*puVar5)(puVar5,1);
          *plVar11 = 0;
        }
      }
      uVar12 = (int)puVar10 + 1;
      puVar10 = (undefined8 *)(ulonglong)uVar12;
      plVar11 = plVar11 + 1;
    } while (uVar12 < 2);
    if (_DAT_14350a4b8 != (longlong *)0x0) {
      func_0x000141228704(_DAT_14350a4b8,0x20);
      _DAT_14350a4b8 = (longlong *)0x0;
    }
  }
  if ((_DAT_142e99460 != (undefined8 *)0x0) &&
     (FUN_141d07a70(), _DAT_142e99460 != (undefined8 *)0x0)) {
    (**(code **)*_DAT_142e99460)(_DAT_142e99460,1);
    _DAT_142e99460 = (undefined8 *)0x0;
  }
  FUN_141bda030(param_1);
  FUN_141bd9fa0(param_1);
  FUN_141bda0c0(param_1);
  if (*(longlong **)(param_1 + 0x478) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0x478) + 0x50))();
    (**(code **)(**(longlong **)(param_1 + 0x478) + 0x38))(*(longlong **)(param_1 + 0x478),param_2);
    puVar10 = *(undefined8 **)(param_1 + 0x478);
    if (puVar10 != (undefined8 *)0x0) {
      (**(code **)*puVar10)(puVar10,1);
      *(undefined8 *)(param_1 + 0x478) = 0;
    }
  }
  if (*(longlong **)(param_1 + 0xbe0) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0xbe0) + 0x50))();
    (**(code **)(**(longlong **)(param_1 + 0xbe0) + 0x38))(*(longlong **)(param_1 + 0xbe0),param_2);
    puVar10 = *(undefined8 **)(param_1 + 0xbe0);
    if (puVar10 != (undefined8 *)0x0) {
      (**(code **)*puVar10)(puVar10,1);
      *(undefined8 *)(param_1 + 0xbe0) = 0;
    }
  }
  if (*(longlong **)(param_1 + 0xbf0) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(param_1 + 0xbf0) + 0x50))();
    (**(code **)(**(longlong **)(param_1 + 0xbf0) + 0x38))(*(longlong **)(param_1 + 0xbf0),param_2);
    puVar10 = *(undefined8 **)(param_1 + 0xbf0);
    if (puVar10 != (undefined8 *)0x0) {
      (**(code **)*puVar10)(puVar10,1);
      *(undefined8 *)(param_1 + 0xbf0) = 0;
    }
  }
  lVar13 = FUN_140166af0();
  if ((*(uint **)(lVar13 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar12 = **(uint **)(lVar13 + 0x10);
    if ((_DAT_1434c8630 != 0) && (uVar12 < _DAT_1434c8660)) {
      puVar15 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
    }
  }
  for (; puVar15 != (undefined8 *)0x0; puVar15 = (undefined8 *)puVar15[1]) {
    plVar11 = (longlong *)*puVar15;
    (**(code **)(*plVar11 + 0x10))(plVar11);
    (**(code **)*plVar11)(plVar11,1);
  }
  FUN_140010a20(lVar13 + 8);
  lVar13 = FUN_140185ed0();
  if (lVar13 != 0) {
    uVar8 = FUN_140185ed0();
    FUN_141ef48f0(uVar8);
  }
  lVar13 = *(longlong *)(_DAT_142ea6838 + 0x18);
  iVar7 = *(int *)(lVar13 + 8);
  if (((iVar7 < 0xb) && (10 < *(int *)(lVar13 + 0xc) + iVar7)) &&
     (0 < *(int *)(*(longlong *)(lVar13 + 0x10) + (longlong)(10 - iVar7) * 4))) {
    for (piVar14 = *(int **)(lVar13 + 0x18); piVar14 != *(int **)(lVar13 + 0x20);
        piVar14 = piVar14 + 1) {
      if (*piVar14 == 10) goto LAB_141bde38f;
    }
    puStack_50 = &UNK_14271e4b8;
    plStack_48 = (longlong *)0x0;
    lStack_40 = 0;
    plVar11 = (longlong *)FUN_140010f60(*(int **)(lVar13 + 0x20),0,0);
    cStack_38 = '\0';
    piVar14 = (int *)&UNK_1426cf7c0;
    plStack_48 = plVar11;
    do {
      lStackX_8 = CONCAT44(lStackX_8._4_4_,*piVar14);
      for (plVar2 = (longlong *)*plVar11; plVar2 != plVar11; plVar2 = (longlong *)*plVar2) {
        if ((int)plVar2[2] == *piVar14) {
          if (plVar2 != plVar11) goto LAB_141bde345;
          break;
        }
      }
      plVar3 = (longlong *)plVar11[1];
      lVar13 = FUN_14013f840(plVar2,plVar11,plVar3,&lStackX_8);
      if (lStack_40 == 0xaaaaaaaaaaaaaa9) {
        FUN_141227b78(&UNK_142575aa0);
        pcVar6 = (code *)swi(3);
        (*pcVar6)();
        return;
      }
      lStack_40 = lStack_40 + 1;
      plVar11[1] = lVar13;
      *plVar3 = lVar13;
      plVar11 = plStack_48;
LAB_141bde345:
      piVar14 = piVar14 + 1;
    } while (piVar14 != (int *)&UNK_1426cf7e8);
    FUN_141ef56f0(&puStack_50);
    puStack_50 = &UNK_14271e4b8;
    if (cStack_38 == '\0') {
      FUN_141ef56f0(&puStack_50);
    }
    FUN_140010c50(&plStack_48);
    lVar13 = FUN_140014ed0();
    (**(code **)(**(longlong **)(lVar13 + 0x28) + 0x58))(*(longlong **)(lVar13 + 0x28),plStack_48);
  }
LAB_141bde38f:
  plVar11 = *(longlong **)(param_1 + 0x48);
  if (plVar11 != (longlong *)0x0) {
    lStackX_8 = param_1;
    (**(code **)(*plVar11 + 0x10))(plVar11,&lStackX_8);
  }
  return;
}

