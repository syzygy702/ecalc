#-------------------------------------------------
#
# Project created by QtCreator 2014-02-10T14:57:03
#
#-------------------------------------------------

QT       += core gui widgets

TARGET = ecalc
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp

HEADERS  += mainwindow.h

FORMS    += mainwindow.ui

RESOURCES += \
    qreplus.qrc

win32: RC_FILE = qreplus.rc

win32{
    WININSTALLDIR = D:/Projects/ecalc/build/Qt-$${QT_VERSION}
    msvc:WININSTALLDIR = $${WININSTALLDIR}/msvc
    mingw:WININSTALLDIR = $${WININSTALLDIR}/mingw
    contains(QMAKE_HOST.arch, x86_64): WININSTALLDIR = $${WININSTALLDIR}_64
    target.path = $$WININSTALLDIR
    message("Win install dir: $${target.path}")
    INSTALLS += target
}

