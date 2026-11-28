
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141603870(longlong *param_1,longlong *param_2,char param_3)

{
  short sVar1;
  uint *puVar2;
  int *piVar3;
  longlong *plVar4;
  short *psVar5;
  bool bVar6;
  char cVar7;
  int iVar8;
  short *psVar9;
  longlong *plVar10;
  longlong lVar11;
  longlong *plVar12;
  longlong *plVar13;
  ulonglong uVar14;
  int iVar15;
  ulonglong uVar16;
  undefined4 uVar17;
  undefined8 uVar18;
  uint uVar19;
  ulonglong uVar20;
  undefined8 *puVar21;
  undefined1 auStack_98 [32];
  undefined4 uStack_78;
  undefined4 uStack_70;
  undefined1 uStack_68;
  uint uStack_58;
  short asStack_54 [6];
  ulonglong uStack_48;
  
  uStack_48 = _DAT_142c03448 ^ (ulonglong)auStack_98;
  if ((param_2 == (longlong *)0x0) ||
     (cVar7 = (**(code **)(*param_2 + 0x48))(param_2), cVar7 == '\0')) {
    (**(code **)(*param_1 + 0x108))(param_1,0);
    goto LAB_141604536;
  }
  plVar13 = (longlong *)0x0;
  if (((longlong *)param_2[0x12] != (longlong *)0x0) &&
     (cVar7 = (**(code **)(*(longlong *)param_2[0x12] + 0x48))(), cVar7 != '\0')) {
    plVar13 = *(longlong **)(param_2[0x12] + 0x10);
  }
  *(char *)((longlong)param_1 + 700) = param_3;
  psVar9 = _DAT_142c0a268;
  switch(param_3) {
  case '\x02':
    uVar17 = 0x687;
    uVar19 = 0x688;
    uVar18 = 0x689;
    if ((plVar13 != (longlong *)0x0) &&
       (cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13), cVar7 != '\0')) {
      psVar9 = asStack_54;
      for (lVar11 = 6; lVar11 != 0; lVar11 = lVar11 + -1) {
        *(undefined1 *)psVar9 = 0;
        psVar9 = (short *)((longlong)psVar9 + 1);
      }
      cVar7 = (**(code **)(*plVar13 + 0x48))(plVar13);
      if (cVar7 != '\0') {
        psVar9 = (short *)FUN_14170dbe0(plVar13);
        if ((_DAT_142e99c98 == 0) || (cVar7 = *(char *)(_DAT_142e99c98 + 0x188), cVar7 == -1)) {
          cVar7 = FUN_1416ac280();
        }
        FUN_140014c70();
        uVar14 = 0;
        uVar16 = uVar14;
        if (psVar9 != (short *)0x0) {
          sVar1 = *psVar9;
          uVar16 = 0;
          psVar5 = psVar9;
          while (sVar1 != 0) {
            psVar5 = psVar5 + 1;
            uVar16 = (ulonglong)((int)uVar16 + 1);
            sVar1 = *psVar5;
          }
        }
        uVar20 = (ulonglong)(cVar7 == '\x01') + 1;
        if (uVar16 + 1 <= uVar20) {
          uVar20 = uVar16 + 1;
        }
        if (uVar20 != 0) {
          lVar11 = (longlong)asStack_54 - (longlong)psVar9;
          do {
            uVar14 = (ulonglong)((int)uVar14 + 1);
            *(short *)(lVar11 + (longlong)psVar9) = *psVar9;
            psVar9 = psVar9 + 1;
          } while (uVar14 < uVar20);
        }
        lVar11 = 4;
        if (cVar7 != '\x01') {
          lVar11 = 2;
        }
        *(undefined2 *)((longlong)asStack_54 + lVar11) = 0;
      }
      psVar9 = asStack_54;
    }
    break;
  case '\x03':
    uVar17 = 0x68a;
    uVar19 = 0x68b;
    uVar18 = 0x68c;
    break;
  case '\x04':
    uVar17 = 0x68d;
    uVar19 = 0x68e;
    uVar18 = 0x68f;
    break;
  case '\x05':
    uVar17 = 0x690;
    uVar19 = 0x691;
    uVar18 = 0x692;
    break;
  case '\x06':
    uVar17 = 0x693;
    uVar19 = 0x694;
    uVar18 = 0x695;
    break;
  case '\a':
    uVar17 = 0x696;
    uVar19 = 0x697;
    uVar18 = 0x698;
    break;
  case '\b':
    uVar17 = 0x699;
    uVar19 = 0x69a;
    uVar18 = 0x69b;
    break;
  case '\t':
    cVar7 = FUN_1417abb60(param_2);
    if (cVar7 == '\0') {
      uVar17 = 0x69f;
      uVar19 = 0x6a0;
      uVar18 = 0x6a1;
    }
    else {
      uVar17 = 0x69c;
      uVar19 = 0x69d;
      uVar18 = 0x69e;
    }
    break;
  case '\n':
    uVar17 = 0x6a4;
    uVar19 = 0x6a5;
    uVar18 = 0x6a6;
    break;
  default:
    (**(code **)(*param_1 + 0x108))(param_1,0);
    goto LAB_141604536;
  }
  FUN_141d17320(param_1,_UNK_14219eda0,uVar17);
  FUN_141d17320(param_1,_UNK_14219eda8,uVar19);
  FUN_141d17320(param_1,_UNK_14219edb0,uVar18);
  plVar13 = param_1 + 0x28;
  FUN_141d17190(plVar13,0x29,psVar9);
  lVar11 = _DAT_142e98bc8;
  bVar6 = false;
  uStack_58 = uVar19 & 0xffffff00;
  *(undefined1 *)((longlong)param_1 + 0x2b4) = 0;
  plVar12 = *(longlong **)(lVar11 + 0xe0);
  if ((plVar12 == (longlong *)0x0) ||
     (cVar7 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar7 == '\0')) {
code_r0x000141604208:
    lVar11 = param_1[0x2a];
    if (0x2a < (int)lVar11) {
      iVar8 = 0x2a;
      plVar12 = (longlong *)FUN_141d15440(plVar13);
      if (plVar12 == (longlong *)0x0) {
        if (param_1[0x30] != 0) {
          puVar2 = *(uint **)(param_1[0x30] + 8);
          if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x000141604260:
            puVar21 = (undefined8 *)0x0;
          }
          else {
            uVar19 = *puVar2;
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar19)) goto code_r0x000141604260;
            puVar21 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
          }
          for (; puVar21 != (undefined8 *)0x0; puVar21 = (undefined8 *)puVar21[1]) {
            piVar3 = (int *)*puVar21;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
              plVar12 = *(longlong **)(piVar3 + 2);
              goto code_r0x000141604282;
            }
          }
        }
        plVar12 = (longlong *)0x0;
      }
