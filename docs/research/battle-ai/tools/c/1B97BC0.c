
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141b97bc0(undefined8 param_1,int *param_2,byte param_3,char param_4)

{
  code *pcVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  longlong lVar8;
  undefined8 uVar9;
  longlong *plVar11;
  longlong lVar12;
  int iVar13;
  longlong lVar14;
  int iVar15;
  bool bVar16;
  undefined1 auStack_f8 [32];
  undefined8 uStack_d8;
  undefined1 auStack_c8 [144];
  ulonglong uStack_38;
  ulonglong uVar10;
  
  uStack_38 = _DAT_142c03448 ^ (ulonglong)auStack_f8;
  iVar13 = *param_2;
  if ((((param_3 != 0) && (*(char *)(_DAT_142e98bc8 + 0x1ed59f) == '\0')) &&
      ((lVar8 = FUN_14000f740(), *(int *)(lVar8 + 8) == 5 ||
       (lVar8 = FUN_14000f740(), *(int *)(lVar8 + 8) - 2U < 2)))) && (iVar13 == 0x6a4)) {
    uVar9 = FUN_14000f740();
    FUN_141d14e50(uVar9);
LAB_141b97c48:
    FUN_14067cd90(param_2,param_3,param_4);
    goto LAB_141b9c99b;
  }
  lVar8 = _DAT_142ea65b8;
  lVar12 = _DAT_142e98bc8;
  if (iVar13 < 0x100) {
    if (iVar13 == 0xff) {
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        bVar3 = FUN_141b4bef0(param_2[1]);
        if ((byte)(bVar3 - 1) < 0x33) {
          if (0x33 < (ulonglong)bVar3) {
            FUN_140584f70();
            pcVar1 = (code *)swi(3);
            (*pcVar1)();
            return;
          }
          plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x546808 + (ulonglong)bVar3 * 8);
          if ((plVar11 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) {
            FUN_141b42a00(plVar11,param_2[2]);
          }
        }
LAB_141b98f1e:
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
LAB_141b98f4e:
      bVar16 = iVar13 == 0;
LAB_141b9bcb7:
      if (!bVar16) {
        if (lVar8 == 0) goto LAB_141b9c99b;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      goto LAB_141b9c99b;
    }
    switch(iVar13) {
    case 0:
      lVar12 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if (lVar8 != 0) {
          lVar12 = lVar8 + 0xe0;
        }
        *(undefined4 *)(lVar12 + 0xc) = *(undefined4 *)(lVar12 + 8);
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      bVar16 = iVar13 == 0;
      goto code_r0x000141b99934;
    default:
      goto LAB_141b9c987;
    case 5:
      lVar14 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if (lVar8 != 0) {
          lVar14 = lVar8 + 0xe0;
        }
        *(undefined4 *)(lVar14 + 0xc) = *(undefined4 *)(lVar14 + 8);
        *(undefined1 *)(lVar12 + 0x1ed580) = 1;
joined_r0x000141b97ec4:
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      goto code_r0x000141b99931;
    case 7:
      lVar14 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if (lVar8 != 0) {
          lVar14 = lVar8 + 0xe0;
        }
        *(undefined4 *)(lVar14 + 0xc) = *(undefined4 *)(lVar14 + 8);
        *(undefined1 *)(lVar12 + 0x1ed581) = 1;
        goto joined_r0x000141b97ec4;
      }
code_r0x000141b99931:
      bVar16 = iVar13 == 0;
      goto code_r0x000141b99934;
    case 10:
      lVar12 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if (param_2[1] == 1) {
          if (lVar8 != 0) {
            lVar12 = lVar8 + 0xe0;
          }
          *(undefined4 *)(lVar12 + 0xc) = 10;
        }
        else {
          if (lVar8 != 0) {
            lVar12 = lVar8 + 0xe0;
          }
          *(int *)(lVar12 + 0xc) = param_2[1];
        }
code_r0x000141b9b50f:
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      bVar16 = iVar13 == 0;
      goto LAB_141b9b541;
    case 0x14:
      lVar12 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if (*(int *)(lVar8 + 0x130 + (ulonglong)(uint)param_2[1] * 4) == 1) {
          if (lVar8 != 0) {
            lVar12 = lVar8 + 0xe0;
          }
          iVar6 = param_2[2];
        }
        else {
          if (lVar8 != 0) {
            lVar12 = lVar8 + 0xe0;
          }
          iVar6 = param_2[3];
        }
        *(int *)(lVar12 + 0xc) = iVar6;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0x19:
      lVar12 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        iVar6 = *(int *)(lVar8 + 0x130 + (ulonglong)(uint)param_2[1] * 4);
        if (iVar6 == 1) {
          if (lVar8 != 0) {
            lVar12 = lVar8 + 0xe0;
          }
          iVar6 = param_2[2];
code_r0x000141b9818d:
          *(int *)(lVar12 + 0xc) = iVar6;
        }
        else {
          if (iVar6 == 2) {
            if (lVar8 != 0) {
              lVar12 = lVar8 + 0xe0;
            }
            iVar6 = param_2[3];
            goto code_r0x000141b9818d;
          }
          if (iVar6 == 3) {
            if (lVar8 != 0) {
              lVar12 = lVar8 + 0xe0;
            }
            iVar6 = param_2[4];
            goto code_r0x000141b9818d;
          }
        }
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0x1a:
      FUN_14066c9a0(param_2,param_3,param_4);
      break;
    case 0x1b:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bca8e0(param_2);
        goto code_r0x000141b9bea2;
      }
      goto code_r0x000141b9bed2;
    case 0x1c:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bca760(param_2);
code_r0x000141b988e9:
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      goto code_r0x000141b98919;
    case 0x1d:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if ((((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) &&
         ((FUN_141bca5b0(param_2), lVar8 = _DAT_142ea65b8, param_3 != 0 &&
          (0x17ae4 < iVar15 - 3000U)))) {
        FUN_141565cc0(_DAT_142e99738 + 0x140,0);
        lVar8 = _DAT_142ea65b8;
      }
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0x1e:
      lVar14 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if (((uint)param_2[1] < 100) &&
           (*(char *)((ulonglong)(uint)param_2[1] + 0x1ed580 + lVar12) != '\0')) {
          if (lVar8 != 0) {
            lVar14 = lVar8 + 0xe0;
          }
          iVar6 = param_2[2];
        }
        else {
          if (lVar8 != 0) {
            lVar14 = lVar8 + 0xe0;
          }
          iVar6 = param_2[3];
        }
        *(int *)(lVar14 + 0xc) = iVar6;
joined_r0x000141b98a91:
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      goto code_r0x000141b9c1d1;
    case 0x28:
      FUN_14066cbe0(param_2,param_3,param_4);
      break;
    case 0x2d:
      FUN_14066cd90(param_2,param_3,param_4);
      break;
    case 0x32:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bca1d0(param_2);
code_r0x000141b9bda8:
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      goto code_r0x000141b9bdd8;
    case 0x37:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bca000(param_2);
code_r0x000141b9a128:
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
code_r0x000141b9a158:
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0x38:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bc9dc0(param_2);
code_r0x000141b9ac8b:
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      goto code_r0x000141b9acbb;
    case 0x3c:
      FUN_14066cfb0(param_2,param_3,param_4);
      break;
    case 0x46:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bc9ab0(param_2);
        goto code_r0x000141b9ac8b;
      }
      goto code_r0x000141b9acbb;
    case 0x4b:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bc98c0(param_2);
        goto code_r0x000141b9bda8;
      }
      goto code_r0x000141b9bdd8;
    case 100:
      FUN_14066d1f0(param_2,param_3,param_4);
      break;
    case 0x9b:
      FUN_14066d460(param_2,param_3,param_4);
      break;
    case 0xa0:
      FUN_14066d6e0(param_2,param_3,param_4);
      break;
    case 0xa5:
      FUN_14066d8a0(param_2,param_3,param_4);
      break;
    case 0xaa:
      FUN_14066da70(param_2,param_3,param_4);
      break;
    case 0xb4:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bc9170(param_2);
        goto code_r0x000141b988e9;
      }
code_r0x000141b98919:
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0xbe:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bc8f90(param_2);
        goto code_r0x000141b9ac8b;
      }
      goto code_r0x000141b9acbb;
    case 0xd2:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        cVar4 = (char)param_2[2];
        uVar7 = param_2[1];
        if (param_2[3] != 0) {
          if (uVar7 < 0x20) {
            cVar2 = *(char *)((ulonglong)uVar7 + 0x1ed560 + lVar12);
          }
          else {
            cVar2 = '\0';
          }
          cVar4 = cVar4 + cVar2;
        }
        if (uVar7 < 0x20) {
          *(char *)((ulonglong)uVar7 + 0x1ed560 + lVar12) = cVar4;
        }
        goto joined_r0x000141b98a91;
      }
      goto code_r0x000141b9c1d1;
    case 0xdc:
      if (_DAT_142ea65b8 == 0) {
        iVar13 = 0;
      }
      else {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if ((uint)param_2[1] < 100) {
          *(bool *)((ulonglong)(uint)param_2[1] + 0x1ed580 + lVar12) = param_2[2] != 0;
        }
code_r0x000141b98d02:
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      goto code_r0x000141b98d32;
    case 0xe6:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        uVar5 = FUN_141b45c10(param_2[1],0);
        if (((((ushort)(uVar5 - 1) < 0x1450) &&
             (plVar11 = *(longlong **)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar5 * 8),
             plVar11 != (longlong *)0x0)) &&
            ((cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0' &&
             ((cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0' &&
              (plVar11 == *(longlong **)(_DAT_142e98bc8 + 0xe0))))))) && ((uint)param_2[2] < 100)) {
          *(bool *)((ulonglong)(uint)param_2[2] + 0x1ed580 + _DAT_142e98bc8) = param_2[3] != 0;
        }
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
code_r0x000141b9c1d1:
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0xf0:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        if ((uint)param_2[1] < 0x14) {
          *(bool *)((ulonglong)(uint)param_2[1] + 0x1ede7e + lVar12) = param_2[2] != 0;
        }
        goto code_r0x000141b98d02;
      }
