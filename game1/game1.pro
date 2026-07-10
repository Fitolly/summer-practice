# QT += widgets

# CONFIG += c++17

# # You can make your code fail to compile if it uses deprecated APIs.
# # In order to do so, uncomment the following line.
# #DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# SOURCES += \
#     car.cpp \
#     game_widget.cpp \
#     main.cpp \
#     mainwindow.cpp

# HEADERS += \
#     car.h \
#     game_widget.h \
#     mainwindow.h

# FORMS += \
#     mainwindow.ui

# # Default rules for deployment.
# qnx: target.path = /tmp/$${TARGET}/bin
# else: unix:!android: target.path = /opt/$${TARGET}/bin
# !isEmpty(target.path): INSTALLS += target

QT       += core gui testlib

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Имена наших файлов в проекте
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    car.cpp \
    game_widget.cpp

HEADERS += \
    mainwindow.h \
    car.h \
    game_widget.h

# Убираем упоминания .ui форм, так как интерфейс полностью в коде
FORMS -= mainwindow.ui