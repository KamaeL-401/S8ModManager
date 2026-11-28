
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1419e3f80(longlong param_1)

{
  longlong lVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  undefined4 uVar8;
  longlong lVar9;
  uint uVar10;
  undefined1 auStack_258 [32];
  uint uStack_238;
  undefined1 auStack_228 [512];
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_258;
  if ((*(int *)(*(longlong *)(param_1 + 0x238) + 0x20) - 1U & 0xfffffffd) == 0) {
    iVar2 = FUN_141899240();
    iVar3 = FUN_14189c5e0(*(undefined8 *)(param_1 + 0x238));
    uVar5 = FUN_1417f4470();
    uVar5 = FUN_140014490(uVar5);
    uVar6 = FUN_140014c70();
    uStack_238 = iVar2;
    FUN_140014c50(uVar6,uVar5,0x2000,&UNK_1420a6e3c);
    lVar1 = param_1 + 0x140;
    FUN_141d17190(lVar1,0x12,uVar5,1);
    uVar5 = FUN_141d1c620(iVar2 - iVar3);
    uVar8 = 9;
    if (iVar3 == 0) {
      uVar8 = 1;
    }
    FUN_141d17190(lVar1,0x14,uVar5,1);
    FUN_141d17280(lVar1,0x14,uVar8);
    iVar2 = FUN_1418991b0(*(undefined8 *)(param_1 + 0x238));
    uVar5 = *(undefined8 *)(param_1 + 0x238);
    uVar4 = FUN_1418991b0(uVar5);
    uVar10 = 0;
    if (uVar4 != 0) {
      uVar7 = FUN_141899240(uVar5);
      uVar10 = (uint)((uVar7 & 0xffffffff) / (ulonglong)uVar4);
      if (0x1e < uVar10) {
        uVar10 = 0x1e;
      }
    }
    lVar9 = _DAT_142c0a268;
    if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
       (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
      lVar9 = (ulonglong)
              *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0x244 +
                        (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0;
    }
    uVar5 = FUN_140014c70();
    uStack_238 = uVar10;
    FUN_140014c50(uVar5,auStack_228,0x2000,lVar9);
    if ((uVar10 < 0x1e) && (iVar2 != 0)) {
      FUN_141d17190(lVar1,0x54,auStack_228,1);
      uVar5 = 9;
    }
    else {
      FUN_141d17190(lVar1,0x54,auStack_228,1);
      uVar5 = 1;
    }
    FUN_141d17280(lVar1,0x54,uVar5);
  }
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_258);
  return;
}