code_r0x000141604282:
      if (((iVar8 < (int)lVar11) &&
          (plVar10 = *(longlong **)(param_1[0x29] + 0x150), plVar10 != (longlong *)0x0)) &&
         ((puVar21 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
          *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
          (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
        *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) | 0x40;
      }
      if (plVar12 != (longlong *)0x0) {
        (**(code **)(*plVar12 + 0x108))(plVar12,0);
      }
    }
    lVar11 = param_1[0x2a];
    if (0x2b < (int)lVar11) {
      iVar8 = 0x2b;
      plVar12 = (longlong *)FUN_141d15440(plVar13);
      if (plVar12 == (longlong *)0x0) {
        if (param_1[0x30] != 0) {
          puVar2 = *(uint **)(param_1[0x30] + 8);
          if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x000141604338:
            puVar21 = (undefined8 *)0x0;
          }
          else {
            uVar19 = *puVar2;
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar19)) goto code_r0x000141604338;
            puVar21 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
          }
          for (; puVar21 != (undefined8 *)0x0; puVar21 = (undefined8 *)puVar21[1]) {
            piVar3 = (int *)*puVar21;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
              plVar12 = *(longlong **)(piVar3 + 2);
              goto code_r0x00014160435b;
            }
          }
        }
        plVar12 = (longlong *)0x0;
      }
