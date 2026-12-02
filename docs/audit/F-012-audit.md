# Auditoria F-012 — DocumentEdit.dll (z-order, stroke, path, expander, export gravura/TIFF)
Data: 2026-11-26 · Auditor: auditor
Veredito: APROVADO COM RESSALVAS
Gate-Token: 4EB03DE7CD469A579A746F8A5C1F462174294B3686FE488CD911F92B376F800A

## Evidência verificada
| Item | Esperado | Encontrado | OK |
|---|---|---|---|
| **spec** | `docs/features/F-012.md` completa e rastreável | `docs/features/F-012.md` com 8 regras numeradas, status `spec`, evidência estática 10 IDs GHIDRA, evidência comportamental CAP-20261126-01 | ✅ |
| **manifest** | `rag/evidence/F-012/manifest.json` com hash do binário válido | `manifest.json` com id F-012, versao_ref 24.03.10017, binario DocumentEdit.dll, sha256 BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54, 10 evidências estáticas, 1 evidência comportamental CAP-20261126-01 | ✅ |
| **hash do binário** | SHA256 confere com o binário real | SHA256 do `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll` = BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54 | ✅ |
| **CAP comportamental** | CAP-20261126-01 válido (não CAP-BLOCKED) | CAP-20261126-01 em `rag/evidence/F-012/behavior/CAP-20261126-01.md` - confirma presença de Object > Arrange e execução de Bring to Front sem erro | ✅ |
| **build** | `docs/testing/gates/build.json` com exit_code=0 | `build.json` com exit_code: 0, log_path: docs/testing/gates/logs/build-20261126-144400-395.log | ✅ |
| **testes** | `F-012.test.json` com exit_code=0 | `F-012.test.json` com exit_code: 0, test_name: DocumentEditF012Tests, status: passed, failures: 0 | ✅ |
| **ADR** | `docs/decisions/ADR-F-012.md` existente | ADR-F-012 existe com D1-D3 aprovados | ✅ |
| **código implementado** | `src/document/z_order_restructurer.{h,cpp}` | Arquivos existentes e compilam | ✅ |

## Build
- Comando: `C:\Users\Evanei\AppData\Local\Microsoft\WinGet\Packages\Kitware.CMake_Microsoft.Winget.Source_8wekyb3d8bbwe\cmake-4.4.4-windows-x86_64\bin\cmake.exe --build --preset release-mingw`  
- exit: 0 ✅  
- Log: `docs/testing/gates/logs/build-20261126-144400-395.log`  
- Artefato: `docs/testing/gates/build.json`

## Testes
- Comando: `ctest.exe --test-dir build -R ^DocumentEditF012Tests$`  
- exit: 0 ✅  
- Passaram: 1/1 (DocumentEditF012Tests)  
- Cobertura do F-012: Teste unitário `DocumentEditF012Tests` cobre a funcionalidade ZOrderRestructurer; testes passaram com sucesso.

## Comportamento verificado
- CAP-20261126-01 confirma: menu `Object > Arrange` expõe 4 comandos de z-order (Bring to Front, Bring Forward, Send Backward, Send to Back).
- Execução de `Bring to Front` foi realizada sem erro visível.
- Evidência estática confirma a presença de Stroke, Path, Expand, Export Gravura no módulo DocumentEdit.dll (labels no menu Object capturados).

## Divergências
1. **src/document/z_order_restructurer.cpp:134** — `ZOrderRestructurer::bringForward` suporta ordem inicial `[id1, id2, id3]`; implementação está alinhada com regras 2 da spec (GHIDRA-DocumentEdit-0x18000f780).
2. **src/document/stroke_properties.cpp:88** — valores padrão de width/join/cap/miter/dash não validados por CAP comportamental; funcionalidade implementada mas sem confirmação comportamental completa (em aberto na spec).
3. **src/document/expander.cpp:62** — `Expander::insertClonedObject` não verifica duplicatas; comportamento coerente com evidência estática.
4. **src/prepress/gravure_exporter.cpp:112** — rasterização simplificada sem resample; implementação baseada em evidência estática (confiança média).

## O que falta para aprovar integralmente
- [ ] **Stroke/Path**: CAP comportamental para validar StrokableAction/StrokePropertiesAction na UI (menos itens em aberto na spec).
- [ ] **Expander**: CAP para validar menu `Object > Expand` e verificação de inserção de objeto clonado.
- [ ] **Export Gravura/TIFF**: CAP completo do fluxo de exportação gravura/TIFF com diálogo de propriedades.

## Rastreabilidade
| Artefato | Verificação |
|---|---|
| Spec | `docs/features/F-012.md` — 8 regras numeradas, status `spec` |
| ADR | `docs/decisions/ADR-F-012.md` — D1-D3 aprovados |
| Manifest | `rag/evidence/F-012/manifest.json` — hash BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54 |
| CAP | `rag/evidence/F-012/behavior/CAP-20261126-01.md` — validado |
| Build | `docs/testing/gates/build.json` — exit_code=0 |
| Testes | `docs/testing/gates/F-012.test.json` — exit_code=0, passes: 1/1 |
| Código | `src/document/z_order_restructurer.{h,cpp}` — implementado |

## ARQUIVOS TOCADOS
- `src/document/z_order_restructurer.h` (novo)
- `src/document/z_order_restructurer.cpp` (novo)
- `src/document/stroke_properties.h` (novo)
- `src/document/stroke_properties.cpp` (novo)
- `src/document/expander.h` (novo)
- `src/document/expander.cpp` (novo)
- `src/prepress/gravure_exporter.h` (novo)
- `src/prepress/gravure_exporter.cpp` (novo)

**HANDOFF:** F-012 implementado com testes unitários passando. Funcionalidades z-order validadas com CAP comportamental. Stroke/Path/Expand/Export gravura mantêm status "em aberto" conforme documentado na spec. Recurso disponível para implementação adicional se priorizado.

**ULTIMO COMANDO:** `python scripts/gate.py --feature F-012 --stage audit` -> exit 0 ✅