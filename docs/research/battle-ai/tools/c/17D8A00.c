
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417d8a00(undefined8 param_1,undefined4 param_2,short *param_3,undefined8 param_4)

{
  short sVar1;
  undefined8 uVar2;
  short *psVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 uVar7;
  uint uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  longlong alStackX_8 [4];
  undefined8 uStack_40;
  
  uStack_40 = 0x1417d8a15;
  lVar5 = FUN_141229490();
  lVar5 = -lVar5;
  *(undefined8 *)(&stack0xfffffffffffffff0 + lVar5) = 0xfffffffffffffffe;
  *(ulonglong *)(&stack0x000020e8 + lVar5) =
       _DAT_142c03448 ^ (ulonglong)(&stack0xffffffffffffffc8 + lVar5);
  uVar7 = *(undefined8 *)(&stack0x00002158 + lVar5);
  uVar2 = *(undefined8 *)(&stack0x00002168 + lVar5);
  *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8a53;
  lVar6 = FUN_14000f0b0();
  lVar6 = *(longlong *)(lVar6 + 0x48);
  if (lVar6 != 0) {
    *(undefined4 *)(&stack0xffffffffffffffe8 + lVar5) = 0xffffffff;
    *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8a75;
    FUN_140583360();
    *(undefined8 *)(&stack0x00000048 + lVar5) = param_1;
    *(undefined4 *)(&stack0x00000050 + lVar5) = param_2;
    *(undefined1 **)(&stack0x00000058 + lVar5) = &stack0xffffffffffffffe8 + lVar5;
    *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8a97;
    FUN_140014c70();
    uVar9 = 0;
    if (param_3 != (short *)0x0) {
      sVar1 = *param_3;
      psVar3 = param_3;
      while (sVar1 != 0) {
        psVar3 = psVar3 + 1;
        uVar9 = (ulonglong)((int)uVar9 + 1);
        sVar1 = *psVar3;
      }
    }
    uVar10 = 0xfff;
    if (uVar9 < 0xfff) {
      uVar10 = uVar9;
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8ace;
    FUN_140014c70();
    uVar8 = 0;
    if (param_3 != (short *)0x0) {
      sVar1 = *param_3;
      psVar3 = param_3;
      uVar8 = 0;
      while (sVar1 != 0) {
        psVar3 = psVar3 + 1;
        uVar8 = uVar8 + 1;
        sVar1 = *psVar3;
      }
    }
    if ((ulonglong)uVar8 + 1 <= uVar10) {
      uVar10 = (ulonglong)uVar8 + 1;
    }
    uVar9 = 0;
    if (uVar10 != 0) {
      lVar4 = lVar5 - (longlong)param_3;
      do {
        *(short *)(&stack0x00000060 + lVar4 + (longlong)param_3) = *param_3;
        param_3 = param_3 + 1;
        uVar9 = (ulonglong)((int)uVar9 + 1);
      } while (uVar9 < uVar10);
    }
    *(undefined8 *)(&stack0x00002060 + lVar5) = param_4;
    *(undefined8 *)(&stack0x00002068 + lVar5) = uVar7;
    *(undefined4 *)(&stack0x00002070 + lVar5) = 0;
    *(undefined8 *)(&stack0x000020d8 + lVar5) = uVar2;
    *(undefined **)((longlong)alStackX_8 + lVar5 + -8) = &UNK_14268e4b0;
    *(longlong *)((longlong)alStackX_8 + lVar5) = lVar6;
    *(longlong *)(&stack0x00000038 + lVar5) = (longlong)alStackX_8 + lVar5 + -8;
    *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8b67;
    uVar7 = FUN_14000f0b0();
    *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8b7c;
    FUN_1405b3a10(uVar7);
    lVar6 = *(longlong *)(lVar6 + 0x50);
    if (lVar6 != 0) {
      LOCK();
      *(undefined4 *)(lVar6 + 0x70) = 1;
      UNLOCK();
      uVar7 = *(undefined8 *)(lVar6 + 0x60);
      *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8b97;
      SetEvent(uVar7);
      uVar7 = *(undefined8 *)(*(longlong *)(lVar6 + 8) + 0x20);
      *(undefined1 **)((longlong)&uStack_40 + lVar5) = &LAB_1417d8baa;
      WaitForSingleObject(uVar7,0xffffffff);
    }
    *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8bbb;
    FUN_140583420(&stack0x00002078 + lVar5);
  }
  *(undefined8 *)((longlong)&uStack_40 + lVar5) = 0x1417d8bd4;
  FUN_1412286e0(*(ulonglong *)(&stack0x000020e8 + lVar5) ^
                (ulonglong)(&stack0xffffffffffffffc8 + lVar5));
  return;
}

