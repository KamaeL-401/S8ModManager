
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_140660770(int *param_1,uint *param_2,undefined4 *param_3,int param_4)

{
  longlong *plVar1;
  longlong lVar2;
  code *pcVar3;
  longlong lVar4;
  char cVar5;
  int *piVar6;
  ushort uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  
  uVar9 = 0;
  *param_3 = 0;
  lVar4 = _DAT_142e98bc8;
  if (*param_1 != 7) {
    return param_1;
  }
  if (param_4 == 0) goto LAB_14066089b;
  uVar7 = *(ushort *)(_DAT_142e9c960 + 0x3b0);
  if ((ushort)(uVar7 - 1) < 0x4b0) {
    if (0x4b0 < (ulonglong)uVar7) {
      FUN_140584f70();
      pcVar3 = (code *)swi(3);
      piVar6 = (int *)(*pcVar3)();
      return piVar6;
    }
    plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x554e08 + (ulonglong)uVar7 * 8);
    if ((((plVar1 == (longlong *)0x0) ||
         (cVar5 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar5 == '\0')) ||
        ((longlong *)plVar1[2] == (longlong *)0x0)) ||
       (cVar5 = (**(code **)(*(longlong *)plVar1[2] + 0x48))(), cVar5 == '\0')) goto LAB_140660893;
    lVar2 = plVar1[2];
    uVar7 = (short)param_1[2] * 0xc + (*(byte *)(param_1 + 3) - 1);
    uVar10 = (uint)uVar7;
    uVar8 = (uint)(ushort)((*(byte *)(lVar4 + 0x72d2) - 1) + *(short *)(lVar4 + 0x72d0) * 0xc);
    if (uVar8 <= uVar7) {
      uVar8 = uVar8 + param_1[4];
      if (uVar7 == uVar8 || (int)(uint)uVar7 < (int)uVar8) {
        uVar10 = uVar8 & 0xffff;
      }
      *(short *)(lVar2 + 0x6a) = (short)((ulonglong)uVar10 / 0xc);
      *(char *)(lVar2 + 0x6c) = (char)uVar10 + (char)((ulonglong)uVar10 / 0xc) * -0xc + '\x01';
      goto LAB_140660893;
    }
  }
  else {
LAB_140660893:
    uVar9 = 1;
  }
  *param_2 = uVar9;
LAB_14066089b:
  uVar9 = *param_2;
  if (param_1[1] != 0) {
    uVar9 = (uint)(uVar9 == 0);
  }
  *param_2 = uVar9;
  *param_3 = 1;
  return param_1 + 5;
}