code_r0x000141b98d32:
      if (iVar13 != 0) {
        if (lVar8 == 0) break;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      break;
    case 0xfa:
      uVar9 = 0;
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        uVar5 = FUN_141b45c10(param_2[1],0);
        if ((ushort)(uVar5 - 1) < 0x1450) {
          uVar9 = *(undefined8 *)(_DAT_142e98bc8 + 0x21bdf0 + (ulonglong)uVar5 * 8);
        }
        FUN_141b42af0(uVar9,param_2[2]);
        goto LAB_141b98e1d;
      }
      goto LAB_141b98e4d;
    }
    goto LAB_141b9c99b;
  }
  if (iVar13 < 0x231) {
    if (iVar13 == 0x230) {
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bc8130(param_2);
        goto LAB_141b999e6;
      }
      goto LAB_141b99a16;
    }
    switch(iVar13) {
    case 0x104:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        FUN_141720240(&DAT_142c64650);
        uVar9 = (**(code **)(_DAT_142c64650 + 8))(&DAT_142c64650,0x35b62);
        FUN_14064dd30(uVar9,0,0);
        lVar8 = _DAT_142ea65b8;
        lVar12 = _DAT_142e98bc8;
        if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
          *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        *(undefined1 *)(lVar12 + 0x7354) = 1;
        plVar11 = *(longlong **)(lVar12 + 0x546968);
        if ((plVar11 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), lVar8 = _DAT_142ea65b8, cVar4 != '\0'))
        {
          *(undefined2 *)((longlong)plVar11 + 10) = 0x34;
        }
