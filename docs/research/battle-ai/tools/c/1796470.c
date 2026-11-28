
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141796470(longlong *param_1,byte param_2,char param_3,uint param_4)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  byte bVar4;
  ulonglong uVar5;
  int iVar6;
  int iVar7;
  int aiStackX_8 [2];
  int aiStack_28 [4];
  
  if ((param_1 != (longlong *)0x0) && (cVar3 = (**(code **)(*param_1 + 0x48))(), cVar3 != '\0')) {
    aiStackX_8[0] = 0;
    aiStack_28[0] = 0;
    iVar6 = 0;
    iVar7 = 0;
    if (param_2 == 0) {
LAB_14179653b:
      iVar6 = (100 - iVar7) - iVar6;
      if (iVar6 < 1) {
        iVar6 = 0;
      }
      return (ulonglong)(uint)((int)(iVar6 * param_4) / 100);
    }
    if ((byte)(param_2 - 1) < 100) {
      uVar5 = (ulonglong)param_2;
      if (100 < uVar5) {
        FUN_140584f70();
        pcVar2 = (code *)swi(3);
        uVar5 = (*pcVar2)();
        return uVar5;
      }
      plVar1 = *(longlong **)(_DAT_142e98bc8 + 0x5469e0 + uVar5 * 8);
      if ((plVar1 != (longlong *)0x0) &&
         (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) {
        if (param_3 == '\0') {
          bVar4 = *(byte *)((longlong)plVar1 + 0xe);
        }
        else {
          bVar4 = *(byte *)((longlong)plVar1 + 0x14);
        }
        param_4 = (uint)bVar4;
        if (100 < uVar5) {
          FUN_140584f70();
          pcVar2 = (code *)swi(3);
          uVar5 = (*pcVar2)();
          return uVar5;
        }
        FUN_1417482c0(param_1,*(undefined8 *)(_DAT_142e98bc8 + 0x5469e0 + uVar5 * 8),aiStackX_8,
                      aiStack_28);
        iVar6 = aiStackX_8[0];
        iVar7 = aiStack_28[0];
        goto LAB_14179653b;
      }
    }
  }
  return 0;
}

