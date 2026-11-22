# 분석한 함수 근거

원본 파일 해시: `9ad4af486c7e8fe73f4d30cd446ab39cf61f0667a0c7327197512460b919c649`

주소는 원본 파일의 주소가 아니라 실행 시 확보하는 공통 메모리 시작점에 대한 상대 주소다.
`0x200000` 묶음은 `hid.dll+0x1EC000`, `0x120000` 묶음은 `hid.dll+0x1D3B30`에서 복원했다.
분석용 파일에는 도구가 읽을 수 있도록 임시 실행 파일 머리말을 붙였다. 원본과 설치 파일은 변경하지 않았다.

## `0x203424`

근거 식별자: `ev_4af95499c3500a0e01fc6d2d1373de6629d06ec6703a8efb7304f172ea99d0ec`

```c

bool FUN_00203424(longlong param_1,longlong param_2,longlong *param_3,longlong *param_4,
                 longlong param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  bool bVar4;
  undefined8 uVar5;
  bool bVar6;
  char cVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  longlong lVar12;
  longlong lVar13;
  int *piVar14;
  ulonglong uVar15;
  longlong lVar16;
  int iVar17;
  longlong *plVar18;
  longlong *plVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  longlong lVar24;
  int iVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  undefined8 local_78;
  int local_70;
  undefined8 local_6c;
  float local_58;
  int local_54;
  int local_50;
  int local_4c;
  longlong local_48;
  
  if (((((*(uint *)(param_1 + 0x113c) & 0x900) != 0x900) ||
       (iVar20 = 0, *(int *)(param_1 + 0x1054) == 0)) ||
      (cVar7 = FUN_00205450(param_1,param_2,param_3), cVar7 == '\0')) ||
     ((cVar7 = FUN_00203e24(param_2,param_4), cVar7 == '\0' ||
      (lVar12 = FUN_0020b828((longlong)param_4), lVar12 == 0)))) {
    return false;
  }
  lVar12 = FUN_0020b828((longlong)param_3);
  lVar13 = FUN_0020b828((longlong)param_4);
  if (lVar13 == lVar12) {
    return false;
  }
  if (param_5 == 0) {
    return false;
  }
  local_50 = FUN_002053c4(param_1,param_2,(longlong)param_3);
  if (local_50 < 0xc) {
    return false;
  }
  if (*(char *)((longlong)param_4 + 0x105) != '\0') {
    return false;
  }
  if (*(char *)((longlong)param_4 + 0xe9) != '\0') {
    return false;
  }
  lVar12 = param_3[0x12];
  if (lVar12 == 0) {
    return false;
  }
  plVar18 = param_4;
  lVar13 = FUN_0020b828((longlong)param_4);
  if (*(longlong *)(lVar12 + 0x30) == lVar13) {
    return false;
  }
  if ((*(longlong *)(lVar12 + 0x38) != 0) && (*(longlong *)(lVar12 + 0x38) == param_4[3])) {
    return false;
  }
  lVar12 = FUN_0020b828((longlong)plVar18);
  if (lVar12 == 0) {
    return false;
  }
  if (0x77 < *(byte *)(lVar12 + 8) - 1) {
    return false;
  }
  uVar15 = (ulonglong)*(byte *)(lVar12 + 8);
  plVar18 = param_3;
  lVar12 = FUN_0020b828((longlong)param_3);
  if ('\0' < *(char *)(lVar12 + 0x149 + uVar15)) {
    return false;
  }
  lVar12 = FUN_0020b828((longlong)plVar18);
  iVar23 = iVar20;
  if (*(longlong *)(lVar12 + 0x1c8) != 0) {
    lVar12 = FUN_0020b828((longlong)param_4);
    lVar13 = FUN_0020b828((longlong)param_3);
    if (*(longlong *)(lVar13 + 0x1c8) == *(longlong *)(lVar12 + 0x1c8)) {
      return false;
    }
  }
  do {
    lVar24 = (longlong)(iVar23 << 4);
    lVar12 = FUN_0020b828((longlong)param_4);
    plVar18 = param_3;
    lVar13 = FUN_0020b828((longlong)param_3);
    if (*(longlong *)(lVar24 + 0x338 + lVar13) == lVar12) {
      return false;
    }
    lVar12 = FUN_0020b828((longlong)plVar18);
    if (*(longlong **)(lVar24 + 0x668 + lVar12) == param_4) {
      return false;
    }
    iVar23 = iVar23 + 1;
  } while (iVar23 < 0x33);
  bVar4 = false;
  do {
    if (*(longlong **)((longlong)param_3 + (longlong)iVar20 + 0x20) == param_4) {
      bVar4 = true;
    }
    iVar20 = iVar20 + 8;
  } while (iVar20 != 0x30);
  if (!bVar4) {
    return false;
  }
  if ((*(ushort *)(param_4 + 0x24) & 0x880) != 0) {
    return false;
  }
  piVar14 = (int *)FUN_00205298(&local_78,param_2);
  if (*piVar14 == 0) {
    return false;
  }
  if (piVar14[1] != 0) {
    return false;
  }
  fVar28 = *(float *)(param_5 + -0x78);
  if (fVar28 < 0.0) {
    return false;
  }
  if (1.0 <= fVar28) {
    return false;
  }
  lVar12 = (ulonglong)*(byte *)(param_3 + 1) * 0x1000;
  if (*(int *)(lVar12 + 0x40000 + param_1) != 0x1cc) {
    return false;
  }
  local_48 = *(longlong *)(lVar12 + 0x40028 + param_1);
  if (local_48 == 0) {
    return false;
  }
  if (*(longlong **)(lVar12 + 0x40008 + param_1) != param_3) {
    return false;
  }
  lVar13 = *(longlong *)(param_2 + 0x2e98bc8);
  if (*(longlong *)(lVar12 + 0x40010 + param_1) != lVar13) {
    return false;
  }
  lVar24 = FUN_0020b828((longlong)param_3);
  if (*(longlong *)(lVar12 + 0x40018 + param_1) != lVar24) {
    return false;
  }
  if (*(int *)(lVar12 + 0x40020 + param_1) != *(int *)(param_1 + 0x1450)) {
    return false;
  }
  iVar20 = FUN_00215f70(lVar13);
  if (*(int *)(lVar12 + 0x40004 + param_1) != iVar20) {
    return false;
  }
  piVar14 = FUN_00213af4((int *)&local_78,param_1,param_2,(longlong)param_3,0,0,1,10);
  iVar20 = piVar14[1];
  uVar5 = *(undefined8 *)piVar14;
  iVar23 = piVar14[2];
  uVar1 = *(undefined8 *)(piVar14 + 3);
  piVar14 = FUN_00213af4((int *)&local_78,param_1,param_2,(longlong)param_4,0,0,0,10);
  uVar2 = *(undefined8 *)piVar14;
  iVar11 = piVar14[2];
  uVar3 = *(undefined8 *)(piVar14 + 3);
  local_78 = uVar5;
  local_70 = iVar23;
  local_6c = uVar1;
  uVar15 = FUN_00202d58(param_1,(longlong)param_3);
  lVar12 = FUN_0020aff8((longlong)&local_78,(int)uVar15);
  iVar10 = *(int *)((longlong)param_4 + 0xc4);
  iVar8 = (int)lVar12;
  iVar25 = iVar8;
  local_78 = uVar2;
  local_70 = iVar11;
  local_6c = uVar3;
  lVar12 = FUN_0020aff8((longlong)&local_78,iVar10);
  iVar17 = 0;
  iVar9 = (int)lVar12;
  iVar22 = 0;
  lVar12 = 1;
  iVar21 = 1;
  if ((((iVar23 == 0 && iVar11 == 0) && (0 < iVar20)) && (0 < iVar25)) &&
     ((0 < iVar9 && (iVar10 - 1U < 999999)))) {
    iVar20 = 0;
    iVar17 = 0;
    do {
      plVar18 = *(longlong **)((longlong)(iVar20 * 8) + 0x20 + (longlong)param_4);
      iVar23 = iVar22;
      iVar11 = iVar17;
      if (((plVar18 != (longlong *)0x0) && (plVar18 != param_3)) && (plVar18 != param_4)) {
        lVar13 = param_2;
        cVar7 = FUN_00203e24(param_2,plVar18);
        if ((((cVar7 == '\0') ||
             (plVar19 = plVar18, lVar24 = FUN_0020b828((longlong)plVar18), lVar24 == 0)) ||
            (lVar24 = FUN_0020b828((longlong)plVar19), lVar24 == 0)) ||
           (uVar15 = (ulonglong)*(byte *)(lVar24 + 8),
           0x77 < (uint)*(byte *)(lVar24 + 8) - (int)lVar12)) {
          iVar21 = 2;
          iVar25 = iVar8;
          goto LAB_002039b8;
        }
        plVar19 = param_4;
        lVar16 = FUN_0020b828((longlong)param_4);
        if ((((lVar24 == lVar16) ||
             (lVar16 = FUN_0020b828((longlong)plVar19), '\0' < *(char *)(uVar15 + 0x149 + lVar16)))
            || ((lVar16 = FUN_0020b828((longlong)plVar19), *(longlong *)(lVar16 + 0x1c8) != 0 &&
                (lVar16 = FUN_0020b828((longlong)plVar19),
                *(longlong *)(lVar16 + 0x1c8) == *(longlong *)(lVar24 + 0x1c8))))) &&
           ((*(char *)((longlong)plVar18 + 0x105) == '\0' &&
            (*(char *)((longlong)plVar18 + 0xe9) == '\0')))) {
          piVar14 = FUN_00213af4((int *)&local_78,param_1,lVar13,(longlong)plVar18,0,0,(byte)lVar12,
                                 5);
          if ((piVar14[2] != 0) || (999999 < *(uint *)((longlong)plVar18 + 0xc4))) {
            iVar21 = 2;
            lVar12 = 1;
            iVar25 = iVar8;
            goto LAB_002039b8;
          }
          local_70 = 0;
          local_78 = *(undefined8 *)piVar14;
          local_6c = *(undefined8 *)(piVar14 + 3);
          lVar13 = FUN_0020aff8((longlong)&local_78,(int)*(uint *)((longlong)plVar18 + 0xc4) / 2);
          lVar12 = 1;
          iVar10 = (int)lVar13;
          iVar23 = iVar17;
          iVar11 = iVar10;
          if ((iVar10 <= iVar17) && (iVar23 = iVar22, iVar11 = iVar17, iVar22 < iVar10)) {
            iVar23 = iVar10;
          }
        }
      }
      iVar17 = iVar11;
      iVar22 = iVar23;
      iVar20 = iVar20 + (int)lVar12;
    } while (iVar20 < 6);
    iVar21 = 0;
    iVar25 = iVar8;
  }
LAB_002039b8:
  fVar26 = (float)(*(uint *)(param_1 + 0x1040) >> 0x18);
  if ((int)fVar26 < (int)*(uint *)(param_1 + 0x10a8)) {
    fVar26 = (float)*(uint *)(param_1 + 0x10a8);
  }
  if ((int)fVar26 < 0x1e) {
    fVar26 = 4.2039e-44;
  }
  if (100 < (int)fVar26) {
    return false;
  }
  local_4c = iVar22 + iVar17;
  lVar13 = (longlong)local_4c * (longlong)(int)fVar26 + 99;
  lVar13 = SUB168(SEXT816(-0x5c28f5c28f5c28f5) * SEXT816(lVar13),8) + lVar13;
  lVar13 = ((lVar13 >> 6) - (lVar13 >> 0x3f)) + (longlong)iVar9;
  iVar20 = (int)lVar13;
  if (100000000 < lVar13) {
    iVar20 = 100000000;
  }
  if (lVar13 < lVar12) {
    iVar20 = (int)lVar12;
  }
  if ((iVar21 != 0) || (iVar21 = 3, (longlong)iVar25 * 100 < (longlong)iVar20 * 0x69))
  goto LAB_00203b9e;
  local_54 = 0;
  local_58 = fVar26;
  lVar12 = FUN_00206ee8(param_1,param_2,param_3);
  iVar21 = 0;
  if (lVar12 == 0) {
LAB_00203b67:
    fVar27 = 1.1;
  }
  else {
    bVar4 = false;
    bVar6 = false;
    for (iVar23 = 0; iVar23 < 6; iVar23 = iVar23 + 1) {
      lVar13 = (longlong)(iVar23 * 0x60);
      if ((((*(longlong **)(lVar12 + 0x80 + lVar13) == param_4) &&
           (cVar7 = FUN_00206df0(param_1,param_2,(longlong)param_3,
                                 (undefined8 *)(lVar12 + 0x80 + lVar13)), bVar4 = bVar6,
           cVar7 != '\0')) &&
          (iVar11 = FUN_00215f70(*(longlong *)(param_2 + 0x2e98bc8)),
          iVar11 - *(int *)(lVar12 + 0x90 + lVar13) < 4)) &&
         (((*(int *)(lVar12 + 0xd4 + lVar13) == 0x1a6 && (0 < *(int *)(lVar12 + 200 + lVar13))) &&
          ((0 < *(int *)(lVar12 + 0xbc + lVar13) &&
           (*(int *)(lVar12 + 0xa0 + lVar13) < *(int *)(lVar12 + 0xd0 + lVar13))))))) {
        uVar15 = FUN_00202d58(param_1,(longlong)param_3);
        if (*(int *)(lVar12 + 0xd0 + lVar13) <= (int)uVar15) {
          bVar6 = true;
          bVar4 = true;
        }
      }
    }
    iVar21 = local_54;
    fVar26 = local_58;
    if (!bVar4) goto LAB_00203b67;
    fVar27 = 1.2;
  }
  if ((float)iVar8 / (float)iVar20 <= fVar27) {
    fVar27 = (float)iVar8 / (float)iVar20;
  }
  *(float *)(param_5 + -0x78) = fVar27;
  iVar25 = iVar8;
LAB_00203b9e:
  local_78 = CONCAT44(fVar26,0x1b0);
  local_70 = iVar20;
  local_58 = fVar28;
  FUN_0020d454(param_1,param_2,param_3,param_4,0x7b,iVar21,(uint)(iVar21 == 0),fVar28,
               *(undefined4 *)(param_5 + -0x78),iVar25,iVar9,local_4c,local_50,0x69,local_48,
               (longlong)&local_78);
  return iVar21 == 0;
}


```

