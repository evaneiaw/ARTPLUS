---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18004B1D0
nome: Create
funcao: Create
confianca: alta
xrefs: []
strings: []
---

# Create @ 0x18004B1D0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18004B1D0`
- nome Ghidra: `Create`
- assinatura: `unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> Create(void)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 92 bytes
- thunk: false

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

- `1800be834` `FUN_1800be834`
- `18004a940` `VariableDataModule`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* public: static class std::unique_ptr<class ArtDoc::Module,struct std::default_delete<class
   ArtDoc::Module> > __cdecl DocumentVariableData::VariableDataModule::Create(void) */

void __cdecl DocumentVariableData::VariableDataModule::Create(void)

{
  VariableDataModule *this;
  longlong *plVar1;
  longlong *in_RCX;
  
                    /* 0x4b1d0  189
                       ?Create@VariableDataModule@DocumentVariableData@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
                        */
  this = (VariableDataModule *)FUN_1800be834(0x30);
  if (this == (VariableDataModule *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    plVar1 = (longlong *)VariableDataModule(this);
  }
  if (plVar1 == (longlong *)0x0) {
    *in_RCX = 0;
    return;
  }
  *in_RCX = (longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1;
  return;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.

## Justificativa de confianca

export nomeado (VariableDataModule::Create), 92 B, aloca 0x30 e constroi o modulo: e a fabrica do modulo.
