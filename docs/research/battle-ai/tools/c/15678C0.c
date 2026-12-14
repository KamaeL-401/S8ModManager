
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8
FUN_1415678c0(longlong param_1,uint param_2,int param_3,float param_4,undefined8 param_5,int param_6
             ,char param_7)

{
  int iVar1;
  undefined8 uVar2;
  float fVar3;
  undefined4 uVar4;
  
  if (0x22 < param_2) {
    return 0;
  }
  *(uint *)(param_1 + 0x10) = param_2;
  if (((*(uint *)(param_1 + 0x14) == param_2) && (*(char *)(param_1 + 0x18) == param_7)) &&
     (param_6 != 0)) {
LAB_141567930:
    uVar2 = 1;
  }
  else {
    iVar1 = FUN_141568660();
    if ((iVar1 != 0) && (*(int *)(param_1 + 0xb0) == 0)) {
      if ((*(uint *)(param_1 + 0xc) == param_2) &&
         ((*(char *)(param_1 + 0x18) == param_7 && (param_6 != 0)))) goto LAB_141567930;
      FUN_1415684e0(param_1);
    }
    if (param_3 == 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = *(undefined4 *)(param_1 + 0x24 + (longlong)(int)param_2 * 4);
    }
    *(undefined4 *)(param_1 + 0x1c) = uVar4;
    *(uint *)(param_1 + 0x14) = param_2;
    *(char *)(param_1 + 0x18) = param_7;
    fVar3 = 0.0;
    if ((0.0 <= param_4) && (fVar3 = _DAT_1427aaecc, param_4 <= _DAT_1427aaecc)) {
      fVar3 = param_4;
    }
    *(float *)(param_1 + 0xcc) = fVar3;
    uVar2 = 0;
  }
  return uVar2;
}

