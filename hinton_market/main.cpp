#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QSqlDatabase>
#include <QDebug>

#include "headers/repository/InMemoryRepositoryImplementor.h"
#include "headers/repository/SqliteRepositoryImplementor.h"
#include "headers/repository/DataRepository.h"
#include "headers/control/SessionControl.h"
#include "headers/control/BookingControl.h"
#include "headers/control/WaitlistControl.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qDebug() << "Available SQL drivers:" << QSqlDatabase::drivers();

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "hinton_market_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    RepositoryImplementor* implementor = new SqliteRepositoryImplementor("market.db");
    //RepositoryImplementor* implementor = new InMemoryRepositoryImplementor();
    DataRepository* dataRepository = new DataRepository(implementor);
    SessionControl* sessionControl = new SessionControl(dataRepository);
    BookingControl* bookingControl = new BookingControl(dataRepository);
    WaitlistControl* waitlistControl = new WaitlistControl(dataRepository);

    MainWindow w(sessionControl, dataRepository, bookingControl, waitlistControl);
    w.showMaximized();

    int result = a.exec();

    delete waitlistControl;
    delete bookingControl;
    delete sessionControl;
    delete dataRepository;
    delete implementor;

    return result;
}
