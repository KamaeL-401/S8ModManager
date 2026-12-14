
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ed2d40(longlong param_1,byte param_2)

{
  longlong lVar1;
  uint uVar2;
  uint *puVar3;
  longlong *plVar4;
  uint uVar5;
  longlong lVar6;
  longlong lVar7;
  
  uVar5 = 0;
  lVar7 = 0;
  lVar6 = _DAT_1434c8630;
  do {
    puVar3 = *(uint **)(param_1 + 0x10 + lVar7 * 0x10);
    if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141ed2d8f:
      plVar4 = (longlong *)0x0;
    }
    else {
      uVar2 = *puVar3;
      if ((lVar6 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141ed2d8f;
      plVar4 = *(longlong **)(lVar6 + (ulonglong)uVar2 * 8);
    }
    if (plVar4 != (longlong *)0x0) {
      do {
        *(uint *)(*plVar4 + 0x40) = *(uint *)(*plVar4 + 0x40) & 0xffffbfff | (uint)param_2 << 0xe;
        plVar4 = (longlong *)plVar4[1];
        lVar6 = _DAT_1434c8630;
      } while (plVar4 != (longlong *)0x0);
    }
    puVar3 = *(uint **)(param_1 + 0x1b0 + lVar7 * 0x10);
    if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141ed2dec:
      plVar4 = (longlong *)0x0;
    }
    else {
      uVar2 = *puVar3;
      if ((lVar6 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141ed2dec;
      plVar4 = *(longlong **)(lVar6 + (ulonglong)uVar2 * 8);
    }
    if (plVar4 != (longlong *)0x0) {
      do {
        *(uint *)(*plVar4 + 0x40) = *(uint *)(*plVar4 + 0x40) & 0xffffbfff | (uint)param_2 << 0xe;
        plVar4 = (longlong *)plVar4[1];
        lVar6 = _DAT_1434c8630;
      } while (plVar4 != (longlong *)0x0);
    }
    puVar3 = *(uint **)(param_1 + 0x350 + lVar7 * 0x10);
    if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141ed2e4c:
      plVar4 = (longlong *)0x0;
    }
    else {
      uVar2 = *puVar3;
      if ((lVar6 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141ed2e4c;
      plVar4 = *(longlong **)(lVar6 + (ulonglong)uVar2 * 8);
    }
    if (plVar4 != (longlong *)0x0) {
      do {
        *(uint *)(*plVar4 + 0x40) = *(uint *)(*plVar4 + 0x40) & 0xffffbfff | (uint)param_2 << 0xe;
        plVar4 = (longlong *)plVar4[1];
        lVar6 = _DAT_1434c8630;
      } while (plVar4 != (longlong *)0x0);
    }
    lVar1 = lVar7 + 1;
    puVar3 = *(uint **)(param_1 + 0x10 + lVar1 * 0x10);
    if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141ed2eb0:
      plVar4 = (longlong *)0x0;
    }
    else {
      uVar2 = *puVar3;
      if ((lVar6 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141ed2eb0;
      plVar4 = *(longlong **)(lVar6 + (ulonglong)uVar2 * 8);
    }
    if (plVar4 != (longlong *)0x0) {
      do {
        *(uint *)(*plVar4 + 0x40) = *(uint *)(*plVar4 + 0x40) & 0xffffbfff | (uint)param_2 << 0xe;
        plVar4 = (longlong *)plVar4[1];
        lVar6 = _DAT_1434c8630;
      } while (plVar4 != (longlong *)0x0);
    }
    puVar3 = *(uint **)(param_1 + 0x1b0 + lVar1 * 0x10);
    if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141ed2f0c:
      plVar4 = (longlong *)0x0;
    }
    else {
      uVar2 = *puVar3;
      if ((lVar6 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141ed2f0c;
      plVar4 = *(longlong **)(lVar6 + (ulonglong)uVar2 * 8);
    }
    if (plVar4 != (longlong *)0x0) {
      do {
        *(uint *)(*plVar4 + 0x40) = *(uint *)(*plVar4 + 0x40) & 0xffffbfff | (uint)param_2 << 0xe;
        plVar4 = (longlong *)plVar4[1];
        lVar6 = _DAT_1434c8630;
      } while (plVar4 != (longlong *)0x0);
    }
    puVar3 = *(uint **)(param_1 + 0x350 + lVar1 * 0x10);
    if ((puVar3 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141ed2f6c:
      plVar4 = (longlong *)0x0;
    }
    else {
      uVar2 = *puVar3;
      if ((lVar6 == 0) || (_DAT_1434c8660 <= uVar2)) goto LAB_141ed2f6c;
      plVar4 = *(longlong **)(lVar6 + (ulonglong)uVar2 * 8);
    }
    if (plVar4 != (longlong *)0x0) {
      do {
        *(uint *)(*plVar4 + 0x40) = *(uint *)(*plVar4 + 0x40) & 0xffffbfff | (uint)param_2 << 0xe;
        plVar4 = (longlong *)plVar4[1];
        lVar6 = _DAT_1434c8630;
      } while (plVar4 != (longlong *)0x0);
    }
    uVar5 = uVar5 + 2;
    lVar7 = lVar7 + 2;
    if (0x19 < uVar5) {
      return;
    }
  } while( true );
}

