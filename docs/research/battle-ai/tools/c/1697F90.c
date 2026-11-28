
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141697f90(longlong param_1,undefined4 param_2,undefined4 param_3)

{
  uint uVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  uint uVar5;
  longlong lVar6;
  undefined8 uVar7;
  int aiStackX_20 [2];
  longlong lStack_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  cVar4 = FUN_141698930();
  if (cVar4 != '\0') {
    return;
  }
  lVar6 = 0;
  aiStackX_20[0] = 0;
  while (*(int *)(param_1 + 0x1c0 + lVar6 * 4) == aiStackX_20[lVar6]) {
    lVar6 = lVar6 + -1;
    if (lVar6 < 0) {
      return;
    }
  }
  FUN_14000efd0(param_1,0xbbb);
  FUN_14000efd0(param_1,0xbbc);
  FUN_141678b80(param_1,1);
  if ((_DAT_14350a4c0 != 0) &&
     (((*(uint *)(param_1 + 0x1c0) & 1) != 0 || ((*(uint *)(param_1 + 0x1c0) & 4) != 0)))) {
    FUN_141684fd0(_DAT_14350a4c0,param_2,param_3);
  }
  if (*(longlong *)(param_1 + 0x1a8) != 0) {
    uVar1 = *(uint *)(param_1 + 0x1c0);
    if ((uVar1 & 8) == 0) {
      if ((uVar1 & 0x10) == 0) {
        if ((uVar1 & 0x20) != 0) {
          FUN_141617940();
        }
      }
      else {
        FUN_14162c6f0();
      }
    }
    else {
      *(undefined4 *)(*(longlong *)(param_1 + 0x1a8) + 0x1b4) = 10;
    }
  }
  lVar6 = *(longlong *)(param_1 + 0x1a0);
  if (lVar6 != 0) {
    uVar1 = *(uint *)(param_1 + 0x1c0);
    if ((uVar1 & 0x40) == 0) {
      if ((char)uVar1 < '\0') {
        if (*(longlong *)(lVar6 + 0x1a0) != 0) {
          FUN_14165d3d0();
        }
      }
      else if ((uVar1 >> 8 & 1) != 0) {
        FUN_14165cec0();
      }
    }
    else if (*(longlong *)(lVar6 + 0x1a0) != 0) {
      FUN_14165d440();
    }
  }
  lVar6 = *(longlong *)(param_1 + 0x1a0);
  if (lVar6 != 0) {
    uVar1 = *(uint *)(param_1 + 0x1c0);
    if ((uVar1 >> 9 & 1) == 0) {
      if ((uVar1 >> 10 & 1) == 0) {
        if (((uVar1 >> 0xb & 1) != 0) && (*(longlong *)(lVar6 + 0x1b0) != 0)) {
          FUN_141659600();
        }
      }
      else if (*(longlong *)(lVar6 + 0x1b0) != 0) {
        FUN_14168ae60();
      }
    }
    else if (*(longlong *)(lVar6 + 0x1b0) != 0) {
      FUN_14168af10();
    }
  }
  if (*(longlong *)(param_1 + 0x1a0) != 0) {
    uVar1 = *(uint *)(param_1 + 0x1c0);
    if ((uVar1 >> 0xc & 1) == 0) {
      if ((uVar1 >> 0xd & 1) == 0) {
        if ((uVar1 >> 0xe & 1) != 0) {
          FUN_14165cc30();
        }
      }
      else {
        FUN_14165cd00();
      }
    }
    else {
      FUN_14165cd90();
    }
  }
  if ((*(longlong *)(param_1 + 0x1b0) != 0) && (*(longlong *)(param_1 + 0x1b8) != 0)) {
    FUN_141663f90();
    uVar1 = *(uint *)(param_1 + 0x1c0);
    if ((uVar1 >> 0xf & 1) == 0) {
      if ((uVar1 >> 0x10 & 1) == 0) {
        if ((uVar1 >> 0x11 & 1) == 0) {
          if ((uVar1 >> 0x12 & 1) == 0) {
            if ((uVar1 >> 0x13 & 1) == 0) goto LAB_1416981ac;
            uVar7 = 4;
          }
          else {
            uVar7 = 3;
          }
        }
        else {
          uVar7 = 2;
        }
      }
      else {
        uVar7 = 1;
      }
    }
    else {
      uVar7 = 0;
    }
    FUN_1416640b0(*(undefined8 *)(param_1 + 0x1b0),uVar7);
  }
LAB_1416981ac:
  *(undefined4 *)(param_1 + 0x1c4) = param_2;
  *(undefined4 *)(param_1 + 0x1c8) = 2;
  plVar3 = _DAT_143510578;
  if ((*(char *)(param_1 + 0x1cc) != '\0') &&
     (cVar4 = *(char *)(param_1 + 0x1cd), *(char *)((longlong)_DAT_143510578 + 0x19) == '\0')) {
    *(undefined1 *)(_DAT_143510578 + 3) = 1;
    uStack_10 = *(undefined4 *)(param_1 + 0x1c0);
    lVar6 = plVar3[1];
    lStack_18 = param_1;
    if (lVar6 - *plVar3 >> 4 != 0) {
      if (cVar4 == '\0') {
        uVar1 = *(uint *)(lVar6 + -8);
        *(uint *)(*(longlong *)(lVar6 + -0x10) + 0x1c0) =
             *(uint *)(*(longlong *)(lVar6 + -0x10) + 0x1c0) & 0xfffffffd;
        FUN_141697d10(*(undefined8 *)(plVar3[1] + -0x10),0);
        uVar5 = *(uint *)(*(longlong *)(plVar3[1] + -0x10) + 0x1c0);
        if ((uVar1 & 2) == 0) {
          uVar5 = uVar5 & 0xfffffffd;
        }
        else {
          uVar5 = uVar5 | 2;
        }
        *(uint *)(*(longlong *)(plVar3[1] + -0x10) + 0x1c0) = uVar5;
      }
      else {
        FUN_141697d10(*(undefined8 *)(lVar6 + -0x10));
      }
    }
    plVar2 = (longlong *)plVar3[1];
    if ((longlong *)plVar3[2] == plVar2) {
      FUN_140033dd0(plVar3,plVar2,&lStack_18);
    }
    else {
      *plVar2 = lStack_18;
      plVar2[1] = CONCAT44(uStack_c,uStack_10);
      plVar3[1] = plVar3[1] + 0x10;
    }
    *(undefined1 *)(plVar3 + 3) = 0;
  }
  return;
}

