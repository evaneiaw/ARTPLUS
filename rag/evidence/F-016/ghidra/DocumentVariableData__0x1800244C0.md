---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800244C0
nome: ChangeTracker
funcao: ChangeTracker
confianca: media
xrefs: [180029730]
strings: []
---

# ChangeTracker @ 0x1800244C0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800244C0`
- nome Ghidra: `ChangeTracker`
- assinatura: `undefined ChangeTracker(ChangeTracker * this)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 209 bytes
- thunk: false

## Xrefs de entrada

- `180029730` `GetChangeTracker`


## Xrefs de saida (chamadas)

- `1800be834` `FUN_1800be834`
- `180023f10` `FUN_180023f10`
- `180022750` `FUN_180022750`
- `180028bf0` `FUN_180028bf0`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* public: __cdecl DocumentVariableData::ChangeTracker::ChangeTracker(void) __ptr64 */

ChangeTracker * __thiscall DocumentVariableData::ChangeTracker::ChangeTracker(ChangeTracker *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  longlong lVar5;
  longlong *plVar6;
  undefined8 *puVar7;
  undefined8 in_R9;
  ChangeTracker *local_res8;
  longlong *local_res10;
  ChangeTracker *local_res18;
  ChangeTracker *local_res20;
  
                    /* 0x244c0  26  ??0ChangeTracker@DocumentVariableData@@QEAA@XZ */
  *(undefined ***)this =
       boost::signals2::
       signal<void___cdecl(void),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(void)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64)>,boost::signals2::dummy_mutex>
       ::vftable;
  local_res8 = this;
  local_res18 = this;
  local_res20 = this + 0x10;
  local_res10 = (longlong *)FUN_1800be834(0x28);
  if (local_res10 == (longlong *)0x0) {
    puVar7 = (undefined8 *)0x0;
  }
  else {
    puVar7 = FUN_180023f10(local_res10,(longlong *)&local_res8,&local_res8,in_R9);
  }
  *(undefined8 **)(this + 0x10) = puVar7;
  *(undefined8 *)(this + 0x18) = 0;
  puVar7 = FUN_180022750(&local_res10,puVar7);
  plVar6 = local_res10;
  uVar4 = *(undefined8 *)(this + 0x18);
  *(undefined8 *)(this + 0x18) = *puVar7;
  *puVar7 = uVar4;
  if (local_res10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_res10 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)(*local_res10 + 8))(local_res10);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 0x10))(plVar6);
      }
    }
  }
  FUN_180028bf0();
  return this;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.
