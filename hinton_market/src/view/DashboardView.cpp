#include "./headers/view/DashboardView.h"
#include "../../headers/view/MarketScheduleView.h"
#include "mainwindow.h"

DashboardView::DashboardView(Vendor* vendor,
                             SessionControl* sessionControl,
                             DataRepository* dataRepository,
                             BookingControl* bookingControl,
                             WaitlistControl* waitlistControl,
                             QWidget *parent)
    : QWidget(parent),
      vendor(vendor),
      sessionControl(sessionControl),
      dataRepository(dataRepository),
      bookingControl(bookingControl),
      waitlistControl(waitlistControl)
{
    buildUI();
    refreshVendorInfo();
    clearDashboardData();

    loadCompliance();

    QScreen* screen = QGuiApplication::primaryScreen();
    if (screen) {
        QRect screenGeometry = screen->availableGeometry();
        move(screenGeometry.center() - rect().center());
    }

    loadVendorNotifications();
    loadWaitlistPositions();

    loadVendorBookings();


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
    leftLayout->addWidget(logoutButton);
    leftLayout->addStretch();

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

    auto adjustComplianceHeight = [this]() {
        int height = complianceTable->horizontalHeader()->height() + 10;

        for (int i = 0; i < complianceTable->rowCount(); ++i) {
            height += complianceTable->rowHeight(i);
        }

        complianceTable->setMinimumHeight(height);
    };

    connect(complianceTable->model(), &QAbstractItemModel::rowsInserted, this, adjustComplianceHeight);
    connect(complianceTable->model(), &QAbstractItemModel::rowsRemoved, this, adjustComplianceHeight);

    complianceLayout->addWidget(complianceTable);
    complianceBox->setLayout(complianceLayout);
    mainLayout->addWidget(complianceBox);


    // Bookings
    QGroupBox* bookingsBox = new QGroupBox("Upcoming Stall Bookings");
    styleGroupBox(bookingsBox);

    QVBoxLayout* bookingsLayout = new QVBoxLayout();

    bookingsTable = new QTableWidget();
    //bookingsTable->setMinimumHeight(100);

    auto adjustHeight = [this]() {
        int height = bookingsTable->horizontalHeader()->height() + 10;

        for (int i = 0; i < bookingsTable->rowCount(); ++i) {
            height += bookingsTable->rowHeight(i);
        }

        bookingsTable->setMinimumHeight(height);
    };

    connect(bookingsTable->model(), &QAbstractItemModel::rowsInserted, this, adjustHeight);
    connect(bookingsTable->model(), &QAbstractItemModel::rowsRemoved, this, adjustHeight);

    bookingsTable->setColumnCount(3);
    bookingsTable->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    bookingsTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    bookingsTable->setHorizontalHeaderLabels(
        QStringList() << "Market Date"
                      << "Payment Status"
                      << "Booking Confirmation Details"
    );
    styleTable(bookingsTable);

    bookingsLayout->addWidget(bookingsTable, 1);
    bookingsBox->setLayout(bookingsLayout);
    mainLayout->addWidget(bookingsBox, 1);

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

    auto adjustWaitlistHeight = [this]() {
        int height = waitlistTable->horizontalHeader()->height() + 10;

        for (int i = 0; i < waitlistTable->rowCount(); ++i) {
            height += waitlistTable->rowHeight(i);
        }

        waitlistTable->setMinimumHeight(height);
    };

    connect(waitlistTable->model(), &QAbstractItemModel::rowsInserted, this, adjustWaitlistHeight);
    connect(waitlistTable->model(), &QAbstractItemModel::rowsRemoved, this, adjustWaitlistHeight);

    waitlistLayout->addWidget(waitlistTable);
    waitlistBox->setLayout(waitlistLayout);
    mainLayout->addWidget(waitlistBox);

    // Notifications
    QGroupBox* notificationsBox = new QGroupBox("System Notifications");
    styleGroupBox(notificationsBox);

    QVBoxLayout* notificationsLayout = new QVBoxLayout();

    notificationsList = new QListWidget();
    auto adjustNotificationsHeight = [this]() {
        int height = 10;

        for (int i = 0; i < notificationsList->count(); ++i) {
            height += notificationsList->sizeHintForRow(i);
        }

        notificationsList->setMinimumHeight(height + 10);
    };

    connect(notificationsList->model(), &QAbstractItemModel::rowsInserted, this, adjustNotificationsHeight);
    connect(notificationsList->model(), &QAbstractItemModel::rowsRemoved, this, adjustNotificationsHeight);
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

void DashboardView::removeBookingRow(const QString& marketDate)
{
    for (int row = 0; row < bookingsTable->rowCount(); ++row) {
        
        // Grab the item sitting in Column 0 (which is the Market Date column)
        QTableWidgetItem* dateItem = bookingsTable->item(row, 0);

        //  make sure the row isn't empty, then check if the date matches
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
    if (!vendor || !dataRepository) return;

    notificationsList->clear();

    // Get vendor-specific notifications
    QList<Notification> vendorNotes = dataRepository->getNotifications(vendor->getUsername());

    // Get global notifications
    QList<Notification> globalNotes = dataRepository->getGlobalNotifications();

    // merge them
    QList<Notification> all = vendorNotes;
    all.append(globalNotes);

    // sort newest first
    std::sort(all.begin(), all.end(),
              [](const Notification& a, const Notification& b) {
                  return a.getSentAt() > b.getSentAt();
              });

    // render
    for (const Notification& n : all) {
        QString prefix = "[" + n.categoryToString() + "] ";
        QString time   = n.getSentAt().toString("yyyy-MM-dd hh:mm");
        notificationsList->addItem(time + " — " + prefix + n.getMessage());
    }
}

void DashboardView::clearDashboardData()
{
    complianceTable->setRowCount(0);
    bookingsTable->setRowCount(0);
    waitlistTable->setRowCount(0);
    notificationsList->clear();
}

void DashboardView::loadCompliance()
{
    if (!vendor) return;

    complianceTable->setRowCount(0);

    ComplianceDocument* doc = vendor->getCompliance();

    if (!doc) return;

    QDate expiry = QDate::fromString(doc->getExpiryDate(), "yyyy-MM-dd");
    QString status = doc->isExpired() ? "Expired" : "Valid";

    addComplianceDocumentRow(
        doc->getType(),
        doc->getDocumentNumber(),
        doc->getDetails(),
        expiry,
        status
    );
}

void DashboardView::onBookStallClicked()
{
    MarketScheduleView* marketScheduleView = new MarketScheduleView(vendor, sessionControl, dataRepository, bookingControl, waitlistControl);
    marketScheduleView->setAttribute(Qt::WA_DeleteOnClose);

    connect(marketScheduleView, &MarketScheduleView::bookingSuccessful, 
        this, &DashboardView::addBookingRow);
    // connect(marketScheduleView, &MarketScheduleView::bookingSuccessful, 
    //     this, &DashboardView::loadVendorNotifications);
    
    connect(marketScheduleView, &MarketScheduleView::cancelBooking,
        this, &DashboardView::removeBookingRow);
    // connect(marketScheduleView, &MarketScheduleView::cancelBooking, 
    //     this, &DashboardView::loadVendorNotifications);
    
    connect(marketScheduleView, &MarketScheduleView::backRequested, 
        this, &DashboardView::show);
    connect(marketScheduleView, &MarketScheduleView::backRequested, 
        this, &DashboardView::loadVendorNotifications);

    connect(marketScheduleView, &MarketScheduleView::vendorJoinedWaitlist,
        this, &DashboardView::onWaitlistJoined);
    connect(marketScheduleView, &MarketScheduleView::vendorOptedOutWaitlist,
        this, &DashboardView::onWaitlistOptedOut);
    marketScheduleView->showMaximized();
    this->hide();
}

void DashboardView::onLogoutClicked()
{
    if (sessionControl != nullptr) {
        sessionControl->logout();
    }

    MainWindow* loginWindow = new MainWindow(sessionControl, dataRepository, bookingControl, waitlistControl);
    loginWindow->setAttribute(Qt::WA_DeleteOnClose);
    loginWindow->showMaximized();

    this->close();
}


void DashboardView::loadWaitlistPositions()
{
    if (!vendor || !dataRepository || !dataRepository->getSchedule() || !waitlistControl) return;

    for (MarketDate* date : dataRepository->getSchedule()->getMarketDates()) {
        int position = waitlistControl->getPosition(vendor, date);
        if (position != -1) {
            addWaitlistRow(date->getDate(), position);
        }
    }
}


void DashboardView::onWaitlistJoined(const QString& marketDate, int position)
{
    addWaitlistRow(marketDate, position);
    loadVendorNotifications();   // refresh notifications panel
}

void DashboardView::onWaitlistOptedOut(const QString& marketDate)
{
    // find and remove the row matching this date
    for (int i = 0; i < waitlistTable->rowCount(); i++) {
        if (waitlistTable->item(i, 0)->text() == marketDate) {
            waitlistTable->removeRow(i);
            break;
        }
    }
    loadVendorNotifications();
}

void DashboardView::loadVendorBookings() {
    if (!vendor || !dataRepository || !dataRepository->getSchedule()) {
        return; 
    }

    QList<MarketDate*> allDates = dataRepository->getSchedule()->getMarketDates();

    for (MarketDate* date : allDates) {
        Stall* vendorStall = dataRepository->getVendorStall(vendor->getCategory(), vendor->getBusinessName(), *date);
        // check if the logged-in vendor owns a stall on this date
        if (vendorStall != nullptr) {
            QString timeString = vendorStall->getBookingTime();
            // if they do, add it to the table
            addBookingRow(date->getDate(), "Accepted", "Booked at: "+timeString);
        }
    }
}
