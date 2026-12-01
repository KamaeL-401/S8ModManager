
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong f_transport_6610(longlong param_1,longlong param_2,int param_3,longlong *param_4)

{
  float fVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  char cVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  ulonglong uVar10;
  longlong lVar11;
  uint uVar12;
  longlong lVar13;
  undefined4 auStackX_10 [2];
  undefined8 in_stack_ffffffffffffffa0;
  undefined8 in_stack_ffffffffffffffa8;
  uint uVar14;
  longlong lStack_48;
  longlong lStack_40;
  undefined8 uStack_38;
  
  uVar10 = 0;
  if (*(longlong *)(param_2 + 0x2e98bc8) == 0) {
    return 0;
  }
  if (param_3 == 0x1d) {
    if (param_4 != (longlong *)0x0) {
      uVar10 = func_0x0001800f2068(param_1,param_2,param_4);
      return uVar10;
    }
    return 0;
  }
  iVar7 = 0;
  if (param_3 == 0x1e) {
    if (param_4 != (longlong *)0x0) {
      lVar13 = param_4[9];
      lVar11 = func_0x0001800f2c48(param_1,param_2,lVar13);
      if ((((lVar11 != 0) && (0 < (int)param_4[8])) && ((ulonglong)param_4[0xe] < 100)) &&
         ((1 < *(int *)(lVar11 + 0x38) || (1 < *(int *)(lVar11 + 0x54))))) {
        lVar4 = param_4[0xe];
        param_4[0xe] = 0;
        func_0x0001800f275c(param_1,param_2,lVar13,lVar11,*(undefined8 *)(lVar11 + 0x28),0x62,
                            *(int *)(lVar11 + 0x38) < 2,1,(int)lVar4,0,0);
        return 1;
      }
    }
    return 0;
  }
  if (param_3 == 0x1f) {
    if (param_4 != (longlong *)0x0) {
      uVar10 = func_0x0001800f2ed4(param_1,param_2,param_4);
      return uVar10;
    }
    return 0;
  }
  if (param_3 == 0x20) {
    if (param_4 != (longlong *)0x0) {
      uVar10 = func_0x0001800f241c(param_1,param_2,param_4);
      return uVar10;
    }
    return 0;
  }
  if (param_3 == 0x21) {
    if (param_4 != (longlong *)0x0) {
      uVar10 = func_0x0001800f32b8(param_1,param_2,param_4);
      return uVar10;
    }
    return 0;
  }
  if (param_3 == 0x22) {
    if (param_4 != (longlong *)0x0) {
      uVar10 = func_0x0001800f3588(param_1,param_2,param_4);
      return uVar10;
    }
    return 0;
  }
  if (param_3 == 1) {
    if (((param_4 != (longlong *)0x0) &&
        (plVar2 = (longlong *)param_4[8], plVar2 != (longlong *)0x0)) &&
       ((*plVar2 == param_2 + 0x2689638 &&
        ((((byte)((char)plVar2[1] - 1U) < 0x33 && ((longlong *)param_4[0xe] != (longlong *)0x0)) &&
         (*(longlong *)param_4[0xe] == param_2 + 0x2688548)))))) {
      uVar10 = func_0x0001800f4a8c(param_1,param_2,param_4);
      return uVar10;
    }
    return param_2 + 0x1459514;
  }
  if (param_3 == 2) {
    if (param_4 == (longlong *)0x0) {
      return 0;
    }
    if (*param_4 != param_2 + 0x2689638) {
      return 0;
    }
    if (0x32 < (byte)((char)param_4[1] - 1U)) {
      return 0;
    }
    func_0x0001800f02e0(param_1,param_2,param_4,2);
    lVar13 = (ulonglong)*(byte *)(param_4 + 1) * 0x400;
    auStackX_10[0] = 0xffffffff;
    iVar7 = func_0x0001800f3e88(param_1,param_2,param_4,auStackX_10);
    if (iVar7 == 0) {
      iVar7 = func_0x0001800f0b38(param_1,param_2,param_4);
    }
    if ((*(uint *)(param_1 + 0x11b8) & 0x80000) != 0) {
      iVar8 = func_0x0001800f3e88(param_1,param_2,param_4,0);
      uVar9 = 0x19d;
      if (iVar8 == 0) goto LAB_1800f6870;
    }
    uVar9 = 0x1009;
LAB_1800f6870:
    *(undefined4 *)(lVar13 + 0x910b0 + param_1) = uVar9;
    *(uint *)(lVar13 + 0x910b4 + param_1) = (uint)(iVar7 != 0);
    *(undefined4 *)(lVar13 + 0x910b8 + param_1) = auStackX_10[0];
    *(uint *)(lVar13 + 0x910bc + param_1) = *(uint *)(param_1 + 0x11b8) >> 10 & 1;
    return (longlong)iVar7;
  }
  if (param_3 == 3) {
    if (param_4 == (longlong *)0x0) {
      return 0;
    }
    func_0x0001800f4660(param_1,param_2,*param_4,param_4[1]);
    return 0;
  }
  if (param_3 == 4) {
    iVar7 = func_0x0001800f3e88(param_1,param_2,param_4,0);
    if (iVar7 != 0) goto LAB_1800f690d;
  }
  else {
    if (param_3 == 9) {
      func_0x0001800f0940(param_1,param_2,param_4);
      return 0;
    }
    if (param_3 == 10) {
      iVar7 = func_0x0001800f1558(param_1,param_2,param_4);
      goto LAB_1800f690d;
    }
    if (param_3 == 0xb) {
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
      func_0x0001800f4eb4(param_1,param_2,param_4);
      return 0;
    }
    if (param_3 == 0xc) {
      lVar13 = func_0x0001800f5ad4(param_1,param_2,param_4[9]);
      if (lVar13 == 0) {
        return 0;
      }
      lVar11 = *(longlong *)(param_2 + 0x2e98bc8);
      if (lVar11 != 0) {
        iVar7 = (uint)*(byte *)(lVar11 + 0x72d2) +
                ((uint)*(ushort *)(lVar11 + 0x72d0) + (uint)*(ushort *)(lVar11 + 0x72d0) * 2) * 4;
      }
      if (*(int *)(lVar13 + 0x2c) != iVar7) {
        return 0;
      }
      if (*(int *)(lVar13 + 0x8c) != 0) {
        return 0;
      }
      fVar1 = *(float *)(param_4 + 5);
      if (fVar1 < _DAT_1800f0204) {
        return 0;
      }
      if (_DAT_1800f020c <= fVar1) {
        return 0;
      }
      *(int *)(lVar13 + 0xd0) = (int)(fVar1 * _DAT_1800f0208);
      return 0;
    }
    if (param_3 == 0xd) {
      func_0x0001800f1fb4(param_1,param_2,param_4);
      return 0;
    }
    if (param_3 == 0xe) {
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
      plVar2 = (longlong *)param_4[1];
      lVar13 = func_0x0001800f5ad4(param_1,param_2,*param_4);
      if (lVar13 != 0) {
        lVar11 = *(longlong *)(param_2 + 0x2e98bc8);
        if (lVar11 == 0) {
          iVar7 = 0;
        }
        else {
          iVar7 = (uint)*(byte *)(lVar11 + 0x72d2) +
                  ((uint)*(ushort *)(lVar11 + 0x72d0) + (uint)*(ushort *)(lVar11 + 0x72d0) * 2) * 4;
        }
        if ((*(int *)(lVar13 + 0x2c) == iVar7) && (*(int *)(lVar13 + 0x8c) == 0)) {
          *(undefined4 *)(lVar13 + 0x80) = 0;
          *(undefined4 *)(lVar13 + 0xd0) = 0;
          *(longlong **)(lVar13 + 0x60) = plVar2;
          if (((plVar2 != (longlong *)0x0) &&
              ((*plVar2 == param_2 + 0x2689638 && ((byte)((char)plVar2[1] - 1U) < 0x33)))) &&
             (plVar2[0x12] != 0)) {
            uVar10 = *(ulonglong *)(plVar2[0x12] + 0x10);
          }
          *(ulonglong *)(lVar13 + 0x68) = uVar10;
        }
      }
      func_0x0001800f3904(param_1,param_2,*param_4);
      return 0;
    }
    if (param_3 - 0xfU < 2) {
      uVar10 = func_0x0001800f1c6c(param_1,param_2,param_4,param_3 + -0xe);
      return uVar10;
    }
    if (param_3 == 0x11) {
      lVar13 = param_4[1];
      lVar11 = func_0x0001800f5ad4(param_1,param_2,lVar13);
      if (lVar11 == 0) {
        return 0;
      }
      plVar2 = (longlong *)param_4[0xb];
      if (plVar2 == (longlong *)0x0) {
        return 0;
      }
      if (*plVar2 != param_2 + 0x2689638) {
        return 0;
      }
      if (0x32 < (byte)((char)plVar2[1] - 1U)) {
        return 0;
      }
      do {
        iVar7 = (int)uVar10;
        uVar12 = 0xbc;
        if (iVar7 == 1) {
          uVar12 = 0xc4;
        }
        if (iVar7 == 0) {
          uVar12 = 0xc0;
        }
        uVar10 = (ulonglong)(iVar7 + 1U);
        *(undefined4 *)(lVar11 + 0xe4 + (longlong)(iVar7 * 4)) =
             *(undefined4 *)(lVar13 + (ulonglong)uVar12);
      } while ((int)(iVar7 + 1U) < 3);
      *(longlong *)(lVar11 + 0xf0) = param_4[10];
      return 0;
    }
    if (param_3 == 0x12) {
      func_0x0001800f0fb8(param_1,param_2,param_4);
      func_0x0001800f632c(param_1,param_2,param_4);
      return 0;
    }
    if (param_3 == 0x13) {
      lVar13 = func_0x0001800f5ad4(param_1,param_2,param_4[0xb]);
      if (lVar13 == 0) {
        return 0;
      }
      if (*(int *)(lVar13 + 0xb0) == 0) {
        return 0;
      }
      if (*(longlong *)(lVar13 + 0x38) != param_4[10]) {
        return 0;
      }
      *(undefined4 *)(lVar13 + 0xb4) = 1;
      return 0;
    }
    uVar14 = (uint)((ulonglong)in_stack_ffffffffffffffa8 >> 0x20);
    uVar12 = (uint)((ulonglong)in_stack_ffffffffffffffa0 >> 0x20);
    if (param_3 == 0x14) {
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
      func_0x0001800f1700(param_1,param_2,*param_4,param_4[1],0x42,0,0,(int)param_4[2],
                          (int)param_4[3],(ulonglong)uVar12 << 0x20,(ulonglong)uVar14 << 0x20);
      return 0;
    }
    if (param_3 - 0x15U < 3) {
      if (param_4 != (longlong *)0x0) {
        if (param_3 == 0x15) {
          lVar13 = 8;
        }
        else {
          lVar13 = 0x58;
          if (param_3 != 0x16) {
            lVar13 = 0x40;
          }
        }
        if ((0 < (int)param_4[0xe]) &&
           (cVar5 = func_0x0001800f3a70(param_1,param_2,*(undefined8 *)((longlong)param_4 + lVar13),
                                        param_3 + -0x14), cVar5 != '\0')) {
          param_4[0xe] = 0;
        }
        return param_4[0xe];
      }
      return 0;
    }
    if (param_3 == 0x18) {
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
LAB_1800f6c67:
      func_0x0001800f425c(param_1,param_2,param_4);
      return 0;
    }
    if (param_3 == 0x1b) {
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
      func_0x0001800f61fc(param_1,param_2,param_4);
      return 0;
    }
    if (param_3 == 0x19) {
      bVar6 = func_0x0001800f3a70(param_1,param_2,param_4);
      return (ulonglong)bVar6;
    }
    if (param_3 == 0x1c) {
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
      cVar5 = func_0x0001800f48bc(param_1,param_2,*param_4,param_4[1]);
      if (cVar5 == '\0') {
        return 0;
      }
      return 1;
    }
    if (param_3 != 6) {
      if (param_3 != 8) {
        if (param_3 != 7) {
          if (param_3 != 5) {
            return 0;
          }
          func_0x0001800f02e0(param_1,param_2,param_4);
          return 0;
        }
        if (param_4 == (longlong *)0x0) {
          return 0xffffffffffffffff;
        }
        iVar7 = func_0x0001800f1478(param_1,param_2,*param_4,param_4[1]);
        goto LAB_1800f690d;
      }
      if (param_4 == (longlong *)0x0) {
        return 0;
      }
      plVar2 = (longlong *)*param_4;
      if (plVar2 == (longlong *)0x0) {
        return 0;
      }
      if (*plVar2 != param_2 + 0x2689638) {
        return 0;
      }
      if (0x32 < (byte)((char)plVar2[1] - 1U)) {
        return 0;
      }
      plVar3 = (longlong *)param_4[1];
      if (plVar3 == (longlong *)0x0) {
        return 0;
      }
      if (*plVar3 != param_2 + 0x2688548) {
        return 0;
      }
      func_0x0001800f1700(param_1,param_2,plVar2,0,0x40,0,1,(short)plVar3[1],(int)plVar3[0x6d],
                          CONCAT44(uVar12,*(undefined4 *)((longlong)plVar3 + 0x374)),
                          (ulonglong)uVar14 << 0x20);
      lStack_48 = *param_4;
      lStack_40 = param_4[1];
      uStack_38 = 1;
      param_4 = &lStack_48;
      goto LAB_1800f6c67;
    }
  }
  iVar7 = func_0x0001800f0b38(param_1,param_2,param_4);
LAB_1800f690d:
  return (longlong)iVar7;
}

