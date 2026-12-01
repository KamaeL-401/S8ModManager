
void f_transport_4660(longlong param_1,longlong param_2,longlong param_3,longlong *param_4)

{
  undefined4 uVar1;
  longlong *plVar2;
  ulonglong uVar3;
  uint uVar4;
  longlong lVar5;
  undefined8 uVar6;
  longlong lVar7;
  int iVar8;
  longlong lVar9;
  uint uVar10;
  
  plVar2 = *(longlong **)(param_3 + 8);
  if (((((plVar2 != (longlong *)0x0) && (*plVar2 == param_2 + 0x2689638)) &&
       ((byte)((char)plVar2[1] - 1U) < 0x33)) &&
      ((param_4 != (longlong *)0x0 && (*param_4 == param_2 + 0x2689638)))) &&
     (((byte)((char)param_4[1] - 1U) < 0x33 &&
      (lVar7 = *(longlong *)(param_2 + 0x2e98bc8), *(longlong *)(param_3 + 0x10) == lVar7)))) {
    lVar9 = plVar2[0x12];
    if (lVar9 == 0) {
      lVar5 = 0;
    }
    else {
      lVar5 = *(longlong *)(lVar9 + 0x10);
    }
    if (*(longlong *)(param_3 + 0x18) == lVar5) {
      if (param_4[0x12] == 0) {
        lVar5 = 0;
      }
      else {
        lVar5 = *(longlong *)(param_4[0x12] + 0x10);
      }
      if (lVar9 == 0) {
        lVar9 = 0;
      }
      else {
        lVar9 = *(longlong *)(lVar9 + 0x10);
      }
      if (lVar5 == lVar9) {
        iVar8 = 0;
        if (lVar7 != 0) {
          iVar8 = (uint)*(byte *)(lVar7 + 0x72d2) +
                  ((uint)*(ushort *)(lVar7 + 0x72d0) + (uint)*(ushort *)(lVar7 + 0x72d0) * 2) * 4;
        }
        if (((*(int *)(param_3 + 4) == iVar8) && (((byte)*(undefined4 *)(param_3 + 0xd4) & 6) == 6))
           && ((*(int *)(param_3 + 0xd8) != 0 && (*(int *)(param_3 + 0xdc) != 0)))) {
          uVar10 = 0;
          uVar4 = 0;
          do {
            if ((0 < *(int *)(param_3 + 0x60 + (longlong)(int)(uVar4 * 4))) &&
               (0 < *(int *)(param_3 + 0x78 + (longlong)(int)(uVar4 * 4)))) {
              uVar10 = uVar10 | 1 << (uVar4 & 0x1f);
            }
            uVar4 = uVar4 + 1;
          } while ((int)uVar4 < 3);
          if (uVar10 != 0) {
            lVar9 = (ulonglong)*(byte *)(plVar2 + 1) * 0x80 + param_1;
            *(undefined4 *)(lVar9 + 0xf8000) = 0;
            lVar7 = *(longlong *)(param_2 + 0x2e98bc8);
            iVar8 = 0;
            if (lVar7 != 0) {
              iVar8 = (uint)*(byte *)(lVar7 + 0x72d2) +
                      ((uint)*(ushort *)(lVar7 + 0x72d0) + (uint)*(ushort *)(lVar7 + 0x72d0) * 2) *
                      4;
            }
            *(int *)(lVar9 + 0xf8004) = iVar8;
            *(longlong **)(lVar9 + 0xf8008) = plVar2;
            if (plVar2[0x12] == 0) {
              uVar6 = 0;
            }
            else {
              uVar6 = *(undefined8 *)(plVar2[0x12] + 0x10);
            }
            *(undefined8 *)(lVar9 + 0xf8010) = uVar6;
            *(longlong *)(lVar9 + 0xf8018) = plVar2[0x12];
            *(longlong **)(lVar9 + 0xf8020) = param_4;
            *(undefined8 *)(lVar9 + 0xf8028) = *(undefined8 *)(param_2 + 0x2e98bc8);
            uVar1 = *(undefined4 *)(param_1 + 0x1450);
            *(uint *)(lVar9 + 0xf8034) = uVar10;
            iVar8 = 0;
            *(undefined4 *)(lVar9 + 0xf8030) = uVar1;
            do {
              lVar7 = (longlong)(iVar8 * 4);
              *(undefined4 *)(lVar9 + 0xf8038 + lVar7) = *(undefined4 *)(param_3 + 0x60 + lVar7);
              *(undefined4 *)(lVar9 + 0xf8044 + lVar7) = *(undefined4 *)(param_3 + 0x78 + lVar7);
              uVar4 = 0xbc;
              if (iVar8 == 1) {
                uVar4 = 0xc4;
              }
              uVar3 = (ulonglong)uVar4;
              if (iVar8 == 0) {
                uVar3 = 0xc0;
              }
              iVar8 = iVar8 + 1;
              *(undefined4 *)(lVar9 + 0xf8050 + lVar7) = *(undefined4 *)((longlong)plVar2 + uVar3);
              *(undefined4 *)(lVar9 + 0xf805c + lVar7) = *(undefined4 *)(param_3 + 0xe8 + lVar7);
            } while (iVar8 < 3);
            *(undefined4 *)(lVar9 + 0xf8068) = *(undefined4 *)(param_3 + 0x3ac);
            *(undefined4 *)(lVar9 + 0xf806c) = *(undefined4 *)(param_3 + 0x30);
            *(undefined4 *)(lVar9 + 0xf8000) = 0x1009;
          }
        }
      }
    }
  }
  return;
}