## `0x202f98`

근거 식별자: `ev_1b2d19447eaf7425121f71deed40a53c546f7fd90da7d21c2c33da2709737239`

```c

undefined8
FUN_00202f98(longlong param_1,longlong param_2,longlong *param_3,longlong *param_4,longlong param_5)

{
  int iVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  char cVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  longlong lVar9;
  int *piVar10;
  ulonglong uVar11;
  int iVar12;
  longlong *plVar13;
  longlong *plVar14;
  int iVar15;
  longlong lVar16;
  longlong lVar17;
  int iVar18;
  ulonglong uVar19;
  float fVar20;
  undefined8 local_58;
  undefined4 local_50;
  undefined8 local_4c;
  
  if ((*(uint *)(param_1 + 0x113c) & 0x100) != 0) {
    cVar5 = FUN_00205450(param_1,param_2,param_3);
    iVar18 = 0;
    if (((cVar5 != '\0') && (cVar5 = FUN_00203e24(param_2,param_4), cVar5 != '\0')) &&
       (lVar7 = FUN_0020b828((longlong)param_4), lVar7 != 0)) {
      lVar7 = FUN_0020b828((longlong)param_3);
      lVar8 = FUN_0020b828((longlong)param_4);
      if (((((lVar8 != lVar7) && (*(char *)((longlong)param_4 + 0x105) == '\0')) &&
           ((*(char *)((longlong)param_4 + 0xe9) == '\0' &&
            ((param_5 != 0 && (iVar6 = FUN_002053c4(param_1,param_2,(longlong)param_3), 5 < iVar6)))
            ))) && (fVar20 = *(float *)(param_5 + -0x78), 0.7 <= fVar20)) &&
         (((fVar20 < 1.0 &&
           (lVar7 = *(longlong *)(param_2 + 0x2e98bc8), param_3 != *(longlong **)(lVar7 + 0x1edf08))
           ) && (param_3 != *(longlong **)(lVar7 + 0x1edfb0))))) {
        uVar11 = 0;
        uVar19 = 1;
        iVar15 = iVar18;
        do {
          plVar13 = *(longlong **)((longlong)param_3 + (longlong)(iVar15 * 8) + 0x20);
          if (plVar13 != (longlong *)0x0) {
            cVar5 = FUN_00203e24(param_2,plVar13);
            if (cVar5 == '\0') {
              return 0;
            }
            plVar14 = plVar13;
            lVar8 = FUN_0020b828((longlong)plVar13);
            if (lVar8 == 0) {
              return 0;
            }
            if (plVar14 == param_4) {
              uVar11 = uVar19 & 0xff;
            }
            else {
              lVar8 = FUN_0020b828((longlong)plVar13);
              lVar9 = FUN_0020b828((longlong)param_3);
              if (lVar8 != lVar9) {
                return 0;
              }
            }
          }
          iVar15 = iVar15 + (int)uVar19;
        } while (iVar15 < 6);
        if ((char)uVar11 != '\0') {
          uVar11 = 0;
          do {
            plVar13 = *(longlong **)((longlong)iVar18 + 0x20 + (longlong)param_4);
            cVar5 = FUN_00203e24(param_2,plVar13);
            if ((cVar5 != '\0') && (plVar13 != param_3)) {
              lVar8 = FUN_0020b828((longlong)plVar13);
              lVar9 = FUN_0020b828((longlong)param_4);
              if ((lVar8 == lVar9) &&
                 ((*(char *)((longlong)plVar13 + 0x105) == '\0' &&
                  (uVar11 = uVar11 & 0xff, *(char *)((longlong)plVar13 + 0xe9) == '\0')))) {
                uVar11 = uVar19 & 0xffffffff;
              }
            }
            iVar18 = iVar18 + 8;
          } while (iVar18 != 0x30);
          if (((char)uVar11 != '\0') &&
             (iVar18 = *(int *)((longlong)param_4 + 0xc4), iVar18 - 1U < 999999)) {
            piVar10 = FUN_00213af4((int *)&local_58,param_1,param_2,(longlong)param_3,0,0,
                                   (byte)uVar19,10);
            iVar15 = piVar10[1];
            uVar4 = *(undefined8 *)piVar10;
            iVar12 = piVar10[2];
            uVar2 = *(undefined8 *)(piVar10 + 3);
            piVar10 = FUN_00213af4((int *)&local_58,param_1,param_2,(longlong)param_4,0,0,0,10);
            uVar3 = *(undefined8 *)piVar10;
            iVar1 = piVar10[4];
            if ((iVar12 == 0 && piVar10[2] == 0) &&
               ((0 < iVar15 && (iVar15 = piVar10[3], 0 < iVar15)))) {
              local_50 = 0;
              local_58 = uVar4;
              local_4c = uVar2;
              uVar11 = FUN_00202d58(param_1,(longlong)param_3);
              lVar8 = FUN_0020aff8((longlong)&local_58,(int)uVar11);
              lVar17 = (longlong)(int)lVar8;
              local_50 = 0;
              local_4c = CONCAT44(iVar1,iVar15);
              local_58 = uVar3;
              lVar9 = FUN_0020aff8((longlong)&local_58,iVar18);
              uVar11 = 0;
              iVar18 = (int)lVar9;
              if ((0 < (int)lVar17) && ((0 < iVar18 && ((longlong)iVar18 * 0x73 <= lVar17 * 100))))
              {
                lVar9 = FUN_00206ee8(param_1,param_2,param_3);
                if (param_3 != (longlong *)0x0) {
                  uVar11 = (ulonglong)*(byte *)(param_3 + 1);
                }
                iVar15 = FUN_00215f70(lVar7);
                if (lVar9 != 0) {
                  lVar16 = uVar11 * 0x400;
                  lVar17 = *(longlong *)(lVar16 + 0x20020 + param_1);
                  if ((((lVar17 != 0) && (*(longlong **)(lVar16 + 0x20000 + param_1) == param_3)) &&
                      (*(longlong *)(lVar16 + 0x20008 + param_1) == lVar7)) &&
                     ((lVar7 = FUN_0020b828((longlong)param_3),
                      *(longlong *)(lVar16 + 0x20010 + param_1) == lVar7 &&
                      (*(int *)(lVar16 + 0x2001c + param_1) == *(int *)(param_1 + 0x1450))))) {
                    iVar12 = iVar15 + -1;
                    iVar12 = (int)(((longlong)iVar12 / 3 + ((longlong)iVar12 >> 0x3f) & 0xffffffffU)
                                  >> 0x1f) + 1 + iVar12 / 3 + (iVar12 >> 0x1f);
                    if ((*(int *)(lVar9 + 0x3a0) != iVar12) ||
                       ((*(longlong *)(lVar9 + 0x3b0) == lVar17 &&
                        (*(float *)(lVar9 + 0x3b8) < fVar20)))) {
                      *(longlong *)(lVar9 + 0x3b0) = lVar17;
                      *(int *)(lVar9 + 0x3a0) = iVar12;
                      *(float *)(lVar9 + 0x3b8) = fVar20;
                      *(int *)(lVar9 + 0x3a4) = iVar15;
                      *(longlong **)(lVar9 + 0x3a8) = param_4;
                      FUN_0020d454(param_1,param_2,param_3,param_4,0x66,0,1,fVar20,iVar6,(int)lVar8,
                                   iVar18,0x73,iVar12,0,param_5,0);
                      return 1;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return 0;
}


```

