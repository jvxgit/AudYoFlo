#!/bin/bash

# QT_VERSION -> $1, e.g. "5.15.2" or "6.8.3"
# ARCH -> $2, "gcc_64" (Qt5) or "linux_gcc_64" (Qt >= 6.7)
# AQT_VERSION -> $3, minimum version of aqtinstall - informative only on linux: aqt is used from the
#                python installation (pip install aqtinstall). For Qt >= 6.8, aqtinstall >= 3.2 is required.
# MODULES -> $4.., optional list of add-on modules, e.g. "qtwebsockets" (Qt6)

# aqt list-qt linux desktop --arch 5.15.2

QT_VERSION=$1
QT_ARCH=$2
AQT_VERSION=$3
shift $(( $# < 3 ? $# : 3 ))
QT_MODULES="$@"

# The installation folder is "gcc_64" also for arch "linux_gcc_64"
QT_DIR=$QT_ARCH
if [ "$QT_ARCH" == "linux_gcc_64" ]; then
	QT_DIR=gcc_64
fi

if [ ! -d "qt/$QT_VERSION/$QT_DIR" ]; then
	echo "Using python module aqt, recommended version >= $AQT_VERSION"
	if [ -z "$QT_MODULES" ]; then
		echo aqt install-qt linux desktop $QT_VERSION $QT_ARCH -O qt
		python3 -m aqt install-qt linux desktop $QT_VERSION $QT_ARCH -O qt
	else
		echo aqt install-qt linux desktop $QT_VERSION $QT_ARCH -O qt -m $QT_MODULES
		python3 -m aqt install-qt linux desktop $QT_VERSION $QT_ARCH -O qt -m $QT_MODULES
	fi
fi
