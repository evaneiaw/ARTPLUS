// F-017 — LayoutEngine (backend) — contrato HONESTO dos stubs.
//
// Escopo: src/prepress/LayoutEngine.h + src/prepress/LayoutEngine.cpp
// Evidência: rag/evidence/F-017/ (7 GHIDRA-* + CAP-20261129-01).
// Bloqueio: BLO-012 (aceito) — não há implementação de layout na v24.03.10017
// que possa ser reproduzida. Nenhum método pode fingir sucesso: os `bool`
// devem retornar `false` e `LoadLayoutMarks()` NÃO deve marcar estado válido.
//
// Estes testes fixam o contrato do stub honesto. Enquanto o .cpp ainda
// devolver `true` em ParseLayoutMarks()/GenerateLayoutGraph() e/ou marcar
// `s_marks` válido em LoadLayoutMarks(), os casos abaixo reprovam — isso é
// intencional: o teste descreve o contrato, não o defeito.
//
// LACUNA DECLARADA (não inventar API): `LayoutEnginePlugin::s_marks` é
// `private static`, não existe getter. O estado interno NÃO é observável
// diretamente; é provado apenas por efeito nos métodos que dependem dele
// (`ApplyLayoutMarks()` e `SaveLayoutMarks()` retornam `s_marks.isValid()`).
//
// Ordem dos slots importa: LayoutMarks/s_marks são estado estático do
// processo. Os casos que dependem do estado default rodam antes dos que
// exercitam `LoadLayoutMarks()`; os últimos reafirmam `false` para provar
// que nada ficou "válido" no caminho.

#include <QtTest/QtTest>

#include "../../src/prepress/LayoutEngine.h"

using namespace ArtPlus;

class TestLayoutEngineF017 : public QObject {
    Q_OBJECT

private slots:
    // 1. LayoutMarks default é inválido e setValid reflete em isValid().
    void layoutMarksDefaultAndSetValid_F017()
    {
        LayoutMarks marks;
        QCOMPARE(marks.isValid(), false);

        marks.setValid(true);
        QCOMPARE(marks.isValid(), true);

        marks.setValid(false);
        QCOMPARE(marks.isValid(), false);

        // setValid é idempotente nos dois sentidos.
        marks.setValid(false);
        QCOMPARE(marks.isValid(), false);
        marks.setValid(true);
        QCOMPARE(marks.isValid(), true);
        marks.setValid(false);
        QCOMPARE(marks.isValid(), false);
    }

    // 2. Estado default: nenhum stub de layout reporta sucesso.
    void stubsReturnFalseInDefaultState_F017()
    {
        QCOMPARE(LayoutEnginePlugin::ParseLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::GenerateLayoutGraph(), false);
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);
    }

    // 3. LoadLayoutMarks() falha e não deixa estado válido para trás.
    //    Sem getter de s_marks, a prova é a ausência de efeito observável:
    //    Apply/Save continuam false depois do Load.
    void loadLayoutMarksDoesNotValidate_F017()
    {
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);

        QCOMPARE(LayoutEnginePlugin::LoadLayoutMarks(), false);

        // Nenhum estado válido foi marcado — os dependentes seguem false.
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);

        // Um LayoutMarks novo continua inválido (o stub não vaza estado).
        LayoutMarks fresh;
        QCOMPARE(fresh.isValid(), false);
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
    }

    // 4. Construtor idempotente + chamadas repetidas continuam false.
    void constructorIdempotentAndRepeatedCallsStayFalse_F017()
    {
        LayoutEnginePlugin first;
        LayoutEnginePlugin second;

        QCOMPARE(LayoutEnginePlugin::ParseLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::ParseLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::GenerateLayoutGraph(), false);
        QCOMPARE(LayoutEnginePlugin::GenerateLayoutGraph(), false);
        QCOMPARE(LayoutEnginePlugin::LoadLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::LoadLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);

        // Instâncias subsequentes não alteram o contrato.
        LayoutEnginePlugin third;
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);

        Q_UNUSED(first);
        Q_UNUSED(second);
        Q_UNUSED(third);
    }

    // 5. ExportLayout()/RenderLayout() são void: não lançam e não alteram
    //    o estado observável dos métodos que dependem de s_marks.
    void voidMethodsHaveNoObservableStateChange_F017()
    {
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::ParseLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::GenerateLayoutGraph(), false);

        LayoutEnginePlugin::ExportLayout();
        LayoutEnginePlugin::RenderLayout();

        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::ParseLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::GenerateLayoutGraph(), false);

        // Repetição não muda nada (sem acumulação de efeito).
        LayoutEnginePlugin::ExportLayout();
        LayoutEnginePlugin::ExportLayout();
        LayoutEnginePlugin::RenderLayout();
        LayoutEnginePlugin::RenderLayout();

        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::LoadLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::ApplyLayoutMarks(), false);
        QCOMPARE(LayoutEnginePlugin::SaveLayoutMarks(), false);
    }
};

QTEST_APPLESS_MAIN(TestLayoutEngineF017)
#include "test_layoutengine_f017.moc"
