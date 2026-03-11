#include "./headers/view/DashboardView.h"
#include "../../headers/view/MarketScheduleView.h"
#include "mainwindow.h"

DashboardView::DashboardView(Vendor* vendor,
                             SessionControl* sessionControl,
                             DataRepository* dataRepository,
                             QWidget *parent)
    : QWidget(parent),
      vendor(vendor),
      sessionControl(sessionControl),
      dataRepository(dataRepository)
{
    buildUI();
    refreshVendorInfo();
    clearDashboardData();

    loadVendorNotifications();
    // --- temporary test waitlistControl - TO BE DELETED -----
   testWaitlistControl = new WaitlistControl();

   QList<MarketDate*> dummyDates;

   dummyDates.append(new MarketDate("2026-05-04"));

   testWaitlistControl->initializeWaitlists(dummyDates);
   // --------------------------------------------------------------------------

}

QString DashboardView::categoryToString() const
{
    if (!vendor) {
        return "-";
    }

    if (vendor->getCategory() == VendorCategory::Food) {
        return "Food";
    }

    if (vendor->getCategory() == VendorCategory::Artisan) {
        return "Artisan";
    }

    return "-";
}

void DashboardView::buildUI()
{
    setWindowTitle("Vendor Dashboard");
    resize(1100, 750);

    QHBoxLayout* rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // LEFT SIDEBAR
    QWidget* leftPanel = new QWidget(this);
    leftPanel->setFixedWidth(280);
    leftPanel->setStyleSheet(
        "background: qlineargradient("
        "x1:0, y1:0, x2:0, y2:1,"
        "stop:0 #4F46E5,"
        "stop:1 #7C3AED"
        ");"
    );

    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(30, 50, 30, 40);
    leftLayout->setSpacing(14);

    QLabel* logoLabel = new QLabel(teamName, leftPanel);
    logoLabel->setStyleSheet(
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "letter-spacing: 2px;"
    );

    QLabel* titleLabel = new QLabel("Dashboard", leftPanel);
    titleLabel->setStyleSheet(
        "color: white;"
        "font-size: 28px;"
        "font-weight: bold;"
    );

    QLabel* subtitleLabel = new QLabel("Manage your market activity", leftPanel);
    subtitleLabel->setWordWrap(true);
    subtitleLabel->setStyleSheet(
        "color: rgba(255,255,255,0.80);"
        "font-size: 13px;"
    );

    bookStallButton = new QPushButton("View Market Dates", leftPanel);
    bookStallButton->setMinimumHeight(42);
    bookStallButton->setCursor(Qt::PointingHandCursor);
    bookStallButton->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(255,255,255,0.18);"
        "   color: white;"
        "   border: none;"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   padding: 10px 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255,255,255,0.28);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(255,255,255,0.35);"
        "}"
    );
    // cancelBookStallButton = new QPushButton("Cancel Stall", leftPanel);
    // cancelBookStallButton->setMinimumHeight(42);
    // cancelBookStallButton->setCursor(Qt::PointingHandCursor);
    // cancelBookStallButton->setStyleSheet(
    //     "QPushButton {"
    //     "   background-color: rgba(255,255,255,0.18);"
    //     "   color: white;"
    //     "   border: none;"
    //     "   border-radius: 10px;"
    //     "   font-size: 14px;"
    //     "   font-weight: bold;"
    //     "   padding: 10px 14px;"
    //     "}"
    //     "QPushButton:hover {"
    //     "   background-color: rgba(255,255,255,0.28);"
    //     "}"
    //     "QPushButton:pressed {"
    //     "   background-color: rgba(255,255,255,0.35);"
    //     "}"
    // );

    logoutButton = new QPushButton("Logout");
    logoutButton->setCursor(Qt::PointingHandCursor);
    logoutButton->setFixedHeight(42);
    logoutButton->setStyleSheet(
        "QPushButton {"
        "   background-color: white;"
        "   color: #6D28D9;"
        "   border: 2px solid #E9D5FF;"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: #F5F3FF;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #EDE9FE;"
        "}"
    );

    connect(bookStallButton, &QPushButton::clicked,
            this, &DashboardView::onBookStallClicked);
    
    connect(logoutButton, &QPushButton::clicked,
         this, &DashboardView::onLogoutClicked);

    leftLayout->addWidget(logoLabel);
    leftLayout->addSpacing(10);
    leftLayout->addWidget(titleLabel);
    leftLayout->addWidget(subtitleLabel);
    leftLayout->addSpacing(25);
    leftLayout->addWidget(bookStallButton);

    // ---- Test join waitlist ---
    isInWaitlist = false;   //initial state

    waitlistButton = new QPushButton("Join Waitlist", leftPanel);
    waitlistButton->setMinimumHeight(42);
    waitlistButton->setCursor(Qt::PointingHandCursor);
    waitlistButton->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(255,255,255,0.10);"
        "   color: rgba(255,255,255,0.90);"
        "   border: 1px solid rgba(255,255,255,0.35);"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   padding: 10px 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255,255,255,0.20);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(255,255,255,0.30);"
        "}"
    );

    // ONE connect andone slot to handle both join and opt-out
    connect(waitlistButton, &QPushButton::clicked,
            this, &DashboardView::onWaitlistButtonClicked);

    leftLayout->addWidget(waitlistButton);
    // -------------------

    leftLayout->addWidget(logoutButton);
    leftLayout->addStretch();

    // =================== RIGHT CONTENT ====================
    QWidget* rightPanel = new QWidget(this);
    rightPanel->setStyleSheet("background-color: #F5F3FF;");

    QVBoxLayout* outerLayout = new QVBoxLayout(rightPanel);
    outerLayout->setContentsMargins(24, 24, 24, 24);

    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setStyleSheet("background: transparent;");

    QWidget* contentWidget = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(contentWidget);
    mainLayout->setSpacing(18);

    QLabel* headerLabel = new QLabel(
        "Welcome back, " + vendor->getName() + "!"
        );
    headerLabel->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: #3730A3;"
    );

    QLabel* subHeaderLabel = new QLabel("Welcome to your dashboard. All in one view");
    subHeaderLabel->setStyleSheet(
        "font-size: 13px;"
        "color: #6B7280;"
    );

    mainLayout->addWidget(headerLabel);
    mainLayout->addWidget(subHeaderLabel);

    auto styleGroupBox = [](QGroupBox* box) {
        box->setStyleSheet(
            "QGroupBox {"
            "   background-color: white;"
            "   border: 1px solid #E5E7EB;"
            "   border-radius: 14px;"
            "   margin-top: 10px;"
            "   padding-top: 16px;"
            "   font-size: 14px;"
            "   font-weight: bold;"
            "   color: #374151;"
            "}"
            "QGroupBox::title {"
            "   subcontrol-origin: margin;"
            "   left: 14px;"
            "   padding: 0 6px 0 6px;"
            "}"
        );

        QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
        shadow->setBlurRadius(18);
        shadow->setOffset(0, 4);
        shadow->setColor(QColor(0, 0, 0, 20));
        box->setGraphicsEffect(shadow);
    };

    auto styleTable = [](QTableWidget* table) {
        table->setStyleSheet(
            "QTableWidget {"
            "   background-color: white;"
            "   border: none;"
            "   gridline-color: #E5E7EB;"
            "   font-size: 13px;"
            "}"
            "QHeaderView::section {"
            "   background-color: #EEF2FF;"
            "   color: #4338CA;"
            "   padding: 8px;"
            "   border: none;"
            "   font-weight: bold;"
            "}"
        );
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);
        table->verticalHeader()->setVisible(false);
    };

    // Business Information
    QGroupBox* businessInfoBox = new QGroupBox("Business Information");
    styleGroupBox(businessInfoBox);

    QFormLayout* businessInfoLayout = new QFormLayout();
    businessInfoLayout->setContentsMargins(18, 18, 18, 18);
    businessInfoLayout->setSpacing(10);

    businessNameValue = new QLabel("-");
    ownerNameValue = new QLabel("-");
    emailValue = new QLabel("-");
    phoneValue = new QLabel("-");
    addressValue = new QLabel("-");
    categoryValue = new QLabel("-");

    QString valueStyle = "color: #111827; font-size: 13px;";
    businessNameValue->setStyleSheet(valueStyle);
    ownerNameValue->setStyleSheet(valueStyle);
    emailValue->setStyleSheet(valueStyle);
    phoneValue->setStyleSheet(valueStyle);
    addressValue->setStyleSheet(valueStyle);
    categoryValue->setStyleSheet(valueStyle);

    businessInfoLayout->addRow("Business Name:", businessNameValue);
    businessInfoLayout->addRow("Owner Name:", ownerNameValue);
    businessInfoLayout->addRow("Email:", emailValue);
    businessInfoLayout->addRow("Phone:", phoneValue);
    businessInfoLayout->addRow("Mailing Address:", addressValue);
    businessInfoLayout->addRow("Vendor Category:", categoryValue);

    businessInfoBox->setLayout(businessInfoLayout);
    mainLayout->addWidget(businessInfoBox);

    // Compliance
    QGroupBox* complianceBox = new QGroupBox("Compliance Documentation Status");
    styleGroupBox(complianceBox);

    QVBoxLayout* complianceLayout = new QVBoxLayout();

    complianceTable = new QTableWidget();
    complianceTable->setColumnCount(5);
    complianceTable->setHorizontalHeaderLabels(
        QStringList() << "Type"
                      << "Document Number"
                      << "Details"
                      << "Expiry Date"
                      << "Status"
    );
    styleTable(complianceTable);

    complianceLayout->addWidget(complianceTable);
    complianceBox->setLayout(complianceLayout);
    mainLayout->addWidget(complianceBox);

    // Bookings
    QGroupBox* bookingsBox = new QGroupBox("Upcoming Stall Bookings");
    styleGroupBox(bookingsBox);

    QVBoxLayout* bookingsLayout = new QVBoxLayout();

    bookingsTable = new QTableWidget();
    bookingsTable->setColumnCount(3);
    bookingsTable->setHorizontalHeaderLabels(
        QStringList() << "Market Date"
                      << "Payment Status"
                      << "Booking Confirmation Details"
    );
    styleTable(bookingsTable);

    bookingsLayout->addWidget(bookingsTable);
    bookingsBox->setLayout(bookingsLayout);
    mainLayout->addWidget(bookingsBox);

    // Waitlist
    QGroupBox* waitlistBox = new QGroupBox("Current Waitlist Positions");
    styleGroupBox(waitlistBox);

    QVBoxLayout* waitlistLayout = new QVBoxLayout();

    waitlistTable = new QTableWidget();
    waitlistTable->setColumnCount(2);
    waitlistTable->setHorizontalHeaderLabels(
        QStringList() << "Market Date"
                      << "Queue Position"
    );
    styleTable(waitlistTable);

    waitlistLayout->addWidget(waitlistTable);
    waitlistBox->setLayout(waitlistLayout);
    mainLayout->addWidget(waitlistBox);

    // Notifications
    QGroupBox* notificationsBox = new QGroupBox("System Notifications");
    styleGroupBox(notificationsBox);

    QVBoxLayout* notificationsLayout = new QVBoxLayout();

    notificationsList = new QListWidget();
    notificationsList->setStyleSheet(
        "QListWidget {"
        "   border: none;"
        "   background-color: white;"
        "   font-size: 13px;"
        "   padding: 6px;"
        "}"
        "QListWidget::item {"
        "   padding: 10px;"
        "   border-bottom: 1px solid #E5E7EB;"
        "}"
    );

    notificationsLayout->addWidget(notificationsList);
    notificationsBox->setLayout(notificationsLayout);
    mainLayout->addWidget(notificationsBox);

    mainLayout->addStretch();

    scrollArea->setWidget(contentWidget);
    outerLayout->addWidget(scrollArea);

    rootLayout->addWidget(leftPanel);
    rootLayout->addWidget(rightPanel, 1);
}

