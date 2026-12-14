
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1417f35d0(int param_1,int param_2,uint param_3,int param_4,int param_5,int param_6,
                       int param_7)

{
  ushort uVar1;
  longlong *plVar2;
  char cVar3;
  uint uVar4;
  ulonglong uVar5;
  ushort uVar6;
  uint uVar7;
  
  uVar7 = 0;
  if (1 < param_2) {
    uVar1 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
    plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
    uVar4 = 1;
    if (1 < (int)param_3) {
      uVar4 = param_3;
    }
    uVar6 = (*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) + *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc;
    if (((param_1 == 1) || (param_1 == 2)) && (plVar2 != (longlong *)0x0)) {
      cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2,(ulonglong)uVar6 % (ulonglong)uVar4);
      if (cVar3 != '\0') {
        uVar7 = (uint)*(ushort *)(plVar2 + 1);
      }
    }
    uVar7 = (uint)uVar1 + param_4 + param_5 + param_6 + param_7 + uVar6 / uVar4 + uVar7;
    uVar4 = (uVar7 & 0xf) + 1;
    uVar5 = (ulonglong)uVar4;
    if (uVar4 != 0) {
      do {
        uVar7 = uVar7 * 0x693d4b5 + 0xd6faaf49;
        uVar7 = uVar7 * 0x10000 | uVar7 >> 0x10;
        uVar5 = uVar5 - 1;
      } while (uVar5 != 0);
    }
    uVar7 = uVar7 * 0x41c64e6d + 0x3039;
    return (longlong)(int)(uVar7 * 0x10000 & 0x7fffffff | uVar7 >> 0x10) % (longlong)param_2 &
           0xffffffff;
  }
  return 0;
}

