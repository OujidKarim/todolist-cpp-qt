QT += widgets core

# In Qt 6, some deprecated Qt 5 classes might need the core5compat module.
# However, for this project's standard widgets and JSON handling, standard modules are enough.

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/task.cpp \
    src/taskdialog.cpp

HEADERS += \
    src/mainwindow.h \
    src/task.h \
    src/taskdialog.h

FORMS += \
    src/mainwindow.ui \
    src/taskdialog.ui

# Set C++17 as it's required for Qt 6
CONFIG += c++17
