cmake_minimum_required(VERSION 3.22)
project(ArtPlus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets PrintSupport Test ZlibPrivate)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Source files

set(DOCUMENT_SOURCES
    src/document/open_error.h
    src/document/file_dispatcher.cpp
    src/document/file_dispatcher.h
    src/document/artplus_open_handler.cpp
    src/document/artplus_open_handler.h
    src/document/document_model.cpp
    src/document/document_model.h
    src/document/document_serializer.cpp
    src/document/document_serializer.h
    src/document/undo.cpp
    src/document/undo.h
    src/document/document_save_manager.cpp
    src/document/document_save_manager.h
    src/document/dynamic_marks_controller.cpp
    src/document/dynamic_marks_controller.h
    src/document/object_manager.cpp
    src/document/object_manager.h
    src/document/expander.cpp
    src/document/expander.h
    src/document/stroke_properties.cpp
    src/document/stroke_properties.h
    src/document/z_order_restructurer.cpp
    src/document/z_order_restructurer.h
)

set(PDF_SOURCES
    src/pdf/pdf_open_handler.cpp
    src/pdf/pdf_open_handler.h
    src/pdf/pdf_types.cpp
    src/pdf/pdf_types.h
    src/pdf/pdf_lexer.cpp
    src/pdf/pdf_lexer.h
    src/pdf/pdf_parser.h
    src/pdf/pdf_document.cpp
    src/pdf/pdf_document.h
    src/pdf/pdf_content.cpp
    src/pdf/pdf_content.h
    src/pdf/pdf_importer.cpp
    src/pdf/pdf_importer.h
    src/pdf/pdf_exporter.cpp
    src/pdf/pdf_exporter.h
    src/pdf/pdf_engine.h
    src/pdf/markset_pdf_loader.cpp
    src/pdf/markset_pdf_loader.h
)

set(UI_SOURCES
    src/ui/main_window.cpp
    src/ui/main_window.h
    src/ui/document_marks_panel.cpp
    src/ui/document_marks_panel.h
    src/ui/styles/StyleLoader.cpp
    src/ui/styles/StyleLoader.h
    src/ui/styles/styles.qss
    src/ui/components/ToolbarButton.cpp
    src/ui/components/ToolbarButton.h
    src/ui/dialogs/ArtProDialogs.cpp
    src/ui/dialogs/ArtProDialogs.h
    src/ui/panels/DynamicMarksPanel.cpp
    src/ui/panels/DynamicMarksPanel.h
    src/ui/panels/InspectorPanel.cpp
    src/ui/panels/InspectorPanel.h
    src/ui/panels/LayersPanel.cpp
    src/ui/panels/LayersPanel.h
    src/ui/panels/ObjectsPanel.cpp
    src/ui/panels/ObjectsPanel.h
    src/ui/artpro/ArtProIcons.cpp
    src/ui/artpro/ArtProIcons.h
    src/ui/artpro/ArtProPanels.cpp
    src/ui/artpro/ArtProPanels.h
)

set(PREPRESS_SOURCES
    src/prepress/variables.cpp
    src/prepress/variables.h
    src/prepress/variable_data.cpp
    src/prepress/variable_data.h
    src/prepress/bearer_bar.cpp
    src/prepress/bearer_bar.h
    src/prepress/barcode.cpp
    src/prepress/barcode.h
    src/prepress/dimensions.cpp
    src/prepress/dimensions.h
    src/prepress/cut_mark.cpp
    src/prepress/cut_mark.h
    src/prepress/markset_processor.cpp
    src/prepress/markset_processor.h
    src/prepress/markset_commands.cpp
    src/prepress/markset_commands.h
    src/prepress/markset_reporter.h
    src/prepress/trapping.cpp
    src/prepress/trapping.h
    src/prepress/trapping_flag.h
    src/prepress/trapping_flag.cpp
    src/prepress/step_repeat.cpp
    src/prepress/step_repeat.h
    src/prepress/packaging.cpp
    src/prepress/packaging.h
    src/prepress/marks.cpp
    src/prepress/marks.h
    src/prepress/imposition.cpp
    src/prepress/imposition.h
    src/prepress/automation_engine.cpp
    src/prepress/automation_engine.h
    src/prepress/gravure_exporter.cpp
    src/prepress/gravure_exporter.h
    src/prepress/placed_art.cpp
    src/prepress/placed_art.h
    src/prepress/warp.cpp
    src/prepress/warp.h
)

