
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141799090(longlong *param_1,longlong param_2)

{
  longlong *plVar1;
  code *pcVar2;
  char cVar3;
  int iVar4;
  longlong lVar5;
  uint uVar6;
  longlong *plVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uStackX_18;
  
  uStackX_18 = 1;
  do {
    if ((param_1 == (longlong *)0x0) ||
       (cVar3 = (**(code **)(*param_1 + 0x48))(param_1), cVar3 == '\0')) {
      uVar6 = 0;
    }
    else {
      uVar10 = 0;
      uVar9 = 0xffffffff;
      if (((uint *)param_1[0x6c] == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
LAB_141799145:
        plVar7 = (longlong *)0x0;
      }
      else {
        uVar6 = *(uint *)param_1[0x6c];
        if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar6)) goto LAB_141799145;
        plVar7 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar6 * 8);
      }
      for (; plVar7 != (longlong *)0x0; plVar7 = (longlong *)plVar7[1]) {
        plVar1 = (longlong *)*plVar7;
        uVar6 = uVar9;
        if (((plVar1 != (longlong *)0x0) &&
            (cVar3 = (**(code **)(*plVar1 + 0x48))(plVar1), cVar3 != '\0')) &&
           ((longlong *)plVar1[6] == param_1)) {
          if (*(char *)((longlong)plVar1 + 0x24) == '\x03') {
            if ((*(char *)((longlong)plVar1 + 0x22) == (char)uStackX_18) &&
               (uVar6 = (uint)*(byte *)((longlong)plVar1 + 0x23),
               (int)(uint)*(byte *)((longlong)plVar1 + 0x23) <= (int)uVar9)) {
              uVar6 = uVar9;
            }
          }
          else if ((*(char *)((longlong)plVar1 + 0x22) == (char)uStackX_18) &&
                  (uVar10 < *(byte *)((longlong)plVar1 + 0x23))) {
            uVar10 = (uint)*(byte *)((longlong)plVar1 + 0x23);
          }
        }
        uVar9 = uVar6;
      }
      cVar3 = (**(code **)(*param_1 + 0x48))(param_1);
      if ((cVar3 != '\0') && (param_1 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
        iVar8 = 0;
        uVar6 = 1;
        do {
          iVar4 = FUN_1417abbf0(uVar6 & 0xffff);
          if (iVar4 != 0) {
            if ((ushort)((short)uVar6 - 1U) < 500) {
              if (500 < (ulonglong)(uVar6 & 0xffff)) {
                FUN_140584f70();
                pcVar2 = (code *)swi(3);
                (*pcVar2)();
                return;
              }
              plVar7 = *(longlong **)(_DAT_142e98bc8 + 0x588ef0 + (ulonglong)(uVar6 & 0xffff) * 8);
            }
            else {
              plVar7 = (longlong *)0x0;
            }
            cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7);
            if (cVar3 != '\0') {
              if (*(char *)((longlong)plVar7 + 0xe) == '\x16') {
                iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar7 + 0x12);
              }
              if (*(char *)((longlong)plVar7 + 0x14) == '\x16') {
                iVar8 = iVar8 + (uint)*(ushort *)(plVar7 + 3);
              }
              if (*(char *)((longlong)plVar7 + 0x1a) == '\x16') {
                iVar8 = iVar8 + (uint)*(ushort *)((longlong)plVar7 + 0x1e);
              }
            }
          }
          uVar6 = uVar6 + 1;
        } while (uVar6 != 0x1f5);
        if (iVar8 != 0) {
          lVar5 = FUN_140685840();
          uVar10 = uVar10 * *(int *)(lVar5 + 0x37f0);
        }
      }
      iVar8 = FUN_141790b20(param_1,uStackX_18 & 0xff,0,0,0,1,0,0,0);
      uVar6 = uVar9 - iVar8;
      if ((int)uVar9 <= (int)(iVar8 + uVar10)) {
        uVar6 = uVar10;
      }
    }
    uVar9 = uStackX_18 + 1;
    *(uint *)(param_2 + -4 + (ulonglong)(uStackX_18 & 0xff) * 4) = uVar6;
    uStackX_18 = uVar9;
    if (uVar9 == 6) {
      return;
    }
  } while( true );
}