void DashboardView::refreshVendorInfo()
{
    if (!vendor) return;

    businessNameValue->setText(vendor->getBusinessName());
    ownerNameValue->setText(vendor->getName());
    emailValue->setText(vendor->getEmail());
    phoneValue->setText(vendor->getPhone());
    addressValue->setText(vendor->getMailingAddress());
    categoryValue->setText(categoryToString());
}

void DashboardView::addComplianceDocumentRow(const QString& type,
                                                     const QString& documentNumber,
                                                     const QString& details,
                                                     const QDate& expiryDate,
                                                     const QString& status)
{
    int row = complianceTable->rowCount();
    complianceTable->insertRow(row);

    complianceTable->setItem(row, 0, new QTableWidgetItem(type));
    complianceTable->setItem(row, 1, new QTableWidgetItem(documentNumber));
    complianceTable->setItem(row, 2, new QTableWidgetItem(details));
    complianceTable->setItem(row, 3, new QTableWidgetItem(expiryDate.toString("yyyy-MM-dd")));
    complianceTable->setItem(row, 4, new QTableWidgetItem(status));
}

void DashboardView::addBookingRow(const QString& marketDate,
                                          const QString& paymentStatus,
                                          const QString& confirmationDetails)
{
    int row = bookingsTable->rowCount();
    bookingsTable->insertRow(row);

    bookingsTable->setItem(row, 0, new QTableWidgetItem(marketDate));
    bookingsTable->setItem(row, 1, new QTableWidgetItem(paymentStatus));
    bookingsTable->setItem(row, 2, new QTableWidgetItem(confirmationDetails));
}

