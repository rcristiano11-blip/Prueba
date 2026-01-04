find_package(Qt6 6.5 COMPONENTS Core Gui Qml Quick REQUIRED)

qt_standard_project_setup()

qt_add_executable(dl_x_browser
  src/main.cpp
)

qt_add_qml_module(dl_x_browser
  URI DLX
  QML_FILES
    qml/Main.qml
    qml/TabStrip.qml
    qml/Controls.qml
  RESOURCES
    qml/Theme.qml
)

target_link_libraries(dl_x_browser
  PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    dl_x_core
    dl_x_storage
)

