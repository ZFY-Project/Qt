QT += widgets

CONFIG += c++17
INCLUDEPATH += src

SOURCES += \
    src/core/document.cpp \
    src/core/element.cpp \
    src/core/library.cpp \
    src/diagram/diagramarrow.cpp \
    src/diagram/diagramblock.cpp \
    src/diagram/diagramgroup.cpp \
    src/diagram/diagrampin.cpp \
    src/diagram/diagramscene.cpp \
    src/diagram/diagramview.cpp \
    src/main/main.cpp \
    src/main/mainwindow.cpp

HEADERS += \
    src/core/document.h \
    src/core/element.h \
    src/core/library.h \
    src/diagram/diagramarrow.h \
    src/diagram/diagramblock.h \
    src/diagram/diagramgroup.h \
    src/diagram/diagrampin.h \
    src/diagram/diagramscene.h \
    src/diagram/diagramview.h \
    src/main/mainwindow.h

FORMS += \
    src/forms/ui/mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    assets/resources.qrc
