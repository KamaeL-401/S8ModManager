
uint f_transport_3E88(longlong param_1,longlong param_2,longlong *param_3,uint *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong *plVar4;
  uint uVar5;
  ulonglong uVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  
  if (param_4 != (uint *)0x0) {
    *param_4 = 0xffffffff;
  }
  if ((((param_3 != (longlong *)0x0) && (*param_3 == param_2 + 0x2689638)) &&
      ((byte)((char)param_3[1] - 1U) < 0x33)) &&
     ((lVar8 = param_3[0x12], lVar8 != 0 && (*(longlong *)(lVar8 + 0x10) != 0)))) {
    lVar7 = *(longlong *)(param_2 + 0x2e98bc8);
    lVar9 = (ulonglong)*(byte *)(param_3 + 1) * 0x80 + param_1;
    if (lVar7 == 0) {
      iVar10 = 0;
    }
    else {
      iVar10 = (uint)*(byte *)(lVar7 + 0x72d2) +
               ((uint)*(ushort *)(lVar7 + 0x72d0) + (uint)*(ushort *)(lVar7 + 0x72d0) * 2) * 4;
    }
    if (((((*(int *)(lVar9 + 0xf8000) == 0x1009) && (*(longlong **)(lVar9 + 0xf8008) == param_3)) &&
         ((*(longlong *)(lVar9 + 0xf8010) == *(longlong *)(lVar8 + 0x10) &&
          (((*(longlong *)(lVar9 + 0xf8018) == lVar8 && (*(longlong *)(lVar9 + 0xf8028) == lVar7))
           && (*(int *)(lVar9 + 0xf8030) == *(int *)(param_1 + 0x1450))))))) &&
        ((uVar11 = iVar10 - *(int *)(lVar9 + 0xf8004), uVar11 < 4 &&
         (plVar4 = *(longlong **)(lVar9 + 0xf8020), plVar4 != (longlong *)0x0)))) &&
       ((*plVar4 == param_2 + 0x2689638 && ((byte)((char)plVar4[1] - 1U) < 0x33)))) {
      if (plVar4[0x12] == 0) {
        lVar7 = 0;
      }
      else {
        lVar7 = *(longlong *)(plVar4[0x12] + 0x10);
      }
      if (lVar7 == *(longlong *)(lVar8 + 0x10)) {
        if (param_4 != (uint *)0x0) {
          *param_4 = uVar11;
        }
        uVar12 = 0;
        uVar11 = 0;
        do {
          uVar5 = 0x109;
          if (uVar11 == 1) {
            uVar5 = 0x10b;
          }
          uVar6 = (ulonglong)uVar5;
          if (uVar11 == 0) {
            uVar6 = 0x10a;
          }
          if (*(char *)((longlong)param_3 + uVar6) == '\x02') {
            lVar8 = (longlong)(int)(uVar11 * 4);
            iVar10 = *(int *)(lVar9 + 0xf8038 + lVar8);
            if (((0 < iVar10) && (iVar1 = *(int *)(lVar9 + 0xf8044 + lVar8), 0 < iVar1)) &&
               ((iVar2 = *(int *)(lVar9 + 0xf8050 + lVar8), iVar10 <= iVar2 &&
                (iVar3 = *(int *)(lVar9 + 0xf805c + lVar8), -1 < iVar3)))) {
              uVar5 = 0xbc;
              if (uVar11 == 1) {
                uVar5 = 0xc4;
              }
              uVar6 = (ulonglong)uVar5;
              if (uVar11 == 0) {
                uVar6 = 0xc0;
              }
              if ((iVar2 - iVar10 < *(int *)((longlong)param_3 + uVar6)) &&
                 ((longlong)*(int *)((longlong)plVar4 + uVar6) < (longlong)iVar1 + (longlong)iVar3))
              {
                uVar12 = uVar12 | 1 << (uVar11 & 0x1f);
              }
            }
          }
          uVar11 = uVar11 + 1;
        } while ((int)uVar11 < 3);
        return uVar12;
      }
    }
  }
  return 0;
}

