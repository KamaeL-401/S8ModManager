
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_1417a6a60(longlong *param_1)

{
  longlong *plVar1;
  undefined4 *puVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  undefined8 *puVar6;
  undefined4 uVar7;
  undefined *puStack_20;
  undefined4 *puStack_18;
  
  if ((param_1 != (longlong *)0x0) && (cVar3 = (**(code **)(*param_1 + 0x48))(), cVar3 != '\0')) {
    if (*(int *)((longlong)param_1 + 0x374) != -1) {
      return *(int *)((longlong)param_1 + 0x374);
    }
    plVar1 = (longlong *)param_1[0x1e];
    if ((plVar1 != (longlong *)0x0) &&
       (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
      puStack_20 = &UNK_142578a30;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_18 = (undefined4 *)0x0;
      }
      else {
        puStack_18 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      puVar2 = puStack_18;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (puVar2 == (undefined4 *)0x0) {
        uVar7 = 0x14000;
      }
      else {
        uVar7 = *puVar2;
      }
      puVar6 = (undefined8 *)FUN_140011050(0x1434c8620,uVar7,1);
      if (puVar6 != (undefined8 *)0x0) {
        *puVar6 = param_1;
      }
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      iVar4 = FUN_14175c040(0x16,&puStack_20);
      iVar4 = (uint)*(ushort *)(plVar1 + 2) + iVar4;
      plVar1 = (longlong *)param_1[0x66];
      if ((plVar1 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
        iVar4 = iVar4 + (uint)*(ushort *)((longlong)plVar1 + 0xc);
      }
      iVar5 = FUN_1417acc70(param_1,0x93);
      puVar2 = puStack_18;
      *(int *)((longlong)param_1 + 0x374) = iVar4 + iVar5;
      if ((puStack_18 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar2);
        FUN_140015180(0x1434c8668,puVar2);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      return iVar4 + iVar5;
    }
  }
  return 0;
}

