
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141ee43e0(undefined4 param_1)

{
  short *psVar1;
  char *pcVar2;
  longlong lVar3;
  undefined8 uVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 uVar7;
  uint uVar8;
  undefined8 in_RCX;
  ulonglong uVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  bool bVar15;
  undefined4 extraout_XMM0_Da;
  undefined1 auStack_868 [32];
  longlong lStack_848;
  undefined8 uStack_82a;
  undefined2 auStack_810 [1012];
  ulonglong uStack_28;
  
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_868;
  uVar9 = 0;
  iVar14 = 0;
  uVar7 = *(undefined8 *)(_DAT_142e99c98 + 400);
  iVar12 = 1;
  do {
    pcVar2 = &UNK_1420dec70 + uVar9;
    if (*pcVar2 == '\0') break;
    iVar12 = iVar12 * 0x1f;
    uVar8 = (int)uVar9 + 1;
    uVar9 = (ulonglong)uVar8;
    iVar14 = iVar14 + *pcVar2 * iVar12;
  } while (uVar8 != 0xffffffff);
  uVar9 = 0;
  iVar12 = 0;
  iVar13 = 1;
  do {
    pcVar2 = &UNK_1420dec28 + uVar9;
    if (*pcVar2 == '\0') break;
    iVar13 = iVar13 * 0x1f;
    uVar8 = (int)uVar9 + 1;
    uVar9 = (ulonglong)uVar8;
    iVar12 = iVar12 + *pcVar2 * iVar13;
  } while (uVar8 != 0xffffffff);
  bVar15 = _DAT_143b93050 == 0;
  _DAT_143b93050 = (uint)bVar15;
  if (_DAT_143b93050 != 0) {
    iVar12 = iVar14;
  }
  if (*(longlong *)((ulonglong)bVar15 * 8 + 0x142ea6828) == 0) {
    uVar4 = FUN_141804e30(uVar7,0,iVar12);
    *(undefined8 *)((longlong)(int)_DAT_143b93050 * 8 + 0x142ea6828) = uVar4;
    param_1 = FUN_141804db0(uVar7);
  }
  bVar15 = false;
  lVar5 = FUN_14076bdd0(param_1,uVar7,0xe17f5c21);
  if (lVar5 != 0) {
    lVar3 = *(longlong *)(lVar5 + 0x20);
    if ((lVar3 != 0) && (lVar6 = FUN_14076bdd0(extraout_XMM0_Da,uVar7,iVar12), lVar6 != 0)) {
      FUN_140c84fa0(lVar3);
      *(undefined4 *)(lVar3 + 0x19cc) = 0xfffffffd;
      FUN_14012c590(lVar6,0,uVar7);
      bVar15 = true;
    }
    FUN_14012c590(lVar5,0,uVar7);
    if (bVar15) goto LAB_141ee46f8;
  }
  if ((_DAT_142ea6688 == 0) && (_DAT_142ea6688 = 1, _DAT_142ea6690 == 0)) {
    FUN_14124e4c0((longlong)&uStack_82a + 2,0,0x800);
    lStack_848 = (longlong)&uStack_82a + 2;
    iVar12 = SHGetFolderPathW(0,5,0);
    if (-1 < iVar12) {
      puVar11 = &uStack_82a;
      do {
        psVar1 = (short *)((longlong)puVar11 + 2);
        puVar11 = (undefined8 *)((longlong)puVar11 + 2);
      } while (*psVar1 != 0);
      *(undefined4 *)puVar11 = _DAT_142009284;
      puVar11 = &uStack_82a;
      do {
        puVar10 = puVar11;
        puVar11 = (undefined8 *)((longlong)puVar10 + 2);
      } while (*(short *)((longlong)puVar10 + 2) != 0);
      *(undefined8 *)((longlong)puVar10 + 2) = _DAT_1420a6da0;
      *(undefined8 *)((longlong)puVar10 + 10) = _UNK_1420a6da8;
      *(undefined4 *)((longlong)puVar10 + 0x12) = _DAT_1420a6db0;
      puVar11 = &uStack_82a;
      do {
        psVar1 = (short *)((longlong)puVar11 + 2);
        puVar11 = (undefined8 *)((longlong)puVar11 + 2);
      } while (*psVar1 != 0);
      *(undefined4 *)puVar11 = _DAT_142009244;
      puVar11 = &uStack_82a;
      do {
        puVar10 = puVar11;
        puVar11 = (undefined8 *)((longlong)puVar10 + 2);
      } while (*(short *)((longlong)puVar10 + 2) != 0);
      *(undefined8 *)((longlong)puVar10 + 2) = _DAT_1420a6e28;
      *(undefined4 *)((longlong)puVar10 + 10) = _DAT_1420a6e30;
      puVar11 = &uStack_82a;
      do {
        psVar1 = (short *)((longlong)puVar11 + 2);
        puVar11 = (undefined8 *)((longlong)puVar11 + 2);
      } while (*psVar1 != 0);
      *(undefined4 *)puVar11 = _DAT_1420092d4;
      puVar11 = &uStack_82a;
      do {
        puVar10 = puVar11;
        puVar11 = (undefined8 *)((longlong)puVar10 + 2);
      } while (*(short *)((longlong)puVar10 + 2) != 0);
      *(undefined4 *)((longlong)puVar10 + 2) = _DAT_1420a6e08;
      *(undefined4 *)((longlong)puVar10 + 6) = _UNK_1420a6e0c;
      *(undefined4 *)((longlong)puVar10 + 10) = _UNK_1420a6e10;
      *(undefined4 *)((longlong)puVar10 + 0xe) = _UNK_1420a6e14;
      _DAT_142ea6690 = 0;
      *(undefined8 *)((longlong)puVar10 + 0x12) = _DAT_1420a6e18;
      *(undefined2 *)((longlong)puVar10 + 0x1a) = _DAT_1420a6e20;
      _DAT_142ea6690 = func_0x00014125da88((longlong)&uStack_82a + 2,&UNK_1420a6de0);
    }
  }
  uVar7 = FUN_141eeecd0(in_RCX);
  FUN_141d1b340(0x142c778b8,&UNK_1420dec00,uVar7);
  FUN_141ee42b0(in_RCX);
LAB_141ee46f8:
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_868);
  return;
}