## `0x213af4`

근거 식별자: `ev_c6751e9b7dc420400b3ff5082a5a65d568d788f799f01db65ace2dd6d87e546e`

```c

int * FUN_00213af4(int *param_1,longlong param_2,longlong param_3,longlong param_4,longlong param_5,
                  longlong param_6,byte param_7,int param_8)

{
  undefined8 uVar1;
  longlong *plVar2;
  undefined1 auVar3 [16];
  bool bVar4;
  bool bVar5;
  int *piVar6;
  longlong lVar7;
  longlong lVar8;
  ulonglong uVar9;
  int iVar10;
  uint uVar11;
  longlong lVar12;
  longlong lVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  longlong lVar18;
  int iVar19;
  int iVar20;
  int local_90;
  int local_78;
  undefined8 local_74;
  int aiStack_6c [13];
  
  param_1[0] = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  if (param_4 == 0) {
    return param_1;
  }
  iVar19 = *(int *)(param_2 + 0xe8c00);
  lVar13 = (ulonglong)*(byte *)(param_4 + 8) * 0x400 + param_2;
  piVar6 = (int *)FUN_00205298((undefined8 *)&local_78,param_3);
  lVar18 = 0x20c49ba5e353f7cf;
  iVar14 = *piVar6;
  uVar1 = *(undefined8 *)(piVar6 + 1);
  if ((*(int *)(lVar13 + 0xdbc00) != iVar19) || (*(longlong *)(lVar13 + 0xdbc08) != param_4)) {
    lVar7 = 0;
    do {
      *(undefined8 *)(lVar13 + 0xdbc00 + lVar7 * 8) = 0;
      lVar7 = lVar7 + 1;
    } while (lVar7 != 0x80);
    lVar7 = lVar13 + 0xdbc40;
    *(int *)(lVar13 + 0xdbc00) = iVar19;
    iVar19 = 0;
    *(longlong *)(lVar13 + 0xdbc08) = param_4;
    lVar12 = param_3 + 0x2688548;
    do {
      plVar2 = *(longlong **)(*(longlong *)(param_3 + 0x2e98bc8) + 0x21bdf0 + (longlong)iVar19);
      if ((((plVar2 != (longlong *)0x0) && (*plVar2 == lVar12)) && (plVar2[4] == param_4)) &&
         (lVar8 = FUN_0020b828(param_4), plVar2[3] == lVar8)) {
        if (plVar2[2] == 0) {
          *(int *)(lVar13 + 0xdbc18) = *(int *)(lVar13 + 0xdbc18) + 1;
LAB_00213c10:
          *(int *)(lVar13 + 0xdbc28) = *(int *)(lVar13 + 0xdbc28) + 1;
        }
        else if ((byte)(*(char *)(plVar2[2] + 8) - 1U) < 7) {
          *(int *)(lVar13 + 0xdbc10) = *(int *)(lVar13 + 0xdbc10) + 1;
          if ((*(char *)((longlong)plVar2 + 0x319) == '\0') && ((*(byte *)(plVar2 + 100) & 1) != 0))
          {
            bVar4 = false;
          }
          else {
            *(int *)(lVar13 + 0xdbc20) = *(int *)(lVar13 + 0xdbc20) + 1;
            bVar4 = true;
          }
          if (((iVar14 == 0) || (200000 < *(uint *)((longlong)plVar2 + 0x374))) ||
             (lVar8 = (longlong)(int)*(uint *)(plVar2 + 0x6d), 3000 < *(uint *)(plVar2 + 0x6d))) {
            *(int *)(lVar13 + 0xdbc18) = *(int *)(lVar13 + 0xdbc18) + 1;
            if (bVar4) goto LAB_00213c10;
          }
          else {
            local_78 = iVar14;
            local_74 = uVar1;
            uVar9 = FUN_00200704(*(uint *)((longlong)plVar2 + 0x374),&local_78);
            iVar10 = (int)uVar9;
            auVar3 = SEXT816(lVar18) * SEXT816(lVar8 * iVar10);
            local_90 = (int)(auVar3._8_8_ >> 7) - (auVar3._12_4_ >> 0x1f);
            FUN_0020a558(lVar7,(longlong)plVar2,iVar10,0);
            FUN_0020a558(lVar13 + 0xdbd00,(longlong)plVar2,local_90,lVar13 + 0xdbf40);
            if (bVar4) {
              FUN_0020a558(lVar13 + 0xdbdc0,(longlong)plVar2,iVar10,0);
              FUN_0020a558(lVar13 + 0xdbe80,(longlong)plVar2,local_90,lVar13 + 0xdbf98);
            }
            lVar7 = lVar13 + 0xdbc40;
            lVar18 = 0x20c49ba5e353f7cf;
            lVar12 = param_3 + 0x2688548;
          }
        }
      }
      iVar19 = iVar19 + 8;
    } while (iVar19 != 0xa288);
  }
  iVar19 = *(int *)(lVar13 + 0xdbc10);
  iVar20 = 0;
  iVar10 = *(int *)(lVar13 + 0xdbc20);
  *param_1 = iVar19;
  param_1[1] = iVar10;
  iVar16 = *(int *)((ulonglong)param_7 * 0x10 + 0xdbc18 + lVar13);
  param_1[2] = iVar16;
  if ((param_5 == 0) ||
     ((*(char *)(param_5 + 0x319) == '\0' && ((*(byte *)(param_5 + 800) & 1) != 0)))) {
    bVar4 = false;
  }
  else {
    bVar4 = true;
  }
  if ((param_6 == 0) ||
     ((*(char *)(param_6 + 0x319) == '\0' && ((*(byte *)(param_6 + 800) & 1) != 0)))) {
    bVar5 = false;
  }
  else {
    bVar5 = true;
  }
  if (param_5 != 0) {
    iVar19 = iVar19 + -1;
    *param_1 = iVar19;
    if (bVar4) {
      iVar10 = iVar10 + -1;
      param_1[1] = iVar10;
    }
    if (((param_7 == 0) || (bVar4)) &&
       ((iVar14 == 0 ||
        ((200000 < *(uint *)(param_5 + 0x374) || (3000 < *(uint *)(param_5 + 0x368))))))) {
      param_1[2] = iVar16 + -1;
    }
  }
  if (param_6 != 0) {
    *param_1 = iVar19 + 1;
    if (bVar5) {
      param_1[1] = iVar10 + 1;
    }
    if ((param_7 == 0) || (bVar5)) {
      if ((iVar14 != 0) &&
         ((*(uint *)(param_6 + 0x374) < 0x30d41 &&
          (lVar18 = (longlong)(int)*(uint *)(param_6 + 0x368), *(uint *)(param_6 + 0x368) < 0xbb9)))
         ) {
        local_78 = iVar14;
        local_74 = uVar1;
        uVar9 = FUN_00200704(*(uint *)(param_6 + 0x374),&local_78);
        iVar19 = (int)uVar9;
        iVar20 = (int)((lVar18 * iVar19) / 1000);
        goto LAB_00213e95;
      }
      param_1[2] = param_1[2] + 1;
    }
  }
  iVar19 = 0;
LAB_00213e95:
  iVar14 = 0;
  do {
    aiStack_6c[1] = 0;
    aiStack_6c[2] = 0;
    aiStack_6c[3] = 0;
    aiStack_6c[4] = 0;
    aiStack_6c[5] = 0;
    aiStack_6c[6] = 0;
    aiStack_6c[7] = 0;
    aiStack_6c[8] = 0;
    aiStack_6c[9] = 0;
    aiStack_6c[10] = 0;
    lVar18 = (longlong)(iVar14 * 0xc0) +
             (ulonglong)(-(uint)(param_7 != 0) & 0x180) + 0xdbc40 + lVar13;
    iVar10 = 0;
    do {
      if ((param_5 == 0) || (*(uint *)(lVar18 + iVar10) != (uint)*(ushort *)(param_5 + 8))) {
        iVar16 = *(int *)(lVar18 + 4 + (longlong)iVar10);
        uVar9 = 0;
LAB_00213ef3:
        uVar11 = (uint)uVar9;
        if (iVar16 <= aiStack_6c[uVar9 + 1]) goto code_r0x00213ef9;
        iVar17 = 9;
        if (uVar11 < 9) {
          do {
            iVar15 = iVar17 + -1;
            aiStack_6c[(longlong)iVar17 + 1] = aiStack_6c[iVar17];
            iVar17 = iVar15;
          } while ((int)uVar11 < iVar15);
        }
        aiStack_6c[uVar9 + 1] = iVar16;
      }
LAB_00213f24:
      iVar10 = iVar10 + 8;
    } while (iVar10 != 0x58);
    iVar10 = iVar19;
    if (iVar14 != 0) {
      iVar10 = iVar20;
    }
    uVar9 = 0;
    while (uVar11 = (uint)uVar9, iVar10 <= aiStack_6c[uVar9 + 1]) {
      uVar9 = (ulonglong)(uVar11 + 1);
      if (9 < (int)(uVar11 + 1)) goto LAB_00213f6d;
    }
    iVar16 = 9;
    if (uVar11 < 9) {
      do {
        iVar17 = iVar16 + -1;
        aiStack_6c[(longlong)iVar16 + 1] = aiStack_6c[iVar16];
        iVar16 = iVar17;
      } while ((int)uVar11 < iVar17);
    }
    aiStack_6c[uVar9 + 1] = iVar10;
LAB_00213f6d:
    uVar9 = 0;
    if (0 < param_8) {
      do {
        if (iVar14 == 0) {
          param_1[3] = param_1[3] + aiStack_6c[uVar9 + 1];
        }
        else {
          param_1[4] = param_1[4] + aiStack_6c[uVar9 + 1];
        }
        uVar11 = (int)uVar9 + 1;
        uVar9 = (ulonglong)uVar11;
      } while ((int)uVar11 < param_8);
    }
    iVar14 = iVar14 + 1;
    if (1 < iVar14) {
      return param_1;
    }
  } while( true );
code_r0x00213ef9:
  uVar9 = (ulonglong)(uVar11 + 1);
  if (9 < (int)(uVar11 + 1)) goto LAB_00213f24;
  goto LAB_00213ef3;
}


```