void DashboardView::removeBookingRow(const QString& marketDate,
                                          const QString& paymentStatus,
                                          const QString& confirmationDetails)
{
    for (int row = 0; row < bookingsTable->rowCount(); ++row) {
        
        // Grab the item sitting in Column 0 (which is the Market Date column)
        QTableWidgetItem* dateItem = bookingsTable->item(row, 0);

        //  make sure the row isn't empty, then check if the text matches
        if (dateItem != nullptr && dateItem->text() == marketDate) { 
            bookingsTable->removeRow(row);
            break; 
        }
    }
}

void DashboardView::addWaitlistRow(const QString& marketDate,
                                           int queuePosition)
{
    int row = waitlistTable->rowCount();
    waitlistTable->insertRow(row);

    waitlistTable->setItem(row, 0, new QTableWidgetItem(marketDate));
    waitlistTable->setItem(row, 1, new QTableWidgetItem(QString::number(queuePosition)));
}

void DashboardView::addNotificationItem(const QString& message,
                                                const QDateTime& timestamp)
{
    notificationsList->addItem(timestamp.toString("yyyy-MM-dd hh:mm") + " - " + message);
}


// loads all vendor notifications into the notifications panel
void DashboardView::loadVendorNotifications()
{
    if (!vendor) return;

    notificationsList->clear();

    for (Notification* n : vendor->getNotifications()) {
        QString prefix = "[" + n->categoryToString() + "] ";
        QString time   = n->getSentAt().toString("yyyy-MM-dd hh:mm");
        notificationsList->addItem(time + " — " + prefix + n->getMessage());
    }
}

