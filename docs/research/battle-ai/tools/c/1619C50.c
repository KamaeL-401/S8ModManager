
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141619c50(longlong param_1)

{
  int *piVar1;
  longlong lVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  undefined4 uVar9;
  undefined4 auStack_78 [2];
  undefined8 uStack_70;
  undefined4 auStack_68 [2];
  undefined8 uStack_60;
  undefined *puStack_58;
  longlong lStack_50;
  undefined **ppuStack_20;
  
  lVar4 = FUN_1417ea330();
  iVar3 = func_0x0001417ea420(lVar4 + 8,0x1a);
  if (iVar3 == 0) {
    lVar4 = FUN_14000f740();
    if ((*(int *)(lVar4 + 8) == 4) || (lVar4 = FUN_14000f740(), *(uint *)(lVar4 + 8) < 2)) {
      plVar5 = (longlong *)FUN_14000f740();
      FUN_141d0f360(plVar5);
      FUN_141d0f2d0(plVar5);
      piVar1 = (int *)(*plVar5 + 0x1c0);
      FUN_1416291f0(*plVar5,0xffffffff,piVar1);
      *(uint *)(plVar5 + 1) = 3 - (uint)(*piVar1 != 0);
    }
    if (*(int *)(param_1 + 0x480) == 0) {
      FUN_1417e87e0(0x142c67260,*(undefined4 *)(param_1 + 0x478));
    }
    uVar6 = FUN_14000f0b0();
    FUN_14000f150(uVar6);
  }
  else {
    puVar8 = (undefined8 *)0x0;
    *(undefined8 *)(param_1 + 0x490) = 0;
    lVar2 = _DAT_1435100b8;
    lVar4 = _DAT_1435100b8 + 0x10;
    EnterCriticalSection(lVar4);
    if (*(longlong *)(lVar2 + 0x80) != *(longlong *)(lVar2 + 0x88)) {
      do {
        FUN_141806380(lVar2,*(undefined4 *)(*(longlong *)(lVar2 + 0x88) + -8));
      } while (*(longlong *)(lVar2 + 0x80) != *(longlong *)(lVar2 + 0x88));
    }
    LeaveCriticalSection(lVar4);
    FUN_141808350(lVar2,0x1a42ef8,param_1 + 0x494);
    if ((*(int *)(param_1 + 0x478) - 6U & 0xfffffff7) == 0) {
      FUN_141ef55a0(param_1 + 0x498,0x29);
      FUN_141ef5640(param_1 + 0x498);
    }
    lVar4 = FUN_140014ed0();
    auStack_78[0] = 0x35;
    uStack_70 = 0;
    puVar7 = (undefined8 *)
             (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                       (*(longlong **)(lVar4 + 0x118),600,auStack_78);
    uVar9 = 0;
    if (puVar7 != (undefined8 *)0x0) {
      FUN_141ede250(puVar7);
      *(undefined1 *)(puVar7 + 0x34) = 0;
      puVar7[0x35] = 0;
      puVar7[0x36] = 0;
      puVar7[0x37] = 0;
      puVar7[0x38] = 0;
      *(undefined2 *)(puVar7 + 0x39) = 0;
      *puVar7 = &UNK_142575cd0;
      *(undefined4 *)(puVar7 + 0x3a) = 0xffffffff;
      puVar7[0x3b] = 0;
      puVar7[0x3c] = 0;
      puVar7[0x3d] = 0;
      lVar4 = FUN_140014ed0();
      auStack_68[0] = 0x35;
      uStack_60 = 0;
      lVar4 = (**(code **)(**(longlong **)(lVar4 + 0x118) + 0x28))
                        (*(longlong **)(lVar4 + 0x118),0x1d8,auStack_68);
      if (lVar4 != 0) {
        puVar8 = (undefined8 *)FUN_141698330(lVar4);
      }
      puVar7[0x3b] = puVar8;
      FUN_1416983a0(puVar8,0);
      *(uint *)(puVar7 + 8) = *(uint *)(puVar7 + 8) | 0x40000;
      *puVar7 = &UNK_1425ed9c8;
      *(undefined4 *)(puVar7 + 0x3e) = 0;
      puVar7[0x3f] = 0;
      *(undefined4 *)(puVar7 + 0x40) = 1;
      *(undefined8 *)((longlong)puVar7 + 0x204) = 1;
      *(undefined4 *)((longlong)puVar7 + 0x20c) = 0;
      puVar7[0x42] = 0;
      puVar7[0x48] = 0;
      puVar7[0x49] = 0;
      puVar8 = puVar7;
    }
    *(undefined8 **)(param_1 + 0x488) = puVar8;
    uVar6 = 0;
    if (puVar8 != (undefined8 *)0x0) {
      EnterCriticalSection(0x142c7c4a0);
      _DAT_142c7c488 = _DAT_142c7c488 + -1;
      if (-1 < _DAT_142c7c488) {
        uVar9 = 10;
      }
      _DAT_142c7c4c8 = uVar9;
      LeaveCriticalSection(0x142c7c4a0);
      uVar6 = *(undefined8 *)(param_1 + 0x488);
    }
    puStack_58 = &UNK_1425ed188;
    ppuStack_20 = &puStack_58;
    lStack_50 = param_1;
    FUN_14000ef40(uVar6,100,&puStack_58);
    (**(code **)(**(longlong **)(param_1 + 0x488) + 0x310))
              (*(longlong **)(param_1 + 0x488),param_1 + 0x478);
  }
  return 1;
}

