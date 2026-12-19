#******************************************************************************
#  db48x.pro                                                      DB48X project
#******************************************************************************
#
#  File Description:
#
#    Configurations specific to a simulator build
#
#
#
#
#
#
#
#
#******************************************************************************
#  (C) 2022 Christophe de Dinechin <christophe@dinechin.org>
#  (C) 2022 Claudio Lapilli and the newRPL team
#  This software is licensed under the terms described in LICENSE.txt
#******************************************************************************

QT += core gui widgets multimedia
TEMPLATE = app

CONFIG += debug warn_off c++17

# Qt support code (RPL engine is in libdb48x.a, built by make-it-quick)
SOURCES +=                                      \
        sim-main.cpp                            \
        sim-install.cpp                         \
        sim-eval.cpp                            \
        sim-window.cpp                          \
 	sim-screen.cpp                          \
 	sim-rpl.cpp                             \
	dmcp.cpp                                \
	../recorder/recorder.c                  \
	../recorder/recorder_ring.c             \
        ../fonts/EditorFont.cc                  \
        ../fonts/HelpFont.cc                    \
        ../fonts/ReducedFont.cc                 \
        ../fonts/StackFont.cc                   \
        ../src/algebraic.cc                     \
        ../src/arithmetic.cc                    \
        ../src/array.cc                         \
        ../src/bignum.cc                        \
        ../src/catalog.cc                       \
        ../src/characters.cc                    \
        ../src/command.cc                       \
        ../src/comment.cc                       \
        ../src/compare.cc                       \
        ../src/complex.cc                       \
        ../src/conditionals.cc                  \
        ../src/constants.cc                     \
        ../src/continued-fraction.cc            \
        ../src/custom.cc                        \
        ../src/datetime.cc                      \
        ../src/decimal.cc                       \
        ../src/dmcp/main.cc                     \
        ../src/dmcp/sysmenu.cc                  \
        ../src/dmcp/target.cc                   \
        ../src/equations.cc                     \
        ../src/expression.cc                    \
        ../src/factor.cc                        \
        ../src/file.cc                          \
        ../src/files.cc                         \
        ../src/finance.cc                       \
        ../src/font.cc                          \
        ../src/fraction.cc                      \
        ../src/functions.cc                     \
        ../src/graphics.cc                      \
        ../src/grob.cc                          \
        ../src/hwfp.cc                          \
        ../src/integer.cc                       \
        ../src/integrate.cc                     \
        ../src/library.cc                       \
        ../src/list.cc                          \
        ../src/locals.cc                        \
        ../src/logical.cc                       \
        ../src/loops.cc                         \
        ../src/menu.cc                          \
        ../src/object.cc                        \
        ../src/plot.cc                          \
        ../src/polynomial.cc                    \
        ../src/program.cc                       \
        ../src/range.cc                         \
        ../src/renderer.cc                      \
        ../src/runtime.cc                       \
        ../src/settings.cc                      \
        ../src/solve.cc                         \
        ../src/stack.cc                         \
        ../src/stats.cc                         \
        ../src/symbol.cc                        \
        ../src/tag.cc                           \
        ../src/tests.cc                         \
        ../src/text.cc                          \
        ../src/unit.cc                          \
        ../src/user_interface.cc                \
        ../src/util.cc                          \
        ../src/variables.cc

HEADERS +=                                      \
        sim-install.h                           \
	sim-window.h                            \
	sim-screen.h                            \
	sim-rpl.h


# User interface forms
FORMS    += sim-window.ui
RESOURCES +=                    \
        sim.qrc                 \
        config.qrc              \
        state.qrc 		\
	library.qrc             \
	help-db48x.qrc		\
	help/img.qrc


# Indicate we are on simulator
DEFINES += SIMULATOR CONFIG_FIXED_BASED_OBJECTS
DEFINES += CONFIG_MATRIX_DIAGONAL CONFIG_MATRIX_SCHUR CONFIG_MATRIX_ANALYSIS
DEFINES += CONFIG_MATRIX_OPERATIONS CONFIG_MATRIX_ISOMETRIES

# Pass debug flag
debug:DEFINES += DEBUG

# For DMCP headers
DEFINES += __packed= USE_QT
macx:DEFINES += _WCHAR_T_DEFINED

# Configure help file
DEFINES += 	HELPFILE_NAME=\\\"help/db48x.md\\\"
DEFINES += 	HELPINDEX_NAME=\\\"help/db48x.idx\\\"
DEFINES +=      MEMORY=100

color:DEFINES += CONFIG_COLOR

# Additional external library HIDAPI linked statically into the code
INCLUDEPATH += ../src/dm42 ../src/dmcp ../src ..

win32:   LIBS += -lsetupapi -lgnurx
android: LIBS +=
android: QMAKE_LFLAGS += -Wl,-z,max-page-size=16384
freebsd: LIBS += -lthr -liconv
macx:    LIBS += -framework CoreFoundation -framework IOKit
macx:    QMAKE_CFLAGS +=
macx:    LIBS +=
clang:   QMAKE_CFLAGS   += -Wall -Wno-unknown-pragmas
clang:   QMAKE_CXXFLAGS += -Wall -Wno-unknown-pragmas -Wno-vla-extension
gcc:     QMAKE_CFLAGS   += -Wall -Wno-unknown-warning-option -Wno-packed-bitfield-compat
gcc:     QMAKE_CXXFLAGS += -Wall -Wno-unknown-warning-option -Wno-packed-bitfield-compat

isEmpty(OBJECTS_DIR): OBJECTS_DIR=db48x-build

ICON = db48x.icns

DISTFILES +=                                    \
    android/db48x/AndroidManifest.xml           \
    android/db48x/build.gradle                  \
    android/db48x/res/values/libs.xml           \
    android/db48x/res/xml/qtprovider_paths.xml

ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android/db48x
