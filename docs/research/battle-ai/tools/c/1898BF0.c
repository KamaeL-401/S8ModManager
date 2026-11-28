
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_141898bf0(longlong *param_1)

{
  byte bVar1;
  ushort uVar2;
  longlong *plVar3;
  longlong *plVar4;
  longlong lVar5;
  char cVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  int iVar10;
  double dVar11;
  
  if ((longlong *)*param_1 == (longlong *)0x0) {
    return 0;
  }
  cVar6 = (**(code **)(*(longlong *)*param_1 + 0x48))();
  if (cVar6 == '\0') {
    return 0;
  }
  if ((longlong *)param_1[3] == (longlong *)0x0) {
    return 0;
  }
  cVar6 = (**(code **)(*(longlong *)param_1[3] + 0x48))();
  if (cVar6 == '\0') {
    return 0;
  }
  if ((int)param_1[5] < 1) {
    return 0;
  }
  plVar3 = *(longlong **)(*param_1 + 0x18);
  if (plVar3 == (longlong *)0x0) {
    return 0;
  }
  cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3);
  if (cVar6 == '\0') {
    return 0;
  }
  iVar10 = 0;
  if (((longlong *)param_1[3] != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*(longlong *)param_1[3] + 0x48))(), cVar6 != '\0')) {
    plVar4 = (longlong *)param_1[3];
    if ((plVar4 == (longlong *)0x0) ||
       (cVar6 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar6 == '\0')) {
      iVar10 = 0;
    }
    else {
      bVar1 = *(byte *)((longlong)plVar4 + 0x11);
      iVar7 = FUN_141772510(plVar3);
      iVar10 = 0;
      if (-1 < 100 - iVar7) {
        iVar10 = 100 - iVar7;
      }
      iVar10 = (int)(longlong)(((float)iVar10 / _DAT_1427aace8) * (float)bVar1);
    }
    lVar5 = param_1[5];
    lVar9 = FUN_140685840();
    dVar11 = (double)func_0x000141261a10((double)((int)lVar5 / *(int *)(lVar9 + 0x520)),
                                         (longlong)(int)lVar5 % (longlong)*(int *)(lVar9 + 0x520) &
                                         0xffffffff);
    iVar10 = (int)(longlong)dVar11 * iVar10;
  }
  if (((longlong *)param_1[4] != (longlong *)0x0) &&
     (cVar6 = (**(code **)(*(longlong *)param_1[4] + 0x48))(), cVar6 != '\0')) {
    plVar4 = (longlong *)param_1[4];
    if ((plVar4 == (longlong *)0x0) ||
       (cVar6 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar6 == '\0')) {
      iVar7 = 0;
    }
    else {
      uVar2 = *(ushort *)((longlong)plVar4 + 0xc);
      iVar8 = FUN_141772750(plVar3,7);
      iVar7 = 0;
      if (-1 < 100 - iVar8) {
        iVar7 = 100 - iVar8;
      }
      iVar7 = (int)(longlong)(((float)iVar7 / _DAT_1427aace8) * (float)uVar2);
    }
    iVar10 = iVar10 + iVar7;
  }
  if ((longlong *)param_1[6] != (longlong *)0x0) {
    cVar6 = (**(code **)(*(longlong *)param_1[6] + 0x48))();
    if (cVar6 != '\0') {
      plVar4 = (longlong *)param_1[6];
      if ((plVar4 == (longlong *)0x0) ||
         (cVar6 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar6 == '\0')) {
        iVar7 = 0;
      }
      else {
        uVar2 = *(ushort *)((longlong)plVar4 + 10);
        iVar8 = FUN_141772750(plVar3,8);
        iVar7 = 0;
        if (-1 < 100 - iVar8) {
          iVar7 = 100 - iVar8;
        }
        iVar7 = (int)(longlong)(((float)iVar7 / _DAT_1427aace8) * (float)uVar2);
      }
      return iVar10 + iVar7;
    }
    return iVar10;
  }
  return iVar10;
}