code_r0x00014160435b:
      if (((iVar8 < (int)lVar11) &&
          (plVar10 = *(longlong **)(param_1[0x29] + 0x158), plVar10 != (longlong *)0x0)) &&
         ((puVar21 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
          *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
          (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
        *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) | 0x40;
      }
      if (plVar12 != (longlong *)0x0) {
        (**(code **)(*plVar12 + 0x108))(plVar12,0);
      }
    }
    lVar11 = param_1[0x2a];
    if (0x2c < (int)lVar11) {
      iVar8 = 0x2c;
      plVar13 = (longlong *)FUN_141d15440(plVar13);
      if (plVar13 == (longlong *)0x0) {
        if (param_1[0x30] != 0) {
          puVar2 = *(uint **)(param_1[0x30] + 8);
          if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x000141604411:
            puVar21 = (undefined8 *)0x0;
          }
          else {
            uVar19 = *puVar2;
            if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar19)) goto code_r0x000141604411;
            puVar21 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
          }
          for (; puVar21 != (undefined8 *)0x0; puVar21 = (undefined8 *)puVar21[1]) {
            piVar3 = (int *)*puVar21;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
              plVar13 = *(longlong **)(piVar3 + 2);
              goto code_r0x000141604433;
            }
          }
        }
        plVar13 = (longlong *)0x0;
      }
