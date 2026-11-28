
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_1412637a8(undefined8 *param_1)

{
  undefined8 uVar1;
  byte bVar2;
  ulonglong *puVar3;
  ulonglong *puVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong *puVar10;
  
  uVar7 = 0;
  puVar4 = *(ulonglong **)*param_1;
  if (puVar4 == (ulonglong *)0x0) {
LAB_1412637d5:
    uVar1 = 0xffffffff;
  }
  else {
    bVar2 = (byte)_DAT_142c03448 & 0x3f;
    uVar6 = (*puVar4 ^ _DAT_142c03448) >> bVar2 | (*puVar4 ^ _DAT_142c03448) << 0x40 - bVar2;
    puVar10 = (ulonglong *)
              ((puVar4[1] ^ _DAT_142c03448) >> bVar2 | (puVar4[1] ^ _DAT_142c03448) << 0x40 - bVar2)
    ;
    puVar4 = (ulonglong *)
             ((puVar4[2] ^ _DAT_142c03448) >> bVar2 | (puVar4[2] ^ _DAT_142c03448) << 0x40 - bVar2);
    if (puVar10 == puVar4) {
      uVar5 = (longlong)((longlong)puVar4 - uVar6) >> 3;
      uVar8 = uVar5;
      if (0x200 < uVar5) {
        uVar8 = 0x200;
      }
      uVar9 = uVar8 + uVar5;
      if (uVar8 + uVar5 == 0) {
        uVar9 = 0x20;
      }
      if (uVar9 < uVar5) {
LAB_14126385c:
        uVar9 = uVar5 + 4;
        uVar8 = func_0x00014126e668(uVar6,uVar9,8);
        FUN_1412655e0(0);
        if (uVar8 == 0) goto LAB_1412637d5;
      }
      else {
        uVar8 = func_0x00014126e668(uVar6,uVar9,8);
        FUN_1412655e0(0);
        if (uVar8 == 0) goto LAB_14126385c;
      }
      uVar6 = uVar8;
      puVar10 = (ulonglong *)(uVar6 + uVar5 * 8);
      puVar4 = (ulonglong *)(uVar6 + uVar9 * 8);
      bVar2 = -((byte)_DAT_142c03448 & 0x3f) & 0x3f;
      uVar5 = (0UL >> bVar2 | 0L << 0x40 - bVar2) ^ _DAT_142c03448;
      uVar8 = (ulonglong)((longlong)puVar4 + (7 - (longlong)puVar10)) >> 3;
      if (puVar4 < puVar10) {
        uVar8 = uVar7;
      }
      puVar3 = puVar10;
      if (uVar8 != 0) {
        do {
          uVar7 = uVar7 + 1;
          *puVar3 = uVar5;
          puVar3 = puVar3 + 1;
        } while (uVar7 != uVar8);
      }
    }
    bVar2 = -((byte)_DAT_142c03448 & 0x3f) & 0x3f;
    *puVar10 = (*(ulonglong *)param_1[1] >> bVar2 | *(ulonglong *)param_1[1] << 0x40 - bVar2) ^
               _DAT_142c03448;
    bVar2 = -((byte)_DAT_142c03448 & 0x3f) & 0x3f;
    **(ulonglong **)*param_1 = (uVar6 >> bVar2 | uVar6 << 0x40 - bVar2) ^ _DAT_142c03448;
    bVar2 = -((byte)_DAT_142c03448 & 0x3f) & 0x3f;
    *(ulonglong *)(*(longlong *)*param_1 + 8) =
         ((ulonglong)(puVar10 + 1) >> bVar2 | (longlong)(puVar10 + 1) << 0x40 - bVar2) ^
         _DAT_142c03448;
    bVar2 = 0x40 - ((byte)_DAT_142c03448 & 0x3f) & 0x3f;
    uVar1 = 0;
    *(ulonglong *)(*(longlong *)*param_1 + 0x10) =
         ((ulonglong)puVar4 >> bVar2 | (longlong)puVar4 << 0x40 - bVar2) ^ _DAT_142c03448;
  }
  return uVar1;
}

