
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141d0b900(longlong param_1)

{
  longlong lVar1;
  longlong *plVar2;
  longlong *plVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  undefined1 auStack_48 [32];
  longlong alStack_28 [4];
  
  alStack_28[3] = _DAT_142c03448 ^ (ulonglong)auStack_48;
  lVar1 = *(longlong *)(param_1 + 0x18);
  if (lVar1 != 0) {
    alStack_28[0] = *(longlong *)(lVar1 + 0x1a0);
    alStack_28[1] = *(undefined8 *)(lVar1 + 0x1a8);
    alStack_28[2] = *(undefined8 *)(lVar1 + 0x1b0);
    plVar2 = (longlong *)alStack_28[*(uint *)(lVar1 + 0x21dc)];
    cVar4 = (**(code **)(*plVar2 + 0x270))(plVar2);
    if ((cVar4 == '\0') && (((byte)*(undefined4 *)(lVar1 + 0x40) & 3) == 3)) {
      if (*(longlong *)(lVar1 + 8) != 0) {
        uVar6 = *(uint *)(lVar1 + 0x10);
        if (uVar6 == 0xffffffff) {
          iVar5 = FUN_141ede760();
          uVar6 = (uint)(iVar5 != 0);
          *(uint *)(lVar1 + 0x10) = uVar6;
        }
        if (uVar6 == 0) goto LAB_141d0ba11;
      }
      plVar3 = *(longlong **)(lVar1 + 0x1a0);
      (**(code **)(*plVar3 + 0x108))(plVar3,plVar3 == plVar2);
      plVar3 = *(longlong **)(lVar1 + 0x1a8);
      (**(code **)(*plVar3 + 0x108))(plVar3,plVar3 == plVar2);
      plVar3 = *(longlong **)(lVar1 + 0x1b0);
      (**(code **)(*plVar3 + 0x108))(plVar3,plVar3 == plVar2);
      FUN_141642670(plVar2,lVar1 + 0x1b8);
      (**(code **)(*plVar2 + 0x250))(plVar2);
    }
  }
LAB_141d0ba11:
  FUN_1412286e0(alStack_28[3] ^ (ulonglong)auStack_48);
  return;
}

