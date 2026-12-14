
/* WARNING: Removing unreachable block (ram,0x00014175b03b) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14175af40(longlong param_1,longlong *param_2,short param_3)

{
  ushort uVar1;
  longlong *plVar2;
  longlong lVar3;
  undefined8 *puVar4;
  code *pcVar5;
  char cVar6;
  ushort uVar7;
  undefined8 uVar8;
  ushort uVar9;
  longlong *plVar10;
  ulonglong uVar11;
  ushort *puVar12;
  longlong *plVar13;
  uint uVar14;
  uint uVar15;
  longlong *plVar16;
  undefined1 auStack_88 [32];
  short sStack_68;
  uint uStack_64;
  longlong *plStack_60;
  longlong *plStack_58;
  longlong *plStack_50;
  longlong *plStack_48;
  ulonglong uStack_40;
  ulonglong uStack_38;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_88;
  sStack_68 = param_3;
  FUN_140010c50(param_2);
  plVar10 = (longlong *)0x0;
  if ((*(uint **)(param_1 + 8) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar15 = **(uint **)(param_1 + 8);
    if ((_DAT_1434c8630 != 0) && (uVar15 < _DAT_1434c8660)) {
      plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar15 * 8);
    }
  }
  do {
    if (plVar10 == (longlong *)0x0) {
      FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_88);
      return;
    }
    plVar16 = (longlong *)*plVar10;
    plStack_58 = plVar16;
    if ((plVar16 != (longlong *)0x0) &&
       (cVar6 = (**(code **)(*plVar16 + 0x48))(plVar16), cVar6 != '\0')) {
      plVar13 = plVar16 + 0x11;
      uStack_64 = 0;
      do {
        uVar15 = uStack_64;
        plVar2 = (longlong *)*plVar13;
        if ((plVar2 != (longlong *)0x0) &&
           (plStack_60 = plVar13, cVar6 = (**(code **)(*plVar2 + 0x48))(plVar2), cVar6 != '\0')) {
          uVar11 = 0;
          uVar1 = param_3 - 1;
          puVar12 = (ushort *)((longlong)plVar2 + 0xc);
          do {
            uVar14 = (uint)uVar11;
            if ((299 < uVar1) || (*(short *)((longlong)plVar2 + uVar11 * 6 + 10) == param_3)) {
              uVar9 = 0;
              uVar7 = uVar9;
              if (uVar14 < 6) {
                uVar7 = *puVar12;
              }
              if (uVar14 < 6) {
                uVar9 = puVar12[1];
              }
              lVar3 = *param_2;
              uStack_40 = (ulonglong)CONCAT24(uVar9,(uint)uVar7);
              puVar4 = *(undefined8 **)(lVar3 + 8);
              plStack_50 = plVar2;
              plStack_48 = plVar16;
              uVar8 = FUN_140160970(299,lVar3,puVar4,&plStack_50);
              if (param_2[1] == 0x666666666666665) {
                FUN_141227b78(&UNK_142575aa0);
                pcVar5 = (code *)swi(3);
                (*pcVar5)();
                return;
              }
              param_2[1] = param_2[1] + 1;
              *(undefined8 *)(lVar3 + 8) = uVar8;
              *puVar4 = uVar8;
              plVar16 = plStack_58;
              param_3 = sStack_68;
            }
            uVar11 = (ulonglong)(uVar14 + 1);
            puVar12 = puVar12 + 3;
            plVar13 = plStack_60;
            uVar15 = uStack_64;
          } while (uVar14 + 1 < 6);
        }
        uStack_64 = uVar15 + 1;
        plVar13 = plVar13 + 1;
        plStack_60 = plVar13;
      } while (uStack_64 < 3);
    }
    plVar10 = (longlong *)plVar10[1];
  } while( true );
}

