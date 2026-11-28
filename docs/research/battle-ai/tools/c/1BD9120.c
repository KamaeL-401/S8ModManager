
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bd9120(longlong param_1)

{
  uint *puVar1;
  byte bVar2;
  uint uVar3;
  longlong lVar4;
  char cVar5;
  undefined4 uVar6;
  longlong *plVar7;
  longlong lVar8;
  longlong *plVar9;
  longlong *plVar10;
  longlong *plVar11;
  undefined4 auStack_18 [2];
  undefined8 uStack_10;
  
  plVar10 = (longlong *)0x0;
  plVar11 = (longlong *)(*(longlong *)(param_1 + 0x480) * 0x60 + _DAT_1434c8748);
  plVar9 = plVar10;
  if ((*(uint **)(_DAT_142e98bc8 + 0x10) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar3 = **(uint **)(_DAT_142e98bc8 + 0x10);
    if ((_DAT_1434c8630 != 0) && (uVar3 < _DAT_1434c8660)) {
      plVar9 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar3 * 8);
    }
  }
  for (; plVar9 != (longlong *)0x0; plVar9 = (longlong *)plVar9[1]) {
    plVar7 = (longlong *)*plVar9;
    if ((plVar7 != (longlong *)0x0) &&
       (cVar5 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar5 != '\0')) {
      bVar2 = *(byte *)(plVar7 + 1);
      lVar4 = *(longlong *)(*(longlong *)(param_1 + 0x488) + 0x1a8);
      if (plVar7 == (longlong *)plVar11[4]) {
        if ((byte)(bVar2 - 1) < 0x33) {
          puVar1 = (uint *)(*(longlong *)(lVar4 + 0x2f0 + (ulonglong)bVar2 * 8) + 0x40);
          *puVar1 = *puVar1 | 0x80;
        }
        else {
          uRam0000000000000040 = uRam0000000000000040 | 0x80;
        }
      }
      else {
        plVar7 = plVar10;
        if ((byte)(bVar2 - 1) < 0x33) {
          plVar7 = *(longlong **)(lVar4 + 0x2f0 + (ulonglong)bVar2 * 8);
        }
        *(uint *)(plVar7 + 8) = *(uint *)(plVar7 + 8) & 0xffffff7f;
      }
    }
  }
  lVar4 = *(longlong *)(param_1 + 0x488);
  if (((((plVar11 != (longlong *)0x0) && (*plVar11 != 0)) &&
       ((plVar11[1] != 0 || (plVar11[2] != 0)))) && (plVar11[4] != 0)) &&
     ((plVar11[3] != 0 || ((int)plVar11[6] != 0)))) {
    lVar8 = FUN_140014ed0();
    auStack_18[0] = 0x37;
    uStack_10 = 0;
    plVar9 = (longlong *)
             (**(code **)(**(longlong **)(lVar8 + 0x28) + 0x28))
                       (*(longlong **)(lVar8 + 0x28),0x60,auStack_18);
    if (plVar9 != (longlong *)0x0) {
      lVar8 = plVar11[1];
      *plVar9 = *plVar11;
      plVar9[1] = lVar8;
      lVar8 = plVar11[3];
      plVar9[2] = plVar11[2];
      plVar9[3] = lVar8;
      lVar8 = plVar11[5];
      plVar9[4] = plVar11[4];
      plVar9[5] = lVar8;
      lVar8 = plVar11[7];
      plVar9[6] = plVar11[6];
      plVar9[7] = lVar8;
      lVar8 = plVar11[9];
      plVar9[8] = plVar11[8];
      plVar9[9] = lVar8;
      lVar8 = plVar11[0xb];
      plVar9[10] = plVar11[10];
      plVar9[0xb] = lVar8;
      plVar10 = plVar9;
    }
    *(longlong **)(lVar4 + 0x368) = plVar10;
    if (plVar10[1] == 0) {
      uVar6 = 0xc;
      if (plVar10[3] != 0) {
        uVar6 = 6;
      }
      *(undefined4 *)(lVar4 + 0x364) = uVar6;
    }
    else {
      *(undefined4 *)(lVar4 + 0x364) = 2;
    }
  }
  *(undefined4 *)(param_1 + 0x478) = 4;
  return;
}

