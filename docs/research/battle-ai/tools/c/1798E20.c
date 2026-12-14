
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_141798e20(longlong *param_1,char param_2)

{
  byte bVar1;
  code *pcVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  longlong lVar6;
  ulonglong uVar7;
  uint uVar8;
  int iVar9;
  longlong *plVar10;
  uint uVar11;
  float fVar12;
  
  if ((param_1 != (longlong *)0x0) && (cVar3 = (**(code **)(*param_1 + 0x48))(), cVar3 != '\0')) {
    bVar1 = *(byte *)((longlong)param_1 + 0x26);
    lVar5 = FUN_140685840();
    lVar6 = FUN_140685840();
    if (param_2 == '\0') {
      fVar12 = ((float)bVar1 * (float)*(int *)(lVar5 + 0x37bc)) / (float)*(int *)(lVar6 + 0x37c0);
      if (fVar12 <= _DAT_142756574) {
        fVar12 = _DAT_142756574;
      }
      lVar5 = FUN_140685840();
      lVar6 = FUN_140685840();
      iVar9 = 0;
      uVar8 = 1;
      uVar11 = (uint)(((float)*(int *)(lVar5 + 0x37c4) * fVar12) / (float)*(int *)(lVar6 + 0x37c8));
      uVar7 = 1;
      do {
        iVar4 = FUN_1417abbf0(uVar7 & 0xffff);
        if (iVar4 != 0) {
          if ((ushort)((short)uVar7 - 1U) < 500) {
            if (500 < (uVar7 & 0xffff)) {
              FUN_140584f70();
              pcVar2 = (code *)swi(3);
              uVar7 = (*pcVar2)();
              return uVar7;
            }
            plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar7 & 0xffff) * 8);
          }
          else {
            plVar10 = (longlong *)0x0;
          }
          cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10);
          if (cVar3 != '\0') {
            if (*(char *)((longlong)plVar10 + 0xe) == '\x13') {
              iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar10 + 0x12);
            }
            if (*(char *)((longlong)plVar10 + 0x14) == '\x13') {
              iVar9 = iVar9 + (uint)*(ushort *)(plVar10 + 3);
            }
            if (*(char *)((longlong)plVar10 + 0x1a) == '\x13') {
              iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar10 + 0x1e);
            }
          }
        }
        uVar8 = uVar8 + 1;
        uVar7 = (ulonglong)uVar8;
      } while (uVar8 != 0x1f5);
      if (0 < iVar9) {
        lVar5 = FUN_140685840();
        uVar11 = (int)((*(int *)(lVar5 + 0x37d0) * iVar9 + 100) * uVar11) / 100;
      }
    }
    else {
      uVar8 = 1;
      iVar9 = 0;
      fVar12 = ((float)bVar1 * (float)*(int *)(lVar5 + 0x37bc)) / (float)*(int *)(lVar6 + 0x37c0);
      if (fVar12 <= _DAT_142756574) {
        fVar12 = _DAT_142756574;
      }
      uVar11 = (uint)fVar12;
      uVar7 = 1;
      do {
        iVar4 = FUN_1417abbf0(uVar7 & 0xffff);
        if (iVar4 != 0) {
          if ((ushort)((short)uVar7 - 1U) < 500) {
            if (500 < (uVar7 & 0xffff)) {
              FUN_140584f70();
              pcVar2 = (code *)swi(3);
              uVar7 = (*pcVar2)();
              return uVar7;
            }
            plVar10 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (uVar7 & 0xffff) * 8);
          }
          else {
            plVar10 = (longlong *)0x0;
          }
          cVar3 = (**(code **)(*plVar10 + 0x48))(plVar10);
          if (cVar3 != '\0') {
            if (*(char *)((longlong)plVar10 + 0xe) == '\x12') {
              iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar10 + 0x12);
            }
            if (*(char *)((longlong)plVar10 + 0x14) == '\x12') {
              iVar9 = iVar9 + (uint)*(ushort *)(plVar10 + 3);
            }
            if (*(char *)((longlong)plVar10 + 0x1a) == '\x12') {
              iVar9 = iVar9 + (uint)*(ushort *)((longlong)plVar10 + 0x1e);
            }
          }
        }
        uVar8 = uVar8 + 1;
        uVar7 = (ulonglong)uVar8;
      } while (uVar8 != 0x1f5);
      if (0 < iVar9) {
        lVar5 = FUN_140685840();
        uVar11 = (int)((100 - *(int *)(lVar5 + 0x37cc) * iVar9) * uVar11) / 100;
      }
    }
    return (ulonglong)uVar11;
  }
  return 0;
}

