if(JVX_USE_QT)
	if(NOT JVX_COMPILE_BUILDTOOLS)
		if(NOT JVX_RELEASE_SDK AND NOT JVX_USES_SDK)

			#install(DIRECTORY ${QT_INSTALL_PATH}/bin/ DESTINATION ${INSTALL_PATH_RUNTIME_LIBS} FILES_MATCHING PATTERN "*.dll")
			# We must be careful to copy only a subset of the QT dlls: It may be that we use another qt lib on the
			# development machine and then forget to copy the dll. In that case, program will run on development machine
			# but will fail at the customers machine

			if(JVX_QT_USE_QT6)
				# Qt6: no ANGLE (libGLESv2/libEGL) and no Gamepad module any more.
				# QOpenGLWidget lives in the new module OpenGLWidgets.
				set(JVX_QT_DLLS_MIN Core Gui Widgets PrintSupport Svg)
				set(JVX_QT_DLLS_ADD Concurrent OpenGL OpenGLWidgets Network WebSockets)
				set(JVX_QT_DLLS_ADD_NOPREFIX "")
				if(JVX_QT_3D_LIB)
					set(JVX_QT_DLLS_ADD ${JVX_QT_DLLS_ADD}
						3DAnimation 3DCore 3DExtras 3DInput 3DLogic 3DQuick 3DQuickAnimation
						3DQuickExtras 3DQuickInput 3DQuickRender 3DQuickScene2D 3DRender)
				endif()
				set(JVX_QT_PLUGINS_DIR_COPY "platforms;styles;imageformats;iconengines;tls")
			else()
				set(JVX_QT_DLLS_MIN Core Gui Widgets PrintSupport Svg)
				set(JVX_QT_DLLS_ADD Concurrent OpenGL Gamepad Network Websockets
					3DAnimation 3DCore 3DExtras 3DInput 3DLogic 3DQuick 3DQuickAnimation
					3DQuickExtras 3DQuickInput 3DQuickRender 3DQuickScene2D 3DRender)
				set(JVX_QT_DLLS_ADD_NOPREFIX libGLESv2 libEGL)
				set(JVX_QT_PLUGINS_DIR_COPY "platforms;styles;imageformats")
			endif()

			foreach(JVX_QT_FILE_EXTENSION "d" "")
				set(JVX_QT_INSTALL_DLLS_MIN "")
				set(JVX_QT_INSTALL_DLLS_ADD "")
				foreach(qtdll ${JVX_QT_DLLS_MIN})
					list(APPEND JVX_QT_INSTALL_DLLS_MIN ${QT_INSTALL_PATH}/bin/${JVX_QT_NS}${qtdll}${JVX_QT_FILE_EXTENSION}.dll)
				endforeach()
				foreach(qtdll ${JVX_QT_DLLS_ADD_NOPREFIX})
					list(APPEND JVX_QT_INSTALL_DLLS_ADD ${QT_INSTALL_PATH}/bin/${qtdll}${JVX_QT_FILE_EXTENSION}.dll)
				endforeach()
				foreach(qtdll ${JVX_QT_DLLS_ADD})
					list(APPEND JVX_QT_INSTALL_DLLS_ADD ${QT_INSTALL_PATH}/bin/${JVX_QT_NS}${qtdll}${JVX_QT_FILE_EXTENSION}.dll)
				endforeach()

				if(JVX_QT_FILE_EXTENSION STREQUAL "d")
					set(JVX_QT_INSTALL_CONFIGS Debug UnstableDebug)
				else()
					set(JVX_QT_INSTALL_CONFIGS Release UnstableRelease)
				endif()

				install(FILES ${JVX_QT_INSTALL_DLLS_MIN}
					DESTINATION ${INSTALL_PATH_LIB_SHARED}
					CONFIGURATIONS ${JVX_QT_INSTALL_CONFIGS}
					COMPONENT qtdllsmin)

				install(FILES ${JVX_QT_INSTALL_DLLS_ADD}
					DESTINATION ${INSTALL_PATH_LIB_SHARED}
					CONFIGURATIONS ${JVX_QT_INSTALL_CONFIGS}
					COMPONENT qtdlls)
			endforeach()

			jvx_install_qt_plugins(${QT_INSTALL_PATH} ${INSTALL_PATH_BIN}/plugins "JVX_QT_PLUGINS_DIR_COPY")
		endif()
	endif()
endif()
