---
id: ADR-021
feature: F-021
status: aprovado
data: 2026-12-04
versao_ref: 24.03.10017
---

# ADR-021 ? Warp (DocumentWarp.dll)

Estado: aprovado

## Contexto

A especifica??o `docs/features/F-021.md` (`status: spec`, `confianca: media`,
`versao_ref: 24.03.10017`) descreve o Warp do ArtPro+ v24.03.10017: deforma??o de
objetos vetoriais por uma grade origem?destino, com cria??o/coloca??o de grade,
aplica??o, `Unwarp`, undo ?nico, camada de warp e serializa??o `Esko_WarpGrid`/
`Esko_WarpedArt`.

A evid?ncia dispon?vel ?:

- 20 IDs `GHIDRA-DocumentWarp-*` em `rag/evidence/F-021/ghidra/`;
- `CAP-20261201-09` (22 capturas) em `rag/evidence/F-021/behavior/`;
- `rag/evidence/F-021/manifest.json` (SHA-256 `8E52E6C0?72E657C5C3`, 950.192 B).

O que est? **medido**: estrutura de `Grid`/`GridNode`, par `WarpGrid`
(source/destination + sleeve), defaults e chaves de `WarpOptions`, assinaturas e
papeis das opera??es `WarpObjects`, `ReleaseWarpedArt`, `CreateGridObjectFromWarpGrid`,
`PlaceGrid`, `CreateGridFromFile`, `SetWarpGrid`, `RegenerateGridObject`,
`GetOrCreateWarpLayer`/`IsWarpLayer`, writers `Esko_WarpGrid`/`Esko_WarpedArt`,
`GridInfoResources` e o efeito observ?vel da UI (grade, camada `Warp Grid`, tinta
`Bleed #5`, undo `Undo Warp Objects`).

O que **n?o est? medido** (spec ?Em aberto): a matem?tica da deforma??o e toler?ncias,
o mapeamento Collada de `Place...`, os tr?s presets/modos `Angle`/`Outer Arc Length`,
o significado de `ExecuteInMultipleThreads`/inteiro `2`, a edi??o interativa do grid,
faixas de valida??o, o conte?do exato do PDF+ salvo e o m?dulo que hospeda a UI.
`DocumentWarp.dll` n?o importa Qt nem `DocumentUI*`; a UI n?o foi localizada.

## Decis?o

### 1. Fronteira do m?dulo

O backend do Warp ser? implementado como m?dulo de pr?-impress?o em
`src/prepress/warp.h` / `src/prepress/warp.cpp`, sem depend?ncia de Qt ou de UI,
seguindo a evid?ncia de que `DocumentWarp.dll` n?o importa Qt/`DocumentUI*`.
A fachada p?blica ser? `WarpEngine` (opera??es de documento) e os tipos de dados
`WarpGrid`, `Grid`, `GridNode`, `WarpOptions`, `WarpActionResult`.

A UI n?o ser? criada nem alterada nesta feature. Se os controles medidos
(`Prepress > Warp`, toolbar `Warp`, di?logos `Create Warp Grid`/`Warp`) existirem no
`src/ui/`, somente poder?o ser conectados ao backend em etapa posterior, com
adaptadores m?nimos e sem mudan?a visual. Se n?o existirem, o bloqueio ser?
reportado ? n?o se cria controle novo.

### 2. Modelo de dados (medido)

- `Grid`: stride de linha (n? de colunas), vetor de n?s, flags e contornos
  origem/destino (`Grid::GetBoundaryCompound`). Layout medido em
  `GHIDRA-DocumentWarp-0x180038C50`.
- `GridNode`: 0xC0 bytes ? 1 ponto obrigat?rio `PointBase<Milli>` e 4 pontos
  opcionais (com flags), conforme `GHIDRA-DocumentWarp-0x18000B1E0`.
- `WarpGrid`: par `source`/`destination` (`shared_ptr<Grid const>`) + modo sleeve
  (`IsSleeveMode`), com bleed de sleeve como rotina separada.
