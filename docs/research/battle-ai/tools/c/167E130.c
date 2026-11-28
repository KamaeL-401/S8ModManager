
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14167e130(longlong param_1,uint param_2,uint param_3,ushort param_4,uint param_5)

{
  longlong lVar1;
  longlong *plVar2;
  undefined8 uVar3;
  
  if (param_2 < 7) {
    lVar1 = *(longlong *)(param_1 + 0x210 + (ulonglong)param_2 * 8);
    if ((lVar1 != 0) && (param_3 < 9)) {
      plVar2 = *(longlong **)(lVar1 + 0x1d0 + (ulonglong)param_3 * 8);
      if (plVar2 != (longlong *)0x0) {
        if (0xa5 < param_4) {
                    /* WARNING: Could not recover jumptable at 0x00014167e191. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          (**(code **)(*plVar2 + 0x108))(plVar2,0);
          return;
        }
        if (param_5 < 2) {
          *(ushort *)
           (_DAT_142e99460 +
           ((ulonglong)param_3 + ((ulonglong)param_2 + 6 + (ulonglong)param_5 * 7) * 9) * 2) =
               param_4;
        }
        (**(code **)(*plVar2 + 0x108))(plVar2,1);
        *(uint *)(plVar2 + 8) = *(uint *)(plVar2 + 8) & 0xfffffff7;
        lVar1 = *plVar2;
        uVar3 = FUN_14167d370();
        (**(code **)(lVar1 + 0x298))(plVar2,uVar3);
      }
    }
  }
  return;
}

