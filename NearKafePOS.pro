QT       += core gui widgets charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Nama aplikasi
TARGET = NearKafePOS
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    menu.cpp \
    menupromo.cpp \
    kafe.cpp \
    itempesanan.cpp \
    kasir.cpp \
    pesanan.cpp \
    pembayaran.cpp \
    laporanharian.cpp

HEADERS += \
    mainwindow.h \
    menu.h \
    menupromo.h \
    kafe.h \
    itempesanan.h \
    kasir.h \
    pesanan.h \
    pembayaran.h \
    laporanharian.h
