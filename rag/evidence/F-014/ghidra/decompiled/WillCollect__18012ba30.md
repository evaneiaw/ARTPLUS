---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18012ba30
nome: WillCollect
assinatura: void WillCollect(GOType3FontResource * this)
parametros: 1
retorno: void
confianca: media

## Callers (xrefs de entrada)
- 1801b99b4 -> unknown (DATA)
- 18023a3d8 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)
- 1801750b8 -> unknown (DATA)

## Callees (xrefs de saida)
- 180092cd0 operator=
- 180129a50 FUN_180129a50
- 180093080 GetDefault

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: virtual void __cdecl GOType3FontResource::WillCollect(void) __ptr64 */

void __thiscall GOType3FontResource::WillCollect(GOType3FontResource *this)

{
  GOGraphicState *pGVar1;
  
                    /* 0x12ba30  5712  ?WillCollect@GOType3FontResource@@UEAAXXZ */
  pGVar1 = GOGraphicState::GetDefault();
  GOGraphicState::operator=((GOGraphicState *)(this + 0xf8),pGVar1);
  FUN_180129a50(this + 0xd8);
  return;
}


```
