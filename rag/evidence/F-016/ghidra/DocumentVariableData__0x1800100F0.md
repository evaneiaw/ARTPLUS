---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800100F0
nome: SetColor
funcao: SetColor
confianca: alta
xrefs: [18005fba0, 180017260]
strings: []
---

# SetColor @ 0x1800100F0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800100F0`
- nome Ghidra: `SetColor`
- assinatura: `void SetColor(AreaText * this, variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> * param_1, PaintAttribute param_2)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 641 bytes
- thunk: false

## Xrefs de entrada

- `18005fba0` `FUN_18005fba0`
- `180017260` `FUN_180017260`


## Xrefs de saida (chamadas)

- `18000bad0` `FUN_18000bad0`
- `180017970` `FUN_180017970`
- `18000d190` `FUN_18000d190`
- `180011520` `FUN_180011520`
- `18000bbc0` `FUN_18000bbc0`
- `18000da40` `FUN_18000da40`
- `1800be870` `free`
- `EXTERNAL:0000033a` `_invalid_parameter_noinfo_noreturn`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* public: void __cdecl DocumentVariableData::AreaText::SetColor(class std::variant<struct
   std::monostate,struct DocumentVariableData::VariableSeparationName,class
   ArtColor::ColorList<struct DocumentVariableData::VariableColorPolicy> > const & __ptr64,enum
   DocumentVariableData::PaintAttribute) __ptr64 */

void __thiscall
DocumentVariableData::AreaText::SetColor
          (AreaText *this,
          variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
          *param_1,PaintAttribute param_2)

{
  void *pvVar1;
  void *pvVar2;
  variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
  *pvVar3;
  undefined1 local_138;
  undefined7 uStack_137;
  ulonglong local_120;
  undefined4 local_118;
  char local_110;
  undefined1 local_108;
  undefined7 uStack_107;
  ulonglong local_f0;
  undefined4 local_e8;
  char local_e0;
  undefined1 local_d8 [8];
  longlong local_d0 [3];
  undefined1 local_b8 [160];
  char local_18;
  
                    /* 0x100f0  310
                       ?SetColor@AreaText@DocumentVariableData@@QEAAXAEBV?$variant@Umonostate@std@@UVariableSeparationName@DocumentVariableData@@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@W4PaintAttribute@2@@Z
                        */
  if ((param_1 ==
       (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
        *)0x0) ||
     (pvVar3 = param_1,
     param_1[0xc0] !=
     (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
      )0x2)) {
    pvVar3 = (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
              *)0x0;
  }
  if (pvVar3 == (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
                 *)0x0) {
    local_18 = '\0';
    FUN_180017970((Object *)this,(longlong)local_d8,param_2);
  }
  else {
    FUN_18000bad0((longlong)local_d8,(longlong)pvVar3);
    local_18 = '\x01';
    FUN_180017970((Object *)this,(longlong)local_d8,param_2);
  }
  if (local_18 != '\0') {
    FUN_18000d190((longlong)local_b8);
    FUN_180011520(local_d0);
  }
  if ((param_1 ==
       (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
        *)0x0) ||
     (param_1[0xc0] !=
      (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
       )0x1)) {
    param_1 = (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
               *)0x0;
  }
  if (param_2 == 0) {
    if (param_1 ==
        (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
         *)0x0) {
      local_110 = '\0';
      FUN_18000da40((longlong *)(this + 0x7d8),(longlong *)&local_138);
      if ((local_110 != '\0') && (0xf < local_120)) {
        pvVar1 = (void *)CONCAT71(uStack_137,local_138);
        pvVar2 = pvVar1;
        if ((0xfff < local_120 + 1) &&
           (pvVar2 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180010349;
        free(pvVar2);
      }
    }
    else {
      FUN_18000bbc0((undefined8 *)&local_108,(undefined8 *)param_1);
      local_e8 = *(undefined4 *)(param_1 + 0x20);
      local_e0 = '\x01';
      FUN_18000da40((longlong *)(this + 0x7d8),(longlong *)&local_108);
      if ((local_e0 != '\0') && (0xf < local_f0)) {
        pvVar1 = (void *)CONCAT71(uStack_107,local_108);
        pvVar2 = pvVar1;
        if ((0xfff < local_f0 + 1) &&
           (pvVar2 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_180010349:
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar2);
      }
    }
  }
  else if (param_2 == 1) {
    if (param_1 ==
        (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
         *)0x0) {
      local_e0 = '\0';
      FUN_18000da40((longlong *)(this + 0x808),(longlong *)&local_108);
      if ((local_e0 != '\0') && (0xf < local_f0)) {
        pvVar1 = (void *)CONCAT71(uStack_107,local_108);
        pvVar2 = pvVar1;
        if ((0xfff < local_f0 + 1) &&
           (pvVar2 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180010265;
        free(pvVar2);
      }
    }
    else {
      FUN_18000bbc0((undefined8 *)&local_138,(undefined8 *)param_1);
      local_118 = *(undefined4 *)(param_1 + 0x20);
      local_110 = (char)param_2;
      FUN_18000da40((longlong *)(this + 0x808),(longlong *)&local_138);
      if ((local_110 != '\0') && (0xf < local_120)) {
        pvVar1 = (void *)CONCAT71(uStack_137,local_138);
        pvVar2 = pvVar1;
        if ((0xfff < local_120 + 1) &&
           (pvVar2 = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_180010265:
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar2);
      }
    }
  }
  return;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.

## Justificativa de confianca

export AreaText::SetColor(PaintAttribute); contraparte de GetColor.
