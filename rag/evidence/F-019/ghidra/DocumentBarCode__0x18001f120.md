---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18001f120
funcao: DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported
nome: Ghidra `BarCodeModule` (namespace demangled)
confianca: alta
xrefs: [0x180028b40, 0x1800337f0, 0x18004a030]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported

**Endereço:** `0x18001f120`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `bool __thiscall IsBarCodeTypeSupported(Type param_1)`  
**Confiança:** alta

## Interpretação

Consulta em std::set/map interno do módulo (árvore binária sobre +8, comparando o int em +0x1c) se o Type é suportado. Usada por ConvertToBarCode e pelos setters de parâmetros; é o gate que rejeita symbologies desconhecidas vindas de arquivo.

## Xrefs

- chamadores: `180028b40 ConvertToBarCode; 1800337f0 FUN_1800337f0; 18004a030 FUN_18004a030`
- chamados: ``

## Símbolo demangled (comentário do decompilador)

```
?IsBarCodeTypeSupported@BarCodeModule@DocumentBarCode@@QEBA_NW4Type@BarCodeWrapper@@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: bool __cdecl DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported(enum
   BarCodeWrapper::Type)const __ptr64 */

bool __thiscall
DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported(BarCodeModule *this,Type param_1)

{
  char cVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  
                    /* 0x1f120  192
                       ?IsBarCodeTypeSupported@BarCodeModule@DocumentBarCode@@QEBA_NW4Type@BarCodeWrapper@@@Z
                        */
  puVar2 = *(undefined8 **)(this + 8);
  cVar1 = *(char *)((longlong)puVar2[1] + 0x19);
  puVar5 = puVar2;
  puVar4 = (undefined8 *)puVar2[1];
  while (cVar1 == '\0') {
    if (*(int *)((longlong)puVar4 + 0x1c) < (int)param_1) {
      puVar3 = (undefined8 *)puVar4[2];
      puVar4 = puVar5;
    }
    else {
      puVar3 = (undefined8 *)*puVar4;
    }
    puVar5 = puVar4;
    puVar4 = puVar3;
    cVar1 = *(char *)((longlong)puVar3 + 0x19);
  }
  if ((*(char *)((longlong)puVar5 + 0x19) != '\0') ||
     ((int)param_1 < *(int *)((longlong)puVar5 + 0x1c))) {
    puVar5 = puVar2;
  }
  return puVar5 != puVar2;
}


```
