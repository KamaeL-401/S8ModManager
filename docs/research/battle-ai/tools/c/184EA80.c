
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_14184ea80(void)

{
  byte bVar1;
  longlong *plVar2;
  char cVar3;
  longlong lVar4;
  undefined8 uVar5;
  
  plVar2 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
  if (plVar2 != (longlong *)0x0) {
    cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2);
    if (cVar3 != '\0') {
      bVar1 = *(byte *)((longlong)plVar2 + 0xee);
      lVar4 = FUN_140685840();
      if (*(int *)(lVar4 + 0xb38) <= (int)(uint)bVar1) {
        return 8;
      }
      lVar4 = FUN_140685840();
      if (*(int *)(lVar4 + 0xb3c) <= (int)(uint)bVar1) {
        return 10;
      }
      lVar4 = FUN_140685840();
      uVar5 = 4;
      if (*(int *)(lVar4 + 0xb40) <= (int)(uint)bVar1) {
        uVar5 = 6;
      }
      return uVar5;
    }
  }
  return 0xffffffff;
}

