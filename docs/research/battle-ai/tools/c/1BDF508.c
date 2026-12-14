
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_1BDF508(longlong param_1,byte param_2)

{
  bool bVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  longlong *plVar10;
  undefined8 uVar11;
  longlong *plVar12;
  undefined8 uVar13;
  
  lVar6 = FUN_14000f0b0();
  plVar12 = *(longlong **)(lVar6 + 0x20);
  plVar10 = plVar12 + *(longlong *)(lVar6 + 0x10);
  for (; plVar12 != plVar10; plVar12 = plVar12 + 1) {
    lVar6 = *plVar12;
    iVar5 = FUN_141f3ae00(lVar6 + 0x71,&UNK_14209fe00);
    if (iVar5 == 0) goto LAB_141bdf553;
  }
  lVar6 = 0;
LAB_141bdf553:
  lVar7 = FUN_14000f0b0();
  plVar12 = *(longlong **)(lVar7 + 0x20);
  plVar10 = plVar12 + *(longlong *)(lVar7 + 0x10);
  for (; plVar12 != plVar10; plVar12 = plVar12 + 1) {
    lVar7 = *plVar12;
    iVar5 = FUN_141f3ae00(lVar7 + 0x71,&UNK_14209fde0);
    if (iVar5 == 0) goto LAB_141bdf593;
  }
  lVar7 = 0;
LAB_141bdf593:
  lVar8 = FUN_14000f0b0();
  plVar12 = *(longlong **)(lVar8 + 0x20);
  plVar10 = plVar12 + *(longlong *)(lVar8 + 0x10);
  for (; plVar12 != plVar10; plVar12 = plVar12 + 1) {
    lVar8 = *plVar12;
    iVar5 = FUN_141f3ae00(lVar8 + 0x71,&UNK_14209fdc0);
    if (iVar5 == 0) goto LAB_141bdf5d4;
  }
  lVar8 = 0;
LAB_141bdf5d4:
  lVar9 = FUN_14000f0b0();
  plVar12 = *(longlong **)(lVar9 + 0x20);
  plVar10 = plVar12 + *(longlong *)(lVar9 + 0x10);
  for (; plVar12 != plVar10; plVar12 = plVar12 + 1) {
    lVar9 = *plVar12;
    iVar5 = FUN_141f3ae00(lVar9 + 0x71,&UNK_14209fe98);
    if (iVar5 == 0) goto LAB_141bdf613;
  }
  lVar9 = 0;
LAB_141bdf613:
  lVar3 = _DAT_142ea65b8;
  lVar2 = _DAT_142e99460;
  iVar5 = *(int *)(param_1 + 0x4e0);
  if ((iVar5 == 7) || (iVar5 == 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  uVar13 = 1;
  if (bVar1) {
    if (((lVar6 != 0) &&
        (plVar10 = (longlong *)(*(longlong *)(lVar6 + 0x478) + 8), plVar10 != (longlong *)0x0)) &&
       (plVar10 = *(longlong **)(*(longlong *)(*plVar10 + 0x60) + 0x10), plVar10 != (longlong *)0x0)
       ) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x480) == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = 1;
      }
      (**(code **)(*plVar10 + 0x108))(plVar10,uVar11);
      *(byte *)(param_1 + 0x480) = param_2 ^ 1;
    }
    if (((lVar7 != 0) && (*(longlong *)(lVar7 + 0x478) != -8)) &&
       (plVar10 = *(longlong **)
                   (*(longlong *)(*(longlong *)(*(longlong *)(lVar7 + 0x478) + 0x138) + 0x60) + 0x10
                   ), plVar10 != (longlong *)0x0)) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x481) == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = 1;
      }
      (**(code **)(*plVar10 + 0x108))(plVar10,uVar11);
      *(byte *)(param_1 + 0x481) = param_2 ^ 1;
    }
    if ((lVar9 != 0) && (plVar10 = *(longlong **)(lVar9 + 0x478), plVar10 != (longlong *)0x0)) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x483) == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = 1;
      }
      (**(code **)(*plVar10 + 0x108))(plVar10,uVar11);
      *(byte *)(param_1 + 0x483) = param_2 ^ 1;
    }
    if (lVar2 != 0) {
      if (param_2 == 0) {
        cVar4 = FUN_141d0ba60(lVar2);
        if (cVar4 != '\0') {
          if (*(longlong *)(lVar2 + 0x28) != 0) {
            FUN_14163a170();
          }
          *(undefined1 *)(param_1 + 0x485) = 1;
        }
      }
      else if (*(char *)(param_1 + 0x485) == '\0') {
        if (*(longlong *)(lVar2 + 0x28) != 0) {
          FUN_14163a170();
        }
      }
      else {
        FUN_141d0be10(lVar2);
      }
    }
    if (_DAT_14350fe70 != (undefined8 *)0x0) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x487) == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = 1;
      }
      (**(code **)(*(longlong *)*_DAT_14350fe70 + 0x108))((longlong *)*_DAT_14350fe70,uVar11);
      *(byte *)(param_1 + 0x487) = param_2 ^ 1;
    }
  }
  if ((iVar5 - 5U & 0xfffffffd) == 0) {
    if ((lVar8 != 0) &&
       (plVar10 = *(longlong **)
                   (*(longlong *)(*(longlong *)(*(longlong *)(lVar8 + 0x490) + 8) + 0x58) + 0x10),
       plVar10 != (longlong *)0x0)) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x482) == '\0')) {
        bVar1 = false;
      }
      else {
        bVar1 = true;
      }
      lVar6 = *plVar10;
      if (bVar1) {
        (**(code **)(lVar6 + 0x48))();
      }
      else {
        (**(code **)(lVar6 + 0x50))();
      }
      *(byte *)(param_1 + 0x482) = param_2 ^ 1;
    }
    if ((lVar3 != -0xe0) && (plVar10 = *(longlong **)(lVar3 + 0x108), plVar10 != (longlong *)0x0)) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x484) == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = 1;
      }
      (**(code **)(*plVar10 + 0x108))(plVar10,uVar11);
      *(byte *)(param_1 + 0x484) = param_2 ^ 1;
    }
    if ((_DAT_14350fe70 != (undefined8 *)0x0) &&
       (plVar10 = (longlong *)_DAT_14350fe70[1], plVar10 != (longlong *)0x0)) {
      if ((param_2 == 0) || (*(char *)(param_1 + 0x486) == '\0')) {
        uVar13 = 0;
      }
      (**(code **)(*plVar10 + 0x108))(plVar10,uVar13);
      *(byte *)(param_1 + 0x486) = param_2 ^ 1;
    }
  }
  return;
}

