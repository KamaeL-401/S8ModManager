
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141a09190(longlong param_1)

{
  byte bVar1;
  longlong lVar2;
  longlong *plVar3;
  uint *puVar4;
  int *piVar5;
  longlong lVar6;
  undefined1 uVar7;
  char cVar8;
  int iVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  longlong lVar12;
  undefined8 *puVar13;
  int iVar14;
  uint uVar15;
  undefined4 uVar16;
  ulonglong uVar17;
  longlong lVar18;
  int *piVar19;
  undefined8 uVar20;
  longlong lVar21;
  
  FUN_1419f8aa0();
  uVar7 = FUN_14189be90(*(undefined8 *)(param_1 + 0x240));
  FUN_141693230(*(undefined8 *)(param_1 + 0x1a0),0,uVar7);
  uVar7 = FUN_14189be90(*(undefined8 *)(param_1 + 0x240));
  FUN_141693230(*(undefined8 *)(param_1 + 0x1a0),1,uVar7);
  cVar8 = FUN_14189be90(*(undefined8 *)(param_1 + 0x240));
  if ((cVar8 == '\0') || (*(char *)(param_1 + 0x27d) == '\0')) {
    uVar10 = 0;
  }
  else {
    uVar10 = 1;
  }
  FUN_141693230(*(undefined8 *)(param_1 + 0x1a0),2,uVar10);
  cVar8 = FUN_14189be90(*(undefined8 *)(param_1 + 0x240));
  if ((cVar8 == '\0') || (*(char *)(param_1 + 0x27e) == '\0')) {
    uVar10 = 0;
  }
  else {
    uVar10 = 1;
  }
  FUN_141693230(*(undefined8 *)(param_1 + 0x1a0),3,uVar10);
  lVar6 = *(longlong *)(param_1 + 0x268);
  lVar2 = *(longlong *)(lVar6 + 0x238);
  if (*(int *)(lVar2 + 0x20) == 1) {
    *(undefined8 *)(lVar6 + 0x590) = *(undefined8 *)(lVar2 + 0x300);
    *(undefined8 *)(lVar6 + 0x5a0) = *(undefined8 *)(*(longlong *)(lVar6 + 0x238) + 0x308);
  }
  else if (*(int *)(lVar2 + 0x20) == 3) {
    *(undefined8 *)(lVar6 + 0x598) = *(undefined8 *)(lVar2 + 0x300);
    *(undefined8 *)(lVar6 + 0x5a8) = *(undefined8 *)(*(longlong *)(lVar6 + 0x238) + 0x308);
  }
  FUN_1419e42e0(lVar6);
  plVar3 = *(longlong **)(lVar6 + 0x238);
  if (((longlong *)*plVar3 == (longlong *)0x0) ||
     (cVar8 = (**(code **)(*(longlong *)*plVar3 + 0x48))(), cVar8 == '\0')) {
    if (((longlong *)plVar3[1] == (longlong *)0x0) ||
       (cVar8 = (**(code **)(*(longlong *)plVar3[1] + 0x48))(), cVar8 == '\0')) {
      iVar14 = 0;
    }
    else {
      iVar14 = *(int *)(plVar3[1] + 0x1fc);
    }
  }
  else {
    iVar14 = *(int *)(*plVar3 + 0xc4);
  }
  iVar9 = FUN_14189d160(*(undefined8 *)(lVar6 + 0x238));
  uVar10 = FUN_1417f4470();
  uVar10 = FUN_140014490(uVar10);
  uVar11 = FUN_140014c70();
  FUN_140014c50(uVar11,uVar10,0x2000,&UNK_1420a6e3c,iVar14);
  lVar2 = lVar6 + 0x140;
  FUN_141d17190(lVar2,0x16,uVar10);
  uVar10 = FUN_1417f4470();
  uVar10 = FUN_140014490(uVar10);
  uVar11 = FUN_140014c70();
  uVar20 = 9;
  uVar16 = 1;
  if (iVar9 != 0) {
    uVar16 = 9;
  }
  FUN_140014c50(uVar11,uVar10,0x2000,&UNK_1420a6e3c,iVar14 - iVar9);
  FUN_141d17190(lVar2,0x18,uVar10);
  FUN_141d17280(lVar2,0x18,uVar16);
  FUN_1419e3f80(lVar6);
  FUN_1419e3e30(lVar6);
  bVar1 = *(byte *)(*(longlong *)(_DAT_142e98bc8 + 0xe0) + 0xed);
  uVar15 = (uint)bVar1;
  uVar10 = FUN_1417f4470();
  uVar10 = FUN_140014490(uVar10);
  uVar11 = FUN_140014c70();
  FUN_140014c50(uVar11,uVar10,0x2000,&UNK_1420a6e3c,(uint)bVar1);
  FUN_141d17190(lVar2,0x1a,uVar10);
  FUN_141d17280(lVar2,0x1a,1);
  cVar8 = *(char *)(lVar6 + 0x579);
  uVar10 = FUN_1417f4470();
  uVar10 = FUN_140014490(uVar10);
  uVar11 = FUN_140014c70();
  if (cVar8 == '\0') {
    uVar20 = 1;
  }
  else {
    uVar15 = bVar1 - 1;
  }
  FUN_140014c50(uVar11,uVar10,0x2000,&UNK_1420a6e3c,uVar15);
  FUN_141d17190(lVar2,0x1c,uVar10);
  FUN_141d17280(lVar2,0x1c,uVar20);
  FUN_1419e35d0(lVar6);
  FUN_1419e3270(lVar6);
  FUN_1419e2e90(lVar6);
  piVar19 = (int *)(lVar6 + 0x1d0);
  uVar17 = 0;
  plVar3 = *(longlong **)(*(longlong *)(lVar6 + 0x238) + 0x300);
  lVar18 = _DAT_1434c8630;
  do {
    lVar21 = *(longlong *)(lVar6 + 0x238);
    if ((uint)uVar17 < 10) {
      lVar21 = lVar21 + uVar17 * 0x48;
    }
    iVar14 = *piVar19;
    lVar12 = FUN_141d15440(lVar2);
    if (lVar12 == 0) {
      if (((-1 < iVar14) && (iVar14 < *(int *)(lVar6 + 0x150))) &&
         (*(longlong *)(lVar6 + 0x180) != 0)) {
        puVar4 = *(uint **)(*(longlong *)(lVar6 + 0x180) + 8);
        if ((puVar4 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x0001419e5202:
          puVar13 = (undefined8 *)0x0;
        }
        else {
          uVar15 = *puVar4;
          if ((lVar18 == 0) || (_DAT_1434c8660 <= uVar15)) goto code_r0x0001419e5202;
          puVar13 = *(undefined8 **)(lVar18 + (ulonglong)uVar15 * 8);
        }
        for (; puVar13 != (undefined8 *)0x0; puVar13 = (undefined8 *)puVar13[1]) {
          piVar5 = (int *)*puVar13;
          if ((piVar5 != (int *)0x0) && (*piVar5 == iVar14)) {
            lVar12 = *(longlong *)(piVar5 + 2);
            goto code_r0x0001419e5227;
          }
        }
      }
      lVar12 = 0;
    }
code_r0x0001419e5227:
    if (lVar12 != 0) {
      if (((plVar3 == (longlong *)0x0) ||
          (cVar8 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar8 == '\0')) ||
         (*(longlong **)(lVar21 + 0x30) != plVar3)) {
        uVar10 = 0;
      }
      else {
        uVar10 = 1;
      }
      FUN_141698a70(lVar12,uVar10,plVar3);
      lVar18 = _DAT_1434c8630;
    }
    uVar15 = (uint)uVar17 + 1;
    uVar17 = (ulonglong)uVar15;
    piVar19 = piVar19 + 1;
    if (9 < uVar15) {
      return;
    }
  } while( true );
}

