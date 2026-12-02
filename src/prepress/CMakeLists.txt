# F-011 Automation Engine library
add_library(AutomationEngine STATIC
    automation_engine.cpp
    automation_engine.h
)

target_include_directories(AutomationEngine PUBLIC
    )

target_link_libraries(AutomationEngine PUBLIC Qt6::Core Qt6::Gui Qt6::Test)

# F-017 LayoutEngine library
add_library(LayoutEngine STATIC
    LayoutEngine.cpp
    LayoutEngine.h
)

target_include_directories(LayoutEngine PUBLIC
    )

target_link_libraries(LayoutEngine PUBLIC Qt6::Core Qt6::Gui Qt6::Test)
