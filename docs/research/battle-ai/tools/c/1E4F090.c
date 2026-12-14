
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_1E4F090(void)

{
  undefined4 uVar1;
  longlong *plVar2;
  char cVar3;
  longlong lVar4;
  int iVar5;
  int unaff_EBX;
  longlong unaff_RBP;
  int unaff_ESI;
  uint uVar6;
  longlong *unaff_RDI;
  bool bVar7;
  longlong *unaff_R12;
  int unaff_R13D;
  longlong unaff_R15;
  longlong in_stack_00000088;
  
  do {
    iVar5 = 0;
    while( true ) {
      cVar3 = (**(code **)(*unaff_RDI + 0x48))(unaff_RDI);
      if (cVar3 == '\0') {
        bVar7 = false;
      }
      else {
        bVar7 = unaff_RDI == *(longlong **)(_DAT_142e98bc8 + 0xe0);
      }
      FUN_14175cbd0(unaff_RDI,1,unaff_ESI + iVar5,bVar7,0);
      do {
        do {
          uVar6 = 0;
          do {
            if ((uVar6 < 2) &&
               (plVar2 = *(longlong **)(unaff_RBP + 8 + (ulonglong)(uVar6 + 1) * 8),
               plVar2 != (longlong *)0x0)) {
              cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2);
              if (cVar3 != '\0') {
                lVar4 = FUN_140685840();
                uVar1 = *(undefined4 *)(lVar4 + 0x1c5c);
                cVar3 = (**(code **)(*plVar2 + 0x48))(plVar2);
                if (cVar3 == '\0') {
                  bVar7 = false;
                }
                else {
                  bVar7 = plVar2 == *(longlong **)(_DAT_142e98bc8 + 0xe0);
                }
                FUN_14175cbd0(plVar2,1,uVar1,bVar7,0);
              }
            }
            uVar6 = uVar6 + 1;
          } while (uVar6 != 2);
          unaff_RBP = unaff_RBP + 0x70;
          if (unaff_RBP == unaff_R15) {
            do {
              unaff_EBX = unaff_EBX + 1;
              if (unaff_EBX == unaff_R13D) {
                return;
              }
              lVar4 = in_stack_00000088 + (ulonglong)(byte)unaff_EBX + 0x14948;
              unaff_R15 = *(longlong *)(_DAT_142e98bc8 + 8 + lVar4 * 0x18);
              unaff_RBP = *(longlong *)(_DAT_142e98bc8 + lVar4 * 0x18);
            } while (unaff_RBP == unaff_R15);
          }
          unaff_RDI = *(longlong **)(unaff_RBP + 8);
        } while (unaff_RDI == (longlong *)0x0);
        cVar3 = (**(code **)(*unaff_RDI + 0x48))();
      } while (cVar3 == '\0');
      lVar4 = FUN_140685840();
      unaff_ESI = *(int *)(lVar4 + 0x1c5c);
      if (unaff_RDI != unaff_R12) break;
      lVar4 = FUN_140685840();
      iVar5 = *(int *)(lVar4 + 0x1c54);
    }
  } while( true );
}

