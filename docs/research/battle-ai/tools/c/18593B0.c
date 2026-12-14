
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong FUN_1418593b0(char param_1,char param_2,longlong *param_3,longlong param_4,int param_5,
                       undefined1 *param_6)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  longlong *plVar6;
  char cVar7;
  uint uVar8;
  ulonglong in_RAX;
  longlong lVar9;
  ulonglong uVar10;
  uint uVar11;
  undefined1 auStackX_18 [8];
  
  if ((((param_3 != (longlong *)0x0) &&
       (in_RAX = (**(code **)(*param_3 + 0x48))(param_3), (char)in_RAX != '\0')) &&
      (in_RAX = _DAT_142e98bc8, param_3 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
     (((in_RAX = FUN_14179dc10(param_4), (char)in_RAX == '\x01' &&
       (*(char *)(param_4 + 0x81) != '\b')) && ((param_1 == '\0' && (param_2 == '\0')))))) {
    lVar9 = FUN_140685840();
    in_RAX = FUN_141746fd0(auStackX_18,param_4,param_3);
    if (*(int *)(lVar9 + 0x2124) <= *(int *)(in_RAX + 4)) {
      sVar2 = *(short *)(_DAT_142e98bc8 + 0x72d0);
      bVar1 = *(byte *)(_DAT_142e98bc8 + 0x72d2);
      plVar6 = *(longlong **)(_DAT_142e98bc8 + 0xe0);
      uVar3 = *(ushort *)(_DAT_142e98bc8 + 0x7358);
      uVar4 = *(ushort *)(param_4 + 8);
      uVar5 = *(ushort *)(param_3 + 1);
      if ((plVar6 == (longlong *)0x0) ||
         (cVar7 = (**(code **)(*plVar6 + 0x48))(plVar6), cVar7 == '\0')) {
        uVar11 = 0;
      }
      else {
        uVar11 = (uint)*(ushort *)(plVar6 + 1);
      }
      uVar11 = (uint)(ushort)((bVar1 - 1) + sVar2 * 0xc) + (uint)uVar3 + (uint)uVar4 + (uint)uVar5 +
               uVar11;
      uVar8 = (uVar11 & 0xf) + 1;
      uVar10 = (ulonglong)uVar8;
      if (uVar8 != 0) {
        do {
          uVar11 = uVar11 * 0x693d4b5 + 0xd6faaf49;
          uVar11 = uVar11 * 0x10000 | uVar11 >> 0x10;
          uVar10 = uVar10 - 1;
        } while (uVar10 != 0);
      }
      uVar11 = uVar11 * 0x41c64e6d + 0x3039;
      lVar9 = FUN_140685840();
      uVar11 = uVar11 * 0x10000 & 0x7fffffff | uVar11 >> 0x10;
      in_RAX = (ulonglong)((uVar11 / 100) * 100);
      if ((((int)(uVar11 % 100) < *(int *)(lVar9 + 0x2128)) && (param_5 != 0)) &&
         (in_RAX = FUN_140685840(), param_5 <= *(int *)(in_RAX + 0x212c))) {
        uVar11 = (uint)*(ushort *)(param_4 + 8);
        uVar10 = _DAT_142e98bc8;
        in_RAX = func_0x0001416ecd60(_DAT_142e98bc8 + 0xd8,*(ushort *)(param_4 + 8));
        if ((char)in_RAX == '\0') {
          cVar7 = *(char *)(param_4 + 0xa4);
          in_RAX = 0;
          if (cVar7 == '\x01') {
LAB_14185962d:
            *param_6 = 0;
            return CONCAT71((int7)(in_RAX >> 8),1);
          }
          if (cVar7 != '\x02') {
            if (cVar7 != '\x03') goto LAB_141859636;
            sVar2 = *(short *)(uVar10 + 0x72d0);
            bVar1 = *(byte *)(uVar10 + 0x72d2);
            uVar3 = *(ushort *)(uVar10 + 0x7358);
            uVar4 = *(ushort *)(param_3 + 1);
            plVar6 = *(longlong **)(uVar10 + 0xe0);
            uVar8 = 0;
            if ((plVar6 != (longlong *)0x0) &&
               (cVar7 = (**(code **)(*plVar6 + 0x48))(plVar6), uVar8 = 0, cVar7 != '\0')) {
              uVar8 = (uint)*(ushort *)(plVar6 + 1);
            }
            uVar8 = (uint)(ushort)((bVar1 - 1) + sVar2 * 0xc) + (uint)uVar3 + (uVar11 & 0xffff) +
                    (uint)uVar4 + uVar8;
            uVar11 = (uVar8 & 0xf) + 1;
            uVar10 = (ulonglong)uVar11;
            if (uVar11 != 0) {
              do {
                uVar11 = uVar8 * 0x693d4b5 + 0xd6faaf49;
                uVar8 = uVar11 * 0x10000 | uVar11 >> 0x10;
                uVar10 = uVar10 - 1;
              } while (uVar10 != 0);
            }
            uVar11 = uVar8 * 0x4e6d + 0x3039;
            in_RAX = (ulonglong)uVar11;
            if ((uVar11 >> 0x10 & 1) == 0) goto LAB_14185962d;
          }
          *param_6 = 1;
          return CONCAT71((int7)(in_RAX >> 8),1);
        }
      }
    }
  }
LAB_141859636:
  return in_RAX & 0xffffffffffffff00;
}

