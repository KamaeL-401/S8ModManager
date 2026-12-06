
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_141876ca0(longlong param_1,longlong *param_2,undefined8 param_3,undefined8 param_4)

{
  byte bVar1;
  longlong lVar2;
  char cVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  longlong *plVar7;
  longlong lVar8;
  longlong lVar9;
  int iStackX_8;
  int iStackX_c;
  longlong *plStackX_18;
  
  lVar9 = **(longlong **)(**(longlong **)(param_1 + 0x1a0) + 8);
  lVar8 = *(longlong *)(lVar9 + 0x60);
  if (*(char *)(lVar9 + 0x72) == '\0') {
    lVar9 = *(longlong *)(lVar9 + 0x68);
    plStackX_18 = _DAT_142c0a268;
    lVar2 = *(longlong *)(_DAT_142e98bc8 + 0x546cf8);
    FUN_1417a8660(&iStackX_8,lVar2,lVar9,param_4,&plStackX_18,0);
    if (iStackX_8 == 2) {
      if (iStackX_c != 5) {
        return 0;
      }
      if (*param_2 == 0) {
        return 0;
      }
      FUN_141720240(&DAT_142c64650);
      bVar1 = *(byte *)(lVar9 + 0xee);
      _DAT_142c65d70 = FUN_14179caa0(lVar2,lVar9,0);
      _DAT_142c65d70 = _DAT_142c65d70 - (uint)bVar1;
      plVar7 = (longlong *)FUN_14171cec0(&DAT_142c64650,0x13882);
    }
    else {
      if (iStackX_8 != 3) {
        return 0;
      }
      plVar7 = *(longlong **)(lVar8 + 0x10);
      if (((plVar7 == (longlong *)0x0) ||
          (cVar3 = (**(code **)(*plVar7 + 0x48))(plVar7), cVar3 == '\0')) ||
         ((byte)((char)plVar7[1] - 0xcU) < 3)) {
        if (*param_2 == 0) {
          return 0;
        }
        plVar7 = _DAT_142c0a268;
        if (((*(char *)(_DAT_142c643a0 + 0xc) == '\x01') && (_DAT_142c643a0 != 0)) &&
           (*(char *)(_DAT_142c643a0 + 0x14) == '\0')) {
          plVar7 = (longlong *)
                   ((ulonglong)
                    *(uint *)((ulonglong)*(ushort *)(_DAT_142c643a0 + 10) * 0xbab +
                              (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0) +
                    (ulonglong)*(uint *)(_DAT_142c643a0 + 0x10) + _DAT_142c643a0);
        }
      }
      else {
        iVar5 = FUN_140125cd0(lVar9);
        iVar6 = FUN_140125cd0(lVar8);
        if (iVar6 < iVar5) {
          bVar1 = *(byte *)(lVar8 + 0xac);
          lVar8 = FUN_140685840();
          if (((uint)bVar1 != *(uint *)(lVar8 + 0x2c9c)) &&
             (lVar8 = FUN_140685840(), (uint)bVar1 != *(uint *)(lVar8 + 0x2c98))) {
            if (*param_2 != 0) {
              iVar5 = FUN_14179caa0(lVar2,lVar9,0);
              if (iVar5 == 0) {
                uVar4 = *(short *)(lVar2 + 10) + 0x4a81;
                if ((((uVar4 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
                    (_DAT_142c64390 != 0)) && (*(char *)(_DAT_142c64390 + 0x14) == '\0')) {
                  *param_2 = (ulonglong)
                             *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) *
                                       (ulonglong)uVar4 +
                                       (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390)
                             + (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390;
                  return 1;
                }
                *param_2 = (longlong)_DAT_142c0a268;
                return 1;
              }
              FUN_141720240(&DAT_142c64650);
              uVar4 = *(short *)(lVar2 + 10) + 0x4a81;
              plVar7 = _DAT_142c0a268;
              if (((uVar4 < 0x5824) && (*(char *)(_DAT_142c64390 + 0xc) == '\x01')) &&
                 ((_DAT_142c64390 != 0 && (*(char *)(_DAT_142c64390 + 0x14) == '\0')))) {
                plVar7 = (longlong *)
                         ((ulonglong)
                          *(uint *)((ulonglong)*(ushort *)(_DAT_142c64390 + 10) * (ulonglong)uVar4 +
                                    (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390) +
                          (ulonglong)*(uint *)(_DAT_142c64390 + 0x10) + _DAT_142c64390);
              }
              FUN_14171fea0(&DAT_142c64650,plVar7,0);
              _DAT_142c65d70 = iVar5;
              lVar9 = FUN_14171cec0(&DAT_142c64650,0x13885);
              *param_2 = lVar9;
            }
            return 1;
          }
          if (*param_2 == 0) {
            return 0;
          }
          FUN_141720240(&DAT_142c64650);
          plVar7 = (longlong *)FUN_14171cec0(&DAT_142c64650,0x2713d);
        }
        else {
          if (*param_2 == 0) {
            return 0;
          }
          FUN_141720240(&DAT_142c64650);
          plVar7 = (longlong *)FUN_14171cec0(&DAT_142c64650,0x2713c);
        }
      }
    }
  }
  else {
    if (*param_2 == 0) {
      return 0;
    }
    FUN_141720240(&DAT_142c64650);
    _DAT_142c67198 = *(undefined2 *)(lVar8 + 8);
    plVar7 = (longlong *)FUN_14171cec0(&DAT_142c64650,0x27132);
  }
  *param_2 = (longlong)plVar7;
  return 0;
}

