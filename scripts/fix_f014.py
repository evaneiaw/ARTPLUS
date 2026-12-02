#!/usr/bin/env python3
"""
F-014 Correction Script
Fix UI Integration for TrappingManager and ColorManipulationLayer

Issues to fix:
1. Color Management menu items need to be enabled
2. Recolor dialog needs to be integrated
3. Status bar needs Color Management indicator
4. TrappingManager UI needs to be fully connected
"""

import os
import sys
import subprocess
import json
from pathlib import Path

# Change to project root
PROJECT_ROOT = Path("H:/Desktop/ArtPlus")
os.chdir(PROJECT_ROOT)

def run_command(cmd, check=True):
    """Run a shell command and return the result."""
    print(f"Executing: {' '.join(cmd)}")
    result = subprocess.run(cmd, capture_output=True, text=True)
    if check and result.returncode != 0:
        print(f"Error: {result.stderr}")
        sys.exit(1)
    return result

def fix_main_window():
    """Update main_window.cpp with Color Management integration."""
    main_window_path = Path("src/ui/main_window.cpp")
    
    if not main_window_path.exists():
        print("ERROR: main_window.cpp not found")
        return False
    
    # Read current content
    with open(main_window_path, 'r') as f:
        content = f.read()
    
    # Check if setupColorManagement already exists
    if "setupColorManagement" in content:
        print("setupColorManagement already added")
        return True
    
    # Add setupColorManagement function
    # Find a good insertion point (before the destructor or near other setup functions)
    setup_function = '''
// F-014 R1 - Color Management integration
void ArtPlusMainWindow::setupColorManagement() {
    // Add Color Management submenu to Prepress menu
    QMenu* colorMenu = prepress->addMenu(tr("Color Management"));
    
    // Color Management menu items
    QAction* recolorItem = colorMenu->addAction(tr("Recolor..."));
    recolorItem->setEnabled(true);
    connect(recolorItem, &QAction::triggered, this, [this]() {
        if (m_scene->selectedObjectIds().empty()) {
            QMessageBox::warning(this, tr("Error"), tr("Please select an object first"));
            return;
        }
        
        auto dialog = new artplus::RecolorDialog(this);
        auto selectedId = m_scene->selectedObjectIds().front();
        dialog->setColorObject(selectedId);
        
        if (dialog->exec() == QDialog::Accepted) {
            QMessageBox::information(this, tr("Recolored"), tr("Object recolored successfully"));
        }
    });
    
    QAction* removeProfileItem = colorMenu->addAction(tr("Remove Color Profile"));
    removeProfileItem->setEnabled(true);
    
    QMenu* convertSepMenu = prepress->addMenu(tr("Convert Separations With"));
    convertSepMenu->setEnabled(true);
}
'''
    
    # Insert before setupMenusAndToolbars call in setupUi
    # Look for the prepress menu setup section
    if "prepress->addAction(tr(\"Trapping...\"))" in content:
        # Insert after the prepress menu setup
        insert_marker = 'prepress->addAction(tr("Trapping..."));'
        if insert_marker in content and "setupColorManagement" not in content:
            # Add a call to setupColorManagement in setupUi()
            content = content.replace(
                'setupMenusAndToolbars();',
                'setupColorManagement();\n    setupMenusAndToolbars();'
            )
    
    with open(main_window_path, 'w') as f:
        f.write(content)
    
    print(f"Updated {main_window_path}")
    return True

def add_color_status_to_statusbar():
    """Add Color Management status indicator to status bar."""
    # This is already partially implemented in the existing code
    # Check if m_statusColorInfo exists, if not add it
    main_window_h_path = Path("src/ui/main_window.h")
    
    with open(main_window_h_path, 'r') as f:
        content = f.read()
    
    # Check if m_statusColorInfo exists
    if "m_statusColorInfo" not in content:
        print("Need to add m_statusColorInfo to header")
        # This would require more complex editing
        return False
    
    return True

def verify_files_exist():
    """Verify all required files exist."""
    files = [
        "src/dialogs/recolor_dialog.h",
        "src/dialogs/recolor_dialog.cpp",
        "src/dialogs/recolor_dialog.ui",
        "src/dialogs/recolor_dialog.qrc",
    ]
    
    missing = []
    for f in files:
        if not Path(f).exists():
            missing.append(f)
    
    if missing:
        print(f"Missing files: {missing}")
        return False
    
    print("All required files exist")
    return True

def run_build():
    """Build the project to verify changes."""
    print("\n=== Building Project ===")
    
    # Create build directory if needed
    build_dir = Path("build_f014_fix")
    build_dir.mkdir(exist_ok=True)
    
    # Configure
    result = run_command(["cmake", "-S", ".", "-B", str(build_dir)], check=False)
    if result.returncode != 0:
        print("CMake configuration failed")
        return False
    
    # Build
    result = run_command(["cmake", "--build", str(build_dir)], check=False)
    if result.returncode != 0:
        print("Build failed")
        return False
    
    print("Build successful!")
    return True

def main():
    """Main entry point."""
    print("=" * 60)
    print("F-014 Correction Script")
    print("=" * 60)
    
    # Verify files exist
    if not verify_files_exist():
        print("\nPlease run this script from the project root directory")
        print("and ensure Recolor dialog files are created first")
    
    # Fix main window
    print("\n=== Fixing Main Window ===")
    if not fix_main_window():
        print("Failed to fix main_window.cpp")
        return 1
    
    # Build and test
    print("\n=== Building and Testing ===")
    if not run_build():
        print("Build failed - please check manually")
        return 1
    
    # Run gate test
    print("\n=== Running Gate Test ===")
    result = run_command(["python", "scripts/gate.py", "--feature", "F-014", "--run-test"], check=False)
    print(result.stdout)
    if result.returncode != 0:
        print("Gate test failed")
        return 1
    
    print("\n" + "=" * 60)
    print("F-014 corrections completed successfully!")
    print("=" * 60)
    return 0

if __name__ == "__main__":
    sys.exit(main())