code_r0x000141604433:
      if (((iVar8 < (int)lVar11) &&
          (plVar12 = *(longlong **)(param_1[0x29] + 0x160), plVar12 != (longlong *)0x0)) &&
         ((puVar21 = (undefined8 *)(**(code **)(*plVar12 + 0x88))(plVar12,0,0),
          *(char *)((longlong)plVar12 + 0x112) != '\x01' ||
          (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
        *(uint *)((longlong)plVar12 + 0x104) = *(uint *)((longlong)plVar12 + 0x104) | 0x40;
      }
      if (plVar13 != (longlong *)0x0) {
        (**(code **)(*plVar13 + 0x108))(plVar13,0);
      }
    }
    if (*(uint *)((longlong)param_1 + 0x2c4) < 3) {
      plVar13 = (longlong *)param_1[(ulonglong)*(uint *)((longlong)param_1 + 0x2c4) + 0x3a];
      if (plVar13 != (longlong *)0x0) {
        FUN_141ede800(plVar13);
        (**(code **)(*plVar13 + 0x108))(plVar13,0);
      }
      *(undefined4 *)(param_1 + 0x58) = 0;
      *(undefined4 *)((longlong)param_1 + 0x2c4) = 3;
    }
    if (*(uint *)((longlong)param_1 + 0x2cc) < 3) {
      plVar13 = (longlong *)param_1[(ulonglong)*(uint *)((longlong)param_1 + 0x2cc) + 0x3a];
      if (plVar13 != (longlong *)0x0) {
        FUN_141ede800(plVar13);
        (**(code **)(*plVar13 + 0x108))(plVar13,0);
      }
      *(undefined4 *)(param_1 + 0x59) = 0;
      *(undefined4 *)((longlong)param_1 + 0x2cc) = 3;
    }
  }
  else {
    plVar10 = (longlong *)FUN_14170b080(lVar11 + 0xd8);
    if ((plVar10 != (longlong *)0x0) &&
       (((cVar7 = (**(code **)(*plVar10 + 0x48))(plVar10), cVar7 != '\0' &&
         (plVar10 = (longlong *)FUN_14170b080(lVar11 + 0xd8), plVar10 == param_2)) &&
        (cVar7 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar7 != '\0')))) {
      cVar7 = FUN_141796340(plVar12,param_3);
      uStack_58 = (uint)(cVar7 != '\0');
    }
    uVar19 = 0;
    puVar21 = (undefined8 *)(lVar11 + 0x5978);
    do {
      plVar12 = (longlong *)puVar21[-3];
      if (((((plVar12 != (longlong *)0x0) &&
            (cVar7 = (**(code **)(*plVar12 + 0x48))(plVar12), cVar7 != '\0')) &&
           ((plVar10 = (longlong *)*puVar21, plVar10 == param_2 ||
            ((plVar10 == (longlong *)0x0 ||
             (cVar7 = (**(code **)(*plVar10 + 0x48))(), cVar7 == '\0')))))) &&
          ((*(char *)((longlong)plVar12 + 0x39) == '\x02' ||
           (*(char *)((longlong)plVar12 + 0x39) == '\x05')))) &&
         (cVar7 = func_0x0001418217e0(*(undefined1 *)((longlong)plVar12 + 0x3a)), cVar7 == param_3))
      {
        bVar6 = true;
        break;
      }
      uVar19 = uVar19 + 1;
      puVar21 = puVar21 + 6;
    } while (uVar19 < 10);
    lVar11 = FUN_1417ea330();
    iVar8 = func_0x0001417ea420(lVar11 + 8,10);
    if (iVar8 == 0) {
      plVar12 = (longlong *)FUN_1400b1bc0();
      lVar11 = *plVar12;
      cVar7 = FUN_140159400(lVar11);
      if (cVar7 == '\0') {
        cVar7 = '\0';
      }
      else {
        cVar7 = *(char *)(lVar11 + 3);
      }
      if (param_3 == cVar7) {
        *(undefined1 *)((longlong)param_1 + 0x2b4) = 1;
      }
    }
    cVar7 = (char)uStack_58;
    if (cVar7 == '\0') {
      if (!bVar6) goto code_r0x000141604208;
code_r0x000141603ef3:
      iVar8 = (int)param_1[0x2a];
      if ((((0x2a < iVar8) && (*(longlong *)(param_1[0x29] + 0x150) != 0)) &&
          (iVar15 = *(int *)(*plVar13 + 0xfc0), 1 < iVar15)) && ((iVar15 < 5 || (iVar15 - 7U < 2))))
      {
        uStack_68 = 1;
        uStack_70 = 0;
        uStack_78 = 1;
        FUN_141d122d0(*(longlong *)(param_1[0x29] + 0x150),(uStack_58 & 0xff) + 0x28b,param_1,1);
        iVar8 = (int)param_1[0x2a];
      }
      plVar12 = (longlong *)0x0;
      if (0x2a < iVar8) {
        iVar15 = 0x2a;
        plVar10 = (longlong *)FUN_141d15440(plVar13);
        if (plVar10 == (longlong *)0x0) {
          plVar10 = plVar12;
          if (param_1[0x30] != 0) {
            puVar2 = *(uint **)(param_1[0x30] + 8);
            plVar4 = plVar12;
            if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
              uVar19 = *puVar2;
              if ((_DAT_1434c8630 != 0) && (uVar19 < _DAT_1434c8660)) {
                plVar4 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
              }
            }
            for (; plVar4 != (longlong *)0x0; plVar4 = (longlong *)plVar4[1]) {
              piVar3 = (int *)*plVar4;
              if ((piVar3 != (int *)0x0) && (*piVar3 == iVar15)) {
                plVar10 = *(longlong **)(piVar3 + 2);
                break;
              }
            }
          }
          iVar8 = (int)param_1[0x2a];
        }
        if (((iVar15 < iVar8) &&
            (plVar4 = *(longlong **)(param_1[0x29] + 0x150), plVar4 != (longlong *)0x0)) &&
           ((puVar21 = (undefined8 *)(**(code **)(*plVar4 + 0x88))(plVar4,0,0),
            *(char *)((longlong)plVar4 + 0x112) != '\x01' ||
            (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
          *(uint *)((longlong)plVar4 + 0x104) = *(uint *)((longlong)plVar4 + 0x104) & 0xffffffbf;
        }
        if (plVar10 != (longlong *)0x0) {
          (**(code **)(*plVar10 + 0x108))(plVar10,1);
        }
      }
      lVar11 = param_1[0x2a];
      if (0x2b < (int)lVar11) {
        iVar8 = 0x2b;
        plVar10 = (longlong *)FUN_141d15440(plVar13);
        if ((plVar10 == (longlong *)0x0) && (plVar10 = plVar12, param_1[0x30] != 0)) {
          puVar2 = *(uint **)(param_1[0x30] + 8);
          plVar4 = plVar12;
          if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            uVar19 = *puVar2;
            if ((_DAT_1434c8630 != 0) && (uVar19 < _DAT_1434c8660)) {
              plVar4 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
            }
          }
          for (; plVar4 != (longlong *)0x0; plVar4 = (longlong *)plVar4[1]) {
            piVar3 = (int *)*plVar4;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
              plVar10 = *(longlong **)(piVar3 + 2);
              break;
            }
          }
        }
        if (((iVar8 < (int)lVar11) &&
            (plVar4 = *(longlong **)(param_1[0x29] + 0x158), plVar4 != (longlong *)0x0)) &&
           ((puVar21 = (undefined8 *)(**(code **)(*plVar4 + 0x88))(plVar4,0,0),
            *(char *)((longlong)plVar4 + 0x112) != '\x01' ||
            (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
          *(uint *)((longlong)plVar4 + 0x104) = *(uint *)((longlong)plVar4 + 0x104) | 0x40;
        }
        if (plVar10 != (longlong *)0x0) {
          (**(code **)(*plVar10 + 0x108))(plVar10,0);
        }
      }
      lVar11 = param_1[0x2a];
      if (0x2c < (int)lVar11) {
        iVar8 = 0x2c;
        plVar13 = (longlong *)FUN_141d15440(plVar13);
        if ((plVar13 == (longlong *)0x0) && (plVar13 = plVar12, param_1[0x30] != 0)) {
          puVar2 = *(uint **)(param_1[0x30] + 8);
          plVar10 = plVar12;
          if ((puVar2 != (uint *)0x0) && (_DAT_1434c8628 != 0)) {
            uVar19 = *puVar2;
            if ((_DAT_1434c8630 != 0) && (uVar19 < _DAT_1434c8660)) {
              plVar10 = *(longlong **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
            }
          }
          for (; plVar10 != (longlong *)0x0; plVar10 = (longlong *)plVar10[1]) {
            piVar3 = (int *)*plVar10;
            if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
              plVar13 = *(longlong **)(piVar3 + 2);
              break;
            }
          }
        }
        if (((iVar8 < (int)lVar11) &&
            (plVar10 = *(longlong **)(param_1[0x29] + 0x160), plVar10 != (longlong *)0x0)) &&
           ((puVar21 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
            *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
            (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
          *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) | 0x40;
        }
        if (plVar13 != (longlong *)0x0) {
          (**(code **)(*plVar13 + 0x108))(plVar13,0);
        }
      }
      if (cVar7 != '\0') {
        *(undefined4 *)((longlong)param_1 + 0x2c4) = 0;
        goto code_r0x000141604512;
      }
    }
    else {
      if (!bVar6) goto code_r0x000141603ef3;
      lVar11 = param_1[0x2a];
      if (0x2a < (int)lVar11) {
        iVar8 = 0x2a;
        plVar12 = (longlong *)FUN_141d15440(plVar13);
        if (plVar12 == (longlong *)0x0) {
          if (param_1[0x30] != 0) {
            puVar2 = *(uint **)(param_1[0x30] + 8);
            if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x000141603c9a:
              puVar21 = (undefined8 *)0x0;
            }
            else {
              uVar19 = *puVar2;
              if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar19)) goto code_r0x000141603c9a;
              puVar21 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
            }
            for (; puVar21 != (undefined8 *)0x0; puVar21 = (undefined8 *)puVar21[1]) {
              piVar3 = (int *)*puVar21;
              if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
                plVar12 = *(longlong **)(piVar3 + 2);
                goto code_r0x000141603cbc;
              }
            }
          }
          plVar12 = (longlong *)0x0;
        }
code_r0x000141603cbc:
        if (((iVar8 < (int)lVar11) &&
            (plVar10 = *(longlong **)(param_1[0x29] + 0x150), plVar10 != (longlong *)0x0)) &&
           ((puVar21 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
            *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
            (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
          *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) | 0x40;
        }
        if (plVar12 != (longlong *)0x0) {
          (**(code **)(*plVar12 + 0x108))(plVar12,0);
        }
      }
      lVar11 = param_1[0x2a];
      if (0x2c < (int)lVar11) {
        iVar8 = 0x2c;
        plVar12 = (longlong *)FUN_141d15440(plVar13);
        if (plVar12 == (longlong *)0x0) {
          if (param_1[0x30] != 0) {
            puVar2 = *(uint **)(param_1[0x30] + 8);
            if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x000141603d72:
              puVar21 = (undefined8 *)0x0;
            }
            else {
              uVar19 = *puVar2;
              if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar19)) goto code_r0x000141603d72;
              puVar21 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
            }
            for (; puVar21 != (undefined8 *)0x0; puVar21 = (undefined8 *)puVar21[1]) {
              piVar3 = (int *)*puVar21;
              if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
                plVar12 = *(longlong **)(piVar3 + 2);
                goto code_r0x000141603d97;
              }
            }
          }
          plVar12 = (longlong *)0x0;
        }
code_r0x000141603d97:
        if (((iVar8 < (int)lVar11) &&
            (plVar10 = *(longlong **)(param_1[0x29] + 0x160), plVar10 != (longlong *)0x0)) &&
           ((puVar21 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
            *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
            (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
          *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) & 0xffffffbf;
        }
        if (plVar12 != (longlong *)0x0) {
          (**(code **)(*plVar12 + 0x108))(plVar12,1);
        }
      }
      plVar12 = (longlong *)0x1;
      lVar11 = param_1[0x2a];
      if (0x2b < (int)lVar11) {
        iVar8 = 0x2b;
        plVar13 = (longlong *)FUN_141d15440(plVar13);
        if (plVar13 == (longlong *)0x0) {
          if (param_1[0x30] != 0) {
            puVar2 = *(uint **)(param_1[0x30] + 8);
            if ((puVar2 == (uint *)0x0) || (_DAT_1434c8628 == 0)) {
code_r0x000141603e56:
              puVar21 = (undefined8 *)0x0;
            }
            else {
              uVar19 = *puVar2;
              if ((_DAT_1434c8630 == 0) || (_DAT_1434c8660 <= uVar19)) goto code_r0x000141603e56;
              puVar21 = *(undefined8 **)(_DAT_1434c8630 + (ulonglong)uVar19 * 8);
            }
            for (; puVar21 != (undefined8 *)0x0; puVar21 = (undefined8 *)puVar21[1]) {
              piVar3 = (int *)*puVar21;
              if ((piVar3 != (int *)0x0) && (*piVar3 == iVar8)) {
                plVar13 = *(longlong **)(piVar3 + 2);
                goto code_r0x000141603e77;
              }
            }
          }
          plVar13 = (longlong *)0x0;
        }
code_r0x000141603e77:
        if (((iVar8 < (int)lVar11) &&
            (plVar10 = *(longlong **)(param_1[0x29] + 0x158), plVar10 != (longlong *)0x0)) &&
           ((puVar21 = (undefined8 *)(**(code **)(*plVar10 + 0x88))(plVar10,0,0),
            *(char *)((longlong)plVar10 + 0x112) != '\x01' ||
            (lVar11 = (**(code **)*puVar21)(puVar21), lVar11 != 0)))) {
          *(uint *)((longlong)plVar10 + 0x104) = *(uint *)((longlong)plVar10 + 0x104) & 0xffffffbf;
        }
        if (plVar13 != (longlong *)0x0) {
          (**(code **)(*plVar13 + 0x108))(plVar13,1);
        }
      }
      *(undefined4 *)((longlong)param_1 + 0x2c4) = 2;
    }
    *(int *)((longlong)param_1 + 0x2cc) = (int)plVar12;
  }
code_r0x000141604512:
  FUN_1416045f0(param_1);
LAB_141604536:
  FUN_1412286e0(uStack_48 ^ (ulonglong)auStack_98);
  return;
}