## `0x20aff8`

근거 식별자: `ev_b95f521f57c16af7d027b619e6fcace42b2cd5dc9fa9e73fc1930eaea334eed9`

```c

longlong FUN_0020aff8(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  
  iVar1 = *(int *)(param_1 + 0xc);
  lVar3 = 0;
  if (0 < iVar1) {
    if (param_2 < 0) {
      param_2 = 0;
    }
    iVar2 = iVar1;
    if (param_2 < iVar1) {
      iVar2 = param_2;
    }
    lVar3 = ((longlong)iVar2 * (longlong)*(int *)(param_1 + 0x10)) / (longlong)iVar1;
  }
  return lVar3;
}


```

## `0x202d58`

근거 식별자: `ev_aecf3a1e51ece03d18efbce29b0073e6dd995c87d3b2a717d1f0c020ace9bfbe`

```c

ulonglong FUN_00202d58(longlong param_1,longlong param_2)

{
  uint uVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  int iVar5;
  ulonglong uVar6;
  
  uVar4 = (ulonglong)*(uint *)(param_2 + 0xc4);
  if ((int)*(uint *)(param_2 + 0xc4) < 0) {
    uVar4 = 0;
  }
  if (*(int *)(param_1 + 0x109c) != 0) {
    lVar3 = (longlong)*(int *)(param_1 + 0x10a0) * (longlong)(int)uVar4;
    lVar3 = lVar3 + SUB168(SEXT816(-0x5c28f5c28f5c28f5) * SEXT816(lVar3),8);
    iVar5 = *(int *)(param_1 + 0x10f8);
    uVar6 = (lVar3 >> 6) - (lVar3 >> 0x3f);
    iVar2 = *(int *)(param_2 + 0xc0);
    if (*(int *)(param_2 + 0xc0) < 0) {
      iVar2 = 0;
    }
    lVar3 = (longlong)(100 - *(int *)(param_1 + 0x10a4)) * (longlong)iVar2;
    lVar3 = SUB168(SEXT816(-0x5c28f5c28f5c28f5) * SEXT816(lVar3),8) + lVar3;
    if (iVar5 < 1) {
      iVar5 = 1;
    }
    uVar1 = (uint)(((longlong)((int)(lVar3 >> 6) - (int)(lVar3 >> 0x3f)) * 0xf + -15000) /
                  (longlong)iVar5);
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    uVar4 = (ulonglong)uVar1;
    if ((int)uVar6 < (int)uVar1) {
      uVar4 = uVar6 & 0xffffffff;
    }
  }
  return uVar4;
}


```

