
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 f_1BDFDDD(longlong param_1)

{
  short sVar1;
  longlong *plVar2;
  undefined8 uVar3;
  longlong *plVar4;
  char cVar5;
  int iVar6;
  longlong in_RAX;
  longlong lVar7;
  longlong lVar8;
  uint uVar9;
  longlong *plVar10;
  longlong unaff_RDI;
  
  uVar3 = _DAT_1435100b8;
  lVar7 = _DAT_142e99738;
  if (((((*(char *)(in_RAX + 0x2a) != '\0') || (param_1 == 0)) || (*(short *)(param_1 + 0x3b0) == 0)
       ) && (uVar9 = *(uint *)(unaff_RDI + 0x4a8), uVar9 < 0x23)) &&
     ((*(uint *)(_DAT_142e99738 + 0x60) = uVar9, *(uint *)(lVar7 + 100) != uVar9 ||
      (*(char *)(lVar7 + 0x68) != '\0')))) {
    iVar6 = FUN_141568660(lVar7 + 0x50);
    if ((iVar6 != 0) && (*(int *)(lVar7 + 0x100) == 0)) {
      if ((*(uint *)(lVar7 + 0x5c) == uVar9) && (*(char *)(lVar7 + 0x68) == '\0'))
      goto LAB_141bdfe68;
      FUN_1415684e0(lVar7 + 0x50,_DAT_1427aade4);
    }
    *(undefined4 *)(lVar7 + 0x6c) = 0;
    *(uint *)(lVar7 + 100) = uVar9;
    *(undefined1 *)(lVar7 + 0x68) = 0;
    *(undefined4 *)(lVar7 + 0x11c) = 0x447a0000;
  }
LAB_141bdfe68:
  if (*(longlong **)(unaff_RDI + 0x490) != (longlong *)0x0) {
    (**(code **)(**(longlong **)(unaff_RDI + 0x490) + 0x20))();
    FUN_141808e40(*(undefined8 *)(unaff_RDI + 0x490),1);
  }
  if (*(int *)(unaff_RDI + 0x498) != 0) {
    FUN_141808900(uVar3,1);
  }
  FUN_141bdf500();
  lVar7 = FUN_14000f0b0();
  plVar10 = *(longlong **)(lVar7 + 0x20);
  plVar2 = plVar10 + *(longlong *)(lVar7 + 0x10);
  for (; plVar10 != plVar2; plVar10 = plVar10 + 1) {
    lVar7 = *plVar10;
    iVar6 = FUN_141f3ae00(lVar7 + 0x71,&UNK_14209fd88);
    plVar4 = _DAT_14350a4b8;
    if (iVar6 == 0) {
      if ((((lVar7 != 0) &&
           (plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar2 != (longlong *)0x0)) &&
          (cVar5 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar5 != '\0')) &&
         ((lVar7 = *plVar4, lVar7 != 0 && (lVar8 = *(longlong *)(lVar7 + 0x1a0), lVar8 != 0)))) {
        sVar1 = *(short *)((longlong)plVar2 + 0x2e);
        if (sVar1 != *(short *)(lVar8 + 0x1d4)) {
          FUN_14168c8b0();
          lVar8 = *(longlong *)(lVar7 + 0x1a0);
        }
        FUN_141693b50(lVar8,sVar1,1);
      }
      break;
    }
  }
  *(undefined1 *)(unaff_RDI + 0x519) = 1;
  cVar5 = FUN_141bdfd20();
  uVar3 = _DAT_142117478;
  if (cVar5 == '\0') {
    return 0;
  }
  iVar6 = FUN_141ed1040(*(longlong *)(unaff_RDI + 0x510) + 0xa8,_DAT_142117478);
  cVar5 = iVar6 != 0;
  if ((iVar6 == 0) &&
     (lVar7 = *(longlong *)(unaff_RDI + 0x510), ((byte)*(undefined4 *)(lVar7 + 0x40) & 3) == 3)) {
    if (*(longlong *)(lVar7 + 8) != 0) {
      uVar9 = *(uint *)(lVar7 + 0x10);
      if (uVar9 == 0xffffffff) {
        iVar6 = FUN_141ede760();
        uVar9 = (uint)(iVar6 != 0);
        *(uint *)(lVar7 + 0x10) = uVar9;
      }
      if (uVar9 == 0) goto LAB_141be0030;
    }
    lVar7 = *(longlong *)(unaff_RDI + 0x510);
    if (((byte)*(undefined4 *)(lVar7 + 0x40) & 3) == 3) {
      if (*(longlong *)(lVar7 + 8) != 0) {
        uVar9 = *(uint *)(lVar7 + 0x10);
        if (uVar9 == 0xffffffff) {
          iVar6 = FUN_141ede760();
          uVar9 = (uint)(iVar6 != 0);
          *(uint *)(lVar7 + 0x10) = uVar9;
        }
        if (uVar9 == 0) {
          return 0;
        }
      }
      FUN_141ed4880(lVar7 + 0xa8,uVar3,0,_DAT_142756574);
      *(undefined1 *)(lVar7 + 0x1a1) = 1;
    }
  }
  else {
LAB_141be0030:
    if (cVar5 == '\0') {
      return 1;
    }
  }
  return 0;
}

