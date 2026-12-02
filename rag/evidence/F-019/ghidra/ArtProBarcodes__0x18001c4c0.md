---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18001c4c0
funcao: BarQR::GenerateBarcodePaths
nome: Ghidra `BarQR` (namespace demangled)
confianca: alta
xrefs: [0x180025150, 0x180060b02, 0x180060afc, 0x18001afc0]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# BarQR::GenerateBarcodePaths

**Endereço:** `0x18001c4c0`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `int __thiscall GenerateBarcodePaths(jobstr * param_1, List * param_2, int param_3, int param_4, int param_5)`  
**Confiança:** alta

## Interpretação

Gera caminhos do QR: chama CalcBitmapIfNecessary, consulta tabela DAT_180066a0c indexada por this[0x5cc0] (máscara/nível) e monta Path/Sequence no ArtDB::List. Confirma que QR é rasterizado internamente e convertido em vetores.

## Xrefs

- chamadores: `180025150 GenerateBarcodeObjects`
- chamados: `EXTERNAL:00000099 gronew; 180060b02 floor; EXTERNAL:0000002c patbox; EXTERNAL:0000009a setPaint; EXTERNAL:0000002b SpreadChokeWrapper; EXTERNAL:00000098 addontop; 180060afc ceil; 18001afc0 CalcBitmapIfNecessary; EXTERNAL:000000c8 iround; EXTERNAL:0000009b objrem`

## Símbolo demangled (comentário do decompilador)

```
?GenerateBarcodePaths@BarQR@@QEAAHPEAUjobstr@@PEAVList@ArtDB@@HHH@Z */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: int __cdecl BarQR::GenerateBarcodePaths(struct jobstr * __ptr64,class ArtDB::List *
   __ptr64,int,int,int) __ptr64 */

int __thiscall
BarQR::GenerateBarcodePaths
          (BarQR *this,jobstr *param_1,List *param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  double dVar2;
  int iVar3;
  int iVar4;
  Path *pPVar5;
  Sequence *this_00;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  Sequence *local_98;
  Object *local_90 [11];
  
                    /* 0x1c4c0  591
                       ?GenerateBarcodePaths@BarQR@@QEAAHPEAUjobstr@@PEAVList@ArtDB@@HHH@Z */
  CalcBitmapIfNecessary(this,(int *)&local_98);
  iVar1 = *(int *)(&DAT_180066a0c + (longlong)(char)this[0x5cc0] * 4);
  if (*(int *)(this + 0x5cbc) == 0) {
    dVar15 = DAT_180068cc8;
  }
  else {
    dVar15 = (double)*(int *)(this + 0x5cbc);
  }
  iVar10 = (int)dVar15;
  if (this[0x5cc8] != (BarQR)0x0) {
    iVar4 = *(int *)(this + 0x5cd0);
    iVar3 = iVar4 / 2;
    dVar14 = (double)iVar10 * (double)iVar1 * _DAT_180066240;
    dVar12 = ceil(dVar14);
    dVar2 = (double)*(int *)(this + 0x5ccc);
    dVar15 = (double)iVar3;
    dVar14 = floor(dVar14);
    dVar13 = (double)(iVar4 - iVar3);
    pPVar5 = patbox(param_1,(int)((((double)param_3 - dVar14) - dVar2) + dVar13),
                    (int)((dVar12 + (double)param_3 + dVar2) - dVar15),
                    (int)((((double)param_4 - dVar14) - dVar2) + dVar13),
                    (int)((dVar12 + (double)param_4 + dVar2) - dVar15));
    ArtDB::Object::setPaint((Object *)pPVar5,6,false);
    ArtDB::addontop(param_2,(Object *)pPVar5);
  }
  dVar15 = (double)((iVar10 * iVar1) / 2);
  iVar4 = ArtSys::iround(dVar15);
  iVar3 = ArtSys::iround(dVar15);
  local_98 = ArtDB::gronew();
  iVar11 = 0;
  if (0 < iVar1) {
    do {
      iVar8 = 0;
      do {
        iVar9 = 0;
        if (iVar8 < iVar1) {
          iVar6 = iVar11 * *(int *)(&DAT_180066a0c + (longlong)(char)this[0x5cc0] * 4) + iVar8;
          iVar7 = iVar8;
          do {
            if (*(char *)((longlong)iVar6 + *(longlong *)(this + 0x5cd8)) != '*') break;
            iVar9 = iVar9 + 1;
            iVar6 = iVar6 + 1;
            iVar7 = iVar7 + 1;
          } while (iVar7 < iVar1);
          if (iVar9 != 0) {
            pPVar5 = patbox(param_1,iVar11 * iVar10 + (param_3 - iVar4),
                            (iVar11 + 1) * iVar10 + (param_3 - iVar4),
                            iVar8 * iVar10 + (param_4 - iVar3),
                            (iVar9 + iVar8) * iVar10 + (param_4 - iVar3));
            ArtDB::Object::setPaint((Object *)pPVar5,param_5 & 0xffff,false);
            ArtDB::addontop((List *)local_98,(Object *)pPVar5);
            if (1 < iVar9) {
              iVar8 = iVar9 + iVar8 + -1;
            }
          }
        }
        iVar8 = iVar8 + 1;
      } while (iVar8 < iVar1);
      iVar11 = iVar11 + 1;
    } while (iVar11 < iVar1);
  }
  dVar15 = DAT_180066250;
  local_90[0] = (Object *)
                ArtProLib::SpreadChokeWrapper
                          ((Object **)&local_98,1,10,0,3,0,DAT_180066250,-1,false,false,0,0);
  if ((local_90[0] != (Object *)0x0) &&
     (this_00 = ArtProLib::SpreadChokeWrapper
                          (local_90,0,*(int *)(this + 0x5cd0) / 2 + 10,0,3,0,dVar15,-1,false,false,0
                           ,0), this_00 != (Sequence *)0x0)) {
    ArtDB::objrem(local_90[0]);
    ArtDB::objrem((Object *)local_98);
    local_98 = this_00;
    ArtDB::Object::setPaint((Object *)this_00,param_5 & 0xffff,false);
  }
  ArtDB::addontop(param_2,(Object *)local_98);
  return 0;
}


```