## `0x202e38`

근거 식별자: `ev_fbcc9d1da136667188dd26825dc981a9e2f33c8d4a6ed26f15bc0300f04a785a`

```c

int FUN_00202e38(longlong param_1,longlong param_2,longlong *param_3,int *param_4)

{
  ushort uVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  longlong lVar6;
  longlong lVar7;
  
  *param_4 = -1;
  iVar4 = *(int *)(param_1 + 0x1058);
  if (iVar4 - 5U < 0x3e4) {
    if ((((*(int *)(param_1 + 0x1108) != 0) && (*(int *)(param_1 + 0x1114) != 0)) &&
        (param_3 != (longlong *)0x0)) && (*param_3 == param_2 + 0x2689638)) {
      if (param_3[0x12] == 0) {
        lVar6 = 0;
      }
      else {
        lVar6 = *(longlong *)(param_3[0x12] + 0x10);
      }
      if (((((byte)((char)param_3[1] - 1U) < 0x33) &&
           (lVar2 = *(longlong *)(param_2 + 0x2e98bc8), lVar2 != 0)) &&
          ((lVar6 != 0 &&
           ((uVar1 = *(ushort *)(lVar2 + 0x72d0), uVar1 != 0 &&
            ((byte)(*(char *)(lVar2 + 0x72d2) - 1U) < 0xc)))))) &&
         ((lVar7 = (ulonglong)*(byte *)(param_3 + 1) * 0x40,
          *(longlong **)(lVar7 + 0xc000 + param_1) == param_3 &&
          (((((*(longlong *)(lVar7 + 0xc008 + param_1) == lVar2 &&
              (*(longlong *)(lVar7 + 0xc010 + param_1) == lVar6)) &&
             (*(int *)(lVar7 + 0xc03c + param_1) == *(int *)(param_1 + 0x1450))) &&
            ((iVar5 = (uint)*(byte *)(lVar2 + 0x72d2) + ((uint)uVar1 + (uint)uVar1 * 2) * 4,
             *(int *)(lVar7 + 0xc018 + param_1) <= iVar5 &&
             (iVar3 = *(int *)(lVar7 + 0xc020 + param_1), iVar3 <= iVar5)))) &&
           ((*(int *)(lVar7 + 0xc024 + param_1) <= iVar5 && (0 < iVar3)))))))) {
        iVar5 = iVar5 - iVar3;
        *param_4 = iVar5;
        if (iVar5 < 9) {
          iVar3 = iVar4;
          if (5 < iVar5) {
            iVar3 = 0x14;
          }
        }
        else {
          iVar3 = 10;
        }
        if (iVar3 < iVar4) {
          iVar4 = iVar3;
        }
      }
    }
  }
  else {
    iVar4 = 100;
  }
  return iVar4;
}


```

