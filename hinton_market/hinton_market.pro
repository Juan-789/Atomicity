QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

TARGET = hinton_market
TEMPLATE = app

# Copy market.db from source to build directory if it doesn't exist
# Points to project_name/market.db

DB_SOURCE = $$PWD/../market.db
# Fallback check: check the current directory 
!exists($$DB_SOURCE): DB_SOURCE = $$PWD/market.db

copydb.commands = test -f $$OUT_PWD/market.db || cp $$shell_path($$DB_SOURCE) $$OUT_PWD/
QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    src/control/WaitlistControl.cpp \
    src/control/BookingControl.cpp \
    src/model/ComplianceDocument.cpp \
    src/model/Stall.cpp \
    src/model/User.cpp \
    src/model/Waitlist.cpp \
    src/model/MarketDate.cpp \
    src/model/Vendor.cpp \
    src/model/WaitlistEntry.cpp \
    src/model/MarketSchedule.cpp \
    src/repository/SqliteRepositoryImplementor.cpp \
    src/view/DashboardView.cpp \
    src/repository/InMemoryRepositoryImplementor.cpp \
    src/repository/DataRepository.cpp \
    src/control/SessionControl.cpp \
    src/view/MarketScheduleView.cpp \
    src/model/MarketOperator.cpp \
    src/model/SystemAdministrator.cpp  \
    src/view/OrganizerDashboardView.cpp \
    src/view/SystemAdministratorDashboardView.cpp


HEADERS += \
    headers/control/BookingControl.h \
    headers/control/WaitlistControl.h \
    headers/model/ComplianceDocument.h \
    headers/model/Notification.h \
    headers/model/Stall.h \
    headers/model/User.h \
    headers/model/Waitlist.h \
    headers/model/MarketDate.h \
    headers/model/Vendor.h \
    headers/model/VendorCategory.h \
    headers/model/WaitlistEntry.h \
    headers/repository/SqliteRepositoryImplementor.h \
    headers/view/DashboardView.h \
    headers/view/OrganizerDashboardView.h \
    mainwindow.h \
    headers/model/MarketSchedule.h \
    headers/repository/RepositoryImplementor.h \
    headers/repository/InMemoryRepositoryImplementor.h \
    headers/repository/DataRepository.h \
    headers/control/SessionControl.h \
    headers/view/MarketScheduleView.h \
    headers/model/MarketOperator.h \
    headers/model/SystemAdministrator.h \
    headers/view/SystemAdministratorDashboardView.h

FORMS += \
    mainwindow.ui

TRANSLATIONS += \
    hinton_market_fr_FR.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    assets/welcome_banner.png

RESOURCES += \
    resources.qrc