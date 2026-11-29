set(SUBPRODUCT_AYFSTARTER_LIBS_INCLUDE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/sources/Libraries")
set(SUBPRODUCT_AYFSTARTER_LIBS_LIB_PATH "${CMAKE_CURRENT_SOURCE_DIR}/sources/Libraries")
set(SUBPRODUCT_AYFSTARTER_LIBS_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/sources/Libraries")
set(SUBPRODUCT_AYFSTARTER_COMPONENTS_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/sources/Components")

set(SUBPRODUCT_AUDIOTOOLS_COMPONENTS_BINARY_DIR ${JVXRT_SUBPRODUCT_SUBPROJECTS_BINARY_DIR}/jvx-audiotools/sources/jvxComponents)
set(SUBPRODUCT_AUDIOTOOLS_LOCAL_QT_LIBS_INCLUDE_DIR ${JVXRT_SUBMODULE_PATH}/jvx-audiotools/sources/jvxLibraries/jvx-qt-audiotools/include)
set(SUBPRODUCT_AUDIOTOOLS_LOCAL_QT_LIB jvx-qt-audiotools_static)

set(SUBPRODUCT_VIDEOTOOLS_LOCAL_QT_LIBS_INCLUDE_DIRS 
	${JVX_BASE_LIBS_INCLUDE_PATH}/jvx-qt-opengl-vid/include
	${JVX_BASE_ROOT}/sources/jvxLibraries/jvx-opengl-cpp/include
	${JVX_BASE_ROOT}/sources/jvxLibraries/third_party/web/stb-dejavu/include
	)
	
set(SUBPRODUCT_VIDEOTOOLS_LOCAL_QT_LIB jvx-qt-opengl-vid_static)


