#!/bin/bash

# QT_VERSION -> $1, e.g. "5.15.2" or "6.8.3"
# ARCH -> $2, e.g. win64_msvc2019_64 or win32_msvc2019 (Qt5), win64_msvc2022_64 (Qt6)
# AQT_VERSION -> $3, version of aqtinstall, e.g. "3.1.6" (Qt5) or "3.3.0" (Qt6, required for Qt >= 6.8). Default: 3.1.6
# MODULES -> $4.., optional list of add-on modules, e.g. "qtwebsockets" (Qt6)

# aqt list-qt windows desktop --arch 5.15.2
# aqt list-qt windows desktop --modules 6.8.3 win64_msvc2022_64
# if [ ! -d "qt/$1/$2" ]; then <- dir check is already in the CMakeLists.txt!!

QT_VERSION=$1
QT_ARCH=$2
AQT_VERSION=$3
if [ -z "$AQT_VERSION" ]; then
	AQT_VERSION="3.1.6"
fi
shift $(( $# < 3 ? $# : 3 ))
QT_MODULES="$@"

# Each aqt version is stored in its own file to allow switching between Qt5 and Qt6
AQT_EXE=aqt-v${AQT_VERSION}.exe
if [ ! -f "$AQT_EXE" ]; then
	echo curl -kLSs https://github.com/miurahr/aqtinstall/releases/download/v${AQT_VERSION}/aqt.exe -o $AQT_EXE
	curl -kLSs https://github.com/miurahr/aqtinstall/releases/download/v${AQT_VERSION}/aqt.exe -o $AQT_EXE
fi

if [ -z "$QT_MODULES" ]; then
	echo ./$AQT_EXE install-qt windows desktop $QT_VERSION $QT_ARCH -O qt
	./$AQT_EXE install-qt windows desktop $QT_VERSION $QT_ARCH -O qt
else
	echo ./$AQT_EXE install-qt windows desktop $QT_VERSION $QT_ARCH -O qt -m $QT_MODULES
	./$AQT_EXE install-qt windows desktop $QT_VERSION $QT_ARCH -O qt -m $QT_MODULES
fi

# fi
