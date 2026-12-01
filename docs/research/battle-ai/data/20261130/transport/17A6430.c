
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_1417a6430(longlong *param_1,int *param_2)

{
  longlong *plVar1;
  char cVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  undefined4 uVar10;
  longlong *plStack_b8;
  undefined4 uStack_b0;
  undefined1 uStack_ac;
  undefined *puStack_a8;
  longlong *plStack_a0;
  longlong *plStack_98;
  undefined *puStack_88;
  undefined1 auStack_68 [8];
  longlong *plStack_60;
  longlong *plStack_58;
  longlong *plStack_40;
  undefined8 uStack_28;
  
  uStack_28 = 0xfffffffffffffffe;
  uVar10 = 0;
  param_2[1] = 0;
  param_2[2] = 0;
  *param_2 = 0;
  uStack_b0 = 0;
  uStack_ac = 0;
  plStack_b8 = param_1;
  FUN_14177db80(&plStack_b8);
  iVar7 = 0;
  iVar4 = iVar7;
  if ((param_1 != (longlong *)0x0) &&
     (cVar2 = (**(code **)(*param_1 + 0x48))(param_1), cVar2 != '\0')) {
    iVar4 = FUN_1417a71b0(param_1,*(undefined2 *)((longlong)param_1 + 0xce),
                          *(undefined1 *)((longlong)param_1 + 0xde),1,0);
  }
  iVar5 = FUN_1417a52b0(*(undefined4 *)((longlong)param_1 + 0xc4));
  if (iVar4 < iVar5) {
    *param_2 = 0;
  }
  else {
    cVar2 = *(char *)((longlong)param_1 + 0x10a);
    if (cVar2 == '\0') {
      *param_2 = 0;
    }
    else if ((char)uStack_b0 == '\0') {
      if (uStack_b0._3_1_ == '\0') {
        if (cVar2 == '\x03') {
          lVar9 = FUN_140685840();
          lVar8 = FUN_140685840();
          uVar6 = *(int *)(lVar9 + 0x31a8) * 0x1e;
        }
        else if ((cVar2 == '\x01') || ((int)param_1[0x52] - 1U < 2)) {
          lVar9 = param_1[0x20];
          lVar8 = FUN_140685840();
          uVar6 = (int)lVar9 * 0x1e;
        }
        else {
          if (cVar2 != '\x02') goto LAB_1417a6592;
          lVar9 = FUN_140685840();
          iVar4 = *(int *)(lVar9 + 0x31b4);
          lVar9 = FUN_140685840();
          uVar6 = *(uint *)(lVar9 + 0x31b8);
          lVar9 = param_1[0x20];
          lVar8 = FUN_140685840();
          uVar6 = (uint)((int)lVar9 * iVar4 * 0x1e) / uVar6;
        }
        *param_2 = (int)param_1[0x18] - uVar6 / *(uint *)(lVar8 + 0x1a80);
      }
      else {
        *param_2 = 0;
      }
    }
    else {
      *param_2 = 0;
    }
LAB_1417a6592:
    iVar4 = *param_2;
    if (*param_2 < 1) {
      iVar4 = iVar7;
    }
    *param_2 = iVar4;
  }
  cVar2 = *(char *)((longlong)param_1 + 0x10b);
  if (cVar2 == '\0') {
    param_2[1] = 0;
  }
  else if (uStack_b0._2_1_ == '\0') {
    if (uStack_b0._3_1_ == '\0') {
      if (cVar2 == '\x03') {
        lVar9 = FUN_140685840();
        param_2[1] = *(int *)((longlong)param_1 + 0xc4) - *(int *)(lVar9 + 0x31a8);
      }
      else if ((cVar2 == '\x01') || ((int)param_1[0x52] - 1U < 2)) {
        param_2[1] = *(int *)((longlong)param_1 + 0xc4) - (int)param_1[0x20];
      }
      else if (cVar2 == '\x02') {
        lVar9 = FUN_140685840();
        iVar4 = *(int *)(lVar9 + 0x31bc);
        lVar9 = FUN_140685840();
        param_2[1] = *(int *)((longlong)param_1 + 0xc4) -
                     ((int)param_1[0x20] * iVar4) / *(int *)(lVar9 + 0x31c0);
      }
    }
    else {
      param_2[1] = 0;
    }
  }
  else {
    param_2[1] = 0;
  }
  iVar4 = param_2[1];
  if (param_2[1] < 1) {
    iVar4 = iVar7;
  }
  param_2[1] = iVar4;
  FUN_14170fb20(param_1,auStack_68,0);
  puStack_a8 = &UNK_142595610;
  puStack_88 = &UNK_142595610;
  iVar4 = iVar7;
  plStack_98 = plStack_58;
  plStack_a0 = plStack_60;
joined_r0x0001417a66b7:
  if (plStack_a0 != plStack_40) {
    plVar1 = (longlong *)*plStack_a0;
    if (((longlong *)plVar1[0x1e] == (longlong *)0x0) ||
       (cVar2 = (**(code **)(*(longlong *)plVar1[0x1e] + 0x48))(), cVar2 == '\0')) {
      uVar3 = 0;
    }
    else {
      cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1);
      if ((cVar2 == '\0') || (plVar1 != *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        uVar3 = *(ushort *)(plVar1[0x1e] + 0xe);
      }
      else {
        uVar3 = FUN_1417a6c50();
      }
    }
    iVar4 = iVar4 + (uint)uVar3;
    do {
      plStack_a0 = (longlong *)plStack_a0[1];
      if (plStack_a0 == plStack_98) break;
      cVar2 = (**(code **)(puStack_a8 + 8))(&puStack_a8);
    } while (cVar2 == '\0');
    goto joined_r0x0001417a66b7;
  }
  cVar2 = (**(code **)(*param_1 + 0x48))(param_1);
  iVar5 = iVar7;
  if (cVar2 != '\0') {
    iVar5 = FUN_1417a74b0(param_1,*(undefined2 *)((longlong)param_1 + 0xd2),1);
  }
  if (iVar5 < iVar4) {
    param_2[2] = 0;
    goto LAB_1417a6820;
  }
  cVar2 = *(char *)((longlong)param_1 + 0x109);
  if (cVar2 == '\0') {
    param_2[2] = 0;
  }
  else if (uStack_b0._1_1_ == '\0') {
    if (uStack_b0._3_1_ == '\0') {
      if (cVar2 == '\x03') {
        iVar4 = *(int *)((longlong)param_1 + 0xbc);
        lVar9 = FUN_140685840();
        iVar4 = iVar4 - *(int *)(lVar9 + 0x31c4);
        if (-1 < iVar4) {
          iVar7 = iVar4;
        }
        param_2[2] = iVar7;
      }
      else {
        if ((cVar2 == '\x01') || ((int)param_1[0x52] - 1U < 2)) {
          lVar9 = FUN_140685840();
          iVar4 = *(int *)((longlong)param_1 + 0xbc) - *(int *)(lVar9 + 0x31ac);
        }
        else {
          if (cVar2 != '\x02') goto LAB_1417a6812;
          lVar9 = FUN_140685840();
          iVar4 = *(int *)((longlong)param_1 + 0xbc) - *(int *)(lVar9 + 0x31b0);
        }
        param_2[2] = iVar4;
      }
    }
    else {
      param_2[2] = 0;
    }
  }
  else {
    param_2[2] = 0;
  }
LAB_1417a6812:
  iVar7 = param_2[2];
  if (param_2[2] < 1) {
    iVar7 = 0;
  }
  param_2[2] = iVar7;
LAB_1417a6820:
  if (((0 < *param_2) || (0 < iVar7)) || (0 < param_2[1])) {
    uVar10 = 1;
  }
  return uVar10;
}

