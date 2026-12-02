---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18001a4e0
nome: GetHighlightingMode
assinatura: bool GetHighlightingMode(GOAnnotLink * this, GBuffer * param_1)
parametros: 2
retorno: bool
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- EXTERNAL:0000010a ~GAName
- EXTERNAL:000002d6 GBuffer
- EXTERNAL:000002d7 ~GBuffer
- EXTERNAL:00000148 GetName
- EXTERNAL:000000fa Has
- EXTERNAL:00000300 operator=
- EXTERNAL:00000109 Get
- EXTERNAL:00000304 GName

## Strings referenciadas
- 1801646d0 : 0x49
- 18015f098 : 0021b51c
- 18015f1e8 : 0021bb00
- 18015f0a0 : 0021b536
- 1801646d4 : 0x48
- 18015f208 : 0021bb80
- 180160570 : 00216966
- 1801607e0 : 00217264
- 1801605e8 : 00216b72
- 1801605f0 : 00216b96

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: bool __cdecl GOAnnotLink::GetHighlightingMode(class GBuffer & __ptr64)const __ptr64 */

bool __thiscall GOAnnotLink::GetHighlightingMode(GOAnnotLink *this,GBuffer *param_1)

{
  bool bVar1;
  GBuffer *pGVar2;
  GAName *this_00;
  GName local_res8 [8];
  GName local_res18 [16];
  GBuffer local_18 [16];
  
                    /* 0x1a4d0  3123  ?GetHighlightingMode@GOAnnotLink@@QEBA_NAEAVGBuffer@@@Z
                       0x1a4d0  3124  ?GetHighlightingMode@GOAnnotWidget@@QEBA_NAEAVGBuffer@@@Z */
  pGVar2 = (GBuffer *)GBuffer::GBuffer(local_18,"I");
  GBuffer::operator=(param_1,pGVar2);
  GBuffer::~GBuffer(local_18);
  GName::GName(local_res8,"H");
  bVar1 = GADict::Has((GADict *)(this + 0x48),local_res8);
  if (bVar1) {
    this_00 = (GAName *)GADict::GetName((GADict *)(this + 0x48),local_res18);
    GAName::Get(this_00,param_1);
    GAName::~GAName((GAName *)local_res18);
    return true;
  }
  return false;
}


```
