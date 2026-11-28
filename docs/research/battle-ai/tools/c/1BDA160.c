
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bda160(longlong param_1)

{
  longlong *plVar1;
  undefined4 uVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  longlong lVar6;
  longlong lVar7;
  uint *puVar8;
  undefined8 uVar9;
  bool bVar10;
  undefined4 uVar12;
  undefined8 uVar11;
  
  uVar11 = 0xfffffffffffffffe;
  if (*(longlong *)(param_1 + 0xbc0) == 0) {
    return;
  }
  iVar4 = FUN_1417edcd0();
  if (iVar4 == 0) {
    lVar7 = FUN_14000f410();
    if ((*(char *)(lVar7 + 0x604) == '\0') &&
       (lVar7 = FUN_14000f410(), *(int *)(lVar7 + 0x578) == 0)) {
      lVar7 = FUN_14000f410();
      if (*(int *)(lVar7 + 0x550) == 1) {
        lVar7 = FUN_14000f410();
        lVar7 = *(longlong *)(lVar7 + 0x5c0);
        if ((lVar7 == 0) ||
           ((*(int *)(lVar7 + 0x70) != 1 &&
            ((*(int *)(lVar7 + 0x70) != 6 || (*(char *)(lVar7 + 0x1d0) == '\0')))))) {
          lVar7 = FUN_14000f410();
          iVar4 = FUN_141ed9600(-*(int *)(lVar7 + 0x5f8),5 - (uint)(*(int *)(lVar7 + 0x5f8) != 0));
          bVar10 = iVar4 != 0;
          lVar7 = FUN_1400cfca0();
          if (*(int *)(lVar7 + 0xc0) != 0) {
            FUN_14000f410();
            puVar8 = (uint *)FUN_1400cfca0();
            if ((puVar8[(ulonglong)*puVar8 + 2] & 0x400) != 0) {
              FUN_14000f410();
              FUN_14000f410();
              iVar4 = FUN_141ed9c40();
              bVar10 = iVar4 != 0;
            }
          }
          if (bVar10) goto LAB_141bda2ea;
        }
      }
      else {
        uVar9 = FUN_1400cfca0();
        lVar7 = FUN_14000f410();
        cVar3 = func_0x0001417ed510(uVar9,5 - (uint)(*(int *)(lVar7 + 0x5f8) != 0));
        if ((cVar3 != '\0') || (iVar4 = FUN_1417eddc0(1), iVar4 != 0)) goto LAB_141bda2ea;
        puVar8 = (uint *)FUN_1400d4d40();
        uVar5 = puVar8[((ulonglong)*puVar8 + 1) * 3];
        if (puVar8[((ulonglong)puVar8[1] + 1) * 3] == 2) {
          if (uVar5 == 0) goto LAB_141bda3c3;
LAB_141bda2d3:
          bVar10 = false;
        }
        else {
          if ((puVar8[((ulonglong)puVar8[1] + 1) * 3] != 3) || (uVar5 != 0)) goto LAB_141bda2d3;
LAB_141bda3c3:
          bVar10 = true;
        }
        if (((uVar5 == 1) || (bVar10)) && (iVar4 = FUN_1417ed920(puVar8), iVar4 == 0))
        goto LAB_141bda2ea;
      }
    }
  }
  else {
LAB_141bda2ea:
    *(undefined4 *)(param_1 + 0xae4) = 0;
    *(undefined8 *)(param_1 + 0xa40) = 0;
    *(undefined8 *)(param_1 + 0xa00) = 0;
    *(undefined8 *)(param_1 + 0xa78) = 0;
    *(undefined8 *)(param_1 + 0xab8) = 0;
    *(undefined8 *)(param_1 + 0xa98) = 0;
    *(undefined4 *)(param_1 + 0xb00) = 0;
    FUN_1416af280(param_1 + 0x9a0);
    *(undefined4 *)(param_1 + 0xaf4) = 1;
    *(undefined4 *)(param_1 + 0xaf0) = 0;
    FUN_14160cbe0(*(undefined8 *)(param_1 + 0xbc0),0,1);
    FUN_1417ee130();
  }
  lVar6 = _DAT_142e98bc8;
  lVar7 = *(longlong *)(param_1 + 0xbc0);
  if (*(uint *)(lVar7 + 0x1a8) < 2) {
    FUN_141bda030(param_1);
    *(undefined1 *)(param_1 + 0x4ad) = 0;
    if (*(int *)(_DAT_142e98bc8 + 0xd0) != 9) {
      *(undefined4 *)(_DAT_142e98bc8 + 0xd0) = 5;
    }
    return;
  }
  uVar5 = *(uint *)(_DAT_142e98bc8 + 0x1ed318);
  if ((uVar5 & 2) == 0) {
    if (*(int *)(param_1 + 0xae0) == 0) {
      FUN_14160cbe0(lVar7,0,0,lVar7,uVar11);
    }
LAB_141bda3df:
    lVar7 = *(longlong *)(param_1 + 0xbc0);
  }
  else {
    if (*(uint *)(lVar7 + 0x1a8) != 5) goto LAB_141bda3df;
    if (*(int *)(param_1 + 0xae0) != 0) {
      *(undefined4 *)(param_1 + 0xae4) = 0;
      uVar5 = *(uint *)(lVar6 + 0x1ed318);
    }
    *(uint *)(lVar6 + 0x1ed318) = uVar5 & 0xfffffffd;
    lVar7 = *(longlong *)(param_1 + 0xbc0);
  }
  uVar2 = _UNK_142756574;
  uVar12 = (undefined4)((ulonglong)uVar11 >> 0x20);
  switch(*(undefined4 *)(lVar7 + 0x1a8)) {
  case 0:
  case 2:
    *(undefined4 *)(lVar7 + 0x1ac) = 0;
    FUN_141ed4880(*(longlong *)(lVar7 + 0x1a0) + 0xa8,uRam0000000142c0f100,1,uVar2);
    (**(code **)(**(longlong **)(lVar7 + 0x1a0) + 0x108))(*(longlong **)(lVar7 + 0x1a0),1);
    lVar6 = FUN_14000f740();
    if (*(int *)(lVar6 + 8) - 2U < 2) {
      *(undefined4 *)(lVar7 + 0x1a8) = 7;
      if ((0 < *(int *)(lVar7 + 0x150)) &&
         (plVar1 = (longlong *)**(longlong **)(lVar7 + 0x148), plVar1 != (longlong *)0x0)) {
        lVar7 = (**(code **)(*plVar1 + 0x78))(plVar1,0);
        *(undefined1 *)(lVar7 + 6) = 0xff;
        return;
      }
    }
    else {
      *(undefined4 *)(lVar7 + 0x1a8) = 3;
      if ((0 < *(int *)(lVar7 + 0x150)) &&
         (plVar1 = (longlong *)**(longlong **)(lVar7 + 0x148), plVar1 != (longlong *)0x0)) {
        lVar7 = (**(code **)(*plVar1 + 0x78))(plVar1,0);
        *(undefined1 *)(lVar7 + 6) = 0;
        return;
      }
    }
    break;
  case 1:
  case 5:
    break;
  case 3:
    FUN_141d174b0(lVar7 + 0x140,0,1);
    if (*(uint *)(lVar7 + 0x1ac) < 5) {
      *(uint *)(lVar7 + 0x1ac) = *(uint *)(lVar7 + 0x1ac) + 1;
      if ((0 < *(int *)(lVar7 + 0x150)) &&
         (plVar1 = (longlong *)**(longlong **)(lVar7 + 0x148), plVar1 != (longlong *)0x0)) {
        lVar7 = (**(code **)(*plVar1 + 0x78))(plVar1,0);
        *(undefined1 *)(lVar7 + 6) = 0xff;
      }
      return;
    }
    *(undefined4 *)(lVar7 + 0x1a8) = 4;
    if ((0 < *(int *)(lVar7 + 0x150)) &&
       (plVar1 = (longlong *)**(longlong **)(lVar7 + 0x148), plVar1 != (longlong *)0x0)) {
      lVar6 = (**(code **)(*plVar1 + 0x78))(plVar1,0);
      *(undefined1 *)(lVar6 + 6) = 0xff;
    }
code_r0x00014160ced8:
    FUN_14160d380(*(undefined8 *)(lVar7 + 0x1a0));
    FUN_141565f40(_DAT_142e99738 + 0x140,0x111,0,0,CONCAT44(uVar12,1));
    return;
  case 4:
    iVar4 = (**(code **)(**(longlong **)(lVar7 + 0x1a0) + 0x168))();
    if (iVar4 == 0) {
      FUN_141ed4880(*(longlong *)(lVar7 + 0x1a0) + 0xa8,uRam0000000142c0f110,1,_UNK_142756574);
      *(undefined4 *)(lVar7 + 0x1a8) = 5;
      return;
    }
    break;
  case 6:
    iVar4 = (**(code **)(**(longlong **)(lVar7 + 0x1a0) + 0x170))();
    if (iVar4 == 0) {
      if ((0 < *(int *)(lVar7 + 0x150)) &&
         (plVar1 = (longlong *)**(longlong **)(lVar7 + 0x148), plVar1 != (longlong *)0x0)) {
        lVar6 = (**(code **)(*plVar1 + 0x78))(plVar1,0);
        *(undefined1 *)(lVar6 + 6) = 0;
      }
      FUN_141d174b0(lVar7 + 0x140,0,0);
      *(undefined4 *)(lVar7 + 0x1a8) = 1;
    }
    break;
  case 7:
    lVar6 = FUN_14000f740();
    if (1 < *(int *)(lVar6 + 8) - 2U) {
      *(undefined4 *)(lVar7 + 0x1a8) = 4;
      goto code_r0x00014160ced8;
    }
    break;
  default:
    goto DAT_14160cfbf;
  }
DAT_14160cfbf:
  return;
}