joined_r0x000141b99608:
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      break;
    default:
      goto LAB_141b9c987;
    case 0x10e:
      FUN_14066dc80(param_2,param_3,param_4);
      goto LAB_141b9c99b;
    case 0x111:
      FUN_14066df50(param_2,param_3,param_4);
      goto LAB_141b9c99b;
    case 0x113:
      iVar13 = 0;
      uVar10 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        uStack_d8 = 0x400000000;
        do {
          bVar3 = (byte)uVar10;
          if (((param_2[1] == 0) || (bVar3 != 3)) &&
             ((bVar3 < 4 && ((*(char *)((uVar10 & 0xff) + 0x7350 + lVar12) == '\0' && (bVar3 < 4))))
             )) {
            *(undefined1 *)(lVar12 + 0x7350 + (uVar10 & 0xff)) = 1;
          }
          uVar7 = (int)uVar10 + 1;
          uVar10 = (ulonglong)uVar7;
        } while (uVar7 != 4);
        *(undefined8 *)(lVar12 + 0x192f60) = 0;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      if (iVar13 != 0) {
        if (lVar8 == 0) goto LAB_141b9c99b;
        *(undefined4 *)(lVar8 + 0x1600) = 0;
      }
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15f8) = 0;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      goto LAB_141b9c99b;
    case 0x115:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        bVar3 = FUN_141b45980(param_2[1]);
        if ((byte)(bVar3 - 1) < 0x78) {
          if (0x78 < (ulonglong)bVar3) {
            FUN_140584f70();
            pcVar1 = (code *)swi(3);
            (*pcVar1)();
            return;
          }
          plVar11 = *(longlong **)(lVar12 + 0x557390 + (ulonglong)bVar3 * 8);
          if ((plVar11 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) {
            *(longlong **)(_DAT_142e98bc8 + 0x1ede38) = plVar11;
          }
        }
        lVar8 = _DAT_142ea65b8;
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
      }
      bVar16 = iVar13 == 0;
      goto LAB_141b9b541;
    case 0x116:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        bVar3 = FUN_141b45980(param_2[1]);
        if ((byte)(bVar3 - 1) < 0x78) {
          if (0x78 < (ulonglong)bVar3) {
            FUN_140584f70();
            pcVar1 = (code *)swi(3);
            (*pcVar1)();
            return;
          }
          plVar11 = *(longlong **)(lVar12 + 0x557390 + (ulonglong)bVar3 * 8);
          if ((plVar11 != (longlong *)0x0) &&
             (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) {
            *(byte *)(plVar11 + 0x49) = *(byte *)(plVar11 + 0x49) | 2;
            *(char *)((longlong)plVar11 + 0x249) = (char)param_2[2];
          }
        }
        goto LAB_141b98f1e;
      }
      goto LAB_141b98f4e;
    case 0x118:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        plVar11 = (longlong *)FUN_1416ec880(lVar12 + 0xd8);
        if ((plVar11 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) {
          *(byte *)(plVar11 + 0x49) = *(byte *)(plVar11 + 0x49) | 2;
code_r0x000141b994bf:
          *(longlong **)(lVar12 + 0x1ede48) = plVar11;
          *(undefined1 *)((longlong)plVar11 + 0x249) = 0;
        }
code_r0x000141b994cd:
        *(undefined1 *)(lVar12 + 0x1ede50) = 0;
        *(undefined8 *)(lVar12 + 0x1ede38) = 0;
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b99608;
      }
      break;
    case 0x11b:
      FUN_14066e1f0(param_2,param_3,param_4);
      goto LAB_141b9c99b;
    case 0x11d:
      FUN_14066e3e0(param_2,param_3,param_4);
      goto LAB_141b9c99b;
    case 0x120:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        plVar11 = (longlong *)FUN_1416ec880(lVar12 + 0xd8);
        if ((plVar11 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0')) {
          *(byte *)(plVar11 + 0x49) = *(byte *)(plVar11 + 0x49) & 0xef | 6;
          *(undefined1 *)((longlong)plVar11 + 0x249) = 0;
        }
        lVar8 = _DAT_142e98bc8;
        *(undefined1 *)(_DAT_142e98bc8 + 0x1ede50) = 0;
        *(undefined8 *)(lVar8 + 0x1ede38) = 0;
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b99608;
      }
      break;
    case 0x122:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        plVar11 = (longlong *)FUN_1416ec880(lVar12 + 0xd8);
        if ((plVar11 != (longlong *)0x0) &&
           (cVar4 = (**(code **)(*plVar11 + 0x48))(plVar11), cVar4 != '\0'))
        goto code_r0x000141b994bf;
        goto code_r0x000141b994cd;
      }
      break;
    case 0x125:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        lVar12 = FUN_1416ec880(lVar12 + 0xd8);
        lVar8 = _DAT_142e98bc8;
        *(longlong *)(_DAT_142e98bc8 + 0x1ede48) = lVar12;
        *(undefined1 *)(lVar8 + 0x1ede50) = 1;
code_r0x000141b9977a:
        *(undefined1 *)(lVar12 + 0x249) = 0;
        *(undefined8 *)(lVar8 + 0x1ede38) = 0;
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b99608;
      }
      break;
    case 0x127:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        lVar12 = FUN_1416ec880(lVar12 + 0xd8);
        lVar8 = _DAT_142e98bc8;
        *(longlong *)(_DAT_142e98bc8 + 0x1ede48) = lVar12;
        *(undefined1 *)(lVar8 + 0x1ede50) = 2;
        goto code_r0x000141b9977a;
      }
      break;
    case 300:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        lVar8 = FUN_1417ea330();
        func_0x0001417e4f00(auStack_c8,lVar8 + 8);
        FUN_1417e7660(auStack_c8,1,0);
        lVar8 = FUN_1417ea330();
        func_0x0001417e4f00(lVar8 + 8,auStack_c8);
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b97ec4;
      }
      goto code_r0x000141b99931;
    }
    bVar16 = iVar13 == 0;
