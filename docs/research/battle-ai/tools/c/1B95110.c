
void FUN_141b95110(longlong param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  int iVar4;
  longlong lVar5;
  uint uVar6;
  longlong *plVar7;
  uint uVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined4 uStackX_10;
  
  puVar1 = (undefined4 *)(param_1 + 0x1608);
  *puVar1 = 0x80000000;
  puVar2 = (undefined8 *)(param_1 + 0xe0);
  *(undefined4 *)(param_1 + 0x160c) = 0;
  *(undefined8 *)(param_1 + 0x1610) = 0;
  *(undefined8 *)(param_1 + 0x1618) = 0;
  *puVar2 = 0;
  *(undefined8 *)(param_1 + 0xe8) = 0;
  *(undefined8 *)(param_1 + 0xf0) = 0;
  *(undefined8 *)(param_1 + 0xf8) = 0;
  uVar8 = *(uint *)(param_1 + 0x1628);
  uVar10 = (ulonglong)uVar8;
  if (param_2 < uVar8) {
    if (param_2 - 0x28a < 0x32) {
      uVar8 = param_2 - 0x28a;
      lVar5 = FUN_1405b14a0();
      if ((uVar8 < 0x7fffffff) &&
         (uVar6 = (int)uVar8 >> 0x1f & 0x3f, iVar4 = uVar8 + uVar6,
         (*(ulonglong *)(lVar5 + 0x518 + (ulonglong)(uint)(iVar4 >> 6) * 8) &
         1L << (((byte)iVar4 & 0x3f) - (char)uVar6 & 0x3f)) == 0)) goto LAB_141b953c6;
    }
    lVar9 = *(longlong *)(param_1 + 0x40);
    lVar5 = (ulonglong)(*(int *)(param_1 + 0x4c) * param_2) + (ulonglong)*(uint *)(param_1 + 0x48);
    if (*(int *)(param_1 + 0x68) == 0) {
      uStackX_10 = *(uint *)(lVar9 + lVar5 * 4);
    }
    else {
      uStackX_10 = CONCAT13(*(undefined1 *)(lVar9 + lVar5 * 4),
                            CONCAT12(*(undefined1 *)(lVar9 + 1 + lVar5 * 4),
                                     CONCAT11(*(undefined1 *)(lVar9 + 2 + lVar5 * 4),
                                              *(undefined1 *)(lVar9 + 3 + lVar5 * 4))));
    }
    lVar9 = (ulonglong)uStackX_10 + lVar9;
    *(undefined4 *)(param_1 + 0x100) = 0;
    *(short *)(param_1 + 0x104) = (short)param_2 + 0x1f5;
  }
  else if (param_2 < *(int *)(param_1 + 0x1624) + uVar8) {
    iVar4 = param_2 - uVar8;
    if ((0x1c2 < iVar4 + 1) && (iVar4 < 500)) {
      uVar8 = iVar4 - 0x1c2;
      lVar5 = FUN_1405b14a0();
      if ((uVar8 < 0x7fffffff) &&
         (uVar6 = (int)uVar8 >> 0x1f & 0x3f, iVar4 = uVar8 + uVar6,
         (*(ulonglong *)(lVar5 + 0x510 + (ulonglong)(uint)(iVar4 >> 6) * 8) &
         1L << (((byte)iVar4 & 0x3f) - (char)uVar6 & 0x3f)) == 0)) goto LAB_141b953c6;
      uVar10 = (ulonglong)*(uint *)(param_1 + 0x1628);
    }
    lVar9 = func_0x0001417dad60(param_1,param_2 - (int)uVar10);
    *(undefined4 *)(param_1 + 0x100) = 1;
    *(short *)(param_1 + 0x104) = ((short)param_2 - (short)uVar10) + 1;
  }
  else {
    if (*(int *)(param_1 + 0x1630) + *(int *)(param_1 + 0x1624) + uVar8 <= param_2) {
      return;
    }
    lVar9 = func_0x0001417dad60(param_1 + 0xa8,param_2 - *(int *)(param_1 + 0x162c));
    *(undefined4 *)(param_1 + 0x100) = 2;
    *puVar1 = *(undefined4 *)(lVar9 + 8);
    uVar8 = *(uint *)(lVar9 + 0xc);
    *(uint *)(param_1 + 0x160c) = uVar8;
    *(longlong *)(param_1 + 0x1610) = lVar9 + 0x10;
    lVar5 = lVar9 + 0x10 + (ulonglong)uVar8 * 4;
    *(longlong *)(param_1 + 0x1618) = lVar5;
    if ((((*(int *)(param_1 + 0x160c) == 0) || (*(uint **)(param_1 + 0x1610) == (uint *)0x0)) ||
        (*(int *)((ulonglong)**(uint **)(param_1 + 0x1610) + lVar5) == 0)) &&
       (*(int *)(param_1 + 0x100) == 2)) {
      lVar5 = FUN_14000f0b0();
      if (*(char *)(lVar5 + 0x50) != '\0') {
        plVar7 = *(longlong **)(lVar5 + 0x20);
        plVar3 = plVar7 + *(longlong *)(lVar5 + 0x10);
        for (; plVar7 != plVar3; plVar7 = plVar7 + 1) {
          iVar4 = FUN_141f3ae00(*plVar7 + 0x71,&UNK_14209f498);
          if (iVar4 == 0) goto LAB_141b9537e;
        }
      }
      lVar9 = func_0x0001417dad60(param_1 + 0xa8,0);
    }
  }
LAB_141b9537e:
  if (lVar9 != 0) {
    *puVar1 = *(undefined4 *)(lVar9 + 8);
    uVar8 = *(uint *)(lVar9 + 0xc);
    *(longlong *)(param_1 + 0x1610) = lVar9 + 0x10;
    *(uint *)(param_1 + 0x160c) = uVar8;
    *(ulonglong *)(param_1 + 0x1618) = lVar9 + 0x10 + (ulonglong)uVar8 * 4;
    plVar3 = *(longlong **)(param_1 + 0x108);
    *(uint *)(param_1 + 0xe8) = uVar8;
    *(undefined4 *)(param_1 + 0xec) = 0;
    *puVar2 = puVar1;
    if (plVar3 != (longlong *)0x0) {
      (**(code **)(*plVar3 + 0x108))(plVar3,0);
    }
    FUN_141b966c0(puVar2);
  }
LAB_141b953c6:
  *puVar1 = 0x80000000;
  *(undefined4 *)(param_1 + 0x160c) = 0;
  *(undefined8 *)(param_1 + 0x1610) = 0;
  *(undefined8 *)(param_1 + 0x1618) = 0;
  *puVar2 = 0;
  *(undefined8 *)(param_1 + 0xe8) = 0;
  *(undefined8 *)(param_1 + 0xf0) = 0;
  *(undefined8 *)(param_1 + 0xf8) = 0;
  return;
}

