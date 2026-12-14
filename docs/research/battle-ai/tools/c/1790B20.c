
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_141790b20(longlong param_1,byte param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  int iVar9;
  char in_stack_00000030;
  char in_stack_00000038;
  char in_stack_00000040;
  char in_stack_00000048;
  
  bVar1 = *(byte *)(param_1 + 0x119);
  lVar7 = FUN_140685840();
  if ((byte)(param_2 - 1) < 5) {
    bVar2 = *(byte *)((ulonglong)param_2 + 0xa9 + param_1);
  }
  else {
    bVar2 = 0;
  }
  iVar8 = 0;
  iVar9 = (int)((float)bVar2 * (_DAT_1427aace8 - (float)*(int *)(lVar7 + 0x2d90) * (float)bVar1) *
               _DAT_1427aa48c);
  iVar3 = iVar8;
  if (in_stack_00000030 == '\0') {
    iVar3 = FUN_141795f20(param_1,param_2,0,0);
  }
  iVar4 = FUN_14175c500(param_1,param_2,iVar9,0);
  iVar5 = iVar8;
  if (in_stack_00000038 == '\0') {
    iVar5 = FUN_14175c360(param_1,param_2,in_stack_00000048);
  }
  iVar6 = iVar8;
  if (in_stack_00000040 == '\0') {
    iVar6 = FUN_14175c6a0(param_1,param_2);
  }
  if ((in_stack_00000048 == '\0') && (param_2 == 1)) {
    iVar8 = FUN_14175c1b0(param_1);
  }
  iVar9 = iVar8 + iVar6 + iVar5 + iVar4 + iVar3 + iVar9;
  if (iVar9 < 2) {
    iVar9 = 1;
  }
  return iVar9;
}

