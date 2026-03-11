#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "headers/model/VendorDashboardWidget.h"
#include "headers/model/Vendor.h"
#include "headers/model/VendorCategory.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QMessageBox>
#include <QWidget>
#include <QFrame>
#include <QSpacerItem>
#include <QGraphicsDropShadowEffect>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Hinton Farmers Market");
    setMinimumSize(900, 600);
    setFixedSize(900, 600);  // clean fixed size for demo

    // =============================================
    // ROOT WIDGET — holds the two panels side by side
    // =============================================
    QWidget* root = new QWidget(this);
    root->setStyleSheet("background-color: #F5F3FF;");
    QHBoxLayout* rootLayout = new QHBoxLayout(root);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);
    setCentralWidget(root);

    // =============================================
    // LEFT PANEL — gradient background, branding
    // =============================================
    QWidget* leftPanel = new QWidget();
    leftPanel->setFixedWidth(380);
    leftPanel->setStyleSheet(
        "background: qlineargradient("
        "   x1:0, y1:0, x2:0, y2:1,"
        "   stop:0 #4F46E5,"    // indigo top
        "   stop:1 #7C3AED"     // purple bottom
        ");"
    );

    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setAlignment(Qt::AlignCenter);
    leftLayout->setSpacing(12);
    leftLayout->setContentsMargins(40, 60, 40, 60);

    // 🌿 Emoji as logo or ✅ use a styled text alternative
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

    // Divider line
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

    // =============================================
    // RIGHT PANEL — white, image + input + button
    // =============================================
    QWidget* rightPanel = new QWidget();
    rightPanel->setStyleSheet("background-color: white;");

    QVBoxLayout* rightLayout = new QVBoxLayout(rightPanel);
    rightLayout->setAlignment(Qt::AlignCenter);
    rightLayout->setSpacing(14);
    rightLayout->setContentsMargins(60, 40, 60, 40);

    // Image
    imageLabel = new QLabel(rightPanel);
    QPixmap img(":/images/assets/welcome.png");
    imageLabel->setPixmap(img.scaled(220, 220, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    imageLabel->setAlignment(Qt::AlignCenter);

    // Greeting text
    greetingLabel = new QLabel("Who's joining us today?", rightPanel);
    greetingLabel->setAlignment(Qt::AlignCenter);
    greetingLabel->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        "color: #3730A3;"
    );

    QLabel* hintLabel = new QLabel("Enter your name to get started", rightPanel);
    hintLabel->setAlignment(Qt::AlignCenter);
    hintLabel->setStyleSheet(
        "font-size: 12px;"
        "color: #9CA3AF;"
    );

    // Name input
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
        "QLineEdit[text=''] {"
        "   color: #9CA3AF;"
        "   font-weight: normal;"
        "}"
    );

    // Enter button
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

    // Drop shadow on button
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(109, 40, 217, 80));
    shadow->setOffset(0, 4);
    enterButton->setGraphicsEffect(shadow);

    // Connect signals
    connect(enterButton, &QPushButton::clicked, this, &MainWindow::onEnterClicked);
    connect(nameInput, &QLineEdit::returnPressed, this, &MainWindow::onEnterClicked);

    rightLayout->addStretch();
    rightLayout->addWidget(imageLabel);
    rightLayout->addWidget(greetingLabel);
    rightLayout->addWidget(hintLabel);
    rightLayout->addSpacing(8);
    rightLayout->addWidget(nameInput,   0, Qt::AlignCenter);
    rightLayout->addWidget(enterButton, 0, Qt::AlignCenter);
    rightLayout->addStretch();

    // =============================================
    // ASSEMBLE
    // =============================================
    rootLayout->addWidget(leftPanel);
    rootLayout->addWidget(rightPanel, 1); // right panel takes remaining space
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onEnterClicked() {
    QString name = nameInput->text().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Oops!", "Please enter your name to continue.");
        return;
    }

    Vendor* v = new Vendor(
        name,                        // username
        "vendor1",                   // owner name
        "613-123-4567",              // phone
        "alice@example.com",         // email
        "Best Bakery",               // business name
        "123 Market St, Ottawa, ON", // address
        VendorCategory::Food         // enum
        );

    VendorDashboardWidget* dashboard = new VendorDashboardWidget(v);
    dashboard->show();

    dashboard->addComplianceDocumentRow(
        "Food Handling License",
        "FH-12345",
        "Municipal food permit",
        QDate(2026, 12, 31),
        "Valid"
        );

    dashboard->addBookingRow(
        "2026-04-12",
        "Paid",
        "Booking confirmed"
        );

    dashboard->addNotificationItem(
        "Booking confirmed for 2026-04-12",
        QDateTime::currentDateTime()
        );

    this->close();
}
