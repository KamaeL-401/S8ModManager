
void FUN_14134d530(longlong param_1,uint param_2,uint param_3)

{
  undefined8 uVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  float fVar6;
  int iStackX_24;
  
  uVar1 = *(undefined8 *)(param_1 + 0x28);
  *(ulonglong *)(param_1 + 0x28) = CONCAT44(param_3,param_2);
  FUN_141d15070(param_1 + 0x140,0,param_2,1);
  FUN_141d14c40(param_1 + 0x140,0,param_3,1);
  plVar4 = (longlong *)(param_1 + 0x1a0);
  lVar5 = 0;
  if (plVar4 <= (longlong *)(param_1 + 0x338U)) {
    iStackX_24 = (int)((ulonglong)uVar1 >> 0x20);
    do {
      plVar2 = (longlong *)*plVar4;
      if (plVar2 != (longlong *)0x0) {
        iVar3 = (int)((ulonglong)plVar2[5] >> 0x20);
        fVar6 = (float)(int)uVar1;
        (**(code **)(*plVar2 + 0x90))
                  (plVar2,((int)(((float)(int)*(float *)(plVar2 + 4) * (float)param_2) / fVar6) +
                          (int)(((float)(int)plVar2[5] * (float)param_2) / fVar6) / 2) -
                          (int)plVar2[5] / 2,
                   ((int)(((float)(int)*(float *)((longlong)plVar2 + 0x24) * (float)param_3) /
                         (float)iStackX_24) +
                   (int)(((float)iVar3 * (float)param_3) / (float)iStackX_24) / 2) - iVar3 / 2);
      }
      plVar4 = plVar4 + 1;
      lVar5 = lVar5 + 1;
    } while (lVar5 != 0x33);
  }
  return;
}

