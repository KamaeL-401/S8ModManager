
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141bdc950(longlong param_1)

{
  int *piVar1;
  longlong lVar2;
  char cVar3;
  byte bVar4;
  undefined4 uVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 uVar8;
  uint uVar9;
  int iVar10;
  undefined1 auStackX_10 [8];
  undefined4 auStackX_18 [4];
  undefined4 auStack_88 [2];
  undefined4 *puStack_80;
  undefined4 uStack_78;
  undefined *puStack_70;
  longlong lStack_68;
  undefined **ppuStack_38;
  
  FUN_141bda0c0();
  iVar10 = (*(uint *)(_DAT_142e98bc8 + 0x72d0) >> 0x10 & 0xff) - 1;
  if ((iVar10 + (iVar10 / 3 + (iVar10 >> 0x1f) +
                (int)(((longlong)iVar10 / 3 + ((longlong)iVar10 >> 0x3f) & 0xffffffffU) >> 0x1f)) *
                -3 == 2) && (*(int *)(_DAT_142e98bc8 + 0x1ed4ac) == 0)) {
    plVar6 = (longlong *)FUN_14000f740();
    FUN_141d0f360(plVar6);
    FUN_141d0f2d0(plVar6);
    piVar1 = (int *)(*plVar6 + 0x1c0);
    FUN_141629440(*plVar6,700,piVar1);
    *(uint *)(plVar6 + 1) = (uint)(*piVar1 == 0);
    auStackX_18[0] = 0;
    cVar3 = FUN_141c67f90();
    if (cVar3 == '\0') {
      lVar7 = FUN_14000f0b0();
      lVar7 = *(longlong *)(lVar7 + 0x48);
      if (lVar7 != 0) {
        puStack_80 = auStackX_18;
        auStack_88[0] = 700;
        puStack_70 = &UNK_1425c3930;
        ppuStack_38 = &puStack_70;
        uStack_78 = 0;
        lStack_68 = lVar7;
        uVar8 = FUN_14000f0b0();
        FUN_140127690(uVar8,&UNK_1425c3ad0,auStack_88,&puStack_70);
        lVar7 = *(longlong *)(lVar7 + 0x50);
        if (lVar7 != 0) {
          LOCK();
          *(undefined4 *)(lVar7 + 0x70) = 1;
          UNLOCK();
          SetEvent(*(undefined8 *)(lVar7 + 0x60));
          WaitForSingleObject(*(undefined8 *)(*(longlong *)(lVar7 + 8) + 0x20),0xffffffff);
        }
      }
    }
  }
  lVar7 = _DAT_142e98bc8;
  uVar9 = *(uint *)(_DAT_142e98bc8 + 0x72d0);
  bVar4 = (char)(uVar9 >> 0x10) + 1;
  auStackX_10[2] = bVar4;
  auStackX_10._0_2_ = (short)uVar9;
  if (0xc < bVar4) {
    auStackX_10._0_2_ = (short)uVar9 + 1;
    uVar9 = (uint)(ushort)auStackX_10._0_2_;
    bVar4 = 1;
    auStackX_10[2] = 1;
  }
  *(byte *)(_DAT_142e98bc8 + 0x72d2) = bVar4;
  *(short *)(lVar7 + 0x72d0) = (short)uVar9;
  iVar10 = (*(uint *)(lVar7 + 0x72d0) >> 0x10 & 0xff) - 1;
  iVar10 = iVar10 + (iVar10 / 3 + (iVar10 >> 0x1f) +
                    (int)(((longlong)iVar10 / 3 + ((longlong)iVar10 >> 0x3f) & 0xffffffffU) >> 0x1f)
                    ) * -3;
  if (iVar10 == 0) {
    *(undefined4 *)(param_1 + 0xaf4) = 0;
  }
  lVar2 = *(longlong *)(*(longlong *)(_DAT_142e99460 + 0x20) + 0x1a0);
  FUN_141671930(lVar2);
  if (*(longlong *)(lVar2 + 0x1a0) != 0) {
    FUN_14166edc0(*(longlong *)(lVar2 + 0x1a0),auStackX_10._0_3_);
  }
  if (*(longlong *)(lVar2 + 0x1a8) != 0) {
    FUN_14166edc0(*(longlong *)(lVar2 + 0x1a8),auStackX_10._0_3_);
  }
  *(undefined4 *)(lVar7 + 0xd0) = 0;
  if ((iVar10 != 0) || (uVar5 = 2, *(int *)(_DAT_142e98bc8 + 0x1ed4ac) != 0)) {
    uVar5 = 3;
  }
  *(undefined4 *)(lVar7 + 0xd0) = uVar5;
  FUN_14168ca70(_DAT_14350a4b8,0,5,0,1);
  if (*(longlong *)(_DAT_142e99460 + 0x28) != 0) {
    FUN_14163a170();
  }
  lVar7 = FUN_140685840();
  if (*(int *)(lVar7 + 0x8c) <= (int)(uVar9 & 0xffff)) {
    FUN_141720240(&DAT_142c64650);
    uVar8 = FUN_14171cec0(&DAT_142c64650,0x9c42);
    FUN_14000fd60(uVar8,1);
    lVar7 = FUN_14000f740();
    if ((*(int *)(lVar7 + 8) != 4) && (lVar7 = FUN_14000f740(), 1 < *(uint *)(lVar7 + 8))) {
      FUN_140127430(0xffffffff);
    }
    uVar8 = FUN_14000f0b0();
    FUN_1405fe9f0(uVar8,&UNK_1420a15f0);
    _DAT_143503b2c = 1;
    uVar8 = FUN_14000f0b0();
    FUN_140684660(uVar8,&UNK_1420a1600);
    if (_DAT_142e99c98 != 0) {
      *(undefined1 *)(_DAT_142e99c98 + 0x1ec) = 1;
    }
  }
  return;
}

