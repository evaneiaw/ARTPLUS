#pragma once

// F-017 — scaffolding do subsistema de layout no ArtPlus (backend declarado).
//
// ATENÇÃO: os 7 nomes abaixo são SCAFFOLDING DO CLONE. Eles NÃO são exports
// provados de LayoutEngine.dll nem um motor funcional: a triagem estática da
// v24.03.10017 localizou funções no binário (rag/evidence/F-017/, GHIDRA-*),
// mas a semântica não foi medida e a entrada de usuário correspondente exige
// licença ArtPro+ Advanced/Layout, não adquirida (BLO-012; CAP-20261129-01 é
// negativo — nenhuma UI de layout localizada no original).
//
// Estado: v1 NÃO IMPLEMENTADA (BLO-012 aceito em 2026-12-01). Todos os métodos
// `bool` retornam `false` e nenhum método tem efeito: devolver `true` ou marcar
// `s_marks` válido sem ler/gerar nada seria "sucesso falso" (AGENTS.md §6.6) e
// contradiria §6.1. Não promover nenhum destes nomes a "implementado".
//
// Contrato real e limites: docs/features/F-017.md e
// docs/decisions/ADR-017-layoutengine.md.
// Sem QWidget/QDialog/QMenu/QAction.

#include <QVariant>
#include <QString>

namespace ArtPlus {

// Forward declarations
class LayoutEngine;

// ---------------------------------------------------------------------------
// LayoutMarks — representação de marca de layout.
// Scaffolding: só a flag de validade. Sem geometria, sem unidade — insuficiente
// para implementar BLO-012 (não é contrato de motor, é marcador de estado).
// ---------------------------------------------------------------------------
struct LayoutMarks {
    bool isValid() const { return m_valid; }
    void setValid(bool v) { m_valid = v; }
private:
    bool m_valid = false;
};

// ---------------------------------------------------------------------------
// LayoutEnginePlugin — ponto de entrada do subsistema (scaffolding; nomes do
// mapeamento nominal da ADR-017, não exports provados do binário).
// ---------------------------------------------------------------------------
class LayoutEnginePlugin {
public:
    LayoutEnginePlugin();

    // Scaffolding v1 — NÃO IMPLEMENTADO (BLO-012). Os `bool` retornam false.
    // Os `void` não têm efeito. Assinaturas mantidas como declaração do contrato
    // futuro; nenhuma delas recebe documento/página, logo não pode ter efeito.
    static void ExportLayout();
    static bool ParseLayoutMarks();
    static bool ApplyLayoutMarks();
    static bool GenerateLayoutGraph();
    static void RenderLayout();
    static bool SaveLayoutMarks();
    static bool LoadLayoutMarks();

private:
    // Bookkeeping idempotente do construtor (semântica preservada de propósito).
    // NÃO significa motor inicializado: não há estado de motor a inicializar
    // enquanto BLO-012 estiver aberto; a flag registra apenas que o bootstrap
    // foi tocado, para o construtor continuar idempotente.
    static bool s_initialized;
    // Slot de estado reservado para a v1 futura. Hoje ninguém o marca válido
    // (LoadLayoutMarks não escreve nele) e ninguém o lê para reportar sucesso:
    // mantido porque LayoutMarks é parte declarada do scaffold, não observável.
    static LayoutMarks s_marks;
};

} // namespace ArtPlus