- `WarpOptions`: campos medidos `WarpObjects`, `WarpEpsilonDistance` (default
  `1e-3`), `WarpSampleDistance` (sem default expl?cito/Unidade n?o medida),
  `MinimumImageResolution` (default `300.0` dpi), `CreateCompoundFromWarpGrid`
  (bool), `ExecuteInMultipleThreads` (bool), al?m dos campos de di?logo
  `Add Gradient Noise`/`Warp Outside Grid for` cuja chave exata
  (`NoiseForShadings`/`ClipOnBoundary`) ? hip?tese, n?o fato.

Nenhum campo n?o medido ser? preenchido por suposi??o; os defaults e unidades
ser?o os medidos ou explicitamente `TODO(F-021)`.

### 3. Opera??es e responsabilidades

1. **Cria??o de grade por par?metros** ? `createWarpGridFromParameters(
   ConicalLabelParameters const&) -> variant<WarpGrid, CreateGridError>`.
   A interface segue as tr?s fun??es medidas (`0x180029A40`, `0x180029A20`,
   `0x1800219A0`: amostragem, fit e compostos). A matem?tica/valores de amostragem
   e a f?rmula do arco permanecem n?o medidos: a implementa??o inicial s? poder?
   cobrir o que for provado por comportamento; o restante falhar? explicitamente,
   sem resultado inventado.
2. **Grade ? objeto de documento** ? `createGridObjectFromWarpGrid(Content&,
   WarpGrid const&, nome, transforma??o opcional)`: cria `GridObject` tipo 3,
   contorno, transforma??o e separa??o, conforme
   `GHIDRA-DocumentWarp-0x180029B70`.
3. **Coloca??o de grade** ? `placeGrid(Content&, path, ...)`: l? o formato medido
   `Artpro Warp File V1.0`, aplica `Smooth`, destino, URI, separa??o e transforma??o
   (`GHIDRA-DocumentWarp-0x18005EAD0`/`-0x180028960`). Importa??o Collada
   (`.dae`/`.zae`) fica fora desta decis?o at? haver medi??o; n?o ser? inferida.
4. **Warp** ? `warpObjects(Content&, sele??o, GridObject const&, WarpOptions const&)
   -> WarpActionResult`: sele??o por `DocumentEdit::LayerVisitor`, leitura de
   op??es, coleta de objetos, grade de destino/transforma??o, aplica??o por
   `CloneStrategy`, gera??o do `WarpGrid` resultante, aloca??o de `WarpedArt`
   (grupo interno `0x1FE`) e inser??o no topo (`GHIDRA-DocumentWarp-0x18006D960`,
   `-0x18006F1E0`). A opera??o ? uma ?nica a??o de documento/undo
   (`Undo Warp Objects`).
5. **Unwarp** ? `releaseWarpedArt(Content&, sele??o)`: extrai os objetos do
   `WarpedArt` via grupo tempor?rio `0x1FF`, reinsere no topo e apaga o container
   (`GHIDRA-DocumentWarp-0x18006C780`), mantendo undo ?nico.
6. **Troca/regenera??o de grade** ? `setWarpGrid`/`regenerateGridObject`: a??es de
   documento que atualizam contornos origem/destino, releem o perfil de importa??o,
   apagam/reinserem o conte?do derivado e reaplicam separa??o
   (`GHIDRA-DocumentWarp-0x18003A8F0`/`-0x1800657D0`).
7. **Camada de warp** ? `getOrCreateWarpLayer`/`isWarpLayer`: identifica a camada
   pela propriedade `DocumentWarp.WarpLayer` (e n?o por
   `LogicalLayerExpression`), criando uma camada por nome de warp
   (`GHIDRA-DocumentWarp-0x180054AA0`/`-0x180054DB0`).
