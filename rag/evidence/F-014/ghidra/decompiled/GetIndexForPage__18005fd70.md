---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18005fd70
nome: GetIndexForPage
assinatura: long GetIndexForPage(GODocument * this, GADict * param_1)
parametros: 2
retorno: long
confianca: media

## Callers (xrefs de entrada)
- 18005fe9a -> GetIndexForPage @ 18005fd20 (CONDITIONAL_JUMP)

## Callees (xrefs de saida)
- EXTERNAL:00000120 GADict
- EXTERNAL:00000212 Next
- EXTERNAL:00000123 ~GANumber
- EXTERNAL:00000152 GetDict
- EXTERNAL:0000011d ~GAArray
- EXTERNAL:00000213 ~GAArrayIterator
- EXTERNAL:000000fb ~GADict
- EXTERNAL:00000138 Cast
- EXTERNAL:0000011e GADict
- EXTERNAL:00000214 GAArrayIterator
- EXTERNAL:0000014a GetArray
- EXTERNAL:00000122 GetInt
- EXTERNAL:00000121 operator=
- EXTERNAL:000000fa Has
- EXTERNAL:00000149 GetNumber
- EXTERNAL:00000129 ~GAObject

## Strings referenciadas
- 1801606a0 : 0021688c
- 180160690 : 0021682e
- 180227c78 : 0x0
- 180160570 : 00216966
- 180160830 : 002173f0
- 1801606a8 : 002168a8
- 180160578 : 0021698a
- 1801607f0 : 002172c8
- 180160e40 : 00218368
- 180160688 : 00216818
- 180160e30 : 002183b4
- 180160760 : 00216f74
- 1801607e8 : 00217294
- 1801606b0 : 00216c3c
- 1801606b8 : 00216c58
- 1801606e8 : 002165f6
- 180160e38 : 00218396

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: long __cdecl GODocument::GetIndexForPage(class GADict const & __ptr64)const __ptr64 */

long __thiscall GODocument::GetIndexForPage(GODocument *this,GADict *param_1)

{
  bool bVar1;
  long lVar2;
  GADict *pGVar3;
  GAArray *pGVar4;
  GANumber *this_00;
  long lVar5;
  longlong local_res18;
  longlong local_res20;
  GADict local_58 [8];
  GAObject local_50 [8];
  GName local_48 [8];
  GName local_40 [8];
  GName local_38 [8];
  GAArrayIterator local_30 [24];
  
                    /* 0x5fd20  3140  ?GetIndexForPage@GODocument@@QEBAJAEBVGADict@@@Z */
  lVar5 = 0;
  GADict::GADict((GADict *)&local_res18,param_1);
  GADict::GADict(local_58);
  bVar1 = GADict::Has((GADict *)&local_res18,(GName *)&DAT_180227c78);
  if (bVar1) {
    do {
      pGVar3 = (GADict *)GADict::GetDict((GADict *)&local_res18,local_48);
      GADict::operator=(local_58,pGVar3);
      GADict::~GADict((GADict *)local_48);
      pGVar4 = (GAArray *)GADict::GetArray(local_58,local_40);
      GAArrayIterator::GAArrayIterator(local_30,pGVar4,false);
      GAArray::~GAArray((GAArray *)local_40);
      local_res20 = 0;
      bVar1 = GAArrayIterator::Next(local_30,(GAObject *)&local_res20);
      if (bVar1) {
        do {
          if (local_res20 == local_res18) break;
          GADict::Cast(local_50);
          bVar1 = GADict::Has((GADict *)local_50,(GName *)&DAT_180227a60);
          if (bVar1) {
            this_00 = (GANumber *)GADict::GetNumber((GADict *)local_50,local_38);
            lVar2 = GANumber::GetInt(this_00);
            GANumber::~GANumber((GANumber *)local_38);
          }
          else {
            lVar2 = 1;
          }
          GADict::~GADict((GADict *)local_50);
          lVar5 = lVar5 + lVar2;
          bVar1 = GAArrayIterator::Next(local_30,(GAObject *)&local_res20);
        } while (bVar1);
      }
      GADict::operator=((GADict *)&local_res18,local_58);
      GAObject::~GAObject((GAObject *)&local_res20);
      GAArrayIterator::~GAArrayIterator(local_30);
      bVar1 = GADict::Has((GADict *)&local_res18,(GName *)&DAT_180227c78);
    } while (bVar1);
  }
  GADict::~GADict(local_58);
  GADict::~GADict((GADict *)&local_res18);
  return lVar5;
}


```
