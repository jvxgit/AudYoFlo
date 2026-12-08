set(PROJECT_NAME qt-aqt)
include(${JVX_CMAKE_DIR}/common_local_lib_head.cmake)

# =====================================================================
# Download of Qt via aqt (aqtinstall). The Qt major version is selected
# by option JVX_QT_USE_QT6 (default: Qt5). All version and arch tokens
# are defined in macro jvx_qt_aqt_tokens (macros.cmake).
# =====================================================================
jvx_qt_aqt_tokens()

set(QT_CHECK_DIR "${JVX_QT_AQT_INSTALL_PATH_EXPECTED}")
message("Check directory <${QT_CHECK_DIR}>")
if(NOT EXISTS ${QT_CHECK_DIR})
	message("qt sub project not available. Starting script to download it (aqt ${JVX_QT_AQT_VERSION}, Qt ${JVX_QT_VERSION}, arch ${JVX_QT_ARCH_TOKEN}, modules <${JVX_QT_AQT_MODULES}>).")
	execute_process(COMMAND ${mysh} -c "cd ${CMAKE_CURRENT_SOURCE_DIR} ; ./prepareModules-${JVX_OS}.sh ${JVX_QT_VERSION} ${JVX_QT_ARCH_TOKEN} ${JVX_QT_AQT_VERSION} ${JVX_QT_AQT_MODULES}; exit")
	if(NOT EXISTS ${QT_CHECK_DIR})
		message(FATAL_ERROR "qt-aqt installation failed: directory <${QT_CHECK_DIR}> does not exist.")
	endif()
	message("qt-aqt installation complete.")
endif()

# Report the aqt installation folder to macro find_qt. This variable is never shadowed by
# other settings of QT_INSTALL_PATH and allows to switch between Qt5 and Qt6 in an existing build folder.
set(JVX_QT_AQT_INSTALL_PATH "${QT_CHECK_DIR}" CACHE INTERNAL "Path to Qt installation via aqt")

if(NOT QT_INSTALL_PATH)
	set(QT_INSTALL_PATH "${QT_CHECK_DIR}" CACHE INTERNAL "Set QT_INSTALL_PATH to AQT installation if empty.")
endif()
