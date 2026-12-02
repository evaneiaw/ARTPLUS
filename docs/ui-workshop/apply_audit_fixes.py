from pathlib import Path
import sys

def apply_fixes():
    # === CORREÇÃO 1: ToolbarButton.cpp ===
    p1 = Path('src/ui/components/ToolbarButton.cpp')
    if not p1.exists():
        p1 = Path('H:/Desktop/ArtPlus-UI/src/ui/components/ToolbarButton.cpp')
    
    s = p1.read_text(encoding='utf-8')
    old1 = """void ToolbarButton::applyDesignSystem() {
    // Base stylesheet - colors taken from DESIGN_SYSTEM.md
    setStyleSheet(R"(
        QPushButton {
            background: #1976D2;
            color: #FFFFFF;
            border: none;
            border-radius: 3px;
            padding: 4px 8px;
            font-weight: 500;
        }
        QPushButton:hover {
            background: #1565C0;
        }
        QPushButton:pressed {
            background: #0D47A1;
        }
        QPushButton:disabled {
            background: #EEEEEE;
            color: #757575;
        }
    )");
}"""
    new1 = """void ToolbarButton::applyDesignSystem() {
    // Estilos aplicados via QSS centralizado (src/ui/styles/styles.qss, selector "ToolbarButton").
    // Não usar setStyleSheet aqui para evitar duplicidade com o QSS global.
}"""
    if old1 in s:
        s = s.replace(old1, new1)
        p1.write_text(s, encoding='utf-8')
        print('Correção 1: ToolbarButton.cpp OK')
    else:
        print('Correção 1: ToolbarButton.cpp (bloco não encontrado - talvez já aplicado?)')

    # === CORREÇÃO 2: styles.qss ===
    p2 = Path('src/ui/styles/styles.qss')
    if not p2.exists():
        p2 = Path('H:/Desktop/ArtPlus-UI/src/ui/styles/styles.qss')
    
    s2 = p2.read_text(encoding='utf-8')
    # B.1: Remove icon references from QDockWidget
    old2a = 'titlebar-close-icon: url(:/icons/close.png);'
    s2 = s2.replace(old2a, '')
    old2b = 'titlebar-normal-icon: url(:/icons/undock.png);'
    s2 = s2.replace(old2b, '')
    
    # B.2: Remove image: from QTreeWidget::branch
    old2c = 'image: url(:/icons/chevron-right.png);'
    s2 = s2.replace(old2c, '')
    old2d = 'image: url(:/icons/chevron-down.png);'
    s2 = s2.replace(old2d, '')
    
    p2.write_text(s2, encoding='utf-8')
    print('Correção 2: styles.qss OK')

    # === CORREÇÃO 3: main_window.cpp ===
    p3 = Path('src/ui/main_window.cpp')
    if not p3.exists():
        p3 = Path('H:/Desktop/ArtPlus-UI/src/ui/main_window.cpp')
    
    s3 = p3.read_text(encoding='utf-8')

    # 3a: updateToolbarContext - imposition baseado em hasDocument
    old3a = 'if (m_impositionAct) m_impositionAct->setEnabled(hasSelection);'
    new3a = 'if (m_impositionAct) m_impositionAct->setEnabled(hasDocument);'
    s3 = s3.replace(old3a, new3a)

    # 3b: toolbar assignments without overwriting menu pointers
    old3b = 'm_regMarkAct = addTool("Registration Mark"'
    new3b = 'addTool("Registration Mark"'
    s3 = s3.replace(old3b, new3b)
    
    old3c = 'm_colorBarAct = addTool("Color Bar"'
    new3c = 'addTool("Color Bar"'
    s3 = s3.replace(old3c, new3c)
    
    old3d = 'm_gradStripAct = addTool("Gradation Strip"'
    new3d = 'addTool("Gradation Strip"'
    s3 = s3.replace(old3d, new3d)

    # 3e: TODO markers for placeholder functions
    if 'void ArtPlusMainWindow::marks() {' in s3 and 'TODO(F-011)' not in s3:
        s3 = s3.replace('void ArtPlusMainWindow::marks() {', 'void ArtPlusMainWindow::marks() {\n    // TODO(F-011): implementação real pendente — atualmente apenas exibe status.')
    
    if 'void ArtPlusMainWindow::imposition() {' in s3 and 'TODO(F-010)' not in s3:
        s3 = s3.replace('void ArtPlusMainWindow::imposition() {', 'void ArtPlusMainWindow::imposition() {\n    // TODO(F-010): implementação real pendente — atualmente apenas exibe status.')
    
    if 'void ArtPlusMainWindow::cutLines() {' in s3 and 'TODO(F-012)' not in s3:
        s3 = s3.replace('void ArtPlusMainWindow::cutLines() {', 'void ArtPlusMainWindow::cutLines() {\n    // TODO(F-012): implementação real pendente — atualmente apenas exibe status.')

    # 3f: regMarkAct enablement in context
    if 'm_regMarkAct->setEnabled(hasDocument);' not in s3:
        s3 = s3.replace('if (m_impositionAct) m_impositionAct->setEnabled(hasDocument);', 
                        'if (m_impositionAct) m_impositionAct->setEnabled(hasDocument);\n    if (m_regMarkAct) m_regMarkAct->setEnabled(hasDocument);')

    p3.write_text(s3, encoding='utf-8')
    print('Correção 3: main_window.cpp OK')

if __name__ == "__main__":
    apply_fixes()
    print("FINISH")
