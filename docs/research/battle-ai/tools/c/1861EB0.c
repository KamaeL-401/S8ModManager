
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141861eb0(longlong param_1)

{
  uint uVar1;
  uint *puVar2;
  int *piVar3;
  longlong *plVar4;
  longlong *plVar5;
  char cVar6;
  int iVar7;
  undefined4 uVar8;
  longlong *plVar9;
  undefined8 *puVar10;
  longlong lVar11;
  
  FUN_14168ca70(_DAT_14350a4b8,0,1,0,1);
  FUN_14168ca70(_DAT_14350a4b8,1,3,0,1);
  lVar11 = *(longlong *)(**(longlong **)(param_1 + 0x18) + 0x58);
  plVar5 = *(longlong **)(**(longlong **)(lVar11 + 0x70) + 8);
  plVar9 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  *(longlong **)(lVar11 + 0x80) = plVar9;
  *(undefined8 *)(lVar11 + 0x88) = *(undefined8 *)(*plVar5 + 0x60);
  if ((((plVar9 == (longlong *)0x0) || (cVar6 = (**(code **)(*plVar9 + 0x48))(), cVar6 == '\0')) ||
      (*(longlong **)(lVar11 + 0x88) == (longlong *)0x0)) ||
     (cVar6 = (**(code **)(**(longlong **)(lVar11 + 0x88) + 0x48))(), cVar6 == '\0')) {
    uVar8 = 2;
  }
  else {
    uVar8 = 0;
  }
  *(undefined4 *)(lVar11 + 0x78) = uVar8;
  plVar5 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x108))(plVar5,0);
  }
  plVar5 = *(longlong **)(_DAT_142e99460 + 0x20);
  if (plVar5 != (longlong *)0x0) {
    (**(code **)(*plVar5 + 0x108))(plVar5,0);
  }
  plVar5 = *(longlong **)(_DAT_142e99460 + 0x28);
  if (plVar5 == (longlong *)0x0) {
    return;
  }
  iVar7 = FUN_141ed1040(plVar5 + 0x15,_UNK_142116c58);
  if (iVar7 != 0) {
    return;
  }
  FUN_141ede800(plVar5);
  FUN_141ed4990(plVar5 + 0x15,0,_UNK_142116c58,0,_UNK_142756574,1,1);
  *(undefined2 *)(plVar5 + 0x53) = 0x100;
  *(undefined1 *)((longlong)plVar5 + 0x29a) = 0;
  (**(code **)(*plVar5 + 0x240))(plVar5);
  if (lRam0000000143510118 != 0) {
    FUN_141526160(lRam0000000143510118,0);
  }
  lVar11 = plVar5[0x2a];
  if ((int)lVar11 < 0xc) goto code_r0x00014163a2e6;
  iVar7 = 0xb;
  plVar9 = (longlong *)FUN_141d15440(plVar5 + 0x28);
  if ((plVar9 == (longlong *)0x0) && (plVar5[0x30] != 0)) {
    puVar2 = *(uint **)(plVar5[0x30] + 8);
    if ((puVar2 == (uint *)0x0) || (lRam00000001434c8628 == 0)) {
code_r0x00014163a26e:
      puVar10 = (undefined8 *)0x0;
    }
    else {
      uVar1 = *puVar2;
      if ((lRam00000001434c8630 == 0) || (uRam00000001434c8660 <= uVar1)) goto code_r0x00014163a26e;
      puVar10 = *(undefined8 **)(lRam00000001434c8630 + (ulonglong)uVar1 * 8);
    }
    for (; puVar10 != (undefined8 *)0x0; puVar10 = (undefined8 *)puVar10[1]) {
      piVar3 = (int *)*puVar10;
      if ((piVar3 != (int *)0x0) && (*piVar3 == iVar7)) {
        plVar9 = *(longlong **)(piVar3 + 2);
        break;
      }
    }
  }
  if (((iVar7 < (int)lVar11) &&
      (plVar4 = *(longlong **)(plVar5[0x29] + 0x58), plVar4 != (longlong *)0x0)) &&
     ((puVar10 = (undefined8 *)(**(code **)(*plVar4 + 0x88))(plVar4,0,0),
      *(char *)((longlong)plVar4 + 0x112) != '\x01' ||
      (lVar11 = (**(code **)*puVar10)(puVar10), lVar11 != 0)))) {
    *(uint *)((longlong)plVar4 + 0x104) = *(uint *)((longlong)plVar4 + 0x104) | 0x40;
  }
  if (plVar9 != (longlong *)0x0) {
    (**(code **)(*plVar9 + 0x108))(plVar9,0);
  }
code_r0x00014163a2e6:
  plVar9 = (longlong *)plVar5[0x54];
  if (plVar9 != (longlong *)0x0) {
    (**(code **)(*plVar9 + 0x240))(plVar9,uRam0000000142c0a268);
    (**(code **)(*(longlong *)plVar5[0x54] + 0x108))((longlong *)plVar5[0x54],0);
  }
  return;
}