void DashboardView::clearDashboardData()
{
    complianceTable->setRowCount(0);
    bookingsTable->setRowCount(0);
    waitlistTable->setRowCount(0);
    notificationsList->clear();
}

void DashboardView::onBookStallClicked()
{
    MarketScheduleView* marketScheduleView = new MarketScheduleView(vendor, sessionControl, dataRepository);
    marketScheduleView->setAttribute(Qt::WA_DeleteOnClose);

    connect(marketScheduleView, &MarketScheduleView::bookingSuccessful, 
        this, &DashboardView::addBookingRow);
    connect(marketScheduleView, &MarketScheduleView::cancelBooking,
        this, &DashboardView::removeBookingRow);
    connect(marketScheduleView, &MarketScheduleView::backRequested, 
        this, &DashboardView::show);
    marketScheduleView->show();
    this->hide();
    // BookingScreen* bookingScreen = new BookingScreen();

    // bookingScreen->setAttribute(Qt::WA_DeleteOnClose);

    // MarketDate* placeHolderDate = new MarketDate("2026-06-15", 5, 10);
    // bookingScreen->setBookingContext(this->vendor, placeHolderDate);
    // connect(bookingScreen, &BookingScreen::bookingSuccessful, this, &DashboardView::addBookingRow);
    // bookingScreen->show();
    //if succesfull should put the stall in upcoming stall bookings
}

