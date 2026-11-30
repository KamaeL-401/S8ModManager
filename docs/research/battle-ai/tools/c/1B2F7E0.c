
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b2f7e0(longlong param_1,longlong param_2)

{
  longlong lVar1;
  int iVar2;
  longlong lVar3;
  char cVar4;
  uint uVar5;
  byte bVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  uint uVar9;
  undefined4 uVar10;
  undefined8 uVar11;
  
  if (param_2 != 0) {
    iVar2 = *(int *)(param_2 + 0x88);
    FUN_141b39ff0();
    if (iVar2 - 5U < 2) {
      uVar11 = *(undefined8 *)(param_1 + 0x210);
      cVar4 = func_0x0001417ea420(uVar11,5);
      uVar8 = 0;
      uVar7 = uVar8;
      if ((ulonglong)(longlong)*(int *)(param_1 + 0x200) <
          (ulonglong)(*(longlong *)(param_1 + 0x1f0) - *(longlong *)(param_1 + 0x1e8) >> 2)) {
        uVar7 = (ulonglong)
                *(uint *)(*(longlong *)(param_1 + 0x1e8) + (longlong)*(int *)(param_1 + 0x200) * 4);
      }
      uVar9 = **(uint **)(param_1 + 0x218);
      if (uVar9 < 0x9a) {
        FUN_1417e7660(uVar11,uVar7,cVar4 == '\x04');
        uVar9 = **(uint **)(param_1 + 0x218);
      }
      if (uVar9 == 0x30) {
        cVar4 = func_0x0001417ea420(*(undefined8 *)(param_1 + 0x210),0x30);
        _DAT_142c0f01c = (uint)(cVar4 == '\x01');
        return;
      }
      if (uVar9 == 5) {
        cVar4 = '\0';
        if ((ulonglong)(longlong)*(int *)(param_1 + 0x200) <
            (ulonglong)(*(longlong *)(param_1 + 0x1f0) - *(longlong *)(param_1 + 0x1e8) >> 2)) {
          cVar4 = (char)*(undefined4 *)
                         (*(longlong *)(param_1 + 0x1e8) + (longlong)*(int *)(param_1 + 0x200) * 4);
        }
        uVar10 = 1;
        if (cVar4 == '\0') {
          lVar3 = *(longlong *)(param_1 + 0x210);
          do {
            uVar9 = (uint)uVar8;
            uVar5 = (uint)(byte)(&UNK_142085e80)[uVar9 * 4];
            if (*(uint *)(&UNK_142693750 + (uVar8 & 0xff) * 4) <= uVar5) {
              uVar5 = 1;
            }
            bVar6 = (char)uVar8 * '\x02' & 0x1f;
            lVar1 = lVar3 + (ulonglong)((uVar9 & 0xff) >> 4) * 4;
            uVar8 = (ulonglong)(uVar9 + 1);
            *(uint *)(lVar1 + 0x28) = ~(3 << bVar6) & *(uint *)(lVar1 + 0x28) | uVar5 << bVar6;
          } while ((int)(uVar9 + 1) < 0x2a);
        }
        else {
          if (cVar4 == '\x01') {
            lVar3 = *(longlong *)(param_1 + 0x210);
            do {
              uVar9 = (uint)uVar8;
              uVar5 = (uint)(byte)(&UNK_142085e80)[uVar9 * 4 + 1];
              if (*(uint *)(&UNK_142693750 + (uVar8 & 0xff) * 4) <= uVar5) {
                uVar5 = 1;
              }
              bVar6 = (char)uVar8 * '\x02' & 0x1f;
              lVar1 = lVar3 + (ulonglong)((uVar9 & 0xff) >> 4) * 4;
              uVar8 = (ulonglong)(uVar9 + 1);
              *(uint *)(lVar1 + 0x28) = ~(3 << bVar6) & *(uint *)(lVar1 + 0x28) | uVar5 << bVar6;
            } while ((int)(uVar9 + 1) < 0x2a);
            _DAT_142ea6668 = 1;
            return;
          }
          if (cVar4 == '\x02') {
            lVar3 = *(longlong *)(param_1 + 0x210);
            do {
              uVar9 = (uint)uVar8;
              uVar5 = (uint)(byte)(&UNK_142085e80)[uVar9 * 4 + 2];
              if (*(uint *)(&UNK_142693750 + (uVar8 & 0xff) * 4) <= uVar5) {
                uVar5 = 1;
              }
              bVar6 = (char)uVar8 * '\x02' & 0x1f;
              lVar1 = lVar3 + (ulonglong)((uVar9 & 0xff) >> 4) * 4;
              uVar8 = (ulonglong)(uVar9 + 1);
              *(uint *)(lVar1 + 0x28) = ~(3 << bVar6) & *(uint *)(lVar1 + 0x28) | uVar5 << bVar6;
            } while ((int)(uVar9 + 1) < 0x2a);
            _DAT_142ea6668 = 1;
            return;
          }
          if (cVar4 == '\x03') {
            lVar3 = *(longlong *)(param_1 + 0x210);
            do {
              uVar9 = (uint)uVar8;
              uVar5 = (uint)(byte)(&UNK_142085e80)[uVar9 * 4 + 3];
              if (*(uint *)(&UNK_142693750 + (uVar8 & 0xff) * 4) <= uVar5) {
                uVar5 = 1;
              }
              bVar6 = (char)uVar8 * '\x02' & 0x1f;
              lVar1 = lVar3 + (ulonglong)((uVar9 & 0xff) >> 4) * 4;
              uVar8 = (ulonglong)(uVar9 + 1);
              *(uint *)(lVar1 + 0x28) = ~(3 << bVar6) & *(uint *)(lVar1 + 0x28) | uVar5 << bVar6;
            } while ((int)(uVar9 + 1) < 0x2a);
            _DAT_142ea6668 = 1;
            return;
          }
          if (cVar4 == '\x04') {
            func_0x0001417e3250(*(undefined8 *)(param_1 + 0x210));
            _DAT_142ea6668 = uVar10;
            return;
          }
        }
        _DAT_142ea6668 = 1;
        return;
      }
      if ((uVar9 - 0x55 < 0x27) && (cVar4 != '\x04')) {
        _DAT_142c0f03c = uVar9;
        _DAT_142c0f02c = func_0x000141b3a130(param_1);
      }
    }
    else if (iVar2 == 9) {
      iVar2 = **(int **)(param_1 + 0x218);
      if (iVar2 == 0x1b) {
        _DAT_142ea660c = 1;
        return;
      }
      if (iVar2 != 0) {
        _DAT_142c0f00c = iVar2;
        _DAT_142ea6660 = param_2;
        return;
      }
      _DAT_142ea6608 = 1;
      return;
    }
  }
  return;
}

