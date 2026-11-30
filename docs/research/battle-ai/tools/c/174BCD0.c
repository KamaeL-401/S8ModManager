
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_14174bcd0(longlong *param_1,longlong *param_2,longlong param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char cVar7;
  byte bVar8;
  undefined1 uVar9;
  ushort uVar10;
  int iVar11;
  uint uVar12;
  longlong lVar13;
  longlong *plVar14;
  int iVar15;
  int iVar16;
  char acStackX_8 [8];
  undefined4 auStackX_20 [2];
  longlong *plStack_68;
  longlong *plStack_60;
  undefined2 uStack_58;
  char *pcStack_50;
  undefined8 uStack_48;
  
  lVar13 = FUN_140685840();
  iVar15 = *(int *)(lVar13 + 0x2c04);
  lVar13 = FUN_140685840();
  iVar2 = *(int *)(lVar13 + 0x2c20);
  lVar13 = FUN_140685840();
  iVar3 = *(int *)(lVar13 + 0x2c24);
  lVar13 = FUN_140685840();
  iVar4 = *(int *)(lVar13 + 0x2c28);
  lVar13 = FUN_140685840();
  iVar5 = *(int *)(lVar13 + 0x2c2c);
  lVar13 = FUN_140685840();
  iVar6 = *(int *)(lVar13 + 0x2c30);
  if (iVar2 == 0) {
    iVar2 = 1;
  }
  iVar11 = FUN_1401233c0(param_1);
  uVar1 = *(ushort *)((longlong)param_1 + 0x5e);
  cVar7 = FUN_1417b6aa0(param_1,param_2,0);
  if ((byte)(cVar7 - 1U) < 2) {
    return iVar15;
  }
  iVar16 = 0;
  plVar14 = (longlong *)0x0;
  if ((*(uint **)(param_3 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar12 = **(uint **)(param_3 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar12 < _DAT_1434c8660)) {
      plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar12 * 8);
    }
  }
  if (plVar14 != (longlong *)0x0) {
    do {
      if ((longlong *)*plVar14 == param_2) break;
      plVar14 = (longlong *)plVar14[1];
    } while (plVar14 != (longlong *)0x0);
    if (plVar14 != (longlong *)0x0) {
      return iVar15;
    }
  }
  bVar8 = FUN_14175b170(param_1,param_2);
  auStackX_20[0] = 0x101;
  cVar7 = FUN_1417b4570(param_2,param_1,auStackX_20);
  pcStack_50 = acStackX_8;
  uStack_58 = 1;
  iVar15 = iVar16;
  if (cVar7 != '\0') {
    iVar15 = iVar3;
  }
  uStack_48 = 0;
  plStack_68 = param_1;
  plStack_60 = param_2;
  FUN_14178f7d0(&plStack_68);
  uVar10 = *(ushort *)((longlong)param_2 + 0x5e);
  iVar3 = iVar16;
  if (acStackX_8[0] != '\0') {
    iVar3 = iVar4;
  }
  if ((uVar1 & 0x100) == 0) {
    uVar10 = ~uVar10;
  }
  iVar4 = iVar16;
  if ((uVar10 >> 8 & 1) != 0) {
    iVar4 = iVar5;
  }
  if (((param_1 == param_2) || (cVar7 = (**(code **)(*param_1 + 0x48))(param_1), cVar7 == '\0')) ||
     (cVar7 = (**(code **)(*param_2 + 0x48))(param_2), cVar7 == '\0')) {
    cVar7 = -100;
  }
  else {
    uVar9 = FUN_141712670(_DAT_142e98bc8 + 0x72c8,(short)param_1[1],(short)param_2[1]);
    cVar7 = FUN_1417b0ab0(uVar9);
  }
  if ('\x04' < cVar7) {
    iVar16 = iVar6;
  }
  uVar12 = (uint)(bVar8 >> 1);
  if (0x32 < bVar8) {
    uVar12 = 0x19;
  }
  iVar15 = iVar11 / iVar2 + 100 + ((iVar16 - uVar12) - iVar15) + iVar4 + iVar3;
  if ((iVar15 < 0x65) && (iVar15 < 0x3d)) {
    return 0x3c;
  }
  iVar2 = 100;
  if (iVar15 < 0x65) {
    iVar2 = iVar15;
  }
  return iVar2;
}