code_r0x000141b99934:
    if (!bVar16) {
      if (lVar8 == 0) goto LAB_141b9c99b;
      *(undefined4 *)(lVar8 + 0x1600) = 0;
    }
    if (lVar8 != 0) {
      *(undefined4 *)(lVar8 + 0x15f8) = 0;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    goto LAB_141b9c99b;
  }
  if (0x357 < iVar13) {
    if (0x49c < iVar13) {
      if (0x5a0 < iVar13) {
        if (iVar13 < 0x6a5) {
          if (iVar13 == 0x6a4) goto LAB_141b97c48;
          switch(iVar13) {
          case 0x5a5:
            FUN_14067a500(param_2,param_3,param_4);
            break;
          default:
            goto LAB_141b9c987;
          case 0x5aa:
            FUN_14067a620(param_2,param_3,param_4);
            break;
          case 0x5af:
            FUN_14067a8e0(param_2,param_3,param_4);
            break;
          case 0x5be:
            FUN_14067abb0(param_2,param_3,param_4);
            break;
          case 0x5c3:
            FUN_14067ae80(param_2,param_3,param_4);
            break;
          case 0x5d2:
            FUN_14067b150(param_2,param_3,param_4);
            break;
          case 0x5d7:
            FUN_14067b420(param_2,param_3,param_4);
            break;
          case 0x5e6:
            FUN_14067b6f0(param_2,param_3,param_4);
            break;
          case 0x5eb:
            FUN_14067b9c0(param_2,param_3,param_4);
            break;
          case 0x5f0:
            FUN_14067bc90(param_2,param_3,param_4);
            break;
          case 0x5f5:
            FUN_14067bf60(param_2,param_3,param_4);
            break;
          case 0x5fa:
            FUN_14067c230(param_2,param_3,param_4);
            break;
          case 0x5ff:
            FUN_14067c460(param_2,param_3,param_4);
            break;
          case 0x604:
            FUN_14067c730(param_2,param_3,param_4);
            break;
          case 0x609:
            FUN_14067c9d0(param_2,param_3,param_4);
            break;
          case 0x640:
            FUN_14067cc70(param_2,param_3,param_4);
          }
          goto LAB_141b9c99b;
        }
        if (iVar13 < 0x7c7) {
          if (iVar13 == 0x7c6) {
            FUN_14067dee0(param_2,param_3,param_4);
            goto LAB_141b9c99b;
          }
          switch(iVar13) {
          case 0x6ae:
            FUN_14067cec0(param_2,param_3,param_4);
            break;
          default:
            goto LAB_141b9c987;
          case 0x6b1:
            FUN_14067cfe0(param_2,param_3,param_4);
            break;
          case 0x6b3:
            FUN_14067d180(param_2,param_3,param_4);
            break;
          case 0x6b6:
            FUN_14067d2a0(param_2,param_3,param_4);
            break;
          case 0x6b7:
            FUN_14067d460(param_2,param_3,param_4);
            break;
          case 0x6b8:
            FUN_14067d620(param_2,param_3,param_4);
            break;
          case 0x6c2:
            FUN_14067d700(param_2,param_3,param_4);
            break;
          case 0x6c7:
            FUN_14067d7e0(param_2,param_3,param_4);
            break;
          case 0x6c9:
            FUN_14067d8d0(param_2,param_3,param_4);
            break;
          case 0x6d1:
            FUN_14067d9c0(param_2,param_3,param_4);
            break;
          case 0x6d6:
            FUN_14067db20(param_2,param_3,param_4);
            break;
          case 0x708:
            FUN_14067dc90(param_2,param_3,param_4);
            break;
          case 0x76c:
            FUN_14067ddb0(param_2,param_3,param_4);
          }
          goto LAB_141b9c99b;
        }
        if (iVar13 < 0xa29) {
          if (iVar13 != 0xa28) {
            switch(iVar13) {
            case 2000:
              FUN_14067e010(param_2,param_3,param_4);
              break;
            default:
              goto LAB_141b9c987;
            case 0x7da:
              FUN_14067e140(param_2,param_3,param_4);
              break;
            case 0x7e4:
              FUN_14067e320(param_2,param_3,param_4);
              break;
            case 0x7ee:
              FUN_14067e550(param_2,param_3,param_4);
              break;
            case 0x7f8:
              FUN_14067e7c0(param_2,param_3,param_4);
              break;
            case 0x802:
              FUN_14067e8e0(param_2,param_3,param_4);
              break;
            case 0x804:
              FUN_14067ea10(param_2,param_3,param_4);
              break;
            case 0x805:
              FUN_14067eb30(param_2,param_3,param_4);
              break;
            case 0x80a:
              FUN_14067ec50(param_2,param_3,param_4);
              break;
            case 0x80c:
              FUN_14067ed70(param_2,param_3,param_4);
              break;
            case 0x816:
              FUN_14067ee90(param_2,param_3,param_4);
              break;
            case 0x82a:
              FUN_14067f0a0(param_2,param_3,param_4);
              break;
            case 0x834:
              FUN_14067f1c0(param_2,param_3,param_4);
              break;
            case 0x839:
              FUN_14067f2e0(param_2,param_3,param_4);
              break;
            case 0x83e:
              FUN_14067f4f0(param_2,param_3,param_4);
              break;
            case 0x898:
              FUN_14067f650(param_2,param_3,param_4);
              break;
            case 0x8a2:
              FUN_14067f770(param_2,param_3,param_4);
              break;
            case 0x8ac:
              FUN_14067f890(param_2,param_3,param_4);
            }
            goto LAB_141b9c99b;
          }
        }
        else {
          if (iVar13 < 0xd49) {
            if (iVar13 == 0xd48) {
              FUN_1406812c0(param_2,param_3,param_4);
              goto LAB_141b9c99b;
            }
            switch(iVar13) {
            case 3000:
              FUN_14067fcf0(param_2,param_3,param_4);
              break;
            default:
              goto LAB_141b9c987;
            case 0xbc2:
              FUN_14067fe10(param_2,param_3,param_4);
              break;
            case 0xbcc:
              FUN_14067ff30(param_2,param_3,param_4);
              break;
            case 0xbd6:
              FUN_140680160(param_2,param_3,param_4);
              break;
            case 0xbe0:
              FUN_140680420(param_2,param_3,param_4);
              break;
            case 0xbea:
              FUN_140680540(param_2,param_3,param_4);
              break;
            case 0xbf4:
              FUN_140680660(param_2,param_3,param_4);
              break;
            case 0xbfe:
              FUN_140680780(param_2,param_3,param_4);
              break;
            case 0xc08:
              FUN_1406808a0(param_2,param_3,param_4);
              break;
            case 0xc12:
              FUN_140680ae0(param_2,param_3,param_4);
              break;
            case 0xc1c:
              FUN_140680d00(param_2,param_3,param_4);
              break;
            case 0xc26:
              FUN_140680ee0(param_2,param_3,param_4);
              break;
            case 0xc30:
              FUN_1406810d0(param_2,param_3,param_4);
            }
            goto LAB_141b9c99b;
          }
          if (iVar13 != 0x1869d) {
LAB_141b9c987:
            goto LAB_141b9c99b;
          }
        }
        FUN_14067faf0(param_2,param_3,param_4);
        goto LAB_141b9c99b;
      }
      if (iVar13 == 0x5a0) {
        FUN_14067a3e0(param_2,param_3,param_4);
        goto LAB_141b9c99b;
      }
      switch(iVar13) {
      case 0x4a1:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
            *(undefined4 *)(lVar8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bb1170(param_2);
          goto LAB_141b98e1d;
        }
        goto LAB_141b98e4d;
      default:
        goto LAB_141b9c987;
      case 0x4a7:
        FUN_140674000(param_2,param_3,param_4);
        break;
      case 0x4b0:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          FUN_141bb0c30(param_2);
          lVar8 = _DAT_142ea65b8;
          if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bb0ef0(param_2);
          goto code_r0x000141b9bea2;
        }
        goto code_r0x000141b9bed2;
      case 0x4b1:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          FUN_141bb0740(param_2);
          lVar8 = _DAT_142ea65b8;
          if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bb0960(param_2);
          goto code_r0x000141b9bda8;
        }
        goto code_r0x000141b9bdd8;
      case 0x4ba:
        FUN_140674390(param_2,param_3,param_4);
        break;
      case 0x4bf:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          FUN_141bafdf0(param_2);
          lVar8 = _DAT_142ea65b8;
          if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bb0060(param_2);
          lVar8 = _DAT_142ea65b8;
          goto joined_r0x000141b98a91;
        }
        goto code_r0x000141b9c1d1;
      case 0x4e2:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
            *(undefined4 *)(lVar8 + 0x2048) = 1;
          }
        }
        if ((((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) &&
           ((FUN_141baf590(param_2), lVar8 = _DAT_142ea65b8, param_3 != 0 &&
            (0x17ae4 < iVar15 - 3000U)))) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
        if (iVar13 != 0) {
          if (lVar8 == 0) break;
          *(undefined4 *)(lVar8 + 0x1600) = 0;
        }
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15f8) = 0;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        break;
      case 0x4e5:
        FUN_1406745b0(param_2,param_3,param_4);
        break;
      case 0x4e7:
        FUN_140674830(param_2,param_3,param_4);
        break;
      case 0x4e9:
        FUN_140674b20(param_2,param_3,param_4);
        break;
      case 0x4ec:
        FUN_140674d00(param_2,param_3,param_4);
        break;
      case 0x4ed:
        FUN_140674ee0(param_2,param_3,param_4);
        break;
      case 0x4f6:
        FUN_1406750c0(param_2,param_3,param_4);
        break;
      case 0x4f8:
        FUN_140675490(param_2,param_3,param_4);
        break;
      case 0x4fa:
        FUN_140675860(param_2,param_3,param_4);
        break;
      case 0x4fc:
        FUN_140675aa0(param_2,param_3,param_4);
        break;
      case 0x4fe:
        FUN_140675e30(param_2,param_3,param_4);
        break;
      case 0x500:
        FUN_1406761c0(param_2,param_3,param_4);
        break;
      case 0x502:
        FUN_140676550(param_2,param_3,param_4);
        break;
      case 0x504:
        FUN_1406768e0(param_2,param_3,param_4);
        break;
      case 0x506:
        FUN_140676c70(param_2,param_3,param_4);
        break;
      case 0x50a:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          FUN_141babfe0(param_2);
          lVar8 = _DAT_142ea65b8;
          if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
          }
        }
        if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
          FUN_141565cc0(_DAT_142e99738 + 0x140,0);
          lVar8 = _DAT_142ea65b8;
        }
        bVar16 = iVar13 == 0;
        goto LAB_141b9bcb7;
      case 0x514:
        FUN_140677000(param_2,param_3,param_4);
        break;
      case 0x517:
        FUN_140677300(param_2,param_3,param_4);
        break;
      case 0x519:
        FUN_140677610(param_2,param_3,param_4);
        break;
      case 0x51e:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
            *(undefined4 *)(lVar8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bab660(param_2);
          goto code_r0x000141b9bda8;
        }
        goto code_r0x000141b9bdd8;
      case 0x528:
        FUN_1406777a0(param_2,param_3,param_4);
        break;
      case 0x529:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
            *(undefined4 *)(lVar8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bab380(param_2);
          goto code_r0x000141b9bea2;
        }
        goto code_r0x000141b9bed2;
      case 0x52a:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
            *(undefined4 *)(lVar8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141bab0a0(param_2);
code_r0x000141b9c017:
          lVar8 = _DAT_142ea65b8;
          if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
            FUN_141565cc0(_DAT_142e99738 + 0x140,0);
            lVar8 = _DAT_142ea65b8;
          }
        }
        goto code_r0x000141b9c047;
      case 0x52b:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
            *(undefined4 *)(lVar8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141baae70(param_2);
          goto code_r0x000141b9c017;
        }
