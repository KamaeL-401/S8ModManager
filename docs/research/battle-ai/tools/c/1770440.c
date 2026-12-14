
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141770440(longlong param_1,longlong *param_2)

{
  byte bVar1;
  uint uVar2;
  longlong *plVar3;
  longlong *plVar4;
  code *pcVar5;
  uint *puVar6;
  undefined4 *puVar7;
  char cVar8;
  int iVar9;
  uint uVar10;
  longlong lVar11;
  byte bVar12;
  longlong *plVar13;
  longlong *plVar14;
  longlong lVar15;
  bool bVar16;
  undefined8 uStackX_8;
  longlong *plStackX_10;
  longlong *plStackX_18;
  longlong *plStackX_20;
  undefined4 in_stack_fffffffffffffec8;
  undefined *puStack_108;
  longlong *plStack_100;
  longlong *plStack_f8;
  undefined1 uStack_f0;
  undefined1 uStack_ef;
  undefined *puStack_e8;
  uint *puStack_e0;
  undefined *puStack_d8;
  undefined4 *puStack_d0;
  undefined *puStack_c8;
  longlong *plStack_c0;
  longlong *plStack_b8;
  undefined *puStack_a8;
  longlong *plStack_a0;
  undefined8 uStack_98;
  undefined1 uStack_90;
  undefined1 uStack_8f;
  longlong *plStack_88;
  longlong *plStack_80;
  undefined8 uStack_78;
  undefined *puStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined1 uStack_58;
  undefined1 uStack_57;
  
  uStack_78 = 0xfffffffffffffffe;
  plStackX_10 = param_2;
  FUN_141710a40(param_1,&puStack_c8);
  uStack_90 = *(undefined1 *)(param_1 + 8);
  plStack_a0 = (longlong *)0x0;
  uStack_98 = 0;
  puStack_a8 = &UNK_1425955f8;
  uStack_8f = 0;
  if (plStack_c0 != (longlong *)0x0) {
    do {
      plVar13 = (longlong *)*plStack_c0;
      if ((plVar13 != (longlong *)0x0) &&
         (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')) {
        in_stack_fffffffffffffec8 = 0;
        if (plVar13 == *(longlong **)(param_1 + 0xc0)) {
          FUN_141758b30(plVar13,*(undefined8 *)(_DAT_142e98bc8 + 0x5855e8),0,0,1);
          plVar13[0x1e] = *(longlong *)(_DAT_142e98bc8 + 0x546e00);
          *(undefined4 *)((longlong)plVar13 + 0x374) = 0xffffffff;
        }
        else {
          FUN_141758b30(plVar13,*(undefined8 *)(_DAT_142e98bc8 + 0x585618),0,0,1);
          uStackX_8 = 0xa00000001;
          uVar10 = 1;
          bVar16 = false;
          while (!bVar16) {
            if ((byte)((char)uVar10 - 1U) < 0x16) {
              if (0x16 < (ulonglong)(uVar10 & 0xff)) {
                FUN_140584f70();
                pcVar5 = (code *)swi(3);
                (*pcVar5)();
                return;
              }
              plVar14 = *(longlong **)(_DAT_142e98bc8 + 0x546d60 + (ulonglong)(uVar10 & 0xff) * 8);
              if (((plVar14 != (longlong *)0x0) &&
                  (cVar8 = (**(code **)(*plVar14 + 0x48))(plVar14), cVar8 != '\0')) &&
                 (*(ushort *)((longlong)plVar14 + 0xc) <= *(ushort *)(plVar13 + 0x20))) {
                plVar13[0x1e] = (longlong)plVar14;
                *(undefined4 *)((longlong)plVar13 + 0x374) = 0xffffffff;
                break;
              }
            }
            uVar10 = uVar10 + 1;
            bVar16 = uVar10 == 10;
          }
        }
        *(undefined2 *)((longlong)plVar13 + 0x102) = 0;
        *(undefined1 *)(plVar13 + 0x1f) = 0;
        *(uint *)(plVar13 + 100) = *(uint *)(plVar13 + 100) & 0xfe0fffff;
        *(undefined4 *)((longlong)plVar13 + 0xfa) = 0;
        *(undefined2 *)((longlong)plVar13 + 0xfe) = 0;
        plVar13[0x24] = 0;
        *(undefined1 *)((longlong)plVar13 + 0x11a) = 0;
        plVar13[0x26] = 0;
        *(undefined1 *)(plVar13 + 0x25) = 0;
        cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13);
        if (((cVar8 != '\0') && (plVar13 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) &&
           ((plVar13 = (longlong *)plVar13[0x1e], plVar13 != (longlong *)0x0 &&
            (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')))) {
          FUN_1417b84b0((char)plVar13[1],0);
        }
      }
      do {
        plStack_c0 = (longlong *)plStack_c0[1];
        if (plStack_c0 == plStack_b8) break;
        cVar8 = (**(code **)(puStack_c8 + 8))(&puStack_c8);
      } while (cVar8 == '\0');
      param_2 = plStackX_10;
    } while (plStack_c0 != plStack_a0);
  }
  plVar14 = (longlong *)0x0;
  puStack_a8 = &UNK_142595628;
  puStack_c8 = &UNK_142595628;
  *(undefined1 *)(param_1 + 0x1e0) = 0;
  plVar13 = *(longlong **)(param_1 + 0xc0);
  plStackX_20 = plVar13;
  if ((param_2 == (longlong *)0x0) ||
     (cVar8 = (**(code **)(*param_2 + 0x48))(param_2), cVar8 == '\0')) {
    if ((plVar13 == (longlong *)0x0) ||
       (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 == '\0')) {
      plStackX_10 = (longlong *)0x0;
      param_2 = plVar14;
    }
    else {
      plStackX_10 = (longlong *)plVar13[4];
      param_2 = plStackX_10;
    }
  }
  if ((param_2 != (longlong *)0x0) &&
     (cVar8 = (**(code **)(*param_2 + 0x48))(param_2), cVar8 != '\0')) {
    uVar10 = CONCAT31((int3)((uint)in_stack_fffffffffffffec8 >> 8),1);
    FUN_1417b49e0(param_2,param_1,0,0,uVar10);
    param_2[0x13] = (longlong)plVar13;
    uStack_f0 = *(undefined1 *)(param_1 + 8);
    if ((*(uint **)(_DAT_142e98bc8 + 0x40) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      uVar2 = **(uint **)(_DAT_142e98bc8 + 0x40);
      if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
        plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
      }
    }
    plStack_f8 = (longlong *)0x0;
    puStack_108 = &UNK_1425955f8;
    uStack_ef = 0;
    plStack_100 = plVar14;
    if (plVar14 != (longlong *)0x0) {
      do {
        cVar8 = (**(code **)(puStack_108 + 8))(&puStack_108);
        if (cVar8 != '\0') break;
        plStack_100 = (longlong *)plStack_100[1];
      } while (plStack_100 != plStack_f8);
    }
LAB_1417707b0:
    plVar13 = (longlong *)0x0;
    uStack_58 = *(undefined1 *)(param_1 + 8);
    uStack_68 = 0;
    uStack_60 = 0;
    uStack_57 = 0;
    puStack_70 = &UNK_142595628;
    if (plStack_100 != (longlong *)0x0) {
      lVar15 = *plStack_100;
      *(longlong **)(lVar15 + 0x20) = param_2;
      lVar11 = FUN_1417ea330();
      cVar8 = func_0x0001417ea420(lVar11 + 8,0x38);
      if ((cVar8 != '\0') && (*(char *)(lVar15 + 0x30) == '\0')) {
        puStack_e8 = &UNK_142578a30;
        if (_DAT_142e9a6ec != 0) {
          EnterCriticalSection(0x142e9a720);
        }
        if (_DAT_1434c86a0 == _DAT_1434c8698) {
          puStack_e0 = (uint *)0x0;
        }
        else {
          puStack_e0 = (uint *)FUN_140011170(0x1434c8668);
        }
        puVar6 = puStack_e0;
        if (_DAT_142e9a6ec != 0) {
          LeaveCriticalSection(0x142e9a720);
        }
        FUN_1417b88d0(lVar15,2,&puStack_e8,0);
        plVar14 = plVar13;
        if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if ((_DAT_1434c8630 != 0) && (*puVar6 < _DAT_1434c8660)) {
            plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puVar6 * 8);
          }
        }
        for (; plVar14 != (longlong *)0x0; plVar14 = (longlong *)plVar14[1]) {
          plVar3 = (longlong *)*plVar14;
          if ((((plVar3 != (longlong *)0x0) &&
               (cVar8 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar8 != '\0')) &&
              ((*(byte *)((longlong)plVar3 + 0x324) & 1) == 0)) &&
             (((cVar8 = (**(code **)(*plVar3 + 0x48))(plVar3), cVar8 != '\0' &&
               ((longlong *)plVar3[2] != (longlong *)0x0)) &&
              ((cVar8 = (**(code **)(*(longlong *)plVar3[2] + 0x48))(), cVar8 != '\0' &&
               ((*(char *)(plVar3[2] + 8) == '\x0e' &&
                (*(char *)((longlong)plVar3 + 0x81) == '\x02')))))))) {
            uVar10 = uVar10 & 0xffffff00;
            FUN_1417b0ba0(plVar3,param_2,param_1,0,uVar10,0,0,1,1);
          }
        }
        uStackX_8 = 0;
        if ((*(uint **)(_DAT_142e98bc8 + 0x50) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          uVar2 = **(uint **)(_DAT_142e98bc8 + 0x50);
          if ((_DAT_1434c8630 != 0) && (uVar2 < _DAT_1434c8660)) {
            plVar13 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar2 * 8);
          }
        }
        plStackX_18 = plVar13;
        func_0x00014002fda0(&plStack_88,&plStackX_18,&uStackX_8);
        plVar3 = plStack_80;
        plVar14 = plStackX_10;
        for (plVar13 = plStack_88; plVar13 != plVar3; plVar13 = (longlong *)plVar13[1]) {
          plVar4 = (longlong *)*plVar13;
          if ((((plVar4 != (longlong *)0x0) &&
               (cVar8 = (**(code **)(*plVar4 + 0x48))(plVar4), cVar8 != '\0')) &&
              ((*(byte *)((longlong)plVar4 + 0x324) & 1) == 0)) &&
             (lVar11 = FUN_14175ed80(plVar4), lVar15 == lVar11)) {
            puStack_d8 = &UNK_142578a30;
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            if (_DAT_1434c86a0 == _DAT_1434c8698) {
              puStack_d0 = (undefined4 *)0x0;
            }
            else {
              puStack_d0 = (undefined4 *)FUN_140011170(0x1434c8668);
            }
            puVar7 = puStack_d0;
            if (_DAT_142e9a6ec != 0) {
              LeaveCriticalSection(0x142e9a720);
            }
            iVar9 = FUN_1417b88d0(plVar4,2,&puStack_d8,0);
            if (iVar9 == 0) {
              uVar10 = uVar10 & 0xffffff00;
              FUN_1417b0ba0(plVar4,plVar14,param_1,0,uVar10,0,0,1,1);
            }
            puStack_d8 = &UNK_142578a30;
            if ((puVar7 != (undefined4 *)0x0) && (_DAT_1434c8628 != 0)) {
              if (_DAT_142e9a6ec != 0) {
                EnterCriticalSection(0x142e9a720);
              }
              FUN_140015010(0x1434c8620,*puVar7);
              FUN_140015180(0x1434c8668,puVar7);
              if (_DAT_142e9a6ec != 0) {
                LeaveCriticalSection(0x142e9a720);
              }
            }
            puStack_d0 = (undefined4 *)0x0;
          }
          param_2 = plStackX_10;
          puVar6 = puStack_e0;
        }
        puStack_e8 = &UNK_142578a30;
        if ((puVar6 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puVar6);
          FUN_140015180(0x1434c8668,puVar6);
          if (_DAT_142e9a6ec != 0) {
            LeaveCriticalSection(0x142e9a720);
          }
        }
        puStack_e0 = (uint *)0x0;
      }
      *(uint *)(lVar15 + 800) = *(uint *)(lVar15 + 800) | 2;
      do {
        plStack_100 = (longlong *)plStack_100[1];
        if (plStack_100 == plStack_f8) break;
        cVar8 = (**(code **)(puStack_108 + 8))(&puStack_108);
      } while (cVar8 == '\0');
      goto LAB_1417707b0;
    }
    puStack_108 = &UNK_142595628;
    iVar9 = *(int *)(param_1 + 500);
    if (iVar9 < 1) {
      uVar10 = *(uint *)((longlong)param_2 + 0xbc);
      if ((longlong)(ulonglong)uVar10 < (longlong)-iVar9) {
        iVar9 = -uVar10;
      }
      uVar10 = iVar9 + uVar10;
    }
    else {
      uVar10 = *(int *)((longlong)param_2 + 0xbc) + iVar9;
      if (999999 < uVar10) {
        uVar10 = 999999;
      }
    }
    if (999999 < uVar10) {
      uVar10 = 999999;
    }
    *(uint *)((longlong)param_2 + 0xbc) = uVar10;
    iVar9 = *(int *)(param_1 + 0x1f8);
    if (iVar9 < 1) {
      uVar10 = *(uint *)(param_2 + 0x18);
      if ((longlong)(ulonglong)uVar10 < (longlong)-iVar9) {
        iVar9 = -uVar10;
      }
      uVar10 = iVar9 + uVar10;
    }
    else {
      uVar10 = (int)param_2[0x18] + iVar9;
      if (999999 < uVar10) {
        uVar10 = 999999;
      }
    }
    if (999999 < uVar10) {
      uVar10 = 999999;
    }
    *(uint *)(param_2 + 0x18) = uVar10;
    iVar9 = *(int *)(param_1 + 0x1fc);
    if (iVar9 < 1) {
      uVar10 = *(uint *)((longlong)param_2 + 0xc4);
      if ((longlong)(ulonglong)uVar10 < (longlong)-iVar9) {
        iVar9 = -uVar10;
      }
      uVar10 = iVar9 + uVar10;
    }
    else {
      uVar10 = *(int *)((longlong)param_2 + 0xc4) + iVar9;
      if (999999 < uVar10) {
        uVar10 = 999999;
      }
    }
    if (999999 < uVar10) {
      uVar10 = 999999;
    }
    *(uint *)((longlong)param_2 + 0xc4) = uVar10;
    *(undefined1 *)((longlong)param_2 + 0x105) = 0;
    plVar13 = plStackX_20;
  }
  plVar14 = (longlong *)0x0;
  if ((*(uint **)(_DAT_142e98bc8 + 0x30) != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    uVar10 = **(uint **)(_DAT_142e98bc8 + 0x30);
    if ((_DAT_1434c8630 != 0) && (uVar10 < _DAT_1434c8660)) {
      plVar14 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar10 * 8);
    }
  }
  for (; plVar14 != (longlong *)0x0; plVar14 = (longlong *)plVar14[1]) {
    lVar15 = *plVar14;
    bVar1 = *(byte *)(lVar15 + 8);
    bVar12 = *(byte *)(param_1 + 8);
    if ((bVar12 != bVar1) && (bVar1 < 0x79)) {
      *(undefined1 *)((ulonglong)bVar1 + 0x149 + param_1) = 0;
      bVar12 = *(byte *)(param_1 + 8);
      lVar15 = *plVar14;
    }
    if ((*(byte *)(lVar15 + 8) != bVar12) && (bVar12 < 0x79)) {
      *(undefined1 *)((ulonglong)bVar12 + 0x149 + lVar15) = 0;
    }
  }
  *(undefined8 *)(param_1 + 0x1d8) = 0;
  *(undefined1 *)(param_1 + 0x1c2) = 0;
  *(undefined8 *)(param_1 + 0x1c8) = 0;
  *(undefined8 *)(param_1 + 0x1d0) = 0;
  *(undefined8 *)(param_1 + 500) = 0;
  *(undefined4 *)(param_1 + 0x1fc) = 0;
  if (((plVar13 != (longlong *)0x0) &&
      (cVar8 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar8 != '\0')) &&
     (plVar13 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) {
    *(undefined1 *)(_DAT_142e98bc8 + 0x1ed599) = 1;
  }
  return;
}

