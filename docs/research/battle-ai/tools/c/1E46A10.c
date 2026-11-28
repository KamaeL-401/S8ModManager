
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141e46a10(longlong *param_1)

{
  char cVar1;
  uint uVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  uint uVar6;
  ulonglong uVar7;
  undefined1 auStack_28 [4];
  int iStack_24;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  undefined8 uStack_18;
  undefined2 uStack_10;
  undefined1 uStack_e;
  
  if ((param_1 != (longlong *)0x0) && (cVar1 = (**(code **)(*param_1 + 0x48))(), cVar1 != '\0')) {
    auStack_28[0] = 3;
    lVar3 = FUN_140685840();
    uStack_10 = 1;
    uStack_20 = 0;
    uStack_1c = 0;
    iStack_24 = *(undefined4 *)(lVar3 + 0x177c);
    uStack_18 = 0;
    uStack_e = 0;
    FUN_141783ca0(param_1);
    lVar3 = FUN_140685840();
    uVar7 = 1;
    if (*(int *)(lVar3 + 0x1780) < 2) {
      uVar5 = 1;
    }
    else {
      lVar3 = FUN_140685840();
      uVar5 = (ulonglong)*(uint *)(lVar3 + 0x1780);
    }
    uVar6 = (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                          *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc) +
            (uint)*(ushort *)(_DAT_142e98bc8 + 0x7358) + (uint)*(ushort *)((longlong)param_1 + 0xd6)
    ;
    uVar2 = (uVar6 & 0xf) + 1;
    uVar4 = (ulonglong)uVar2;
    if (uVar2 != 0) {
      do {
        uVar2 = uVar6 * 0x693d4b5 + 0xd6faaf49;
        uVar6 = uVar2 * 0x10000 | uVar2 >> 0x10;
        uVar4 = uVar4 - 1;
      } while (uVar4 != 0);
    }
    auStack_28[0] = 4;
    uStack_20 = 0;
    uStack_1c = 0;
    uStack_18 = 0;
    uVar2 = uVar6 * 0x41c64e6d + 0x3039;
    uStack_10 = 1;
    uStack_e = 0;
    iStack_24 = -((uVar2 * 0x10000 & 0x7fffffff | uVar2 >> 0x10) % 100 +
                 (int)(*(uint *)(param_1 + 0x1f) / uVar5));
    FUN_141783ca0(param_1,auStack_28);
    lVar3 = FUN_140685840();
    if (1 < *(int *)(lVar3 + 0x1784)) {
      lVar3 = FUN_140685840();
      uVar7 = (ulonglong)*(uint *)(lVar3 + 0x1784);
    }
    uVar6 = (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                          *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc) +
            (uint)*(ushort *)(_DAT_142e98bc8 + 0x7358) + *(int *)((longlong)param_1 + 0xc4);
    uVar2 = (uVar6 & 0xf) + 1;
    uVar5 = (ulonglong)uVar2;
    if (uVar2 != 0) {
      do {
        uVar2 = uVar6 * 0x693d4b5 + 0xd6faaf49;
        uVar6 = uVar2 * 0x10000 | uVar2 >> 0x10;
        uVar5 = uVar5 - 1;
      } while (uVar5 != 0);
    }
    uVar2 = uVar6 * 0x41c64e6d + 0x3039;
    FUN_1417b01f0(param_1,-((int)(*(uint *)(param_1 + 0x1f) / uVar7) +
                           (uVar2 * 0x10000 & 0x7fffffff | uVar2 >> 0x10) % 2000),0,0,1,1,0);
  }
  return;
}