code_r0x000141b9c047:
        if (iVar13 != 0) {
          if (lVar8 == 0) break;
          *(undefined4 *)(lVar8 + 0x1600) = 0;
        }
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15f8) = 0;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        break;
      case 0x52c:
        FUN_140677980(param_2,param_3,param_4);
        break;
      case 0x52d:
        FUN_140677b30(param_2,param_3,param_4);
        break;
      case 0x532:
        FUN_140677ce0(param_2,param_3,param_4);
        break;
      case 0x534:
        FUN_140677e40(param_2,param_3,param_4);
        break;
      case 0x537:
        FUN_140677fe0(param_2,param_3,param_4);
        break;
      case 0x539:
        FUN_1406781d0(param_2,param_3,param_4);
        break;
      case 0x53a:
        FUN_1406783c0(param_2,param_3,param_4);
        break;
      case 0x53b:
        iVar13 = 0;
        if (_DAT_142ea65b8 != 0) {
          iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
          *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
          *(undefined4 *)(lVar8 + 0x15fc) = 1;
        }
        iVar15 = *param_2;
        if ((param_4 != '\0') && (iVar13 == 0)) {
          if (lVar8 != 0) {
            *(undefined4 *)(lVar8 + 0x15fc) = 0;
          }
          FUN_141ba9e70(param_2);
          lVar8 = _DAT_142ea65b8;
          if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
            *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
          }
        }
        if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
          FUN_141baa040(param_2);
          lVar8 = _DAT_142ea65b8;
          goto joined_r0x000141b98a91;
        }
        goto code_r0x000141b9c1d1;
      case 0x53c:
        FUN_1406786a0(param_2,param_3,param_4);
        break;
      case 0x541:
        FUN_140678830(param_2,param_3,param_4);
        break;
      case 0x546:
        FUN_140678960(param_2,param_3,param_4);
        break;
      case 0x54b:
        FUN_140678c20(param_2,param_3,param_4);
        break;
      case 0x550:
        FUN_140678d50(param_2,param_3,param_4);
        break;
      case 0x564:
        FUN_140678e80(param_2,param_3,param_4);
        break;
      case 0x56e:
        FUN_140678fb0(param_2,param_3,param_4);
        break;
      case 0x573:
        FUN_1406790e0(param_2,param_3,param_4);
        break;
      case 0x576:
        FUN_140679210(param_2,param_3,param_4);
        break;
      case 0x578:
        FUN_140679330(param_2,param_3,param_4);
        break;
      case 0x57d:
        FUN_140679530(param_2,param_3,param_4);
        break;
      case 0x580:
        FUN_140679660(param_2,param_3,param_4);
        break;
      case 0x581:
        FUN_140679790(param_2,param_3,param_4);
        break;
      case 0x582:
        FUN_1406798c0(param_2,param_3,param_4);
        break;
      case 0x587:
        FUN_140679b90(param_2,param_3,param_4);
        break;
      case 0x596:
        FUN_140679e50(param_2,param_3,param_4);
        break;
      case 0x59b:
        FUN_14067a120(param_2,param_3,param_4);
      }
      goto LAB_141b9c99b;
    }
    if (iVar13 == 0x49c) {
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb1360(param_2);
        goto LAB_141b98e1d;
      }
      goto LAB_141b98e4d;
    }
    switch(iVar13) {
    case 0x35c:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb51e0(param_2);
        goto LAB_141b999e6;
      }
      goto LAB_141b99a16;
    default:
      goto LAB_141b9c987;
    case 0x361:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb4e30(param_2);
        goto LAB_141b999e6;
      }
      goto LAB_141b99a16;
    case 0x366:
      FUN_140670ed0(param_2,param_3,param_4);
      break;
    case 0x370:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb4bb0(param_2);
        goto LAB_141b999e6;
      }
      goto LAB_141b99a16;
    case 899:
      FUN_140671020(param_2,param_3,param_4);
      break;
    case 900:
      FUN_1406713d0(param_2,param_3,param_4);
      break;
    case 0x389:
      FUN_1406715f0(param_2,param_3,param_4);
      break;
    case 0x38a:
      FUN_140671970(param_2,param_3,param_4);
      break;
    case 0x38b:
      FUN_140671c60(param_2,param_3,param_4);
      break;
    case 0x38e:
      FUN_140671f50(param_2,param_3,param_4);
      break;
    case 0x393:
      FUN_1406721b0(param_2,param_3,param_4);
      break;
    case 0x398:
      FUN_140672470(param_2,param_3,param_4);
      break;
    case 0x3ac:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        FUN_141bb34a0(param_2);
        lVar8 = _DAT_142ea65b8;
        if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
          *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb3650(param_2);
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b98a91;
      }
      goto code_r0x000141b9c1d1;
    case 0x3b6:
      FUN_1406726a0(param_2,param_3,param_4);
      break;
    case 0x3c0:
      FUN_1406728e0(param_2,param_3,param_4);
      break;
    case 0x3c5:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        FUN_141bb2c00(param_2);
        lVar8 = _DAT_142ea65b8;
        if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
          *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb2d80(param_2);
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b98a91;
      }
      goto code_r0x000141b9c1d1;
    case 0x3ca:
      FUN_140672b60(param_2,param_3,param_4);
      break;
    case 0x3d4:
      FUN_140672d10(param_2,param_3,param_4);
      break;
    case 0x3de:
      FUN_140672f60(param_2,param_3,param_4);
      break;
    case 1000:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
          *(undefined4 *)(lVar8 + 0x2048) = 1;
        }
      }
      goto code_r0x000141b9b50f;
    case 0x3f2:
      FUN_140673190(param_2,param_3,param_4);
      break;
    case 0x3f7:
      FUN_140673430(param_2,param_3,param_4);
      break;
    case 0x3fc:
      FUN_1406735e0(param_2,param_3,param_4);
      break;
    case 0x406:
      FUN_140673970(param_2,param_3,param_4);
      break;
    case 0x41a:
      iVar13 = 0;
      if (_DAT_142ea65b8 != 0) {
        iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
        *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
        *(undefined4 *)(lVar8 + 0x15fc) = 1;
      }
      iVar15 = *param_2;
      if ((param_4 != '\0') && (iVar13 == 0)) {
        if (lVar8 != 0) {
          *(undefined4 *)(lVar8 + 0x15fc) = 0;
        }
        FUN_141bb17f0(param_2);
        lVar8 = _DAT_142ea65b8;
        if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
          *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
        }
      }
      if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
        FUN_141bb1a30(param_2);
        lVar8 = _DAT_142ea65b8;
        goto joined_r0x000141b98a91;
      }
      goto code_r0x000141b9c1d1;
    case 0x424:
      FUN_140673b10(param_2,param_3,param_4);
      break;
    case 0x42e:
      FUN_140674170(param_2,param_3,param_4);
      break;
    case 0x438:
      FUN_140673d50(param_2,param_3,param_4);
    }
    goto LAB_141b9c99b;
  }
  if (iVar13 == 0x357) {
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bb54a0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb5600(param_2);
      goto LAB_141b999e6;
    }
    goto LAB_141b99a16;
  }
  switch(iVar13) {
  case 600:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc7b70(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc7e10(param_2);
      goto code_r0x000141b9ac8b;
    }
    goto code_r0x000141b9acbb;
  default:
    goto LAB_141b9c987;
  case 0x25d:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc75b0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc7850(param_2);
      goto code_r0x000141b9ac8b;
    }
    goto code_r0x000141b9acbb;
  case 0x262:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if ((lVar8 == 0) || (*(undefined4 *)(lVar8 + 0x15fc) = 0, *(int *)(lVar8 + 0x15f8) == 0)) {
        FUN_141bc6a00(param_2);
        lVar8 = _DAT_142ea65b8;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc6f10(param_2);
LAB_141b999e6:
      lVar8 = _DAT_142ea65b8;
      if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
        FUN_141565cc0(_DAT_142e99738 + 0x140,0);
        lVar8 = _DAT_142ea65b8;
      }
    }
    goto LAB_141b99a16;
  case 0x267:
    FUN_14066e5b0(param_2,param_3,param_4);
    break;
  case 0x26c:
    FUN_14066e820(param_2,param_3,param_4);
    break;
  case 0x26d:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc5b60(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc5f60(param_2);
code_r0x000141b9bea2:
      lVar8 = _DAT_142ea65b8;
      if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
        FUN_141565cc0(_DAT_142e99738 + 0x140,0);
        lVar8 = _DAT_142ea65b8;
      }
    }
    goto code_r0x000141b9bed2;
  case 0x271:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc56a0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc5840(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x276:
    FUN_14066eab0(param_2,param_3,param_4);
    break;
  case 0x280:
    FUN_14066ecb0(param_2,param_3,param_4);
    break;
  case 0x285:
    FUN_14066f000(param_2,param_3,param_4);
    break;
  case 0x28a:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc43a0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc4650(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x28b:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc3d50(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc3f80(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x28c:
    FUN_14066f210(param_2,param_3,param_4);
    break;
  case 0x28f:
    FUN_14066f470(param_2,param_3,param_4);
    break;
  case 0x294:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc2c30(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc2e20(param_2);
      goto code_r0x000141b9ac8b;
    }
    goto code_r0x000141b9acbb;
  case 0x295:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc25d0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc27c0(param_2);
      goto code_r0x000141b9ac8b;
    }
    goto code_r0x000141b9acbb;
  case 0x296:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc1ca0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc2110(param_2);
      goto code_r0x000141b9a128;
    }
    goto code_r0x000141b9a158;
  case 0x29e:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc1300(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc14e0(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x2a3:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc0d90(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc0fa0(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x2a8:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc08f0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc0bf0(param_2);
      lVar8 = _DAT_142ea65b8;
      goto joined_r0x000141b98a91;
    }
    goto code_r0x000141b9c1d1;
  case 0x2aa:
    FUN_14066f700(param_2,param_3,param_4);
    break;
  case 0x2ab:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bc01e0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bc0380(param_2);
LAB_141b98e1d:
      lVar8 = _DAT_142ea65b8;
      if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
        FUN_141565cc0(_DAT_142e99738 + 0x140,0);
        lVar8 = _DAT_142ea65b8;
      }
    }
LAB_141b98e4d:
    bVar16 = iVar13 == 0;
    goto LAB_141b9bcb7;
  case 0x2ad:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbfd20(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbff40(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x2ae:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbf5c0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbf850(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x2b0:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbf070(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbf2d0(param_2);
      goto code_r0x000141b9bda8;
    }
    goto code_r0x000141b9bdd8;
  case 0x2b2:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbe4e0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbeaa0(param_2);
      goto code_r0x000141b9ac8b;
    }
    goto code_r0x000141b9acbb;
  case 0x2b7:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbd9d0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbdfc0(param_2);
code_r0x000141b9a7c8:
      lVar8 = _DAT_142ea65b8;
      if ((param_3 != 0) && (0x17ae4 < iVar15 - 3000U)) {
        FUN_141565cc0(_DAT_142e99738 + 0x140,0);
        lVar8 = _DAT_142ea65b8;
      }
    }
    goto code_r0x000141b9a7f8;
  case 0x2ba:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbcd00(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbd300(param_2);
      goto code_r0x000141b9a7c8;
    }
code_r0x000141b9a7f8:
    if (iVar13 != 0) {
      if (lVar8 == 0) break;
      *(undefined4 *)(lVar8 + 0x1600) = 0;
    }
    if (lVar8 != 0) {
      *(undefined4 *)(lVar8 + 0x15f8) = 0;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    break;
  case 700:
    FUN_14066f950(param_2,param_3,param_4);
    break;
  case 0x2c1:
    FUN_14066fbc0(param_2,param_3,param_4);
    break;
  case 0x2c6:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbc240(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbc3e0(param_2);
      goto code_r0x000141b9bda8;
    }
    goto code_r0x000141b9bdd8;
  case 0x2d0:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bbbc00(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbbed0(param_2);
      lVar8 = _DAT_142ea65b8;
      goto joined_r0x000141b98a91;
    }
    goto code_r0x000141b9c1d1;
  case 0x2d5:
    FUN_14066fdf0(param_2,param_3,param_4);
    break;
  case 0x2da:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bba6f0(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bbad60(param_2);
      goto code_r0x000141b9bea2;
    }
    goto code_r0x000141b9bed2;
  case 0x2df:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bba540(param_2);
      goto code_r0x000141b9bda8;
    }
    goto code_r0x000141b9bdd8;
  case 0x2e4:
    FUN_14066ffd0(param_2,param_3,param_4);
    break;
  case 0x2e7:
    FUN_1406702b0(param_2,param_3,param_4);
    break;
  case 0x2e9:
    FUN_1406704a0(param_2,param_3,param_4);
    break;
  case 0x2eb:
    FUN_140670690(param_2,param_3,param_4);
    break;
  case 0x2ec:
    FUN_140670850(param_2,param_3,param_4);
    break;
  case 0x2ee:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      FUN_141bb8c00(param_2);
      lVar8 = _DAT_142ea65b8;
      if ((iVar15 - 0xbU < 199) && (*(int *)(_DAT_142ea65b8 + 0x2048) == 0)) {
        *(undefined4 *)(_DAT_142ea65b8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb8e70(param_2);
      goto code_r0x000141b9bda8;
    }
    goto code_r0x000141b9bdd8;
  case 0x2f3:
    FUN_140670ac0(param_2,param_3,param_4);
    break;
  case 0x302:
    FUN_140670cb0(param_2,param_3,param_4);
    break;
  case 800:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb7910(param_2);
      goto code_r0x000141b9ac8b;
    }
code_r0x000141b9acbb:
    if (iVar13 != 0) {
      if (lVar8 == 0) break;
      *(undefined4 *)(lVar8 + 0x1600) = 0;
    }
    if (lVar8 != 0) {
      *(undefined4 *)(lVar8 + 0x15f8) = 0;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    break;
  case 0x325:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb7460(param_2);
      goto code_r0x000141b9bea2;
    }
code_r0x000141b9bed2:
    if (iVar13 != 0) {
      if (lVar8 == 0) break;
      *(undefined4 *)(lVar8 + 0x1600) = 0;
    }
    if (lVar8 != 0) {
      *(undefined4 *)(lVar8 + 0x15f8) = 0;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    break;
  case 0x334:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb7060(param_2);
      goto LAB_141b999e6;
    }
    goto LAB_141b99a16;
  case 0x33e:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb69a0(param_2);
      lVar8 = _DAT_142ea65b8;
      goto joined_r0x000141b98a91;
    }
    goto code_r0x000141b9c1d1;
  case 0x348:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb5c60(param_2);
      goto code_r0x000141b9bda8;
    }
code_r0x000141b9bdd8:
    if (iVar13 != 0) {
      if (lVar8 == 0) break;
      *(undefined4 *)(lVar8 + 0x1600) = 0;
    }
    if (lVar8 != 0) {
      *(undefined4 *)(lVar8 + 0x15f8) = 0;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    break;
  case 0x352:
    iVar13 = 0;
    if (_DAT_142ea65b8 != 0) {
      iVar13 = *(int *)(_DAT_142ea65b8 + 0x1600);
      *(uint *)(_DAT_142ea65b8 + 0x15f8) = (uint)param_3;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
    iVar15 = *param_2;
    if ((param_4 != '\0') && (iVar13 == 0)) {
      if (lVar8 != 0) {
        *(undefined4 *)(lVar8 + 0x15fc) = 0;
      }
      if ((iVar15 - 0xbU < 199) && (*(int *)(lVar8 + 0x2048) == 0)) {
        *(undefined4 *)(lVar8 + 0x2048) = 1;
      }
    }
    if (((param_3 != 0) || (iVar15 - 2000U < 1000)) || (iVar15 == 0x1869d)) {
      FUN_141bb5970(param_2);
      goto LAB_141b999e6;
    }
LAB_141b99a16:
    bVar16 = iVar13 == 0;
LAB_141b9b541:
    if (!bVar16) {
      if (lVar8 == 0) break;
      *(undefined4 *)(lVar8 + 0x1600) = 0;
    }
    if (lVar8 != 0) {
      *(undefined4 *)(lVar8 + 0x15f8) = 0;
      *(undefined4 *)(lVar8 + 0x15fc) = 1;
    }
  }
LAB_141b9c99b:
  FUN_1412286e0(uStack_38 ^ (ulonglong)auStack_f8);
  return;
}