8. **Serializa??o** ? writers `Esko_WarpGrid`/`Esko_WarpedArt` e propriedade de
   documento `GridInfoResources`, registrados pelo m?dulo Warp
   (`GHIDRA-DocumentWarp-0x18005F620`/`-0x180064A90`/`-0x180062450`/
   `-0x18007A3A0`). Somente as tags/conte?do medidos ser?o gravados; campos n?o
   medidos do dicion?rio PDF+ ser?o `TODO(F-021)`, nunca inventados.

### 4. Integra??o e depend?ncias

- Opera??es usam `Document`, `Content`, `DocumentEdit`, `ActionList` e
  `GridObject`/`LayerProperties` existentes, preservando o modelo de documento.
- O Warp n?o altera a UI, n?o cria controles e n?o depende de Qt.
- O m?dulo pode ser registrado no carregamento de documento como os demais m?dulos
  de pr?-impress?o; o ponto exato de registro segue o padr?o do projeto, n?o uma
  API inventada.
- Testes e implementa??o posteriores dever?o mapear cada regra medida R1-R8 da
  spec para uma opera??o e um teste; nenhuma regra n?o medida ser? ?aprovada? por
  stub silencioso.

### 5. Limita??es expl?citas

Esta ADR aprova a fronteira, o modelo de dados medido e as responsabilidades das
opera??es. Ela **n?o** autoriza inventar a matem?tica do warp, o parser Collada, os
presets/modos n?o medidos, as faixas de valida??o, o conte?do do PDF+ n?o
inspecionado ou a UI ausente. Esses pontos permanecem `Em aberto` na F-021 e
devem ser resolvidos com evid?ncia comportamental/est?tica adicional antes de
serem implementados. Onde a implementa??o n?o tiver evid?ncia, deve falhar de
forma expl?cita/`TODO(F-021)`, nunca simular sucesso.


## Decis?o de escopo (2026-12-05)

Esta ADR **n?o elimina nem reduz R1?R8** da F-021. A decis?o formal do propriet?rio
(`docs/decisions/DECISAO-ESCOPO-F-021-WARP.md`) mant?m os oito requisitos e exige
engenharia reversa/evid?ncia adicional antes de implementar qualquer parte n?o medida.

A implementa??o atual cobre apenas a superf?cie medida (R8, defaults de R3 e tags de
R6) e falha explicitamente (`WarpError::NotMeasured`) nas opera??es n?o medidas. Isso
**n?o** ? aprova??o da feature nem redu??o de escopo; ? um baseline parcial.

Qualquer redu??o de escopo exigir? decis?o formal posterior, registrada e justificada
por evid?ncia ? nunca por conveni?ncia de aprova??o. At? l?, R1?R8 continuam exigidos e
o laudo REPROVADO da F-021 permanece v?lido.

Em 2026-12-05, a fronteira de implementação do **caminho cônico simples de R1** foi
formalizada em `docs/decisions/DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md`. Essa decisão
autoriza apenas as partes comprovadas (três modos, raios/baseline, linhas/colunas,
grades, Bézier, flag up/down e `GridObject` tipo 3) e mantém fora a variante complexa,
persistência, `Calculate from Selection` e a associação exata aba↔flag. Ela **não reduz
R1–R8**, **não declara R1 completo** e **não altera** o bloqueio operacional.

## Consequ?ncias

- A implementa??o pode come?ar pelo que est? medido: modelo `Grid`/`GridNode`/
  `WarpGrid`, op??es com defaults medidos, cria??o de `GridObject`, camada de warp,
  undo ?nico, `Unwarp`, writers e integra??o de documento.
- A matem?tica da variante complexa, Collada e a UI permanecem bloqueadas por evid?ncia;
  o caminho c?nico simples foi medido (ver `DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md`).
  A feature pode avan?ar em partes, com testes que provem apenas o que existe.
- O gate de c?digo/testes/auditoria continua sendo a autoridade: esta ADR n?o
  substitui build, teste ou auditoria.
