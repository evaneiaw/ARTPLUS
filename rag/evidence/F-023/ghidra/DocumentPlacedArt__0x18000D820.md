---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x18000D820
funcao: DocumentPlacedArt::ReportPlacedArtActionError
nome_ghidra: ReportPlacedArtActionError
confianca: alta
tamanho_bytes: 0x9E
id: GHIDRA-DocumentPlacedArt-0x18000D820
xrefs_entrada: []
xrefs_saida: [0x18000D4D0]
strings: []
---

# DocumentPlacedArt::ReportPlacedArtActionError — `0x18000D820`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Publica um PlacedArtActionError como ContentAction no documento.

## Observacoes

- Aloca 0xa0 bytes, obtem ArtDoc::ContentObject::GetContent e constroi ContentAction(content, 0x10).
- Instala vftable de _anon_DFF7525A::PlacedArtActionErrorReporter e embute ArtSys::Core::Error.
- Copia o codigo de erro de param_2+0x38 e chama ArtDoc::AssociateObjectWithError.

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x18000D4D0` FUN_18000d4d0

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  void ReportPlacedArtActionError(ContentObject * param_1, PlacedArtActionError * param_2)
 * SIZE 0x9e
 * ============================================================ */

/* void __cdecl DocumentPlacedArt::ReportPlacedArtActionError(class ArtDoc::ContentObject const &
   __ptr64,class DocumentPlacedArt::PlacedArtActionError const & __ptr64) */

void __cdecl
DocumentPlacedArt::ReportPlacedArtActionError(ContentObject *param_1,PlacedArtActionError *param_2)

{
  Content *pCVar1;
  ContentAction *local_res18;
  ContentAction *local_res20;
  
                    /* 0xd820  46
                       ?ReportPlacedArtActionError@DocumentPlacedArt@@YAXAEBVContentObject@ArtDoc@@AEBVPlacedArtActionError@1@@Z
                        */
  local_res18 = (ContentAction *)FUN_1800148d8(0xa0);
  local_res20 = local_res18;
  if (local_res18 == (ContentAction *)0x0) {
    local_res18 = (ContentAction *)0x0;
  }
  else {
    pCVar1 = ArtDoc::ContentObject::GetContent(param_1);
    ArtDoc::ContentAction::ContentAction(local_res18,pCVar1,0x10);
    *(undefined ***)local_res18 = _anon_DFF7525A::PlacedArtActionErrorReporter::vftable;
    ArtSys::Core::Error::Error((Error *)(local_res18 + 0x60),(Error *)param_2);
    *(undefined ***)(local_res18 + 0x60) = PlacedArtActionError::_vftable_;
    *(undefined4 *)(local_res18 + 0x98) = *(undefined4 *)(param_2 + 0x38);
    ArtDoc::AssociateObjectWithError((Error *)(local_res18 + 0x60),param_1);
  }
  FUN_18000d4d0(&local_res18);
  return;
}


/* ============================================================
```
