QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    airport.cpp \
    booking.cpp \
    buchungsdetails.cpp \
    checke.cpp \
    customer.cpp \
    datum.cpp \
    flightbooking.cpp \
    hotelbooking.cpp \
    konsistenzpruefungen.cpp \
    kundensuche.cpp \
    main.cpp \
    rentalcarbooking.cpp \
    station.cpp \
    trainbooking.cpp \
    travel.cpp \
    travelagency.cpp \
    travelagencyui.cpp

HEADERS += \
    airport.h \
    booking.h \
    buchungsdetails.h \
    checke.h \
    customer.h \
    datum.h \
    flightbooking.h \
    graph.h \
    hotelbooking.h \
    konsistenzpruefungen.h \
    kundensuche.h \
    rentalcarbooking.h \
    station.h \
    trainbooking.h \
    travel.h \
    travelagency.h \
    travelagencyui.h

FORMS += \
    buchungsdetails.ui \
    checke.ui \
    konsistenzpruefungen.ui \
    kundensuche.ui \
    travelagencyui.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
