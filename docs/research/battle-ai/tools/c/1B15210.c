
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b15210(longlong *param_1,uint *param_2)

{
  longlong *plVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  ulonglong uVar6;
  undefined1 auStack_68 [32];
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined4 uStack_20;
  ulonglong uStack_18;
  
  uStack_18 = _DAT_142c03448 ^ (ulonglong)auStack_68;
  plVar1 = (longlong *)*param_1;
  if (((plVar1 != (longlong *)0x0) && (cVar2 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar2 != '\0')
      ) && ((byte)(*(byte *)((longlong)plVar1 + 0xc) - 1) < 8)) {
    uStack_40 = _DAT_1427b2840;
    uStack_38 = _UNK_1427b2848;
    uStack_20 = 0x7fffffff;
    uStack_30 = _DAT_1427b3280;
    uStack_28 = _UNK_1427b3288;
    uVar3 = *(uint *)((longlong)&uStack_40 + (ulonglong)*(byte *)((longlong)plVar1 + 0xc) * 4);
    uVar6 = (ulonglong)(int)uVar3;
    if (uVar3 < 6) {
      cVar2 = FUN_141b161f0(param_2,0);
      if (cVar2 == '\0') {
        uStack_48 = 0;
        uVar3 = 0;
        uStack_44 = 6;
        do {
          if ((uVar3 < 0x19) &&
             ((param_2[(ulonglong)(longlong)(int)uVar3 >> 5] >> ((byte)uVar3 & 0x1f) & 1) != 0)) {
            if ((0x18 < (uint)uVar6) || ((param_2[uVar6 >> 5] >> ((byte)uVar6 & 0x1f) & 1) == 0))
            goto LAB_141b154b7;
            break;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 != 6);
      }
      iVar5 = 1;
      cVar2 = FUN_141b161f0(param_2,1);
      if (cVar2 == '\0') {
        uVar3 = 0xc;
        uStack_44 = 0xf;
        uStack_48 = 0xc;
        do {
          if ((uVar3 < 0x19) &&
             ((param_2[(ulonglong)(longlong)(int)uVar3 >> 5] >> ((byte)uVar3 & 0x1f) & 1) != 0)) {
            if ((char)plVar1[9] == '\0') {
LAB_141b15395:
              iVar4 = 2;
              if (*(char *)((longlong)plVar1 + 0x61) == '\0') {
                iVar4 = iVar5;
              }
            }
            else if (*(char *)((longlong)plVar1 + 0x61) == '\0') {
              iVar4 = 0;
            }
            else {
              iVar4 = 2;
              if ((char)plVar1[9] == '\0') goto LAB_141b15395;
            }
            uVar3 = *param_2;
            if (((((uVar3 >> 0xc & 1) == 0) && (iVar4 == 0)) ||
                (((uVar3 >> 0xd & 1) == 0 && (iVar4 == iVar5)))) ||
               (((uVar3 >> 0xe & 1) == 0 && (iVar4 == 2)))) goto LAB_141b154b7;
            break;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 != 0xf);
      }
      cVar2 = FUN_141b161f0(param_2,2);
      if (cVar2 == '\0') {
        uVar3 = 0x13;
        uStack_44 = 0x16;
        uStack_48 = 0x13;
        do {
          if ((uVar3 < 0x19) &&
             ((param_2[(ulonglong)(longlong)(int)uVar3 >> 5] >> ((byte)uVar3 & 0x1f) & 1) != 0)) {
            if (((char)plVar1[9] == '\0') ||
               ((*(char *)((longlong)plVar1 + 0x61) != '\0' ||
                (0xb < (byte)(*(byte *)((longlong)plVar1 + 0x6c) - 1))))) {
              if ((*param_2 & 0x200000) == 0) goto LAB_141b154b7;
            }
            else if (((*param_2 >> 0x13 & 1) == 0) &&
                    (((*param_2 >> 0x14 & 1) == 0 ||
                     (6 < (int)((uint)(ushort)(*(short *)((longlong)plVar1 + 0x6a) * 0xc +
                                              (*(byte *)((longlong)plVar1 + 0x6c) - 1)) -
                               (uint)(ushort)((*(byte *)(_DAT_142e98bc8 + 0x72d2) - 1) +
                                             *(short *)(_DAT_142e98bc8 + 0x72d0) * 0xc))))))
            goto LAB_141b154b7;
            break;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 != 0x16);
      }
      cVar2 = FUN_141b161f0(param_2,3);
      if (cVar2 == '\0') {
        uVar3 = 0x10;
        uStack_44 = 0x12;
        uStack_48 = 0x10;
        do {
          if ((uVar3 < 0x19) &&
             ((param_2[(ulonglong)(longlong)(int)uVar3 >> 5] >> ((byte)uVar3 & 0x1f) & 1) != 0)) {
            uVar3 = *param_2;
            if ((((uVar3 >> 0x10 & 1) != 0) || (iVar5 = func_0x000141b185d0(param_1), iVar5 == 0))
               && ((uVar3 >> 0x11 & 1) == 0)) {
              func_0x000141b185d0(param_1);
            }
            break;
          }
          uVar3 = uVar3 + 1;
        } while (uVar3 != 0x12);
      }
    }
  }
LAB_141b154b7:
  FUN_1412286e0(uStack_18 ^ (ulonglong)auStack_68);
  return;
}

