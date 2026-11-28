
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141decb40(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4,
                  undefined1 param_5)

{
  longlong *plVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  undefined4 *puVar5;
  char cVar6;
  short sVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  longlong *plVar19;
  longlong *plVar20;
  longlong *plVar21;
  undefined1 uVar22;
  uint uVar23;
  longlong *plStack_70;
  longlong lStack_68;
  undefined *puStack_60;
  undefined4 *puStack_58;
  longlong lStack_50;
  undefined8 uStack_48;
  
  FUN_141dd47d0(param_1,param_5);
  if (((((longlong *)*param_2 == (longlong *)0x0) ||
       (cVar6 = (**(code **)(*(longlong *)*param_2 + 0x48))(), cVar6 == '\0')) ||
      ((longlong *)param_2[3] == (longlong *)0x0)) ||
     ((cVar6 = (**(code **)(*(longlong *)param_2[3] + 0x48))(), cVar6 == '\0' ||
      ((int)param_2[5] < 1)))) {
    FUN_140755f70(param_1,0,0,0);
    FUN_140755f70(param_1,1,0);
    FUN_140755f70(param_1,2,0);
    uVar9 = 0;
    uVar16 = 0;
  }
  else {
    FUN_1407563f0((longlong)*(int *)(param_1 + 0x270),
                  *(undefined8 *)
                   (*(longlong *)(param_1 + 0x148) + (longlong)*(int *)(param_1 + 0x270) * 8),0x84);
    FUN_1407563f0((longlong)*(int *)(param_1 + 0x274),
                  *(undefined8 *)
                   (*(longlong *)(param_1 + 0x148) + (longlong)*(int *)(param_1 + 0x274) * 8),0x83);
    plVar1 = (longlong *)*param_2;
    iVar11 = 0;
    uStack_48 = 0;
    lStack_50 = 0;
    plStack_70 = &lStack_50;
    lStack_68 = 2;
    iVar10 = (int)param_2[7];
    if ((iVar10 == 1) || (iVar10 == 2)) {
      uVar22 = 0;
    }
    else if ((iVar10 == 3) || (iVar10 == 4)) {
      uVar22 = 1;
    }
    else {
      uVar22 = 0xff;
    }
    uVar23 = *(uint *)(param_2 + 5);
    uVar8 = FUN_141e3cab0(7,plVar1,&plStack_70,param_2[3],uVar23,param_3,uVar22,0);
    lVar4 = param_2[5];
    plVar2 = (longlong *)param_2[3];
    uVar9 = FUN_141e2daf0(1,plVar1,&plStack_70);
    iVar10 = FUN_141e2d990(0,uVar9,(int)lVar4,plVar2,uVar23 & 0xffffff00);
    if ((plVar2 == (longlong *)0x0) || (cVar6 = (**(code **)(*plVar2 + 0x48))(), cVar6 == '\0')) {
      cVar6 = '\0';
    }
    else {
      cVar6 = (char)plVar2[2];
    }
    if (((byte)(cVar6 - 1U) < 4) &&
       (sVar7 = func_0x000141e2d3a0((char)plVar2[2]), (ushort)(sVar7 - 1U) < 0x26)) {
      puStack_60 = &UNK_142578a30;
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      if (_DAT_1434c86a0 == _DAT_1434c8698) {
        puStack_58 = (undefined4 *)0x0;
      }
      else {
        puStack_58 = (undefined4 *)FUN_140011170(0x1434c8668);
      }
      puVar5 = puStack_58;
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
      if ((plVar1 != (longlong *)0x0) &&
         (cVar6 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar6 != '\0')) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (puVar5 == (undefined4 *)0x0) {
          uVar9 = 0x14000;
        }
        else {
          uVar9 = *puVar5;
        }
        plVar19 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
        if (plVar19 != (longlong *)0x0) {
          *plVar19 = (longlong)plVar1;
        }
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
      plVar19 = plStack_70 + lStack_68;
      for (plVar21 = plStack_70; plVar21 != plVar19; plVar21 = plVar21 + 1) {
        plVar3 = (longlong *)*plVar21;
        if ((plVar3 != (longlong *)0x0) &&
           (cVar6 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar6 != '\0')) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          if (puVar5 == (undefined4 *)0x0) {
            uVar9 = 0x14000;
          }
          else {
            uVar9 = *puVar5;
          }
          plVar20 = (longlong *)FUN_140011050(0x1434c8620,uVar9,1);
          if (plVar20 != (longlong *)0x0) {
            *plVar20 = (longlong)plVar3;
          }
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
      }
      iVar11 = FUN_14175c040(sVar7,&puStack_60);
      puVar5 = puStack_58;
      if ((puStack_58 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        FUN_140015010(0x1434c8620,*puVar5);
        FUN_140015180(0x1434c8668,puVar5);
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
      }
    }
    iVar12 = FUN_1413537b0(8,param_3,plVar1);
    iVar13 = FUN_141397d50(plVar1,&plStack_70,plVar2,uVar22);
    uVar9 = FUN_1400e2640(*param_2);
    uVar14 = FUN_140125cd0(*param_2);
    uVar15 = FUN_141e3ce30(7,param_2,param_3);
    uVar16 = FUN_141e3ce30(2,param_2,param_3);
    uVar17 = FUN_141e3ce30(8,param_2,param_3);
    uVar18 = FUN_141e3ce30(3,param_2,param_3);
    FUN_140755f70(param_1,0,uVar18,uVar14);
    FUN_140755f70(param_1,1,uVar15,uVar8);
    FUN_140755f70(param_1,2,uVar17,iVar12 + iVar13 + iVar11 + iVar10);
  }
  FUN_140755f70(param_1,3,uVar16,uVar9);
  return;
}