- Nenhuma altera??o visual ? autorizada; controles existentes s? podem ser
  conectados com adaptadores m?nimos, se existirem.

## Alternativas consideradas

- **Implementar UI primeiro**: rejeitada ? o m?dulo de UI n?o foi identificado e a
  Lei M?xima da Interface pro?be criar/alterar controles.
- **Implementar a matem?tica por infer?ncia**: rejeitada ? a spec n?o mede a
  interpola??o/toler?ncia; seria comportamento inventado.
- **Adiar todo o Warp at? medir tudo**: poss?vel, mas desnecess?ria para as partes
  medidas (modelo, camada, undo, writers), que podem ser implementadas e testadas
  sem inventar o restante.

## Rastreabilidade

| Evid?ncia | Refer?ncia |
|---|---|
| `GHIDRA-DocumentWarp-0x18006D960` | `WarpObjects` (sele??o?op??es?grade?`WarpedArt`) |
| `GHIDRA-DocumentWarp-0x18006C780` | `ReleaseWarpedArt` (grupo 0x1FF) |
| `GHIDRA-DocumentWarp-0x18006F1E0` | `WarpedArt` (grupo 0x1FE) |
| `GHIDRA-DocumentWarp-0x1800657D0` | `RegenerateGridObject` |
| `GHIDRA-DocumentWarp-0x180029B70` | `CreateGridObjectFromWarpGrid` |
| `GHIDRA-DocumentWarp-0x18005EAD0` | `PlaceGrid` |
| `GHIDRA-DocumentWarp-0x180028960` | `CreateGridFromFile` |
| `GHIDRA-DocumentWarp-0x18003A8F0` | `SetWarpGrid` |
| `GHIDRA-DocumentWarp-0x1800219A0` / `-0x180029A20` / `-0x180029A40` | `GetWarpGridFromParameters` |
| `GHIDRA-DocumentWarp-0x18006B1F0` | leitura de `WarpOptions` |
| `GHIDRA-DocumentWarp-0x180038C50` / `-0x18000B1E0` | `Grid` / `GridNode` |
| `GHIDRA-DocumentWarp-0x180062450` | `GridInfoResources` |
| `GHIDRA-DocumentWarp-0x18005F620` / `-0x180064A90` | writers `Esko_WarpGrid`/`Esko_WarpedArt` |
| `GHIDRA-DocumentWarp-0x180054AA0` / `-0x180054DB0` | `GetOrCreateWarpLayer`/`IsWarpLayer` |
| `GHIDRA-DocumentWarp-0x18007A3A0` | `WarpModule` |
| `CAP-20261201-09` | UI, cria??o de grade, warp, undo, camada/tinta, `Unwarp` |
| `docs/features/F-021.md` | spec (status: spec; confian?a: media) |
| `rag/evidence/F-021/manifest.json` | SHA-256 `8E52E6C0?72E657C5C3`, v24.03.10017 |

## Em aberto (n?o autorizados por esta ADR)

1. Matem?tica da deforma??o, interpola??o, toler?ncia de encaixe e bleed.
2. `Place...`/Collada (`.dae`/`.zae`) e o di?logo/filtro de arquivo.
3. Presets/abas da variante complexa e associação exata aba↔flag (o caminho cônico
   simples e os três modos estão medidos — ver
   `DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md`).
4. `ExecuteInMultipleThreads` e o inteiro `2`.
5. `WarpSampleDistance`/`Warp Epsilon` (default/unidade).
6. Faixas de valida??o dos 7 campos num?ricos.
7. Edi??o interativa do grid e undo de n?s.
8. M?dulo que hospeda a UI e conte?do exato do PDF+ salvo.
9. `Calculate from Selection` e o estado que o habilita.
10. Destino f?sico do conte?do warpado e sem?ntica de `WarpedArt` 0x1FE.

Esses itens exigem evid?ncia adicional antes de implementa??o; n?o podem ser
fechados por suposi??o.
