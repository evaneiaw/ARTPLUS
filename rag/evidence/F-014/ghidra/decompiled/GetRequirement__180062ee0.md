---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 180062ee0
nome: GetRequirement
assinatura: bool GetRequirement(GODocument * this, GORequirementType param_1)
parametros: 2
retorno: bool
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- EXTERNAL:0000023c GetDict
- EXTERNAL:0000010a ~GAName
- EXTERNAL:0000011a GetLength
- EXTERNAL:0000011d ~GAArray
- EXTERNAL:000002d7 ~GBuffer
- EXTERNAL:00000115 IsArray
- 180063010 FUN_180063010
- EXTERNAL:000000f9 Get
- EXTERNAL:000000fb ~GADict
- EXTERNAL:00000148 GetName
- EXTERNAL:00000144 operator==
- EXTERNAL:00000243 GetCatalog
- EXTERNAL:00000118 Cast
- EXTERNAL:00000129 ~GAObject

## Strings referenciadas
- 180160fb8 : 0021795a
- 180227af0 : 0x0
- 180160568 : 00216938
- 180160648 : 002166ce
- 180160660 : 00216756
- 180160670 : 002167a8
- 180160f80 : 00217a62
- 1801607e0 : 00217264
- 1801607c0 : 002171d8
- 1801605f0 : 00216b96
- 180160578 : 0021698a
- 180160688 : 00216818
- 18015f0a0 : 0021b536
- 1801606e8 : 002165f6

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: bool __cdecl GODocument::GetRequirement(enum GODocument::GORequirementType)const __ptr64
    */

bool __thiscall GODocument::GetRequirement(GODocument *this,GORequirementType param_1)

{
  bool bVar1;
  long lVar2;
  int iVar3;
  bool local_res8;
  GName local_res20 [8];
  GADict local_38 [8];
  GAObject local_30 [8];
  GName local_28 [8];
  GADict local_20 [8];
  undefined8 local_18;
  undefined8 local_10;
  
                    /* 0x62eb0  3731  ?GetRequirement@GODocument@@QEBA_NW4GORequirementType@1@@Z */
  local_res8 = false;
  GADoc::GetCatalog((GADoc *)(this + 0x198));
  GADict::Get(local_20,local_28);
  bVar1 = GAObject::IsArray((GAObject *)local_28);
  if (bVar1) {
    iVar3 = 0;
    local_18 = 0;
    local_10 = 0;
    FUN_180063010(param_1,&local_18);
    GAArray::Cast(local_30);
    while( true ) {
      lVar2 = GAArray::GetLength((GAArray *)local_30);
      if (lVar2 <= iVar3) break;
      GAArray::GetDict((GAArray *)local_30,(long)local_38);
      GADict::GetName(local_38,local_res20);
      bVar1 = GAName::operator==((GAName *)local_res20,(GBuffer *)&local_18);
      if (bVar1) {
        local_res8 = true;
        GAName::~GAName((GAName *)local_res20);
        GADict::~GADict(local_38);
        break;
      }
      GAName::~GAName((GAName *)local_res20);
      GADict::~GADict(local_38);
      iVar3 = iVar3 + 1;
    }
    GAArray::~GAArray((GAArray *)local_30);
    GBuffer::~GBuffer((GBuffer *)&local_18);
  }
  GAObject::~GAObject((GAObject *)local_28);
  GADict::~GADict(local_20);
  return local_res8;
}


```