## `0x2053c4`

근거 식별자: `ev_333b70f1780043ca2bcc5e5e5b28a25abf12641d6e4b8724a236e50891d88f21`

```c

int FUN_002053c4(longlong param_1,longlong param_2,longlong param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  ulonglong uVar5;
  longlong lVar6;
  
  if (param_3 == 0) {
    uVar5 = 0;
  }
  else {
    uVar5 = (ulonglong)*(byte *)(param_3 + 8);
  }
  lVar4 = *(longlong *)(param_2 + 0x2e98bc8);
  lVar6 = uVar5 << 6;
  iVar2 = FUN_00215f70(lVar4);
  if ((((*(longlong *)(lVar6 + 0xc000 + param_1) == param_3) &&
       (*(longlong *)(lVar6 + 0xc008 + param_1) == lVar4)) &&
      (lVar4 = FUN_0020b828(param_3), *(longlong *)(lVar6 + 0xc010 + param_1) == lVar4)) &&
     ((*(int *)(lVar6 + 0xc03c + param_1) == *(int *)(param_1 + 0x1450) &&
      (*(int *)(lVar6 + 0xc018 + param_1) <= iVar2)))) {
    iVar1 = *(int *)(lVar6 + 0xc020 + param_1);
    iVar3 = -1;
    if (iVar1 <= iVar2) {
      iVar3 = iVar2 - iVar1;
    }
  }
  else {
    iVar3 = -1;
  }
  return iVar3;
}


```

