
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_141797120(int *param_1,longlong *param_2,ushort param_3,char param_4)

{
  code *pcVar1;
  longlong lVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  uint uVar7;
  ulonglong uVar8;
  int *piVar9;
  byte bVar10;
  longlong *plVar11;
  undefined8 *puVar12;
  uint uVar13;
  longlong *plVar14;
  longlong *plVar15;
  longlong *plVar16;
  longlong *plVar17;
  bool bVar18;
  bool bVar19;
  longlong *plStack_78;
  uint *puStack_60;
  int iStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  int iStack_3c;
  
  iStack_58 = CONCAT31(iStack_58._1_3_,1);
  plVar14 = (longlong *)0x0;
  uStack_50 = (longlong *)0x0;
  uStack_48 = (longlong *)0x0;
  plVar16 = plVar14;
  if ((ushort)(param_3 - 1) < 600) {
    if (600 < (ulonglong)param_3) {
      FUN_140584f70();
      pcVar1 = (code *)swi(3);
      piVar9 = (int *)(*pcVar1)();
      return piVar9;
    }
    plVar16 = *(longlong **)(_DAT_142e98bc8 + 0x557758 + (ulonglong)param_3 * 8);
  }
  if ((*(char *)((longlong)plVar16 + 10) == '\x01') &&
     ((byte)((char)*(ushort *)((longlong)plVar16 + 0xc) - 1U) < 0x96)) {
    uVar8 = (ulonglong)*(ushort *)((longlong)plVar16 + 0xc) & 0xff;
    if (0x96 < uVar8) {
      FUN_140584f70();
      pcVar1 = (code *)swi(3);
      piVar9 = (int *)(*pcVar1)();
      return piVar9;
    }
    plVar15 = *(longlong **)(_DAT_142e98bc8 + 0x5454d8 + uVar8 * 8);
    plStack_78 = plVar14;
  }
  else {
    plStack_78 = (longlong *)0x0;
    plVar15 = plVar14;
    if ((*(char *)((longlong)plVar16 + 10) == '\x02') &&
       (plStack_78 = plVar14, (byte)((char)*(ushort *)((longlong)plVar16 + 0xc) - 1U) < 0x96)) {
      uVar8 = (ulonglong)*(ushort *)((longlong)plVar16 + 0xc) & 0xff;
      if (0x96 < uVar8) {
        FUN_140584f70();
        pcVar1 = (code *)swi(3);
        piVar9 = (int *)(*pcVar1)();
        return piVar9;
      }
      plStack_78 = *(longlong **)(_DAT_142e98bc8 + 0x583d00 + uVar8 * 8);
      plVar15 = (longlong *)0x0;
    }
  }
  if (_DAT_142e9a6ec != 0) {
    EnterCriticalSection(0x142e9a720);
  }
  if (_DAT_1434c86a0 == _DAT_1434c8698) {
    puStack_60 = (uint *)0x0;
  }
  else {
    puStack_60 = (uint *)FUN_140011170(0x1434c8668);
  }
  if (_DAT_142e9a6ec != 0) {
    LeaveCriticalSection(0x142e9a720);
  }
  FUN_141766ba0(param_2);
  bVar19 = false;
  if (*(char *)((longlong)plVar16 + 10) == '\x01') {
    bVar5 = (byte)*(undefined2 *)((longlong)plVar16 + 0xc);
    if (bVar5 < 0x97) {
      bVar5 = *(byte *)((ulonglong)bVar5 + 0x138 + (longlong)param_2);
    }
    else {
      bVar5 = 0;
    }
    if ((int)*(char *)((longlong)plVar16 + 0xe) <= (int)(uint)bVar5) {
      bVar19 = true;
    }
  }
  else if (*(char *)((longlong)plVar16 + 10) == '\x02') {
    bVar5 = (byte)*(undefined2 *)((longlong)plVar16 + 0xc);
    if (bVar5 < 0x97) {
      bVar5 = *(byte *)((ulonglong)bVar5 + 0x1cf + (longlong)param_2);
    }
    else {
      bVar5 = 0;
    }
    if ((int)*(char *)((longlong)plVar16 + 0xe) <= (int)(uint)bVar5) {
      bVar19 = true;
    }
  }
  bVar18 = false;
  cVar3 = *(char *)((longlong)plVar16 + 0xe);
  if ('\x01' < cVar3) {
    if (plVar15 == (longlong *)0x0) {
      if (plStack_78 != (longlong *)0x0) {
        if (*(byte *)(plStack_78 + 1) < 0x97) {
          bVar5 = *(byte *)((ulonglong)*(byte *)(plStack_78 + 1) + 0x1cf + (longlong)param_2);
        }
        else {
          bVar5 = 0;
        }
        if (cVar3 + -1 <= (int)(uint)bVar5) {
          bVar18 = true;
        }
      }
    }
    else if (*(byte *)(plVar15 + 1) < 0x97) {
      bVar18 = cVar3 + -1 <=
               (int)(uint)*(byte *)((ulonglong)*(byte *)(plVar15 + 1) + 0x138 + (longlong)param_2);
    }
    else {
      bVar18 = cVar3 + -1 < 1;
    }
  }
  plVar11 = plVar14;
  if ((puStack_60 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
    if ((_DAT_1434c8630 != 0) && (*puStack_60 < _DAT_1434c8660)) {
      plVar11 = *(longlong **)(_DAT_1434c8630 + (ulonglong)*puStack_60 * 8);
    }
  }
  for (; plVar11 != (longlong *)0x0; plVar11 = (longlong *)plVar11[1]) {
    plVar17 = (longlong *)*plVar11;
    if (((((plVar17 != (longlong *)0x0) &&
          (cVar3 = (**(code **)(*plVar17 + 0x48))(plVar17), cVar3 != '\0')) &&
         (*(char *)((longlong)plVar16 + 10) == *(char *)((longlong)plVar17 + 10))) &&
        (*(short *)((longlong)plVar16 + 0xc) == *(short *)((longlong)plVar17 + 0xc))) &&
       ((((byte)(*(char *)((longlong)plVar17 + 10) - 1U) < 2 &&
         (*(char *)((longlong)plVar16 + 0xe) <= *(char *)((longlong)plVar17 + 0xe))) || (bVar19))))
    {
      iStack_58 = (uint)iStack_58._1_3_ << 8;
      *param_1 = iStack_58;
      param_1[1] = 1;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      param_1[6] = 0;
      param_1[7] = iStack_3c;
      if (puStack_60 == (uint *)0x0) {
        return param_1;
      }
      if (_DAT_1434c8628 == 0) {
        return param_1;
      }
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puStack_60);
      FUN_140015180(0x1434c8668,puStack_60);
      if (_DAT_142e9a6ec == 0) {
        return param_1;
      }
      LeaveCriticalSection(0x142e9a720);
      return param_1;
    }
  }
  puVar12 = (undefined8 *)0x0;
  cVar3 = *(char *)((longlong)plVar16 + 10);
  plVar11 = (longlong *)0x0;
  if (((1 < (byte)(cVar3 - 1U)) || (cVar4 = *(char *)((longlong)plVar16 + 0xe), cVar4 < '\x02')) ||
     (bVar18)) {
    if ((((cVar3 == '\x01') && (plVar15 != (longlong *)0x0)) &&
        (plVar11 = plVar15, cVar3 = (**(code **)(*plVar15 + 0x48))(plVar15), lVar2 = _DAT_142e98bc8,
        cVar3 != '\0')) &&
       (((char)plVar15[0xf] != '\0' && (*(char *)((longlong)plVar16 + 0xe) == '\x01')))) {
      cVar3 = *(char *)((longlong)plVar15 + 0xc);
      bVar19 = _DAT_142e98bc8 == _DAT_142e98bc8 + 0x4b8;
      puVar12 = (undefined8 *)(_DAT_142e98bc8 + 0x5454d8);
      while (!bVar19) {
        plVar11 = (longlong *)*puVar12;
        if ((((plVar11 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar11 + 0x48))(), cVar4 != '\0')) &&
            ((plVar17 = (longlong *)*puVar12, plVar15 != plVar17 &&
             (*(char *)((longlong)plVar17 + 0xc) == cVar3)))) &&
           ((0x96 < *(byte *)(plVar17 + 1) ||
            (plVar11 = param_2,
            *(byte *)((ulonglong)*(byte *)(plVar17 + 1) + 0x138 + (longlong)param_2) < 3)))) {
          iStack_58 = (uint)iStack_58._1_3_ << 8;
          *param_1 = iStack_58;
          param_1[1] = 5;
          param_1[2] = 0;
          param_1[3] = 0;
          param_1[4] = 0;
          param_1[5] = 0;
          param_1[6] = 0;
          param_1[7] = iStack_3c;
          if (puStack_60 == (uint *)0x0) {
            return param_1;
          }
          if (_DAT_1434c8628 == 0) {
            return param_1;
          }
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puStack_60);
          FUN_140015180(0x1434c8668,puStack_60);
          if (_DAT_142e9a6ec == 0) {
            return param_1;
          }
          LeaveCriticalSection(0x142e9a720);
          return param_1;
        }
        bVar19 = puVar12 == (undefined8 *)(lVar2 + 0x545988);
        puVar12 = puVar12 + 1;
      }
    }
    if ((((*(char *)((longlong)plVar16 + 10) == '\x02') && (plStack_78 != (longlong *)0x0)) &&
        (plVar11 = plStack_78, cVar3 = (**(code **)(*plStack_78 + 0x48))(plStack_78),
        lVar2 = _DAT_142e98bc8, cVar3 != '\0')) &&
       (((char)plStack_78[8] != '\0' && (*(char *)((longlong)plVar16 + 0xe) == '\x01')))) {
      cVar3 = *(char *)((longlong)plStack_78 + 0xc);
      bVar19 = _DAT_142e98bc8 == _DAT_142e98bc8 + 0x4b8;
      puVar12 = (undefined8 *)(_DAT_142e98bc8 + 0x583d00);
      while (!bVar19) {
        plVar11 = (longlong *)*puVar12;
        if ((((plVar11 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar11 + 0x48))(), cVar4 != '\0')) &&
            ((plVar15 = (longlong *)*puVar12, plStack_78 != plVar15 &&
             (*(char *)((longlong)plVar15 + 0xc) == cVar3)))) &&
           ((0x96 < *(byte *)(plVar15 + 1) ||
            (plVar11 = param_2,
            *(byte *)((ulonglong)*(byte *)(plVar15 + 1) + 0x1cf + (longlong)param_2) < 3)))) {
          iStack_58 = (uint)iStack_58._1_3_ << 8;
          *param_1 = iStack_58;
          param_1[1] = 6;
          param_1[2] = 0;
          param_1[3] = 0;
          param_1[4] = 0;
          param_1[5] = 0;
          param_1[6] = 0;
          param_1[7] = iStack_3c;
          if (puStack_60 == (uint *)0x0) {
            return param_1;
          }
          if (_DAT_1434c8628 == 0) {
            return param_1;
          }
          if (_DAT_142e9a6ec != 0) {
            EnterCriticalSection(0x142e9a720);
          }
          FUN_140015010(0x1434c8620,*puStack_60);
          FUN_140015180(0x1434c8668,puStack_60);
          if (_DAT_142e9a6ec == 0) {
            return param_1;
          }
          LeaveCriticalSection(0x142e9a720);
          return param_1;
        }
        bVar19 = puVar12 == (undefined8 *)(lVar2 + 0x5841b0);
        puVar12 = puVar12 + 1;
      }
    }
    if ((((param_2 != (longlong *)0x0) &&
         (plVar11 = param_2, cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 != '\0')) &&
        (param_2 == *(longlong **)(_DAT_142e98bc8 + 0xe0))) ||
       ((param_4 != '\0' &&
        (((param_2 == (longlong *)0x0 ||
          (plVar11 = param_2, cVar3 = (**(code **)(*param_2 + 0x48))(param_2), cVar3 == '\0')) ||
         (param_2 != *(longlong **)(_DAT_142e98bc8 + 0xe0))))))) {
      plVar15 = plVar16 + 4;
      plVar17 = plVar14;
      do {
        uVar13 = (uint)plVar14;
        if (((uVar13 < 3) && (plVar11 = (longlong *)*plVar15, plVar11 != (longlong *)0x0)) &&
           (cVar3 = (**(code **)(*plVar11 + 0x48))(), cVar3 != '\0')) {
          puVar12 = (undefined8 *)(ulonglong)*(byte *)(*plVar15 + 8);
        }
        else {
          puVar12 = (undefined8 *)((ulonglong)puVar12 & 0xffffffffffffff00);
        }
        if (param_4 == '\0') {
          if (uVar13 < 3) {
            bVar5 = *(byte *)((longlong)(plVar17 + 7) + (longlong)plVar16);
          }
          else {
            bVar5 = 0;
          }
        }
        else if (uVar13 < 3) {
          bVar5 = FUN_1417979e0(*(undefined1 *)((longlong)(plVar17 + 7) + (longlong)plVar16));
        }
        else {
          bVar5 = FUN_1417979e0((ulonglong)plVar11 & 0xffffffffffffff00);
        }
        uVar7 = (uint)puVar12;
        plVar11 = (longlong *)(ulonglong)(uVar7 - 1);
        bVar10 = (byte)(uVar7 - 1);
        if (bVar10 < 0x28) {
          if (param_4 == '\0') {
            uVar7 = (uVar7 & 0xff) - 1;
            if (uVar7 < 0x28) {
              bVar6 = *(byte *)((ulonglong)uVar7 + 0xc4 + (longlong)param_2);
            }
            else {
              bVar6 = 0;
            }
          }
          else {
            uVar7 = (uVar7 & 0xff) - 1;
            if (uVar7 < 0x28) {
              bVar6 = *(byte *)((ulonglong)uVar7 + 0xc4 + *(longlong *)(_DAT_142e98bc8 + 0xe0));
            }
            else {
              bVar6 = 0;
            }
          }
          if ((bVar10 < 0x28) && (bVar6 < bVar5)) {
            iStack_58 = (uint)iStack_58._1_3_ << 8;
            *param_1 = iStack_58;
            param_1[1] = 3;
            param_1[2] = 0;
            param_1[3] = 0;
            param_1[4] = 0;
            param_1[5] = 0;
            param_1[6] = 0;
            param_1[7] = iStack_3c;
            if (puStack_60 == (uint *)0x0) {
              return param_1;
            }
            if (_DAT_1434c8628 == 0) {
              return param_1;
            }
            if (_DAT_142e9a6ec != 0) {
              EnterCriticalSection(0x142e9a720);
            }
            FUN_140015010(0x1434c8620,*puStack_60);
            FUN_140015180(0x1434c8668,puStack_60);
            if (_DAT_142e9a6ec == 0) {
              return param_1;
            }
            LeaveCriticalSection(0x142e9a720);
            return param_1;
          }
        }
        plVar14 = (longlong *)(ulonglong)(uVar13 + 1);
        plVar17 = (longlong *)((longlong)plVar17 + 1);
        plVar15 = plVar15 + 1;
      } while (uVar13 + 1 < 3);
    }
    *param_1 = iStack_58;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = iStack_3c;
    if ((puStack_60 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puStack_60);
      FUN_140015180(0x1434c8668,puStack_60);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  else {
    iStack_58 = (uint)iStack_58._1_3_ << 8;
    if (cVar3 != '\x01') {
      uStack_48 = plStack_78;
      plVar15 = uStack_50;
    }
    uStack_50 = plVar15;
    *param_1 = iStack_58;
    param_1[1] = 4;
    param_1[2] = (int)uStack_50;
    param_1[3] = uStack_50._4_4_;
    param_1[4] = (int)uStack_48;
    param_1[5] = uStack_48._4_4_;
    param_1[6] = cVar4 + -1;
    param_1[7] = iStack_3c;
    if ((puStack_60 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
      if (_DAT_142e9a6ec != 0) {
        EnterCriticalSection(0x142e9a720);
      }
      FUN_140015010(0x1434c8620,*puStack_60);
      FUN_140015180(0x1434c8668,puStack_60);
      if (_DAT_142e9a6ec != 0) {
        LeaveCriticalSection(0x142e9a720);
      }
    }
  }
  return param_1;
}

