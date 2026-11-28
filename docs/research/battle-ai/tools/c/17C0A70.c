
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1417c0a70(undefined8 param_1)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  longlong lVar6;
  undefined8 *puVar7;
  undefined8 uVar8;
  char *pcVar9;
  undefined *puVar10;
  undefined *puVar11;
  undefined8 *puVar12;
  uint uVar13;
  undefined1 auStack_6a8 [32];
  undefined1 *puStack_688;
  undefined *puStack_680;
  undefined8 uStack_678;
  undefined8 uStack_668;
  undefined8 *puStack_658;
  uint uStack_650;
  undefined4 uStack_64c;
  undefined8 uStack_648;
  undefined8 uStack_640;
  undefined8 uStack_638;
  undefined8 uStack_628;
  undefined1 auStack_620 [32];
  uint uStack_600;
  undefined1 auStack_5f0 [56];
  undefined *puStack_5b8;
  undefined4 uStack_5b0;
  undefined1 auStack_540 [160];
  undefined1 auStack_4a0 [120];
  longlong lStack_428;
  ulonglong uStack_410;
  ulonglong uStack_408;
  undefined8 uStack_400;
  undefined8 uStack_3f8;
  undefined1 auStack_1f8 [207];
  char cStack_129;
  char acStack_128 [256];
  ulonglong uStack_28;
  
  uStack_628 = 0xfffffffffffffffe;
  uStack_28 = _DAT_142c03448 ^ (ulonglong)auStack_6a8;
  puVar12 = (undefined8 *)0x0;
  uStack_678 = 0;
  puStack_680 = (undefined *)CONCAT44(puStack_680._4_4_,0x80);
  puStack_688 = (undefined1 *)CONCAT44(puStack_688._4_4_,3);
  lVar6 = CreateFileA(&UNK_1420840d8,0x80000000,1,0);
  if (lVar6 == -1) {
LAB_1417c1183:
    puVar11 = &UNK_142084088;
    puVar10 = &UNK_1420840f0;
  }
  else {
    iVar3 = GetFileSize(lVar6,0);
    CloseHandle(lVar6);
    if (iVar3 != 0x49b68) goto LAB_1417c1183;
    cVar2 = SteamAPI_RestartAppIfNecessary(0);
    if (cVar2 != '\0') goto LAB_1417c11a1;
    iVar3 = SteamInternal_SteamAPI_Init(&UNK_14268dde0,0);
    if (iVar3 == 0) {
      puVar7 = (undefined8 *)SteamInternal_ContextInit(0x142c7eca8);
      (**(code **)(*(longlong *)*puVar7 + 0xb0))((longlong *)*puVar7,&UNK_1417c1270);
      FUN_141eb1fc0();
      if (_DAT_142ea67d8 != (undefined8 *)0x0) goto LAB_1417c11a1;
      lVar6 = FUN_140014ed0();
      uStack_650 = 0x37;
      uStack_648 = 0;
      puStack_658 = (undefined8 *)
                    (**(code **)(**(longlong **)(lVar6 + 0x28) + 0x28))
                              (*(longlong **)(lVar6 + 0x28),0x28,&uStack_650);
      _DAT_142ea67d8 = puVar12;
      if (puStack_658 != (undefined8 *)0x0) {
        *puStack_658 = &UNK_14271bb38;
        puStack_658[1] = 0;
        puStack_658[2] = 0;
        puStack_658[3] = 0;
        puStack_658[4] = 0;
        _DAT_142ea67d8 = puStack_658;
      }
      if (_DAT_142ea67d8 == (undefined8 *)0x0) goto LAB_1417c11a1;
      lVar6 = FUN_1417ea330();
      func_0x0001417e4f00(lVar6 + 8,lVar6 + 0x90);
      uVar8 = FUN_1417ea330();
      FUN_1417e0660(uVar8);
      puVar7 = _DAT_142ea67d8;
      lVar6 = FUN_1417ea330();
      if (lVar6 != 0) {
        *(int *)(puVar7 + 1) = (int)*(undefined8 *)(lVar6 + 0x74);
        *(int *)((longlong)puVar7 + 0xc) = (int)((ulonglong)*(undefined8 *)(lVar6 + 0x74) >> 0x20);
        *(int *)(puVar7 + 2) = (int)*(undefined8 *)(lVar6 + 0x74);
        *(int *)((longlong)puVar7 + 0x14) = (int)((ulonglong)*(undefined8 *)(lVar6 + 0x74) >> 0x20);
        cVar2 = func_0x0001417ea420(lVar6 + 8,0x1b);
        *(uint *)(puVar7 + 3) = (uint)(cVar2 == '\0');
      }
      _DAT_142ea6798 = 1;
      _DAT_142c7c3c0 = 0xffffffff;
      iVar3 = CoInitialize(0);
      puVar7 = puVar12;
      if (-1 < iVar3) {
        do {
          cVar2 = *(char *)(puVar7 + 0x2858fdaa);
          acStack_128[(longlong)puVar7] = cVar2;
          puVar7 = (undefined8 *)((longlong)puVar7 + 1);
        } while (cVar2 != '\0');
        pcVar1 = &cStack_129;
        do {
          pcVar9 = pcVar1;
          pcVar1 = pcVar9 + 1;
        } while (*pcVar1 != '\0');
        *(undefined4 *)pcVar1 = _DAT_1420c2968;
        *(undefined4 *)(pcVar9 + 5) = _UNK_1420c296c;
        *(undefined4 *)(pcVar9 + 9) = _UNK_1420c2970;
        *(undefined4 *)(pcVar9 + 0xd) = _UNK_1420c2974;
        *(undefined4 *)(pcVar9 + 0x11) = _DAT_1420c2978;
        *(undefined2 *)(pcVar9 + 0x15) = _DAT_1420c297c;
        _DAT_142c7c3f8 = CreateMutexA(0,0,acStack_128);
        if (_DAT_142c7c3f8 != 0) {
          iVar3 = GetLastError();
          if (iVar3 == 0xb7) {
            CloseHandle(_DAT_142c7c3f8);
            _DAT_142c7c3f8 = 0;
          }
          else if (_DAT_142c7c3f8 != 0) {
            _DAT_142c7c3a8 = param_1;
            iVar3 = FUN_141ea9ef0(0x142c7c3a0);
            if (iVar3 != 0) {
              InitializeCriticalSection(0x142c7c4a0);
              puStack_658 = (undefined8 *)0x0;
              iVar3 = FUN_141ea9a30(0x142c7c3a0,&puStack_658,&uStack_650);
              if (iVar3 != 0) {
                _DAT_142ea67c0 = _DAT_142c7c3a8;
                _DAT_142ea67c8 = uStack_64c;
                uRam0000000142ea67cc = (undefined4)uStack_648;
                uRam0000000142ea67d0 = uStack_648._4_4_;
                uRam0000000142ea67d4 = (undefined4)uStack_640;
                puStack_680 = &DAT_142ea67bc;
                puStack_688 = (undefined1 *)((ulonglong)puStack_688 & 0xffffffff00000000);
                CreateThread(0,0,FUN_141ea5630,&DAT_142ea67c0);
              }
              FUN_1416a8ea0(&puStack_5b8);
              iVar3 = FUN_14169d330(&puStack_5b8);
              if (iVar3 == 0) {
                FUN_141ea55c0();
              }
              else {
                puVar7 = puVar12;
                if (_DAT_142ea67bc != 0) {
                  PostThreadMessageA(_DAT_142ea67bc,0x800f,0,0);
                }
                do {
                  Sleep(1);
                  if (9999 < (uint)puVar7) break;
                  puVar7 = (undefined8 *)(ulonglong)((uint)puVar7 + 1);
                } while (_DAT_142ea67a8 != 0);
                uVar4 = *(undefined4 *)((longlong)_DAT_142ea67d8 + 0xc);
                uVar5 = *(undefined4 *)(_DAT_142ea67d8 + 1);
                GetCurrentThreadId();
                uStack_678 = CONCAT44(uStack_678._4_4_,0x62);
                puStack_680 = (undefined *)CONCAT44(puStack_680._4_4_,uVar4);
                puStack_688 = (undefined1 *)CONCAT44(puStack_688._4_4_,uVar5);
                SetWindowPos(_DAT_142c7c3b8,0xffffffffffffffff,0);
                GetCurrentThreadId();
                UpdateWindow(_DAT_142c7c3b8);
                GetCurrentThreadId();
                EnableWindow(_DAT_142c7c3b8);
                _DAT_142c7c478 = (uint)(DAT_143503925 != '\0');
                puVar7 = puVar12;
                if (_DAT_142ea6858 != 0) {
                  if (*(char *)(_DAT_142ea6858 + 0x12) == '\0') {
                    iVar3 = FUN_14125eb40();
                    puVar7 = (undefined8 *)(longlong)iVar3;
                  }
                  else {
                    QueryPerformanceCounter(&puStack_658);
                    puVar7 = puStack_658;
                  }
                }
                uStack_410 = (ulonglong)((longlong)puVar7 * 1000) /
                             *(ulonglong *)(_DAT_142ea6858 + 0x18);
                uStack_400 = 0;
                uStack_3f8 = 0;
                uStack_408 = uStack_410;
                GetSystemInfo(auStack_620,
                              (ulonglong)((longlong)puVar7 * 1000) %
                              *(ulonglong *)(_DAT_142ea6858 + 0x18));
                if (uStack_600 != 2) {
                  GetSystemInfo(auStack_5f0);
                }
                uStack_64c = 0x40000;
                uStack_640 = 0;
                uStack_648 = 1;
                uStack_638 = 0;
                iVar3 = *(int *)(_DAT_143510100 + 0x30);
                if (iVar3 != -1) {
                  if (iVar3 == 0) {
                    puVar12 = *(undefined8 **)(lStack_428 + 0xe0);
                  }
                  else {
                    for (puVar7 = *(undefined8 **)(lStack_428 + 0x300);
                        (puVar12 = (undefined8 *)0x0, puVar7 != (undefined8 *)0x0 &&
                        ((puVar12 = (undefined8 *)*puVar7, puVar12 == (undefined8 *)0x0 ||
                         (iVar3 != *(int *)((longlong)puVar12 + 0x34)))));
                        puVar7 = (undefined8 *)puVar7[1]) {
                    }
                  }
                }
                iVar3 = *(int *)(puVar12 + 5);
                uVar8 = *(undefined8 *)(_DAT_143510100 + 0x10);
                GetSystemInfo(auStack_620);
                if (iVar3 + 2U < uStack_600) {
                  uStack_650 = (uStack_600 - iVar3) - 2;
                }
                else {
                  uStack_650 = 4;
                }
                uVar13 = 0x10;
                if (_DAT_142ea67a4 != 0) {
                  uVar13 = 8;
                }
                if (uStack_650 < 4) {
                  uStack_650 = 4;
                }
                else if (uVar13 < uStack_650) {
                  uStack_650 = uVar13;
                }
                uStack_668 = uVar8;
                FUN_140b161d0(lStack_428);
                uStack_5b0 = 1;
                FUN_14169d100(&puStack_5b8);
                DeleteCriticalSection(0x142c7c4a0);
                if (_DAT_142c7c3f8 != 0) {
                  CloseHandle();
                  _DAT_142c7c3f8 = 0;
                }
                _DAT_142c7c3b8 = 0;
                UnregisterClassW(&UNK_1420c28e0,_DAT_142c7c3a8);
                CoUninitialize();
                _DAT_142c7c3c0 = 0xffffffff;
                FUN_141ea55c0();
              }
              puStack_5b8 = &UNK_14265a4c8;
              FUN_141228da4(auStack_4a0,8,10,_guard_check_icall);
              FUN_141228da4(auStack_540,8,10,_guard_check_icall);
              puStack_5b8 = &UNK_14265a458;
              goto LAB_1417c11a1;
            }
            goto LAB_1417c0d61;
          }
        }
        uVar8 = FUN_14169b4b0();
        lVar6 = FindWindowW(&UNK_1420c28e0,uVar8);
        if (lVar6 == 0) {
          FUN_14124e4c0(auStack_1f8,0,200);
          uVar4 = lstrlenA(&UNK_1420c2800);
          uVar5 = FUN_1417f3250();
          puStack_680 = (undefined *)CONCAT44(puStack_680._4_4_,100);
          puStack_688 = auStack_1f8;
          iVar3 = MultiByteToWideChar(uVar5,0,&UNK_1420c2800,uVar4);
          if (iVar3 != 0) {
            uVar8 = FUN_14169b4b0();
            MessageBoxW(0,auStack_1f8,uVar8,0);
            FUN_141ea55c0();
            goto LAB_1417c11a1;
          }
        }
        else {
          iVar3 = IsIconic(lVar6);
          if (iVar3 != 0) {
            ShowWindow(lVar6,9);
          }
          uVar8 = GetLastActivePopup(lVar6);
          SetForegroundWindow(uVar8);
        }
      }
LAB_1417c0d61:
      FUN_141ea55c0();
      goto LAB_1417c11a1;
    }
    puVar11 = &UNK_142084104;
    puVar10 = &UNK_142084090;
  }
  MessageBoxA(0,puVar10,puVar11,0x10);
LAB_1417c11a1:
  FUN_1412286e0(uStack_28 ^ (ulonglong)auStack_6a8);
  return;
}

