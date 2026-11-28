
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1415fff80(longlong param_1)

{
  longlong lVar1;
  longlong lVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined1 uVar6;
  uint uVar7;
  longlong *plVar8;
  
  lVar1 = *(longlong *)(param_1 + 0x1d8);
  if ((((lVar1 != 0) && (*(longlong *)(param_1 + 0x1e0) != 0)) &&
      (plVar8 = *(longlong **)(_DAT_142e98bc8 + 0xe0), plVar8 != (longlong *)0x0)) &&
     (cVar3 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar3 != '\0')) {
    plVar8 = (longlong *)plVar8[2];
    if ((plVar8 == (longlong *)0x0) ||
       (cVar3 = (**(code **)(*plVar8 + 0x48))(plVar8), cVar3 == '\0')) {
      uVar6 = 0;
    }
    else {
      uVar6 = (undefined1)plVar8[1];
    }
    lVar2 = _DAT_142e98bc8;
    plVar8 = (longlong *)(lVar1 + 0x1a0);
    uVar7 = 0;
    do {
      lVar1 = *plVar8;
      if (((lVar1 != 0) && (*(ushort *)(lVar1 + 0x288) < 0xa6)) &&
         ((*(byte *)(lVar1 + 0x40) & 4) != 0)) {
        uVar4 = func_0x000141821050();
        bVar5 = func_0x000141821550(uVar4,uVar6);
        if ((bVar5 < 0x24) &&
           ((*(byte *)((ulonglong)(bVar5 >> 3) + 0x1ecfaa + lVar2) & '\x01' << (bVar5 & 7)) != 0)) {
          lVar1 = *(longlong *)(param_1 + 0x1e0);
          if (*(char *)(lVar1 + 0x2b4) != '\0') {
            return;
          }
          *(undefined1 *)(lVar1 + 0x2b4) = 1;
          *(undefined4 *)(lVar1 + 0x2b8) = 2;
          *(undefined1 *)(*(longlong *)(lVar1 + 0x1e8) + 0x1a1) = 0;
          *(undefined1 *)(*(longlong *)(lVar1 + 0x1e8) + 0x1a2) = 0;
          return;
        }
      }
      uVar7 = uVar7 + 1;
      plVar8 = plVar8 + 1;
    } while (uVar7 < 8);
  }
  return;
}