## `0x1291cc`

근거 식별자: `ev_9bda3bd7ce3414475dae5e496598ace126f37bebf07a86731f77ebec70b93da3`

```c

undefined8 FUN_001291cc(longlong param_1,longlong param_2)

{
  longlong *plVar1;
  byte bVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  
  lVar3 = *(longlong *)(param_2 + 0x2e98bc8);
  if (lVar3 != 0) {
    lVar4 = *(longlong *)(lVar3 + 0x1edfb0);
    plVar5 = (longlong *)FUN_00126910(param_1,param_2,*(longlong *)(lVar3 + 0x1edf08));
    if ((((plVar5 != (longlong *)0x0) && (lVar4 != 0)) && (plVar5[0x71] != 0)) &&
       (((plVar5[0x73] == lVar3 && (plVar5[0x72] == lVar4)) &&
        ((plVar5[0x74] == plVar5[4] && (plVar5[0x77] != plVar5[0x71])))))) {
      bVar2 = *(byte *)(lVar3 + 0x1ee030);
      plVar5[7] = lVar4;
      *(uint *)((longlong)plVar5 + 0x2e4) = (uint)bVar2;
      *(uint *)(plVar5 + 0x5c) = (uint)(bVar2 < 2);
      LOCK();
      plVar1 = (longlong *)(param_1 + 0x1660);
      lVar3 = *plVar1;
      *plVar1 = *plVar1 + 1;
      UNLOCK();
      plVar5[0x5d] = lVar3 + 1;
      if (*(longlong *)(param_1 + 0x1518) != 0) {
        plVar5[0x75] = *(longlong *)(*(longlong *)(param_1 + 0x1518) + 0x17810) + 1;
      }
      FUN_001239a8(param_1,plVar5,0x12);
    }
  }
  return 0;
}


```

