cmake_minimum_required(VERSION 3.16)
project(dolphin-embroidery-thumbnailer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)

find_package(Qt6 REQUIRED COMPONENTS Gui)
find_package(KF6 REQUIRED COMPONENTS KIO)

add_library(embroiderythumbnailer MODULE
    embroiderycreator.h
    embroiderycreator.cpp
)

target_link_libraries(embroiderythumbnailer PRIVATE
    Qt6::Gui
    KF6::KIOGui
)

install(TARGETS embroiderythumbnailer
    DESTINATION ${KDE_INSTALL_PLUGINDIR}/kf6/thumbcreator
)

install(FILES mime/embroidery-mime.xml
    DESTINATION ${KDE_INSTALL_DATADIR}/mime/packages
)

install(PROGRAMS bin/embroidery-thumb
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(CODE "
    if(NOT DEFINED ENV{DESTDIR})
        execute_process(COMMAND update-mime-database \"\$ENV{CMAKE_INSTALL_PREFIX}/${KDE_INSTALL_DATADIR}/mime\")
    endif()
" COMPONENT Devel)

include(GNUInstallDirs)
install(CODE "
    if(NOT DEFINED ENV{DESTDIR})
        set(_mime_dir \"${CMAKE_INSTALL_FULL_DATADIR}/mime\")
        if(EXISTS \"\${_mime_dir}/packages\")
            execute_process(COMMAND update-mime-database \"\${_mime_dir}\")
        endif()
    endif()
" COMPONENT Devel)
