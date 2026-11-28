
int FUN_14179caa0(longlong *param_1,undefined8 param_2,char param_3)

{
  char cVar1;
  byte bVar2;
  int aiStackX_8 [2];
  int aiStackX_20 [2];
  
  if (param_1 != (longlong *)0x0) {
    cVar1 = (**(code **)(*param_1 + 0x48))();
    if (cVar1 != '\0') {
      aiStackX_20[0] = 0;
      aiStackX_8[0] = 0;
      FUN_1417482c0(param_2,param_1,aiStackX_20,aiStackX_8);
      if (param_3 == '\0') {
        bVar2 = *(byte *)((longlong)param_1 + 0xe);
      }
      else {
        bVar2 = *(byte *)((longlong)param_1 + 0x14);
      }
      aiStackX_20[0] = (100 - aiStackX_8[0]) - aiStackX_20[0];
      if (aiStackX_20[0] < 1) {
        aiStackX_20[0] = 0;
      }
      return (int)(aiStackX_20[0] * (uint)bVar2) / 100;
    }
  }
  return 0;
}

