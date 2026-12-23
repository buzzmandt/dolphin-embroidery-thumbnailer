cmake_minimum_required(VERSION 3.16)
project(dolphin-embroidery-thumbnailer VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(GNUInstallDirs)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(KF6 REQUIRED COMPONENTS KIO CoreAddons)

add_library(embroiderythumbnailer MODULE
    src/embroiderythumbnailer.cpp
)

target_link_libraries(embroiderythumbnailer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    KF6::KIOWidgets
    KF6::CoreAddons
)

# Query Qt6's actual plugin dir so Kubuntu/Debian puts KF6 thumbcreators where Dolphin scans
find_program(QTPATHS6_EXECUTABLE NAMES qtpaths6)
if(QTPATHS6_EXECUTABLE)
    execute_process(
        COMMAND "${QTPATHS6_EXECUTABLE}" --plugin-dir
        OUTPUT_VARIABLE _qt6_plugindir
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
endif()

if(_qt6_plugindir)
    set(THUMBCREATOR_INSTALL_DIR "${_qt6_plugindir}/kf6/thumbcreator")
else()
    set(THUMBCREATOR_INSTALL_DIR "${CMAKE_INSTALL_LIBDIR}/qt6/plugins/kf6/thumbcreator")
endif()

install(TARGETS embroiderythumbnailer
    DESTINATION "${THUMBCREATOR_INSTALL_DIR}"
)

# Helper wrapper + Python renderer
install(PROGRAMS bin/embroidery-thumb
    DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(FILES bin/embroidery_thumb.py
    DESTINATION "${CMAKE_INSTALL_DATADIR}/embroidery-thumbnailer"
)

# Shared MIME XML
install(FILES data/embroidery-mime.xml
    DESTINATION "${CMAKE_INSTALL_DATADIR}/mime/packages"
)

# Use CMAKE_INSTALL_FULL_DATADIR so DESTDIR/prefix never collapses to /share/mime
install(CODE "
    if(NOT DEFINED ENV{DESTDIR})
        set(_mime_dir \"${CMAKE_INSTALL_FULL_DATADIR}/mime\")
        if(EXISTS \"\${_mime_dir}/packages\")
            execute_process(COMMAND update-mime-database \"\${_mime_dir}\")
        endif()
    endif()
" COMPONENT Devel)
