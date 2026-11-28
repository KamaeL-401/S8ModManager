
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_1419ec0f0(undefined8 param_1,longlong *param_2,longlong *param_3,longlong *param_4,
                 byte param_5,char param_6)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  longlong *plVar12;
  longlong lVar13;
  float fVar14;
  float fVar15;
  
  if ((((param_3 != (longlong *)0x0) &&
       (cVar2 = (**(code **)(*param_3 + 0x48))(param_3), cVar2 != '\0')) &&
      (param_2 != (longlong *)0x0)) &&
     (cVar2 = (**(code **)(*param_2 + 0x48))(param_2), cVar2 != '\0')) {
    cVar2 = (**(code **)(*param_2 + 0x48))(param_2);
    iVar10 = 0;
    iVar11 = iVar10;
    if ((((cVar2 != '\0') && (cVar2 = (**(code **)(*param_3 + 0x48))(param_3), cVar2 != '\0')) &&
        ((plVar12 = (longlong *)FUN_1416c4790(_DAT_142e98bc8,param_2,param_3),
         plVar12 != (longlong *)0x0 &&
         ((cVar2 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar2 != '\0' &&
          ((char)plVar12[3] == '\x02')))))) && ((*(byte *)((longlong)plVar12 + 0x19) & 1) == 0)) {
      lVar13 = FUN_140685840();
      iVar11 = *(int *)(lVar13 + 0x2454);
    }
    bVar1 = *(byte *)((longlong)param_2 + 0x119);
    lVar13 = FUN_140685840();
    fVar15 = _DAT_1427aace8;
    bVar4 = param_5 - 1;
    if (bVar4 < 5) {
      bVar3 = *(byte *)((ulonglong)param_5 + 0xa9 + (longlong)param_2);
    }
    else {
      bVar3 = 0;
    }
    fVar14 = (float)bVar3 * (_DAT_1427aace8 - (float)*(int *)(lVar13 + 0x2d90) * (float)bVar1) *
             _DAT_1427aa48c;
    iVar5 = FUN_141795f20(param_2,param_5,0,0);
    iVar6 = FUN_14175c360(param_2,param_5,0);
    iVar7 = FUN_14175c6a0(param_2,param_5);
    if (param_5 == 1) {
      iVar8 = FUN_14175c1b0(param_2);
    }
    else {
      iVar8 = 0;
    }
    iVar5 = iVar5 + iVar8 + iVar7 + iVar6 + (int)fVar14;
    bVar1 = *(byte *)((longlong)param_3 + 0x119);
    if (iVar5 < 2) {
      iVar5 = 1;
    }
    lVar13 = FUN_140685840();
    if (bVar4 < 5) {
      bVar3 = *(byte *)((ulonglong)param_5 + 0xa9 + (longlong)param_3);
    }
    else {
      bVar3 = 0;
    }
    fVar14 = (float)bVar3 * (fVar15 - (float)*(int *)(lVar13 + 0x2d90) * (float)bVar1) *
             _DAT_1427aa48c;
    iVar6 = FUN_141795f20(param_3,param_5,0,0);
    iVar7 = FUN_14175c360(param_3,param_5,0);
    iVar8 = FUN_14175c6a0(param_3,param_5);
    if (param_5 == 1) {
      iVar9 = FUN_14175c1b0(param_3);
    }
    else {
      iVar9 = 0;
    }
    iVar6 = iVar6 + iVar9 + iVar7 + iVar8 + (int)fVar14;
    if (iVar6 < 2) {
      iVar6 = 1;
    }
    iVar7 = 0;
    if ((param_4 != (longlong *)0x0) &&
       (cVar2 = (**(code **)(*param_4 + 0x48))(param_4), iVar7 = iVar10, cVar2 != '\0')) {
      bVar1 = *(byte *)((longlong)param_4 + 0x119);
      lVar13 = FUN_140685840();
      if (bVar4 < 5) {
        bVar4 = *(byte *)((ulonglong)param_5 + 0xa9 + (longlong)param_4);
      }
      else {
        bVar4 = 0;
      }
      fVar15 = (float)bVar4 * (fVar15 - (float)*(int *)(lVar13 + 0x2d90) * (float)bVar1) *
               _DAT_1427aa48c;
      iVar7 = FUN_141795f20(param_4,param_5,0,0);
      iVar8 = FUN_14175c360(param_4,param_5,0);
      iVar9 = FUN_14175c6a0(param_4,param_5);
      if (param_5 == 1) {
        iVar10 = FUN_14175c1b0(param_4);
      }
      iVar7 = iVar10 + iVar9 + iVar7 + iVar8 + (int)fVar15;
      if (iVar7 < 2) {
        iVar7 = 1;
      }
    }
    if (((iVar6 <= iVar5) && (iVar7 <= iVar5)) && ((param_6 == '\0' || (iVar5 != iVar7)))) {
      iVar11 = ((iVar5 + iVar6) / 2 - iVar6) + iVar11;
    }
    return iVar11;
  }
  return 0;
}

