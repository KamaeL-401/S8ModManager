
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141b41bb0(longlong param_1)

{
  longlong *plVar1;
  short *psVar2;
  longlong *plVar3;
  longlong lVar4;
  char cVar5;
  int iVar6;
  short *psVar7;
  ulonglong uVar8;
  uint uVar9;
  ulonglong uVar11;
  short asStackX_8 [4];
  ulonglong uVar10;
  
  plVar1 = *(longlong **)(param_1 + 0x10);
  if (plVar1 == (longlong *)0x0) {
    return 0;
  }
  cVar5 = (**(code **)(*plVar1 + 0x48))(plVar1);
  if (cVar5 == '\0') {
    return 0;
  }
  if (((byte)(*(byte *)((longlong)plVar1 + 0x6c) - 1) < 0xc) &&
     ((ushort)(*(short *)((longlong)plVar1 + 0x6a) * 0xc + -1 +
              (ushort)*(byte *)((longlong)plVar1 + 0x6c)) <
      (ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) + *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc)
     )) {
    if ((char)plVar1[9] == '\0') {
      return 0;
    }
    if (*(char *)((longlong)plVar1 + 0x61) != '\0') {
      return 0;
    }
    iVar6 = FUN_141b8d560(plVar1);
    lVar4 = _DAT_142e9a920;
    if (iVar6 != 0) {
      return 0;
    }
    if (*(int *)(_DAT_142e9a920 + 0x80) != 0) {
      if (*(char *)((longlong)plVar1 + 0x62) == '\x02') {
        return 0;
      }
      psVar2 = *(short **)(_DAT_142e9a920 + 0x70);
      psVar7 = *(short **)(_DAT_142e9a920 + 0x68);
      asStackX_8[0] = (short)plVar1[1];
      if (psVar7 != psVar2) {
        do {
          if (*psVar7 == asStackX_8[0]) break;
          psVar7 = psVar7 + 1;
        } while (psVar7 != psVar2);
        if (psVar7 != psVar2) {
          return 0;
        }
      }
      if (*(short **)(_DAT_142e9a920 + 0x78) != psVar2) {
        *psVar2 = asStackX_8[0];
        *(longlong *)(lVar4 + 0x70) = *(longlong *)(lVar4 + 0x70) + 2;
        return 0;
      }
      FUN_140648bd0(_DAT_142e9a920 + 0x68,psVar2,asStackX_8);
      return 0;
    }
  }
  uVar8 = 0;
  uVar10 = uVar8;
  do {
    plVar3 = (longlong *)plVar1[uVar10 + 6];
    if ((plVar3 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar5 != '\0')) {
      if (((byte)(*(byte *)((longlong)plVar3 + 0x6c) - 1) < 0xc) &&
         ((ushort)(*(short *)((longlong)plVar3 + 0x6a) * 0xc + -1 +
                  (ushort)*(byte *)((longlong)plVar3 + 0x6c)) <
          (ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                  *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc))) {
        return 0;
      }
      if (*(char *)((longlong)plVar3 + 0x65) != '\0') {
        return 0;
      }
    }
    uVar9 = (int)uVar10 + 1;
    uVar10 = (ulonglong)uVar9;
    uVar11 = uVar8;
  } while (uVar9 < 3);
  do {
    plVar1 = *(longlong **)(param_1 + 0x38 + uVar11 * 8);
    if (((plVar1 != (longlong *)0x0) &&
        (cVar5 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar5 != '\0')) &&
       (*(char *)((longlong)plVar1 + 0xf9) != '\0')) {
      return 0;
    }
    uVar9 = (int)uVar11 + 1;
    uVar11 = (ulonglong)uVar9;
  } while (uVar9 < 3);
  if (*(char *)(param_1 + 0x1b) == '\0') {
LAB_141b41dcc:
    iVar6 = FUN_141b416b0(param_1);
    if ((iVar6 != 0) && (*(char *)(param_1 + 0xfe) == '\0')) {
      return 1;
    }
  }
  else {
    do {
      plVar1 = *(longlong **)(param_1 + 0x20 + uVar8 * 8);
      if (((plVar1 != (longlong *)0x0) &&
          (cVar5 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar5 != '\0')) &&
         (*(char *)((longlong)plVar1 + 0xfe) == '\0')) goto LAB_141b41dcc;
      uVar9 = (int)uVar8 + 1;
      uVar8 = (ulonglong)uVar9;
    } while (uVar9 < 3);
  }
  return 0;
}

