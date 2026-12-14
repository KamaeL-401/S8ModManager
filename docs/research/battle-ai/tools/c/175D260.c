
void FUN_14175d260(uint *param_1,longlong *param_2,byte param_3,undefined8 param_4,char param_5)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  byte bVar6;
  ushort uVar7;
  
  param_1[0] = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  if ((param_2 != (longlong *)0x0) &&
     (cVar1 = (**(code **)(*param_2 + 0x48))(param_2), cVar1 != '\0')) {
    if (((char)param_1[4] != '\0') && (param_5 == '\0')) {
      param_5 = '\x02';
    }
    uVar3 = FUN_14175d3d0();
    param_1[2] = uVar3;
    if ((byte)(param_3 - 1) < 5) {
      uVar7 = *(ushort *)((longlong)param_2 + (ulonglong)param_3 * 2 + 0xae);
    }
    else {
      uVar7 = 0;
    }
    param_1[3] = uVar7 + uVar3;
    if ((byte)(param_3 - 1) < 5) {
      bVar6 = *(byte *)((ulonglong)param_3 + 0xa9 + (longlong)param_2);
    }
    else {
      bVar6 = 0;
    }
    bVar2 = FUN_1417b7e40(param_2,param_3);
    uVar3 = param_1[1];
    *param_1 = (uint)bVar2;
    if ((int)(uVar3 + bVar6) < (int)(uint)bVar2) {
      do {
        iVar4 = FUN_1417aa930(CONCAT31((int3)(uVar3 >> 8),(char)uVar3 + bVar6),param_5);
        if ((int)param_1[3] < iVar4) break;
        uVar5 = param_1[1] + 1;
        param_1[3] = param_1[3] - iVar4;
        param_1[1] = uVar5;
        uVar3 = uVar5 & 0xff;
      } while ((int)(uVar5 + bVar6) < (int)*param_1);
    }
    uVar3 = *param_1;
    if (uVar3 != 0) {
      if ((byte)(param_3 - 1) < 5) {
        bVar6 = *(byte *)((ulonglong)param_3 + 0xa9 + (longlong)param_2);
      }
      else {
        bVar6 = 0;
      }
      if ((int)uVar3 <= (int)(param_1[1] + (uint)bVar6)) {
        if (bVar6 != uVar3) {
          param_1[2] = param_1[2] - param_1[3];
        }
        param_1[3] = 0;
      }
    }
  }
  return;
}

