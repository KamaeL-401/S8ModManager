
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_1417b7e40(longlong *param_1,byte param_2)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  longlong lVar4;
  uint uVar5;
  byte bVar6;
  
  if (param_1 != (longlong *)0x0) {
    cVar2 = (**(code **)(*param_1 + 0x48))();
    if (cVar2 != '\0') {
      cVar2 = (**(code **)(*param_1 + 0x48))(param_1);
      if (((cVar2 == '\0') || (param_1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
         (*(char *)(_DAT_142e98bc8 + 0x1ed4dc) == '\0')) {
        if ((byte)(param_2 - 1) < 5) {
          cVar2 = (**(code **)(*param_1 + 0x48))(param_1);
          if (cVar2 != '\0') {
            bVar6 = *(byte *)((ulonglong)param_2 + 0xa9 + (longlong)param_1);
            lVar4 = FUN_140685840();
            iVar1 = *(int *)(lVar4 + 0x2c9c);
            lVar4 = FUN_140685840();
            if (iVar1 < (int)(uint)bVar6) {
              uVar5 = *(uint *)(lVar4 + 0x2c98);
            }
            else {
              uVar5 = *(uint *)(lVar4 + 0x2c9c);
            }
            lVar4 = FUN_140685840();
            uVar3 = *(int *)(lVar4 + 0x2ca0) + (uint)bVar6;
            if ((int)uVar3 <= (int)uVar5) {
              uVar5 = uVar3;
            }
            return uVar5 & 0xff;
          }
        }
        return 0;
      }
      if ((byte)(param_2 - 1) < 5) {
        bVar6 = *(byte *)((ulonglong)param_2 + 0xa9 + (longlong)param_1);
      }
      else {
        bVar6 = 0;
      }
      lVar4 = FUN_140685840();
      iVar1 = *(int *)(lVar4 + 0x2c9c);
      lVar4 = FUN_140685840();
      if ((int)(uint)bVar6 <= iVar1) {
        return *(uint *)(lVar4 + 0x2c9c);
      }
      return *(uint *)(lVar4 + 0x2c98);
    }
  }
  lVar4 = FUN_140685840();
  return (uint)*(byte *)(lVar4 + 0x2c9c);
}

