#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QMessageBox>
#include <QWidget>
#include <QFrame>
#include <QSpacerItem>
#include <QGraphicsDropShadowEffect>
#include <QScreen>
#include <QGuiApplication>
#include <QRect>

#include "headers/model/User.h"
#include "headers/view/DashboardView.h"
#include "headers/view/OrganizerDashboardView.h"
#include "headers/view/SystemAdministratorDashboardView.h"

#include "headers/control/SessionControl.h"
#include "headers/control/BookingControl.h"
#include "headers/control/WaitlistControl.h"

class DataRepository;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(SessionControl* sessionControl, DataRepository* dataRepository, BookingControl* bookingControl, WaitlistControl* waitlistControl, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onEnterClicked();

private:
    Ui::MainWindow *ui;
    SessionControl* sessionControl;
    DataRepository* dataRepository;
    BookingControl* bookingControl;
    WaitlistControl* waitlistControl;
    DashboardView* dashboardView;

    // Left panel
    QLabel* appLogoLabel;
    QLabel* appBy;
    QLabel* appTitleLabel;
    QLabel* appSubtitleLabel;
    QLabel* taglineLabel;

    // Right panel
    QLabel* imageLabel;
    QLabel* greetingLabel;
    QLineEdit* nameInput;
    QPushButton* enterButton;
};

#endif
