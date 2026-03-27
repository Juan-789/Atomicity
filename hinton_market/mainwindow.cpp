#include "mainwindow.h"
#include "ui_mainwindow.h"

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

MainWindow::MainWindow(SessionControl* sessionControl, BookingControl* bookingControl, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , sessionControl(sessionControl)
    , bookingControl(bookingControl)
    , dashboardView(nullptr)
{
    ui->setupUi(this);

    setWindowTitle("Hinton Farmers Market");

    QWidget* root = new QWidget(this);
    root->setStyleSheet("background-color: #F5F3FF;");
    QHBoxLayout* rootLayout = new QHBoxLayout(root);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);
    setCentralWidget(root);

    QWidget* leftPanel = new QWidget();
    leftPanel->setFixedWidth(380);
    leftPanel->setStyleSheet(
        "background: qlineargradient("
        "   x1:0, y1:0, x2:0, y2:1,"
        "   stop:0 #4F46E5,"
        "   stop:1 #7C3AED"
        ");"
    );

    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setAlignment(Qt::AlignCenter);
    leftLayout->setSpacing(12);
    leftLayout->setContentsMargins(40, 60, 40, 60);

    appLogoLabel = new QLabel("✦ Atomicity ✦", leftPanel);
    appLogoLabel->setAlignment(Qt::AlignCenter);
    appLogoLabel->setStyleSheet(
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "letter-spacing: 2px;"
        "padding-top: 4px;"
    );

    appBy = new QLabel("\nby", leftPanel);
    appBy->setAlignment(Qt::AlignCenter);
    appBy->setStyleSheet(
        "color: grey;"
        "font-size: 15px;"
        "font-style: italic;"
    );

    appTitleLabel = new QLabel("Hinton Farmers\nMarket", leftPanel);
    appTitleLabel->setAlignment(Qt::AlignCenter);
    appTitleLabel->setStyleSheet(
        "color: white;"
        "font-size: 33px;"
        "font-weight: bold;"
        "line-height: 1.3;"
    );

    QFrame* divider = new QFrame(leftPanel);
    divider->setFrameShape(QFrame::HLine);
    divider->setFixedWidth(60);
    divider->setStyleSheet("color: rgba(255,255,255,0.4);");

    appSubtitleLabel = new QLabel("Connecting local vendors\nwith the community", leftPanel);
    appSubtitleLabel->setAlignment(Qt::AlignCenter);
    appSubtitleLabel->setStyleSheet(
        "color: rgba(255, 255, 255, 0.85);"
        "font-size: 14px;"
        "line-height: 1.6;"
    );

    taglineLabel = new QLabel("🛒  Fresh · Local · Community", leftPanel);
    taglineLabel->setAlignment(Qt::AlignCenter);
    taglineLabel->setStyleSheet(
        "color: rgba(255, 255, 255, 0.6);"
        "font-size: 11px;"
        "margin-top: 20px;"
    );

    leftLayout->addStretch();
    leftLayout->addWidget(appTitleLabel);
    leftLayout->addWidget(appBy);
    leftLayout->addWidget(appLogoLabel);
    leftLayout->addWidget(divider, 0, Qt::AlignCenter);
    leftLayout->addWidget(appSubtitleLabel);
    leftLayout->addStretch();
    leftLayout->addWidget(taglineLabel);

    QWidget* rightPanel = new QWidget();
    rightPanel->setStyleSheet("background-color: white;");

    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setAlignment(Qt::AlignCenter);
    rightLayout->setSpacing(14);
    rightLayout->setContentsMargins(60, 40, 60, 40);

    imageLabel = new QLabel(rightPanel);
    QPixmap img(":/images/assets/welcome.png");
    imageLabel->setPixmap(img.scaled(220, 220, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);

    greetingLabel = new QLabel("Who's joining us today?", rightPanel);
    greetingLabel->setAlignment(Qt::AlignCenter);
    greetingLabel->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        "color: #3730A3;"
    );

    QLabel* hintLabel = new QLabel("Enter your name or username to get started", rightPanel);
    hintLabel->setAlignment(Qt::AlignCenter);
    hintLabel->setStyleSheet(
        "font-size: 12px;"
        "color: #9CA3AF;"
    );

    nameInput = new QLineEdit(rightPanel);
    nameInput->setPlaceholderText("Your name...");
    nameInput->setFixedSize(280, 44);
    nameInput->setStyleSheet(
        "QLineEdit {"
        "   padding: 10px 16px;"
        "   border: 2px solid #E5E7EB;"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: normal;"
        "   color: #111827;"
        "   background-color: #F9FAFB;"
        "}"
        "QLineEdit:focus {"
        "   border: 2px solid #6D28D9;"
        "   background-color: white;"
        "}"
    );

    enterButton = new QPushButton("Get Started  →", rightPanel);
    enterButton->setFixedSize(280, 44);
    enterButton->setCursor(Qt::PointingHandCursor);
    enterButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #6D28D9;"
        "   color: white;"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: #5B21B6;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #4C1D95;"
        "}"
    );

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(109, 40, 217, 80));
    shadow->setOffset(0, 4);
    enterButton->setGraphicsEffect(shadow);

    connect(enterButton, &QPushButton::clicked, this, &MainWindow::onEnterClicked);
    connect(nameInput, &QLineEdit::returnPressed, this, &MainWindow::onEnterClicked);

    rightLayout->addStretch();
    rightLayout->addWidget(imageLabel);
    rightLayout->addWidget(greetingLabel);
    rightLayout->addWidget(hintLabel);
    rightLayout->addSpacing(8);
    rightLayout->addWidget(nameInput, 0, Qt::AlignCenter);
    rightLayout->addWidget(enterButton, 0, Qt::AlignCenter);
    rightLayout->addStretch();

    rootLayout->addWidget(leftPanel);
    rootLayout->addWidget(rightPanel, 1);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onEnterClicked()
{
    QString name = nameInput->text().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Oops!", "Please enter your name or username to continue.");
        return;
    }

    bool success = sessionControl->login(name);

    if (!success) {
        QMessageBox::warning(this, "Login Failed", "User not found. Please enter a valid name or username.");
        return;
    }

    User* currentUser = sessionControl->getCurrentUser();

    if (currentUser == nullptr) {
        QMessageBox::warning(this, "Login Failed", "Something went wrong while starting the session.");
        return;
    }

    // ✅ VENDOR LOGIN
    if (currentUser->getRole() == UserRole::Vendor) {

        Vendor* currentVendor = sessionControl->getCurrentVendor();

        if (currentVendor == nullptr) {
            QMessageBox::warning(this, "Login Failed", "Unable to load vendor dashboard.");
            sessionControl->logout();
            return;
        }

        DashboardView* dashboard = new DashboardView(currentVendor,
                                                     sessionControl,
                                                     sessionControl->getDataRepository(),
                                                     bookingControl);

        dashboard->showMaximized();
        this->hide();
    }

    else if (currentUser->getRole() == UserRole::MarketOperator) {

        OrganizerDashboardView* organizerView =
            new OrganizerDashboardView(sessionControl,
                                       sessionControl->getDataRepository(),
                                       bookingControl);

        organizerView->showMaximized();
        this->hide();
    }

    else if (currentUser->getRole() == UserRole::SystemAdministrator) {

        QMessageBox::information(this,
                                 "Login Successful",
                                 "System Administrator dashboard is not implemented yet.");
    }
}
