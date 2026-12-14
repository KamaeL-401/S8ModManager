
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417d28f0(longlong *param_1,undefined8 param_2)

{
  char cVar1;
  int iVar2;
  longlong lVar3;
  undefined8 uVar4;
  uint uVar5;
  
  cVar1 = (**(code **)(*param_1 + 0x2c0))();
  if (((cVar1 == '\0') && (cVar1 = (**(code **)(*param_1 + 0x2c8))(param_1), cVar1 == '\0')) &&
     (lVar3 = FUN_1400d4d40(), *(int *)(lVar3 + 0x60) != 0)) {
    FUN_141565f40(_DAT_142e99738 + 0x140,0x3a,0,0,1);
    uVar4 = FUN_14000f0b0();
    FUN_1405b3780(uVar4,&UNK_1420844b0);
    return;
  }
  if ((char)param_1[0x34] != '\0') {
    (**(code **)(*param_1 + 0x238))(param_1,0);
    *(undefined1 *)(param_1 + 0x34) = 0;
  }
  if (((byte)(int)param_1[8] & 3) == 3) {
    if (param_1[1] != 0) {
      uVar5 = *(uint *)(param_1 + 2);
      if (uVar5 == 0xffffffff) {
        iVar2 = FUN_141ede760();
        uVar5 = (uint)(iVar2 != 0);
        *(uint *)(param_1 + 2) = uVar5;
      }
      if (uVar5 == 0) {
        return;
      }
    }
    if ((*(uint *)(param_1 + 8) & 0x4000) == 0) {
      lVar3 = FUN_14000f410();
      if (*(char *)(lVar3 + 0x5fc) == '\0') {
        return;
      }
      if ((*(uint *)(param_1 + 8) & 0x8000) == 0) {
        return;
      }
    }
    lVar3 = FUN_14000f410();
    if (*(int *)(lVar3 + 0x550) == 1) {
      (**(code **)(*param_1 + 0x10))(param_1,param_2);
    }
  }
  return;
}

