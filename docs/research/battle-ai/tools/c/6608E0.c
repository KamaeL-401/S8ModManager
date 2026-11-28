
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_1406608e0(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  longlong *plVar1;
  longlong lVar2;
  code *pcVar3;
  ulonglong uVar4;
  char cVar5;
  int *piVar6;
  ushort uVar7;
  uint uVar8;
  
  *param_3 = 0;
  lVar2 = _DAT_142e98bc8;
  if (*param_1 == 5) {
    if (param_4 != 0) {
      uVar7 = *(ushort *)(_DAT_142e9c960 + 0x3b0);
      if ((ushort)(uVar7 - 1) < 0x4b0) {
        if (0x4b0 < (ulonglong)uVar7) {
          FUN_140584f70();
          pcVar3 = (code *)swi(3);
          piVar6 = (int *)(*pcVar3)();
          return piVar6;
        }
        plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar7 * 8);
        if ((((plVar1 != (longlong *)0x0) &&
             (cVar5 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar5 != '\0')) &&
            ((longlong *)plVar1[2] != (longlong *)0x0)) &&
           (cVar5 = (**(code **)(*(longlong *)plVar1[2] + 0x48))(), cVar5 != '\0')) {
          uVar7 = (*(byte *)(lVar2 + 0x72d2) - 1) + *(short *)(lVar2 + 0x72d0) * 0xc +
                  (short)param_1[2];
          uVar4 = (ulonglong)uVar7 / 0xc;
          lVar2 = plVar1[2];
          *(short *)(lVar2 + 0x6a) = (short)uVar4;
          *(char *)(lVar2 + 0x6c) = (char)uVar7 + (char)uVar4 * -0xc + '\x01';
        }
      }
      *param_2 = 1;
    }
    uVar8 = *param_2;
    if (param_1[1] != 0) {
      uVar8 = (uint)(uVar8 == 0);
    }
    *param_2 = uVar8;
    param_1 = param_1 + 3;
    *param_3 = 1;
  }
  return param_1;
}

