
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141795f20(longlong *param_1,char param_2,longlong param_3,longlong *param_4)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  uint uVar8;
  longlong *plVar9;
  int iVar10;
  uint uVar11;
  
  if ((param_1 == (longlong *)0x0) || (cVar3 = (**(code **)(*param_1 + 0x48))(), cVar3 == '\0')) {
    return 0;
  }
  uVar6 = 0;
  uVar11 = 0xffffffff;
  if (((uint *)param_1[0x6c] != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar8 = *(uint *)param_1[0x6c];
    if ((_DAT_1434c8630 != 0) && (uVar8 < _DAT_1434c8660)) {
      plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar8 * 8);
      goto joined_r0x000141795fa9;
    }
  }
  plVar9 = (longlong *)0x0;
joined_r0x000141795fa9:
  for (; plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
    plVar1 = (longlong *)*plVar9;
    uVar8 = uVar11;
    if ((((plVar1 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) && (plVar1 != param_4)) &&
       ((longlong *)plVar1[6] == param_1)) {
      if (*(char *)((longlong)plVar1 + 0x24) == '\x03') {
        if ((*(char *)((longlong)plVar1 + 0x22) == param_2) &&
           (uVar8 = (uint)*(byte *)((longlong)plVar1 + 0x23),
           (int)(uint)*(byte *)((longlong)plVar1 + 0x23) <= (int)uVar11)) {
          uVar8 = uVar11;
        }
      }
      else if ((*(char *)((longlong)plVar1 + 0x22) == param_2) &&
              ((uint)uVar6 < (uint)*(byte *)((longlong)plVar1 + 0x23))) {
        uVar6 = (ulonglong)*(byte *)((longlong)plVar1 + 0x23);
      }
    }
    uVar11 = uVar8;
  }
  if ((param_3 != 0) && (*(char *)(param_3 + 0x22) == param_2)) {
    uVar8 = (uint)*(byte *)(param_3 + 0x23);
    if (*(char *)(param_3 + 0x24) == '\x03') {
      if ((int)uVar11 < (int)uVar8) {
        uVar11 = uVar8;
      }
    }
    else if ((uint)uVar6 < uVar8) {
      uVar6 = (ulonglong)*(byte *)(param_3 + 0x23);
    }
  }
  cVar3 = (**(code **)(*param_1 + 0x48))(param_1);
  if ((cVar3 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    uVar8 = 1;
    iVar10 = 0;
    uVar7 = 1;
    do {
      iVar4 = FUN_1417abbf0(uVar7 & 0xffff);
      if (iVar4 != 0) {
        if ((ushort)((short)uVar7 - 1U) < 500) {
          if (500 < (uVar7 & 0xffff)) {
            FUN_140584f70();
            pcVar2 = (code *)swi(3);
            uVar6 = (*pcVar2)();
            return uVar6;
          }
          plVar9 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar7 & 0xffff) * 8);
        }
        else {
          plVar9 = (longlong *)0x0;
        }
        cVar3 = (**(code **)(*plVar9 + 0x48))(plVar9);
        if (cVar3 != '\0') {
          if (*(char *)((longlong)plVar9 + 0xe) == '\x16') {
            iVar10 = iVar10 + (uint)*(ushort *)((longlong)plVar9 + 0x12);
          }
          if (*(char *)((longlong)plVar9 + 0x14) == '\x16') {
            iVar10 = iVar10 + (uint)*(ushort *)(plVar9 + 3);
          }
          if (*(char *)((longlong)plVar9 + 0x1a) == '\x16') {
            iVar10 = iVar10 + (uint)*(ushort *)((longlong)plVar9 + 0x1e);
          }
        }
      }
      uVar8 = uVar8 + 1;
      uVar7 = (ulonglong)uVar8;
    } while (uVar8 != 0x1f5);
    if (iVar10 != 0) {
      lVar5 = FUN_140685840();
      uVar6 = (ulonglong)(uint)((int)uVar6 * *(int *)(lVar5 + 0x37f0));
    }
  }
  iVar10 = FUN_141790b20(param_1,param_2,0,0,0,1,0,0,0);
  uVar7 = (ulonglong)(uVar11 - iVar10);
  if ((int)uVar11 <= iVar10 + (int)uVar6) {
    uVar7 = uVar6;
  }
  return uVar7;
}

