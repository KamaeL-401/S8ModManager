
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_14175c760(longlong *param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  code *pcVar4;
  float fVar5;
  float fVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  longlong lVar15;
  ulonglong uVar16;
  int iVar17;
  longlong *plVar18;
  uint uVar19;
  longlong *plVar20;
  float fVar21;
  
  if ((param_1 != (longlong *)0x0) && (cVar7 = (**(code **)(*param_1 + 0x48))(), cVar7 != '\0')) {
    bVar1 = *(byte *)((longlong)param_1 + 0x119);
    lVar15 = FUN_140685840();
    fVar6 = _DAT_1427aace8;
    fVar5 = _DAT_1427aa48c;
    fVar21 = (float)*(byte *)((longlong)param_1 + 0xaa) *
             (_DAT_1427aace8 - (float)*(int *)(lVar15 + 0x2d90) * (float)bVar1) * _DAT_1427aa48c;
    iVar8 = FUN_141795f20(param_1,1,0,0);
    iVar9 = FUN_14175c360(param_1,1,0);
    iVar10 = FUN_14175c6a0(param_1,1);
    iVar11 = FUN_14175c1b0(param_1);
    bVar1 = *(byte *)((longlong)param_1 + 0x119);
    iVar8 = iVar10 + iVar11 + iVar9 + iVar8 + (int)fVar21;
    if (iVar8 < 2) {
      iVar8 = 1;
    }
    lVar15 = FUN_140685840();
    iVar9 = *(int *)(lVar15 + 0x2d90);
    bVar2 = *(byte *)((longlong)param_1 + 0xab);
    iVar10 = FUN_141795f20(param_1,2,0,0);
    iVar11 = FUN_14175c360(param_1,2,0);
    iVar12 = FUN_14175c6a0(param_1,2);
    bVar3 = *(byte *)((longlong)param_1 + 0x119);
    iVar10 = iVar11 + iVar12 + (int)((float)bVar2 * (fVar6 - (float)iVar9 * (float)bVar1) * fVar5) +
             iVar10;
    if (iVar10 < 2) {
      iVar10 = 1;
    }
    lVar15 = FUN_140685840();
    iVar9 = *(int *)(lVar15 + 0x2d90);
    bVar1 = *(byte *)((longlong)param_1 + 0xac);
    iVar11 = FUN_141795f20(param_1,3,0,0);
    iVar12 = FUN_14175c360(param_1,3,0);
    iVar13 = FUN_14175c6a0(param_1,3);
    bVar2 = *(byte *)((longlong)param_1 + 0x119);
    iVar11 = iVar12 + iVar13 + (int)((float)bVar1 * (fVar6 - (float)iVar9 * (float)bVar3) * fVar5) +
             iVar11;
    if (iVar11 < 2) {
      iVar11 = 1;
    }
    lVar15 = FUN_140685840();
    iVar9 = *(int *)(lVar15 + 0x2d90);
    bVar1 = *(byte *)((longlong)param_1 + 0xad);
    iVar12 = FUN_141795f20(param_1,4,0,0);
    iVar13 = FUN_14175c360(param_1,4,0);
    iVar14 = FUN_14175c6a0(param_1,4);
    iVar12 = iVar13 + iVar14 + (int)((float)bVar1 * (fVar6 - (float)iVar9 * (float)bVar2) * fVar5) +
             iVar12;
    if (iVar12 < 2) {
      iVar12 = 1;
    }
    iVar17 = 7 - (uint)*(byte *)((longlong)param_1 + 0x119);
    lVar15 = FUN_140685840();
    iVar9 = *(int *)(lVar15 + 0x94);
    lVar15 = FUN_140685840();
    iVar13 = *(int *)(lVar15 + 0x98);
    lVar15 = FUN_140685840();
    iVar14 = *(int *)(lVar15 + 0x9c);
    if (*(int *)(lVar15 + 0x9c) == 0) {
      iVar14 = 1;
    }
    iVar12 = iVar8 + iVar10 + iVar11 + iVar12;
    iVar8 = 1;
    if (1 < iVar12) {
      iVar8 = iVar12;
    }
    iVar14 = (((iVar8 * iVar17) / 7) * iVar13) / iVar14;
    iVar9 = (iVar9 * iVar17) / 7 + ((int)((iVar14 >> 0x1f & 3U) + iVar14) >> 2);
    cVar7 = (**(code **)(*param_1 + 0x48))(param_1);
    iVar8 = 0;
    if ((cVar7 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
      uVar19 = 1;
      plVar18 = (longlong *)0x0;
      do {
        iVar10 = FUN_1417abbf0(uVar19 & 0xffff);
        if (iVar10 != 0) {
          plVar20 = (longlong *)0x0;
          if ((ushort)((short)uVar19 - 1U) < 500) {
            if (500 < (ulonglong)(uVar19 & 0xffff)) {
              FUN_140584f70();
              pcVar4 = (code *)swi(3);
              uVar16 = (*pcVar4)();
              return uVar16;
            }
            plVar20 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)(uVar19 & 0xffff) * 8);
          }
          cVar7 = (**(code **)(*plVar20 + 0x48))(plVar20);
          if (cVar7 != '\0') {
            if (*(char *)((longlong)plVar20 + 0xe) == '\x04') {
              plVar18 = (longlong *)
                        (ulonglong)((int)plVar18 + (uint)*(ushort *)((longlong)plVar20 + 0x12));
            }
            if (*(char *)((longlong)plVar20 + 0x14) == '\x04') {
              plVar18 = (longlong *)(ulonglong)((int)plVar18 + (uint)*(ushort *)(plVar20 + 3));
            }
            if (*(char *)((longlong)plVar20 + 0x1a) == '\x04') {
              plVar18 = (longlong *)
                        (ulonglong)((int)plVar18 + (uint)*(ushort *)((longlong)plVar20 + 0x1e));
            }
          }
        }
        uVar19 = uVar19 + 1;
      } while (uVar19 != 0x1f5);
      lVar15 = FUN_140685840();
      iVar9 = iVar9 + (uint)*(byte *)(_DAT_142e98bc8 + 0x7228) +
              *(int *)(lVar15 + 0x2e90) * (int)plVar18;
    }
    iVar10 = FUN_1417aad60(param_1,0x45);
    if (iVar10 != 0) {
      lVar15 = FUN_140685840();
      iVar8 = *(int *)(lVar15 + 0x2e94);
    }
    uVar19 = 1;
    if (1 < iVar8 + iVar9) {
      uVar19 = iVar8 + iVar9;
    }
    return (ulonglong)uVar19;
  }
  return 0;
}

