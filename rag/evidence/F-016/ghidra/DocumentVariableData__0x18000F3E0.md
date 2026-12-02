---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000F3E0
nome: GetColor
funcao: GetColor
confianca: alta
xrefs: [180011e60, 180012510, 1800172d0, 180032830]
strings: []
---

# GetColor @ 0x18000F3E0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000F3E0`
- nome Ghidra: `GetColor`
- assinatura: `variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> GetColor(AreaText * this, PaintAttribute param_1)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 479 bytes
- thunk: false

## Xrefs de entrada

- `180011e60` `getFormulas`
- `180012510` `regenerateMarkImp`
- `1800172d0` `FUN_1800172d0`
- `180032830` `FUN_180032830`


## Xrefs de saida (chamadas)

- `1800175c0` `FUN_1800175c0`
- `18000a1e0` `FUN_18000a1e0`
- `18000b5f0` `FUN_18000b5f0`
- `18000bbc0` `FUN_18000bbc0`
- `EXTERNAL:0000033a` `_invalid_parameter_noinfo_noreturn`
- `1800be870` `free`
- `18000d190` `FUN_18000d190`
- `180011520` `FUN_180011520`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* WARNING: Removing unreachable block (ram,0x00018000f58b) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: class std::variant<struct std::monostate,struct
   DocumentVariableData::VariableSeparationName,class ArtColor::ColorList<struct
   DocumentVariableData::VariableColorPolicy> > const __cdecl
   DocumentVariableData::AreaText::GetColor(enum DocumentVariableData::PaintAttribute)const __ptr64
    */

undefined8 * __thiscall
DocumentVariableData::AreaText::GetColor(AreaText *this,PaintAttribute param_1)

{
  AreaText *pAVar1;
  void *pvVar2;
  longlong lVar3;
  void *_Memory;
  undefined4 in_register_00000014;
  undefined8 *puVar4;
  int in_R8D;
  undefined1 local_120;
  undefined7 uStack_11f;
  undefined8 local_110;
  ulonglong uStack_108;
  undefined4 local_100;
  char local_f8;
  undefined8 local_e8;
  longlong local_e0;
  longlong local_d8 [2];
  undefined1 local_c8 [144];
  char local_38;
  undefined1 local_30;
  undefined1 local_2f;
  char local_28;
  
                    /* 0xf3e0  219
                       ?GetColor@AreaText@DocumentVariableData@@QEBA?BV?$variant@Umonostate@std@@UVariableSeparationName@DocumentVariableData@@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@W4PaintAttribute@2@@Z
                        */
  puVar4 = (undefined8 *)CONCAT44(in_register_00000014,param_1);
  FUN_1800175c0(&local_e8,(Object *)this,in_R8D);
  if (local_28 == '\0') {
    if ((in_R8D == 0) || (lVar3 = 0x808, in_R8D != 1)) {
      lVar3 = 0x7d8;
    }
    pAVar1 = this + lVar3;
    local_f8 = 0;
    if (pAVar1[0x28] == (AreaText)0x0) {
      *(undefined1 *)(puVar4 + 0x18) = 0;
      return puVar4;
    }
    FUN_18000bbc0((undefined8 *)&local_120,(undefined8 *)pAVar1);
    local_100 = *(undefined4 *)(pAVar1 + 0x20);
    local_f8 = '\x01';
    FUN_18000bbc0(puVar4,(undefined8 *)&local_120);
    *(undefined4 *)(puVar4 + 4) = local_100;
    *(undefined1 *)(puVar4 + 0x18) = 1;
    if (local_f8 != '\0') {
      if (0xf < uStack_108) {
        pvVar2 = (void *)CONCAT71(uStack_11f,local_120);
        _Memory = pvVar2;
        if ((0xfff < uStack_108 + 1) &&
           (_Memory = *(void **)((longlong)pvVar2 + -8),
           0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(_Memory);
      }
      local_110 = _DAT_1800d1420;
      uStack_108 = _UNK_1800d1428;
      local_120 = 0;
    }
  }
  else {
    puVar4[1] = 0;
    puVar4[2] = 0;
    puVar4[3] = 0;
    FUN_18000a1e0(puVar4 + 1,(local_d8[0] - local_e0) / 0x50,&local_e0,local_d8);
    *(undefined1 *)(puVar4 + 0x16) = 0xff;
    FUN_18000b5f0((longlong)local_38 + 1);
    *(undefined1 *)(puVar4 + 0x17) = local_30;
    *(undefined1 *)((longlong)puVar4 + 0xb9) = local_2f;
    *(undefined1 *)(puVar4 + 0x18) = 2;
  }
  if (local_28 != '\0') {
    FUN_18000d190((longlong)local_c8);
    FUN_180011520(&local_e0);
  }
  return puVar4;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.

## Justificativa de confianca

export AreaText::GetColor(PaintAttribute); variante de cor da variavel por atributo de pintura.
