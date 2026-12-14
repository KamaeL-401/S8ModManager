
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e483e0(longlong param_1)

{
  short sVar1;
  ushort uVar2;
  short *psVar3;
  short *psVar4;
  uint uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined1 *puVar9;
  longlong lVar10;
  undefined1 auStack_878 [32];
  undefined8 uStack_858;
  undefined8 uStack_848;
  undefined8 auStack_838 [3];
  ushort auStack_820 [4];
  short asStack_818 [256];
  undefined1 auStack_618 [1536];
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_878;
  FUN_141720240(&DAT_142c64650);
  DAT_142c671ac = *(undefined1 *)(param_1 + 8);
  _DAT_142c671ad = 0;
  FUN_14124e4c0(asStack_818,0,0x200);
  psVar4 = (short *)(**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x1d5a1);
  FUN_140014c70();
  uVar5 = 0;
  if (psVar4 != (short *)0x0) {
    sVar1 = *psVar4;
    psVar3 = psVar4;
    uVar5 = 0;
    while (sVar1 != 0) {
      psVar3 = psVar3 + 1;
      uVar5 = uVar5 + 1;
      sVar1 = *psVar3;
    }
  }
  uVar7 = (ulonglong)uVar5 + 1;
  if (uVar7 < 0x101) {
    if (uVar7 == 0) goto LAB_141e484b5;
  }
  else {
    uVar7 = 0x100;
  }
  lVar10 = (longlong)asStack_818 - (longlong)psVar4;
  uVar5 = 0;
  do {
    uVar5 = uVar5 + 1;
    *(short *)(lVar10 + (longlong)psVar4) = *psVar4;
    psVar4 = psVar4 + 1;
  } while (uVar5 < uVar7);
LAB_141e484b5:
  auStack_820[0] = 0xcb7;
  auStack_820[1] = 0xcb8;
  auStack_820[2] = 0xcb9;
  FUN_14124e4c0(auStack_618,0,0x600);
  puVar9 = auStack_618;
  auStack_838[0] = 0;
  uVar7 = 0;
  auStack_838[1] = 0;
  auStack_838[2] = 0;
  do {
    uVar2 = auStack_820[uVar7];
    auStack_838[uVar7] = puVar9;
    psVar4 = _DAT_142c0a268;
    if ((((uVar2 < 0xd8e) && (*(char *)(_DAT_142c643a0 + 0xc) == '\x01')) && (_DAT_142c643a0 != 0))
       && (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      psVar4 = (short *)((ulonglong)
                         *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * (ulonglong)uVar2 +
                                   _DAT_142c643a0 + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10)) +
                         _DAT_142c643a0 + (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10));
    }
    FUN_140014c70();
    uVar8 = 0;
    if (psVar4 != (short *)0x0) {
      sVar1 = *psVar4;
      psVar3 = psVar4;
      while (sVar1 != 0) {
        psVar3 = psVar3 + 1;
        uVar8 = (ulonglong)((int)uVar8 + 1);
        sVar1 = *psVar3;
      }
    }
    uVar8 = uVar8 + 1;
    if (uVar8 < 0x101) {
      if (uVar8 != 0) goto LAB_141e4858a;
    }
    else {
      uVar8 = 0x100;
LAB_141e4858a:
      lVar10 = (longlong)puVar9 - (longlong)psVar4;
      uVar6 = 0;
      do {
        uVar6 = (ulonglong)((int)uVar6 + 1);
        *(short *)(lVar10 + (longlong)psVar4) = *psVar4;
        psVar4 = psVar4 + 1;
      } while (uVar6 < uVar8);
    }
    uVar7 = uVar7 + 1;
    puVar9 = puVar9 + 0x200;
    if (2 < uVar7) {
      uStack_848 = 0;
      uStack_858 = 0;
      FUN_1417d8a00(auStack_838,3,asStack_818);
      FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_878);
      return;
    }
  } while( true );
}

