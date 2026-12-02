---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18001a4a0
nome: GetExternalLinkType
assinatura: long GetExternalLinkType(GOAnnotLink * this)
parametros: 1
retorno: long
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- EXTERNAL:00000110 IsNull
- EXTERNAL:0000010a ~GAName
- EXTERNAL:0000011e GADict
- EXTERNAL:00000108 Cast
- EXTERNAL:0000013d operator==
- 18001ec60 GetAction
- EXTERNAL:000000f9 Get
- EXTERNAL:000000fb ~GADict
- EXTERNAL:00000129 ~GAObject
- EXTERNAL:00000304 GName

## Strings referenciadas
- 180160690 : 0021682e
- 1801646d8 : 0x53
- 18015f208 : 0021bb80
- 180160568 : 00216938
- 180160620 : 00216634
- 1801605e0 : 00216b4a
- 180163d80 : GoToR
- 180160788 : 00217032
- 180163d88 : Launch
- 180163d98 : 0x55
- 1801605f0 : 00216b96
- 1801606e8 : 002165f6
- 180160578 : 0021698a

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: long __cdecl GOAnnotLink::GetExternalLinkType(void)const __ptr64 */

long __thiscall GOAnnotLink::GetExternalLinkType(GOAnnotLink *this)

{
  bool bVar1;
  long lVar2;
  GAObject local_res10 [8];
  GName local_res18 [8];
  GADict local_res20 [8];
  GName local_18 [16];
  
                    /* 0x1a3d0  2977  ?GetExternalLinkType@GOAnnotLink@@QEBAJXZ */
  lVar2 = 0;
  GADict::GADict(local_res20);
  bVar1 = GOAnnotation::GetAction((GOAnnotation *)this,local_res20);
  if (bVar1) {
    GName::GName(local_18,"S");
    GADict::Get(local_res20,local_res18);
    bVar1 = GAObject::IsNull((GAObject *)local_res18);
    if (!bVar1) {
      GAName::Cast(local_res10);
      bVar1 = GAName::operator==((GAName *)local_res10,"GoToR");
      if (bVar1) {
        lVar2 = 1;
      }
      else {
        bVar1 = GAName::operator==((GAName *)local_res10,"Launch");
        if (bVar1) {
          lVar2 = 2;
        }
        else {
          bVar1 = GAName::operator==((GAName *)local_res10,"URI");
          lVar2 = 0;
          if (bVar1) {
            lVar2 = 4;
          }
        }
      }
      GAName::~GAName((GAName *)local_res10);
    }
    GAObject::~GAObject((GAObject *)local_res18);
  }
  GADict::~GADict(local_res20);
  return lVar2;
}


```
