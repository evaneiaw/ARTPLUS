---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 1800f4d60
nome: SplitBezier
assinatura: void SplitBezier(GPointBase<double> * param_1, GPointBase<double> * param_2, GPointBase<double> * param_3)
parametros: 3
retorno: void
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- EXTERNAL:00000322 GPointBase<double>
- 18014a260 __security_check_cookie

## Strings referenciadas
- 180221980 : 0x2b992ddfa232
- 18015f2f8 : 0021c040
- 180167938 : 0x3fe0000000000000

## Pseudocodigo (Ghidra Decompiler)
```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl GOSegmentSupport::SplitBezier(class GPointBase<double> * __ptr64 const,class
   GPointBase<double> * __ptr64 const,class GPointBase<double> * __ptr64 const) */

void __cdecl
GOSegmentSupport::SplitBezier
          (GPointBase<double> *param_1,GPointBase<double> *param_2,GPointBase<double> *param_3)

{
  double dVar1;
  int iVar2;
  double *pdVar3;
  longlong lVar4;
  int iVar5;
  GPointBase<double> *this;
  longlong lVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  double *pdVar9;
  double dVar10;
  double dVar11;
  undefined1 auStack_168 [32];
  double local_148 [4];
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_88;
  undefined8 uStack_80;
  ulonglong local_48;
  
                    /* 0xf4d30  5527  ?SplitBezier@GOSegmentSupport@@YAXQEAV?$GPointBase@N@@00@Z */
  local_48 = DAT_180221980 ^ (ulonglong)auStack_168;
  this = (GPointBase<double> *)local_148;
  lVar6 = 0x10;
  do {
    lVar4 = lVar6;
    GPointBase<double>::GPointBase<double>(this);
    this = this + 0x10;
    lVar6 = lVar4 + -1;
  } while (lVar6 != 0);
  local_148[0] = *(double *)param_1;
  local_148[1] = *(double *)(param_1 + 8);
  iVar2 = (int)lVar4;
  iVar5 = iVar2 + 1;
  uVar8 = (ulonglong)(iVar2 + 3);
  pdVar9 = local_148 + 2;
  local_148[2] = (double)*(undefined8 *)(param_1 + 0x10);
  local_148[3] = (double)*(undefined8 *)(param_1 + 0x18);
  local_128 = *(undefined8 *)(param_1 + 0x20);
  uStack_120 = *(undefined8 *)(param_1 + 0x28);
  local_118 = *(undefined8 *)(param_1 + 0x30);
  uStack_110 = *(undefined8 *)(param_1 + 0x38);
  do {
    lVar6 = 0;
    lVar4 = (longlong)iVar5;
    if (-1 < iVar5) {
      if (2 < lVar4) {
        dVar1 = *pdVar9;
        uVar7 = lVar4 + 1U >> 2;
        lVar6 = uVar7 * 4;
        pdVar3 = pdVar9;
        do {
          dVar11 = pdVar3[-2] * 0.5 + dVar1 * 0.5;
          pdVar3[6] = dVar11;
          dVar10 = pdVar3[-1] * 0.5 + pdVar3[1] * 0.5;
          pdVar3[7] = dVar10;
          dVar1 = dVar1 * 0.5 + pdVar3[2] * 0.5;
          pdVar3[8] = dVar1;
          pdVar3[9] = pdVar3[3] * 0.5 + pdVar3[1] * 0.5;
          pdVar3[10] = pdVar3[4] * 0.5 + pdVar3[2] * 0.5;
          pdVar3[0xb] = pdVar3[5] * 0.5 + pdVar3[3] * 0.5;
          pdVar3[0xc] = dVar11 * 0.5 + pdVar3[4] * 0.5;
          pdVar3[0xd] = dVar10 * 0.5 + pdVar3[5] * 0.5;
          pdVar3 = pdVar3 + 8;
          uVar7 = uVar7 - 1;
        } while (uVar7 != 0);
        if (lVar4 < lVar6) goto LAB_1800f4ef7;
      }
      pdVar3 = local_148 + (lVar6 + -3 + uVar8) * 2;
      lVar6 = (lVar4 - lVar6) + 1;
      do {
        pdVar3[6] = pdVar3[-2] * 0.5 + *pdVar3 * 0.5;
        pdVar3[7] = pdVar3[-1] * 0.5 + pdVar3[1] * 0.5;
        pdVar3 = pdVar3 + 2;
        lVar6 = lVar6 + -1;
      } while (lVar6 != 0);
    }
LAB_1800f4ef7:
    iVar5 = iVar5 + -1;
    pdVar9 = pdVar9 + 8;
    uVar8 = uVar8 + 4;
    if (0xc < (longlong)uVar8) {
      *(double *)param_2 = local_148[0];
      *(double *)(param_2 + 8) = local_148[1];
      *(undefined8 *)param_3 = local_88;
      *(undefined8 *)(param_3 + 8) = uStack_80;
      *(undefined8 *)(param_2 + 0x10) = local_108;
      *(undefined8 *)(param_2 + 0x18) = uStack_100;
      *(undefined8 *)(param_3 + 0x10) = local_b8;
      *(undefined8 *)(param_3 + 0x18) = uStack_b0;
      *(undefined8 *)(param_2 + 0x20) = local_c8;
      *(undefined8 *)(param_2 + 0x28) = uStack_c0;
      *(undefined8 *)(param_3 + 0x20) = local_e8;
      *(undefined8 *)(param_3 + 0x28) = uStack_e0;
      *(undefined8 *)(param_2 + 0x30) = local_88;
      *(undefined8 *)(param_2 + 0x38) = uStack_80;
      *(undefined8 *)(param_3 + 0x30) = local_118;
      *(undefined8 *)(param_3 + 0x38) = uStack_110;
      return;
    }
  } while( true );
}


```
