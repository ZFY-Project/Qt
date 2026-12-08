QT += widgets

CONFIG += c++17
INCLUDEPATH += src/ui

SOURCES += \
    src/diagram/diagramscene.cpp \
    src/diagram/diagramview.cpp \
    src/main/main.cpp \
    src/main/mainwindow.cpp

HEADERS += \
    src/diagram/diagramscene.h \
    src/diagram/diagramview.h \
    src/main/mainwindow.h

FORMS += \
    src/forms/ui/mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
