#include "LayoutEngine.h"

// F-017 — scaffolding do subsistema de layout (v1 NÃO IMPLEMENTADA).
//
// BLO-012 (aceito em 2026-12-01): o backend de layout/grid depende da semântica
// de grade e da licença ArtPro+ Advanced/Layout, não adquirida; CAP-20261129-01
// é negativo (nenhuma UI de layout na v24.03.10017). Nada aqui foi medido o
// suficiente para virar comportamento.
//
// Contrato: nenhum método produz efeito. Os `bool` retornam `false` (não
// implementado / falha explícita) em vez de `true` sem trabalho — `return true`
// era "sucesso falso" (AGENTS.md §6.6) e contrariava §6.1. `LoadLayoutMarks()`
// não marca `s_marks` válido: inventar estado válido é o mesmo defeito.
// Destino da implementação: docs/features/F-017.md + ADR-017-layoutengine.md.

namespace ArtPlus {

bool LayoutEnginePlugin::s_initialized = false;
LayoutMarks LayoutEnginePlugin::s_marks;

LayoutEnginePlugin::LayoutEnginePlugin() {
    // Bootstrap idempotente (semântica preservada): só registra que o construtor
    // já rodou. Não inicializa motor algum — não existe motor para inicializar
    // enquanto BLO-012 estiver aberto.
    if (!s_initialized) {
        s_initialized = true;
    }
}

void LayoutEnginePlugin::ExportLayout() {
    // TODO(F-017): exportar dados de layout para o documento. Bloqueado por
    // BLO-012: sem contrato de destino e sem Document&/Page& na assinatura.
}

bool LayoutEnginePlugin::ParseLayoutMarks() {
    // TODO(F-017): analisar marcas de layout. Bloqueado por BLO-012 (semântica
    // de marcas/grade não medida na v24.03.10017).
    return false;
}

bool LayoutEnginePlugin::ApplyLayoutMarks() {
    // TODO(F-017): aplicar marcas ao documento. Bloqueado por BLO-012 — o método
    // não recebe documento, logo nunca poderá ter efeito.
    return false;
}

bool LayoutEnginePlugin::GenerateLayoutGraph() {
    // TODO(F-017): gerar grafo/contorno de layout. Bloqueado por BLO-012 (sem
    // tipo de grafo nem parâmetros de grade medidos).
    return false;
}

void LayoutEnginePlugin::RenderLayout() {
    // TODO(F-017): renderizar layout. Bloqueado por BLO-012 — sem superfície de
    // render declarada no contrato atual.
}

bool LayoutEnginePlugin::SaveLayoutMarks() {
    // TODO(F-017): gravar marcas em arquivo. Bloqueado por BLO-012 — não há
    // formato de arquivo medido, e o método fingia sucesso via s_marks.isValid().
    return false;
}

bool LayoutEnginePlugin::LoadLayoutMarks() {
    // TODO(F-017): ler marcas de arquivo. Bloqueado por BLO-012 — não há leitor
    // nem formato medido; não marca estado válido (nada foi carregado).
    return false;
}

} // namespace ArtPlus
