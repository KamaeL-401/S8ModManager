
bool FUN_141bcbaa0(longlong param_1,uint param_2,undefined4 param_3,undefined1 param_4)

{
  undefined8 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  undefined4 uStackX_10;
  
  uVar3 = *(uint *)(param_1 + 0x1628);
  if (param_2 < uVar3) {
    lVar6 = *(longlong *)(param_1 + 0x40);
    lVar7 = (ulonglong)(param_2 * *(int *)(param_1 + 0x4c)) + (ulonglong)*(uint *)(param_1 + 0x48);
    if (*(int *)(param_1 + 0x68) == 0) {
      lVar6 = (ulonglong)*(uint *)(lVar6 + lVar7 * 4) + lVar6;
    }
    else {
      uStackX_10._0_2_ =
           CONCAT11(*(undefined1 *)(lVar6 + 2 + lVar7 * 4),*(undefined1 *)(lVar6 + 3 + lVar7 * 4));
      uStackX_10._0_3_ = CONCAT12(*(undefined1 *)(lVar6 + 1 + lVar7 * 4),(undefined2)uStackX_10);
      uStackX_10 = CONCAT13(*(undefined1 *)(lVar6 + lVar7 * 4),(undefined3)uStackX_10);
      lVar6 = (ulonglong)uStackX_10 + lVar6;
    }
  }
  else {
    if (uVar3 + *(int *)(param_1 + 0x1624) <= param_2) {
      return false;
    }
    lVar6 = *(longlong *)(param_1 + 8);
    lVar7 = (ulonglong)((param_2 - uVar3) * *(int *)(param_1 + 0x14)) +
            (ulonglong)*(uint *)(param_1 + 0x10);
    if (*(int *)(param_1 + 0x30) == 0) {
      uStackX_10 = *(uint *)(lVar6 + lVar7 * 4);
    }
    else {
      uStackX_10._0_2_ =
           CONCAT11(*(undefined1 *)(lVar6 + 2 + lVar7 * 4),*(undefined1 *)(lVar6 + 3 + lVar7 * 4));
      uStackX_10._0_3_ = CONCAT12(*(undefined1 *)(lVar6 + 1 + lVar7 * 4),(undefined2)uStackX_10);
      uStackX_10 = CONCAT13(*(undefined1 *)(lVar6 + lVar7 * 4),(undefined3)uStackX_10);
    }
    lVar6 = (ulonglong)uStackX_10 + lVar6;
  }
  puVar1 = (undefined8 *)(param_1 + 0xe0);
  puVar2 = (undefined4 *)(param_1 + 0x1608);
  *puVar2 = 0x80000000;
  *(undefined4 *)(param_1 + 0x160c) = 0;
  *(undefined8 *)(param_1 + 0x1610) = 0;
  *(undefined8 *)(param_1 + 0x1618) = 0;
  *puVar2 = *(undefined4 *)(lVar6 + 8);
  uVar3 = *(uint *)(lVar6 + 0xc);
  *(longlong *)(param_1 + 0x1610) = lVar6 + 0x10;
  *(uint *)(param_1 + 0x160c) = uVar3;
  *(ulonglong *)(param_1 + 0x1618) = lVar6 + 0x10 + (ulonglong)uVar3 * 4;
  *puVar1 = 0;
  *(undefined8 *)(param_1 + 0xe8) = 0;
  *(undefined8 *)(param_1 + 0xf0) = 0;
  *(undefined8 *)(param_1 + 0xf8) = 0;
  plVar4 = *(longlong **)(param_1 + 0x108);
  *(undefined4 *)(param_1 + 0xe8) = *(undefined4 *)(param_1 + 0x160c);
  *(undefined4 *)(param_1 + 0xec) = 0;
  *puVar1 = puVar2;
  if (plVar4 != (longlong *)0x0) {
    (**(code **)(*plVar4 + 0x108))(plVar4,0);
  }
  iVar5 = FUN_141b96550(puVar1,param_3,param_4);
  *(undefined4 *)(param_1 + 0x160c) = 0;
  *(undefined8 *)(param_1 + 0x1610) = 0;
  *(undefined8 *)(param_1 + 0x1618) = 0;
  *puVar2 = 0x80000000;
  *puVar1 = 0;
  *(undefined8 *)(param_1 + 0xe8) = 0;
  *(undefined8 *)(param_1 + 0xf0) = 0;
  *(undefined8 *)(param_1 + 0xf8) = 0;
  return iVar5 != 0;
}