void DashboardView::onLogoutClicked()
{
    if (sessionControl != nullptr) {
        sessionControl->logout();
    }

    MainWindow* loginWindow = new MainWindow(sessionControl);
    loginWindow->show();

    this->close();
}



// helpers: two button states
void DashboardView::setWaitlistButtonJoinState()
{
    waitlistButton->setText("Join Waitlist");
    waitlistButton->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(255,255,255,0.10);"
        "   color: rgba(255,255,255,0.90);"
        "   border: 1px solid rgba(255,255,255,0.35);"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   padding: 10px 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255,255,255,0.20);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(255,255,255,0.30);"
        "}"
    );
}

void DashboardView::setWaitlistButtonOptOutState()
{
    waitlistButton->setText("Opt Out of Waitlist");
    waitlistButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #F87171;"   // light red
        "   color: white;"
        "   border: none;"
        "   border-radius: 10px;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   padding: 10px 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #FCA5A5;"   // lighter red on hover
        "}"
        "QPushButton:pressed {"
        "   background-color: #991B1B;"
        "}"
    );
}


void DashboardView::onWaitlistButtonClicked()
{
    QString dummyDateStr  = "2026-05-04";
    MarketDate* dummyDate = new MarketDate(dummyDateStr);

    if (!isInWaitlist) {
        //-------- JOIN FLOW -----------------
        bool added = testWaitlistControl->addToWaitlist(vendor, dummyDate);

        if (!added) {
            Notification* n = new Notification(
                "Already on the waitlist for " + dummyDateStr,
                NotificationCategory::System
            );
            vendor->addNotification(n);
            loadVendorNotifications();
            return;
        }

        int position = testWaitlistControl->getPosition(vendor, dummyDate);

        addWaitlistRow(dummyDateStr, position);

        Notification* n = new Notification(
            "You joined the waitlist for " + dummyDateStr
            + " at position " + QString::number(position),
            NotificationCategory::System
        );
        vendor->addNotification(n);

        // flip state + restyle button to red opt-out
        isInWaitlist = true;
        setWaitlistButtonOptOutState();

    } else {
        // --------- OPT OUT FLOW ----------
        int result = testWaitlistControl->optOutOfWaitlist(vendor, dummyDate);

        if (result == -1) {
            Notification* n = new Notification(
                "Could not opt out of waitlist for " + dummyDateStr,
                NotificationCategory::System
            );
            vendor->addNotification(n);
            loadVendorNotifications();
            return;
        }

        // clear the waitlist table row for this date
        for (int i = 0; i < waitlistTable->rowCount(); i++) {
            if (waitlistTable->item(i, 0)->text() == dummyDateStr) {
                waitlistTable->removeRow(i);
                break;
            }
        }

        Notification* n = new Notification(
            "You opted out of the waitlist for " + dummyDateStr,
            NotificationCategory::System
        );
        vendor->addNotification(n);

        // flip state + restyle button back to purple join
        isInWaitlist = false;
        setWaitlistButtonJoinState();
    }

    loadVendorNotifications();
}
