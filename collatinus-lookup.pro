TEMPLATE = app
TARGET = collatinus-lookup
CONFIG += console
CONFIG -= app_bundle
QT += core
QT -= gui

INCLUDEPATH += . src
DEPENDPATH += .
DESTDIR = bin
OBJECTS_DIR = obj-lookup/
MOC_DIR = moc-lookup/

HEADERS += src/ch.h \
           src/irregs.h \
           src/lemme.h \
           src/modele.h \
           src/lemCore.h \
           src/scandeur.h

SOURCES += src/ch.cpp \
           src/irregs.cpp \
           src/lemme.cpp \
           src/modele.cpp \
           src/lemCore.cpp \
           src/scandeur.cpp \
           src/lookup_main.cpp
