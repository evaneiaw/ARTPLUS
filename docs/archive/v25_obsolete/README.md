# Arquivo histórico — evidências da v25.03.116

Arquivos obsoletos e referências à versão **v25.03.116** foram movidos para este diretório em 2026-12-02, para rastreabilidade histórica. **Nada aqui é evidência válida da versão de referência v24.03.10017.**

## Conteúdo

| Origem | Destino | Situação |
|---|---|---|
| `dossiers/ARDLib/evidence/F-001/` | `F-001/` | versionado |
| `dossiers/Document/evidence/` | `Document_evidence/` | versionado (exceto itens locais abaixo) |
| `.scratchpad/` | `.scratchpad/` | somente local |
| Scripts ad-hoc com caminhos da v25 | raiz deste diretório | versionado |

Total em disco: **532 arquivos**. Deste total:

- **494 arquivos versionados** (texto, JSON, Markdown e imagens pequenas);
- **38 arquivos somente locais**, ignorados pelo Git por peso ou tipo:
  - 25 em `.scratchpad/` (inclui `peinfo_v250.txt`, ~2 MB);
  - 7 binários em `Document_evidence/ghidra_exports/` (`*.dll`);
  - 6 logs `*.log`/`*.err` de importação/probe.

O diretório `.scratchpad/` mantém o nome original e por isso continua ignorado pela regra `.scratchpad/` do `.gitignore`; os binários e logs são ignorados por `*.dll`, `*.log` e `*.err`. Um `git clean -fdx` remove esses 38 arquivos — eles não são necessários para build, testes ou gates.

## Regra de uso

1. Não citar este diretório como prova de comportamento da v24.
2. Não usar IDs, endereços ou manifests daqui em specs ou laudos ativos.
3. Se um artefato daqui for necessário, revalidá-lo contra o binário v24.03.10017 em `C:\Esko\bg_prog_artpro+_v240` antes de promover.
