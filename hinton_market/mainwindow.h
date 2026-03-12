#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QString>

#include "headers/control/SessionControl.h"
#include "headers/view/DashboardView.h"
#include "headers/control/BookingControl.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(SessionControl* sessionControl, BookingControl* bookingControl, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onEnterClicked();

private:
    Ui::MainWindow *ui;
    SessionControl* sessionControl;
    BookingControl* bookingControl;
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
