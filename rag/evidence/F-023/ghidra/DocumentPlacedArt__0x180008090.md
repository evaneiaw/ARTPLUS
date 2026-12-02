---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x180008090
funcao: DocumentPlacedArt::PlacedArt::DumpInfo
nome_ghidra: DumpInfo
confianca: alta
tamanho_bytes: 0x67
id: GHIDRA-DocumentPlacedArt-0x180008090
xrefs_entrada: []
xrefs_saida: [0x180002210]
strings: ["PlacedArt", "embedded"]
---

# DocumentPlacedArt::PlacedArt::DumpInfo — `0x180008090`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Retorna par (tipo, estado) usado em relatorios/diagnostico.

## Observacoes

- Retorna pair("PlacedArt", "embedded\n") -- literal, sem ramo condicional.
- CONSEQUENCIA: na v24.03.10017 DumpInfo NAO distingue missing/link; ele sempre reporta "embedded".
- Outros consumidores (preflight/links) precisam de outra fonte para o estado de link.

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x180002210` FUN_180002210

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_> DumpInfo(PlacedArt * this)
 * SIZE 0x67
 * ============================================================ */

/* public: virtual struct std::pair<class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> >,class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > > __cdecl DocumentPlacedArt::PlacedArt::DumpInfo(void)const __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::DumpInfo(PlacedArt *this)

{
  undefined8 *in_RDX;
  
                    /* 0x8090  35
                       ?DumpInfo@PlacedArt@DocumentPlacedArt@@UEBA?AU?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  in_RDX[2] = 0;
  in_RDX[3] = 0;
  FUN_180002210(in_RDX,"PlacedArt",9);
  in_RDX[4] = 0;
  in_RDX[5] = 0;
  in_RDX[6] = 0;
  in_RDX[7] = 0;
  FUN_180002210(in_RDX + 4,"embedded\n",9);
  return;
}


/* ============================================================
```
