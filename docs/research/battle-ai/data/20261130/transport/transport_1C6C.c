
longlong f_transport_1C6C(longlong param_1,longlong param_2,longlong param_3,int param_4)

{
  byte bVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  uint uVar7;
  char cVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  int iVar12;
  int iVar13;
  ulonglong uVar14;
  longlong unaff_GS_OFFSET;
  
  uVar7 = 0x1458800;
  if (param_4 == 1) {
    uVar7 = 0x1458783;
  }
  uVar14 = (ulonglong)uVar7;
  if (((((((*(ulonglong *)(param_3 + 0x78) & 0x40) != 0) &&
         (uVar14 = 0x1458966, (*(uint *)(param_1 + 0x11b8) & 0x100000) != 0)) &&
        (plVar2 = *(longlong **)(param_3 + 8), plVar2 != (longlong *)0x0)) &&
       ((*plVar2 == param_2 + 0x2689638 && (bVar1 = *(byte *)(plVar2 + 1), (byte)(bVar1 - 1) < 0x33)
        ))) && (plVar3 = *(longlong **)(param_3 + 0x58), plVar3 != (longlong *)0x0)) &&
     ((*plVar3 == param_2 + 0x2689638 && ((byte)((char)plVar3[1] - 1U) < 0x33)))) {
    lVar4 = plVar2[0x12];
    if (lVar4 == 0) {
      lVar9 = 0;
    }
    else {
      lVar9 = *(longlong *)(lVar4 + 0x10);
    }
    if (plVar3[0x12] == 0) {
      lVar11 = 0;
    }
    else {
      lVar11 = *(longlong *)(plVar3[0x12] + 0x10);
    }
    if ((lVar9 == lVar11) && (cVar8 = f_transport_40D8(param_2,plVar2), cVar8 == '\0')) {
      plVar5 = *(longlong **)(*(longlong *)(param_2 + 0x2e98bc8) + 0xe0);
      if ((plVar5 == (longlong *)0x0) || (*plVar5 != param_2 + 0x2688548)) {
        lVar9 = 0;
      }
      else {
        lVar9 = plVar5[2];
      }
      if ((((plVar3 != (longlong *)plVar2[0x23]) && (lVar4 != 0)) &&
          (plVar3 == *(longlong **)(lVar4 + 0x58))) &&
         (((((lVar9 == 0 || (*(char *)(lVar9 + 8) != '\x01')) ||
            (plVar5[3] != *(longlong *)(lVar4 + 0x10))) &&
           ((lVar9 = f_transport_5AD4(param_1,param_2,plVar2), lVar9 != 0 &&
            (lVar11 = (ulonglong)bVar1 * 0x400, *(int *)(lVar11 + 0x84000 + param_1) == 0x1cd)))) &&
          ((*(longlong **)(lVar11 + 0x84008 + param_1) == plVar2 &&
           (lVar6 = *(longlong *)(param_2 + 0x2e98bc8),
           *(longlong *)(lVar11 + 0x84010 + param_1) == lVar6)))))) {
        lVar10 = 0;
        if (plVar2[0x12] != 0) {
          lVar10 = *(longlong *)(plVar2[0x12] + 0x10);
        }
        if (*(longlong *)(lVar11 + 0x84018 + param_1) == lVar10) {
          if (lVar6 == 0) {
            iVar12 = 0;
          }
          else {
            iVar12 = (uint)*(byte *)(lVar6 + 0x72d2) +
                     ((uint)*(ushort *)(lVar6 + 0x72d0) + (uint)*(ushort *)(lVar6 + 0x72d0) * 2) * 4
            ;
          }
          if ((((*(int *)(lVar11 + 0x84004 + param_1) == iVar12) &&
               (*(int *)(lVar11 + 0x84020 + param_1) == *(int *)(param_1 + 0x1450))) &&
              (*(int *)(lVar11 + 0x840e4 + param_1) != 0)) &&
             (((*(int *)(lVar11 + 0x843ac + param_1) == *(int *)(unaff_GS_OFFSET + 0x48) &&
               (*(int *)(lVar11 + 0x840d8 + param_1) != 0)) &&
              (iVar12 = *(int *)(lVar11 + 0x84030 + param_1), 0 < iVar12)))) {
            if (lVar6 == 0) {
              iVar13 = 0;
            }
            else {
              iVar13 = (uint)*(byte *)(lVar6 + 0x72d2) +
                       ((uint)*(ushort *)(lVar6 + 0x72d0) + (uint)*(ushort *)(lVar6 + 0x72d0) * 2) *
                       4;
            }
            if (((*(int *)(lVar9 + 0xa0) != iVar13) || (*(int *)(lVar9 + 0xa4) != iVar12)) ||
               (*(longlong *)(lVar9 + 0xa8) != *(longlong *)(param_3 + 0x40))) {
              iVar13 = 0;
              if (lVar6 != 0) {
                iVar13 = (uint)*(byte *)(lVar6 + 0x72d2) +
                         ((uint)*(ushort *)(lVar6 + 0x72d0) + (uint)*(ushort *)(lVar6 + 0x72d0) * 2)
                         * 4;
              }
              *(int *)(lVar9 + 0xa0) = iVar13;
              *(int *)(lVar9 + 0xa4) = iVar12;
              *(undefined8 *)(lVar9 + 0xa8) = *(undefined8 *)(param_3 + 0x40);
              lVar9 = *(longlong *)(*(longlong *)(param_3 + 0x50) + -0x70);
              if (lVar9 == lVar4) {
                *(longlong *)(param_3 + 0x10) = lVar9;
                func_0x0001800f1700(param_1,param_2,plVar2,plVar3,0x41,param_4,1,iVar12,
                                    *(undefined4 *)(lVar11 + 0x84060 + param_1),
                                    *(undefined4 *)(lVar11 + 0x84064 + param_1),
                                    *(undefined4 *)(lVar11 + 0x84068 + param_1));
                return param_2 + 0x145873f;
              }
            }
          }
        }
      }
    }
  }
  return uVar14 + param_2;
}