set(AUTOMATION_SOURCES
    src/automation/action_list.cpp
    src/automation/action_list.h
    src/automation/scripting.cpp
    src/automation/scripting.h
    src/automation/recovery.cpp
    src/automation/recovery.h
    src/automation/performance.cpp
    src/automation/performance.h
)

# Common include directory for all targets using project sources
function(setup_target_incdirs target)
    target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR}/src)
endfunction()

# F-008 Color Management — módulo canônico (spec §9 / ADR-008).
# Precisa existir antes de ser linkado em ArtPlus.
add_subdirectory(src/color_management)
add_subdirectory(src/prepress)

# Integration probes
add_executable(form_parser_probe
    tests/integration/form_parser_probe.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(form_parser_probe PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::ZlibPrivate)
setup_target_incdirs(form_parser_probe)

add_executable(smask_probe
    tests/integration/smask_probe.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(smask_probe PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::ZlibPrivate)
setup_target_incdirs(smask_probe)

add_executable(mirror_probe
    tests/integration/mirror_probe.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(mirror_probe PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::ZlibPrivate)
setup_target_incdirs(mirror_probe)

add_executable(page_placeholders
    tests/integration/page_placeholders.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(page_placeholders PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::ZlibPrivate)
setup_target_incdirs(page_placeholders)

add_executable(form_transform_probe
    tests/integration/form_transform_probe.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(form_transform_probe PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::ZlibPrivate)
setup_target_incdirs(form_transform_probe)

add_executable(pdf_smoke
    tests/integration/pdf_smoke.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(pdf_smoke PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::ZlibPrivate)
setup_target_incdirs(pdf_smoke)

add_executable(form_xobject_test
    tests/integration/form_xobject_test.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(form_xobject_test PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(form_xobject_test)
add_test(NAME FormXObjects COMMAND form_xobject_test)
set_tests_properties(FormXObjects PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")
add_test(NAME PdfSmoke COMMAND pdf_smoke)
set_tests_properties(PdfSmoke PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# Main application
add_executable(ArtPlus
    src/ui/app/main.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
    ${UI_SOURCES}
    ${AUTOMATION_SOURCES}
)
target_link_libraries(ArtPlus PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::PrintSupport Qt6::ZlibPrivate ColorManagement)
setup_target_incdirs(ArtPlus)

enable_testing()

# Unit tests
add_executable(unit_tests
    tests/unit/test_main.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
    ${AUTOMATION_SOURCES}
)
target_link_libraries(unit_tests PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(unit_tests)
add_test(NAME UnitTests COMMAND unit_tests)
set_tests_properties(UnitTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(pdf_roundtrip_test
    tests/unit/test_pdf_roundtrip.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(pdf_roundtrip_test PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(pdf_roundtrip_test)
add_test(NAME PdfRoundTrip COMMAND pdf_roundtrip_test)
set_tests_properties(PdfRoundTrip PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(editing_test
    tests/unit/test_editing.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(editing_test PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(editing_test)
add_test(NAME EditingTests COMMAND editing_test)
set_tests_properties(EditingTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(integration_test_basic
    tests/integration/test_integration_basic.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(integration_test_basic PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(integration_test_basic)
add_test(NAME IntegrationTestBasic COMMAND integration_test_basic)
set_tests_properties(IntegrationTestBasic PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(test_markset_processor
    tests/unit/test_markset_processor.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_include_directories(test_markset_processor PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_markset_processor PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
add_test(NAME MarkSetProcessor COMMAND test_markset_processor)
set_tests_properties(MarkSetProcessor PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(bearer_bar_test
    tests/unit/test_bearer_bar.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(bearer_bar_test PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(bearer_bar_test)
add_test(NAME BearerBarTests COMMAND bearer_bar_test)
set_tests_properties(BearerBarTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(test_cut_mark
    tests/unit/test_cut_mark.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(test_cut_mark PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(test_cut_mark)
add_test(NAME CutMarkTests COMMAND test_cut_mark)
set_tests_properties(CutMarkTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

add_executable(test_save_document
    tests/unit/test_save_document.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(test_save_document PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(test_save_document)
add_test(NAME SaveDocumentTests COMMAND test_save_document)
set_tests_properties(SaveDocumentTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-009 Object Manager tests
add_executable(object_manager_tests
    tests/unit/test_object_manager.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(object_manager_tests PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(object_manager_tests)
add_test(NAME ObjectManagerTests COMMAND object_manager_tests)
set_tests_properties(ObjectManagerTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-010 Trapping tests
add_executable(trapping_tests
    tests/unit/test_trapping.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(trapping_tests PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(trapping_tests)
add_test(NAME TrappingTests COMMAND trapping_tests)
set_tests_properties(TrappingTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-011 Automation Engine tests
add_executable(automation_engine_tests tests/unit/test_automation_engine.cpp)
target_link_libraries(automation_engine_tests PRIVATE Qt6::Core Qt6::Gui Qt6::Test AutomationEngine)
setup_target_incdirs(automation_engine_tests)
add_test(NAME AutomationEngineTests COMMAND automation_engine_tests)
set_tests_properties(AutomationEngineTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-012 Document Edit tests
add_executable(test_document_edit_f012
    tests/unit/test_document_edit_f012.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(test_document_edit_f012 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(test_document_edit_f012)
add_test(NAME DocumentEditF012Tests COMMAND test_document_edit_f012)
set_tests_properties(DocumentEditF012Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-014 Trim Marks & UI Integration tests
add_executable(test_f014_trim_marks_ui
    tests/unit/test_f014_trim_marks_ui.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_link_libraries(test_f014_trim_marks_ui PRIVATE ColorManagement Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(test_f014_trim_marks_ui)
add_test(NAME F014TrimMarksUITests COMMAND test_f014_trim_marks_ui)
set_tests_properties(F014TrimMarksUITests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-015 Action List Integration tests
add_executable(F015ActionListTests
    tests/unit/test_f015_action_list_integration.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
    ${AUTOMATION_SOURCES}
)
target_link_libraries(F015ActionListTests PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(F015ActionListTests)
add_test(NAME F015ActionListTests COMMAND F015ActionListTests)
set_tests_properties(F015ActionListTests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-016 Variable Data tests
add_executable(VariableDataF016Tests
    tests/unit/test_variable_data.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_include_directories(VariableDataF016Tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(VariableDataF016Tests PRIVATE Qt6::Core Qt6::Gui Qt6::Test)
setup_target_incdirs(VariableDataF016Tests)
add_test(NAME VariableDataF016Tests COMMAND VariableDataF016Tests)
set_tests_properties(VariableDataF016Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-017 LayoutEngine tests
add_executable(LayoutEngineF017Tests
    tests/unit/test_layoutengine_f017.cpp
    src/prepress/LayoutEngine.cpp
)
target_include_directories(LayoutEngineF017Tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(LayoutEngineF017Tests PRIVATE Qt6::Core Qt6::Test)
setup_target_incdirs(LayoutEngineF017Tests)
add_test(NAME LayoutEngineF017Tests COMMAND LayoutEngineF017Tests)
set_tests_properties(LayoutEngineF017Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-018 Variables tests
add_executable(VariablesF018Tests tests/unit/test_variables.cpp src/prepress/variables.cpp)
target_include_directories(VariablesF018Tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(VariablesF018Tests PRIVATE Qt6::Core Qt6::Gui Qt6::Test)
setup_target_incdirs(VariablesF018Tests)
add_test(NAME VariablesF018Tests COMMAND VariablesF018Tests)
set_tests_properties(VariablesF018Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-019 Barcode tests
add_executable(BarcodeF019Tests
    tests/unit/test_barcode.cpp
    src/prepress/barcode.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    src/prepress/trapping_flag.cpp
    src/prepress/trapping.cpp
)
target_include_directories(BarcodeF019Tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(BarcodeF019Tests PRIVATE Qt6::Core Qt6::Gui Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(BarcodeF019Tests)
add_test(NAME BarcodeF019Tests COMMAND BarcodeF019Tests)
set_tests_properties(BarcodeF019Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-021 Warp tests
add_executable(WarpF021Tests tests/unit/test_warp.cpp src/prepress/warp.cpp)
target_include_directories(WarpF021Tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(WarpF021Tests PRIVATE Qt6::Core Qt6::Test)
setup_target_incdirs(WarpF021Tests)
add_test(NAME WarpF021Tests COMMAND WarpF021Tests)
set_tests_properties(WarpF021Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-020 Dimensions tests
# `src/prepress/dimensions.cpp` vem de ${PREPRESS_SOURCES} — não repetir aqui
# (fonte duplicada no mesmo alvo).
add_executable(DimensionsF020Tests
    tests/unit/test_dimensions.cpp
    ${DOCUMENT_SOURCES}
    ${PDF_SOURCES}
    ${PREPRESS_SOURCES}
)
target_include_directories(DimensionsF020Tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(DimensionsF020Tests PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
setup_target_incdirs(DimensionsF020Tests)
add_test(NAME DimensionsF020Tests COMMAND DimensionsF020Tests)
set_tests_properties(DimensionsF020Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# F-023 Placed Art tests
# O alvo só existe quando o teste do agente `testes` está presente: referenciar
# um fonte ausente quebra o configure (precedente ADR-019/ADR-020).
if(EXISTS ${CMAKE_SOURCE_DIR}/tests/unit/test_placed_art.cpp)
    add_executable(PlacedArtF023Tests
        tests/unit/test_placed_art.cpp
        ${DOCUMENT_SOURCES}
        ${PDF_SOURCES}
        ${PREPRESS_SOURCES}
    )
    target_include_directories(PlacedArtF023Tests PRIVATE ${CMAKE_SOURCE_DIR})
    target_link_libraries(PlacedArtF023Tests PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Test Qt6::ZlibPrivate)
    setup_target_incdirs(PlacedArtF023Tests)
    add_test(NAME PlacedArtF023Tests COMMAND PlacedArtF023Tests)
    set_tests_properties(PlacedArtF023Tests PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")
endif()

# F-008 Color Management tests
add_executable(test_color_management tests/unit/color_management_tests.cpp)
target_link_libraries(test_color_management PRIVATE ColorManagement Qt6::Core Qt6::Test)
add_test(NAME F-008 COMMAND test_color_management)
set_tests_properties(F-008 PROPERTIES ENVIRONMENT "PATH=C:/Qt/6.8.3/mingw_64/bin\;C:/Windows/System32\;C:/Windows")

# Qt runtime deployment for the application on Windows
if(WIN32 AND TARGET ArtPlus)
    set(_qt6_windeployqt_hints)
    if(Qt6_DIR)
        get_filename_component(_qt6_prefix "${Qt6_DIR}/../../.." ABSOLUTE)
        list(APPEND _qt6_windeployqt_hints "${_qt6_prefix}/bin")
    endif()
    foreach(_qt6_prefix IN LISTS CMAKE_PREFIX_PATH)
        list(APPEND _qt6_windeployqt_hints "${_qt6_prefix}/bin")
    endforeach()

    find_program(_qt6_windeployqt
        NAMES windeployqt.exe windeployqt
        HINTS ${_qt6_windeployqt_hints}
        NO_DEFAULT_PATH
        NO_CACHE)
    if(NOT _qt6_windeployqt)
        message(FATAL_ERROR
            "Could not find windeployqt in the configured Qt 6 prefix (${Qt6_DIR}).")
    endif()

    add_custom_command(TARGET ArtPlus POST_BUILD
        COMMAND "${_qt6_windeployqt}"
            --release
            --compiler-runtime
            --no-translations
            --dir "$<TARGET_FILE_DIR:ArtPlus>"
            "$<TARGET_FILE:ArtPlus>"
        COMMENT "Deploying Qt runtime for ArtPlus"
        VERBATIM)
endif()
