
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd6700(longlong param_1)

{
  longlong *plVar1;
  char cVar2;
  uint uVar3;
  undefined8 uVar4;
  int iVar5;
  longlong lStackX_8;
  
  cVar2 = FUN_141c67f90();
  LOCK();
  uVar3 = *(uint *)(_DAT_142e99c98 + 0x10);
  if (uVar3 == 0) {
    *(uint *)(_DAT_142e99c98 + 0x10) = 0;
    uVar3 = 0;
  }
  UNLOCK();
  iVar5 = (*(uint *)(_DAT_142e98bc8 + 0x72d0) >> 0x10 & 0xff) - 1;
  if (((iVar5 + (iVar5 / 3 + (iVar5 >> 0x1f) +
                (int)(((longlong)iVar5 / 3 + ((longlong)iVar5 >> 0x3f) & 0xffffffffU) >> 0x1f)) * -3
        == 2) || (cVar2 != '\0')) || ((uVar3 & 0x80000000) != 0)) {
    uVar4 = FUN_140185ed0();
    FUN_141ef48f0(uVar4);
    FUN_141ef56f0(param_1 + 0x490);
  }
  plVar1 = *(longlong **)(param_1 + 0x48);
  if (plVar1 != (longlong *)0x0) {
    lStackX_8 = param_1;
    (**(code **)(*plVar1 + 0x10))(plVar1,&lStackX_8);
  }
  return;
}

