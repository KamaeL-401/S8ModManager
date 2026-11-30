
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_14063cbe0(undefined8 param_1,undefined4 *param_2,longlong *param_3)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong lVar3;
  char cVar4;
  int iVar5;
  undefined8 uVar6;
  longlong lVar7;
  longlong *plVar8;
  int iVar9;
  undefined1 auStack_70 [72];
  
  param_3 = (longlong *)*param_3;
  if ((byte)((char)param_3[5] - 1U) < 2) {
    iVar9 = 0;
    cVar4 = (**(code **)(*param_3 + 0x48))(param_3);
    iVar5 = 0;
    if (cVar4 != '\0') {
      iVar5 = iVar9;
      if ((char)param_3[5] == '\x01') {
        plVar1 = (longlong *)param_3[6];
        if (plVar1 != (longlong *)0x0) {
          cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
          if (cVar4 != '\0') {
            uVar6 = FUN_14170f940(plVar1,auStack_70);
            iVar5 = FUN_140123910(uVar6);
          }
        }
      }
      else if (((char)param_3[5] == '\x02') &&
              (plVar1 = (longlong *)param_3[7], plVar1 != (longlong *)0x0)) {
        cVar4 = (**(code **)(*plVar1 + 0x48))(plVar1);
        if ((cVar4 != '\0') &&
           (plVar8 = (longlong *)(_DAT_142e98bc8 + 0x546808), iVar9 = 0,
           plVar8 != (longlong *)(_DAT_142e98bc8 + 0x5469a8))) {
          do {
            plVar2 = (longlong *)*plVar8;
            iVar5 = iVar9;
            if (plVar2 != (longlong *)0x0) {
              cVar4 = (**(code **)(*plVar2 + 0x48))(plVar2);
              if ((cVar4 != '\0') && ((longlong *)plVar2[3] == plVar1)) {
                lVar3 = param_3[2];
                lVar7 = FUN_1417121d0(plVar2);
                if (lVar7 != lVar3) {
                  iVar5 = iVar9 + 1;
                }
              }
            }
            plVar8 = plVar8 + 1;
            iVar9 = iVar5;
          } while (plVar8 != (longlong *)(_DAT_142e98bc8 + 0x5469a8));
        }
      }
    }
    *param_2 = 0;
    param_2[1] = iVar5;
    *(undefined8 *)(param_2 + 2) = _DAT_142c0a268;
    param_2[4] = 0x7fffffff;
    *(undefined8 *)(param_2 + 6) = 0;
    param_2[8] = 0;
  }
  else {
    *param_2 = 4;
    param_2[1] = 0x7fffffff;
    *(undefined8 *)(param_2 + 2) = _DAT_142c0a268;
    param_2[4] = 0x7fffffff;
    *(undefined8 *)(param_2 + 6) = 0;
    param_2[8] = 0;
  }
  return param_2;
}