## `0x122230`

근거 식별자: `ev_e8b34afa3c5f3183da5f312486c10ec3f4142a19ffe0b7ca4bc3a6e5712d1689`

```c

undefined8 FUN_00122230(longlong param_1,longlong param_2,longlong param_3,longlong param_4)

{
  longlong *plVar1;
  longlong lVar2;
  bool bVar3;
  undefined4 uVar4;
  longlong *plVar5;
  int *piVar6;
  int iVar7;
  
  plVar5 = (longlong *)FUN_00126910(param_1,param_2,param_3);
  if ((plVar5 != (longlong *)0x0) && (param_4 != 0)) {
    plVar5[7] = param_4;
    *(int *)(plVar5 + 0x5f) = (int)plVar5[0x17];
    *(undefined4 *)(plVar5 + 0x60) = 0;
    lVar2 = plVar5[0x71];
    if ((lVar2 != 0) && (plVar5[0x77] != lVar2)) {
      plVar5[0x77] = lVar2;
      LOCK();
      plVar1 = (longlong *)(param_1 + 0x1668);
      lVar2 = *plVar1;
      *plVar1 = *plVar1 + 1;
      UNLOCK();
      plVar5[0x5e] = lVar2 + 1;
      if (((((int)plVar5[0x5c] == 1) && (plVar5[0x73] == *(longlong *)(param_2 + 0x2e98bc8))) &&
          (plVar5[0x72] == param_4)) && (plVar5[0x74] == plVar5[4])) {
        piVar6 = (int *)FUN_00123b00(param_1,param_2,param_3,param_4,plVar5);
        if (piVar6 == (int *)0x0) {
          return 0;
        }
        if (*(int *)((longlong)plVar5 + 0x2e4) == 1) {
          iVar7 = *piVar6 + 1;
          if (1000000 < iVar7) {
            iVar7 = 1000000;
          }
          *piVar6 = iVar7;
        }
        else {
          *piVar6 = 0;
          *(undefined4 *)(plVar5 + 0x60) = 2;
        }
        bVar3 = true;
        piVar6[1] = (int)plVar5[3];
        *(int *)(plVar5 + 0x17) = *piVar6;
        *(int *)((longlong)plVar5 + 0xc4) = piVar6[1];
        uVar4 = *(undefined4 *)((longlong)plVar5 + 0x2e4);
      }
      else {
        bVar3 = false;
        *(undefined4 *)(plVar5 + 0x60) = 5;
        uVar4 = 0xff;
      }
      *(undefined4 *)(plVar5 + 0x1b) = uVar4;
      *(int *)((longlong)plVar5 + 0x2fc) = (int)plVar5[0x17];
      if (*(longlong *)(param_1 + 0x1518) != 0) {
        plVar5[0x76] = *(longlong *)(*(longlong *)(param_1 + 0x1518) + 0x17810) + 1;
      }
      FUN_001239a8(param_1,plVar5,0xd);
      if (bVar3) {
        FUN_001278f8(param_1);
      }
    }
  }
  return 0;
}


```


