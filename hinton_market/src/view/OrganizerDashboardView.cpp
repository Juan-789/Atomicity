#include "../../headers/view/OrganizerDashboardView.h"
#include "mainwindow.h"

#include <QSignalBlocker>
#include <algorithm>

OrganizerDashboardView::OrganizerDashboardView(SessionControl* sessionControl,
                                               DataRepository* dataRepository,
                                               BookingControl* bookingControl,
                                               WaitlistControl* waitlistControl,
                                               QWidget* parent)
    : QWidget(parent),
      sessionControl(sessionControl),
      dataRepository(dataRepository),
      bookingControl(bookingControl),
      waitlistControl(waitlistControl),
      selectedVendor(nullptr),
      actionActorName("Organizer"),
      logoutButton(nullptr),
      bookForVendorButton(nullptr),
      cancelForVendorButton(nullptr),
      removeWaitlistButton(nullptr),
      vendorSelector(nullptr),
      marketDateSelector(nullptr),
      overviewDateSelector(nullptr),
      sideTitleLabel(nullptr),
      headerLabel(nullptr),
      subHeaderLabel(nullptr),
      businessNameValue(nullptr),
      ownerNameValue(nullptr),
      emailValue(nullptr),
      phoneValue(nullptr),
      addressValue(nullptr),
      categoryValue(nullptr),
      complianceTable(nullptr),
      bookingsTable(nullptr),
      waitlistTable(nullptr),
      bookedVendorsByDateTable(nullptr),
      waitlistByDateTable(nullptr),
      notificationsList(nullptr)
{
    buildUI();

    setDashboardBranding("Organizer",
                         "Market Organizer Dashboard",
                         "Book stalls, cancel bookings, and manage waitlists on behalf of vendors.",
                         "Organizer");

    loadVendors();
    loadOverviewDates();

}

QString OrganizerDashboardView::categoryToString(Vendor* vendor) const
{
    if (!vendor) return "-";

    if (vendor->getCategory() == VendorCategory::Food) return "Food";
    if (vendor->getCategory() == VendorCategory::Artisan) return "Artisan";

    return "-";
}

QString OrganizerDashboardView::categoryToString(VendorCategory category) const
{
    if (category == VendorCategory::Food) return "Food";
    if (category == VendorCategory::Artisan) return "Artisan";
    return "-";
}

void OrganizerDashboardView::setDashboardBranding(const QString& sidePanelTitle,
                                                  const QString& mainHeaderTitle,
                                                  const QString& mainHeaderSubtitle,
                                                  const QString& actorName)
{
    if (sideTitleLabel) {
        sideTitleLabel->setText(sidePanelTitle);
    }

    if (headerLabel) {
        headerLabel->setText(mainHeaderTitle);
    }

    if (subHeaderLabel) {
        subHeaderLabel->setText(mainHeaderSubtitle);
    }

    actionActorName = actorName;
    setWindowTitle(mainHeaderTitle);
}

void OrganizerDashboardView::buildUI()
{
    setWindowTitle("Organizer Dashboard");

    QHBoxLayout* rootLayout = new QHBoxLayout(this);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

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

    QLabel* logoLabel = new QLabel("✦ Atomicity ✦", leftPanel);
    logoLabel->setStyleSheet(
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "letter-spacing: 2px;"
    );

    sideTitleLabel = new QLabel("Organizer", leftPanel);
    sideTitleLabel->setStyleSheet(
        "color: white;"
        "font-size: 28px;"
        "font-weight: bold;"
    );

    QLabel* subtitleLabel = new QLabel("Manage vendors, bookings, waitlists, and compliance", leftPanel);
    subtitleLabel->setWordWrap(true);
    subtitleLabel->setStyleSheet(
        "color: rgba(255,255,255,0.80);"
        "font-size: 13px;"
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
        "QPushButton:hover { background-color: #F5F3FF; }"
        "QPushButton:pressed { background-color: #EDE9FE; }"
    );

    connect(logoutButton, &QPushButton::clicked,
            this, &OrganizerDashboardView::onLogoutClicked);

    leftLayout->addWidget(logoLabel);
    leftLayout->addSpacing(10);
    leftLayout->addWidget(sideTitleLabel);
    leftLayout->addWidget(subtitleLabel);
    leftLayout->addSpacing(25);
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

    headerLabel = new QLabel("Market Organizer Dashboard");
    headerLabel->setStyleSheet(
        "font-size: 24px;"
        "font-weight: bold;"
        "color: #3730A3;"
    );

    subHeaderLabel = new QLabel("Book stalls, cancel bookings, and manage waitlists on behalf of vendors.");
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
        table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);
    };

    const QString valueStyle = "color: #111827; font-size: 13px;";

    QString comboStyle =
        "QComboBox {"
        "   background-color: white;"
        "   color: #111827;"
        "   border: 1px solid #E5E7EB;"
        "   border-radius: 10px;"
        "   padding: 6px 12px;"
        "}"
        "QComboBox::drop-down {"
        "   border: none;"
        "   width: 24px;"
        "}"
        "QComboBox QAbstractItemView {"
        "   background-color: white;"
        "   color: #111827;"
        "   border: 1px solid #E5E7EB;"
        "   selection-background-color: #EDE9FE;"
        "   selection-color: #111827;"
        "}";

    QGroupBox* vendorSelectionBox = new QGroupBox("Select Vendor and Market Date");
    styleGroupBox(vendorSelectionBox);

    QFormLayout* selectionLayout = new QFormLayout();
    selectionLayout->setContentsMargins(18, 18, 18, 18);
    selectionLayout->setSpacing(10);

    vendorSelector = new QComboBox();
    marketDateSelector = new QComboBox();

    vendorSelector->setMinimumHeight(42);
    marketDateSelector->setMinimumHeight(42);

    vendorSelector->setStyleSheet(comboStyle);
    marketDateSelector->setStyleSheet(comboStyle);

    selectionLayout->addRow("Select Vendor:", vendorSelector);
    selectionLayout->addRow("Select Market Date:", marketDateSelector);

    bookForVendorButton = new QPushButton("Book Stall");
    cancelForVendorButton = new QPushButton("Cancel Booking");
    removeWaitlistButton = new QPushButton("Remove From Waitlist");

    bookForVendorButton->setMinimumHeight(40);
    cancelForVendorButton->setMinimumHeight(40);
    removeWaitlistButton->setMinimumHeight(40);

    bookForVendorButton->setStyleSheet(
        "QPushButton { background-color: #6D28D9; color: white; border-radius: 10px; font-weight: bold; padding: 10px 14px; }"
        "QPushButton:hover { background-color: #5B21B6; }"
    );

    cancelForVendorButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #DC2626;"
        "   color: white;"
        "   border-radius: 10px;"
        "   font-weight: bold;"
        "   padding: 10px 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #B91C1C;"
        "}"
        "QPushButton:disabled {"
        "   background-color: #D1D5DB;"
        "   color: #6B7280;"
        "}"
    );

    removeWaitlistButton->setStyleSheet(
        "QPushButton { background-color: #F87171; color: white; border-radius: 10px; font-weight: bold; padding: 10px 14px; }"
        "QPushButton:hover { background-color: #EF4444; }"
    );

    QHBoxLayout* actionButtonsLayout = new QHBoxLayout();
    actionButtonsLayout->addWidget(bookForVendorButton);
    actionButtonsLayout->addWidget(cancelForVendorButton);
    actionButtonsLayout->addWidget(removeWaitlistButton);

    QVBoxLayout* vendorSelectionOuterLayout = new QVBoxLayout();
    vendorSelectionOuterLayout->addLayout(selectionLayout);
    vendorSelectionOuterLayout->addLayout(actionButtonsLayout);

    vendorSelectionBox->setLayout(vendorSelectionOuterLayout);
    mainLayout->addWidget(vendorSelectionBox);

    QGroupBox* businessInfoBox = new QGroupBox("Selected Vendor Information");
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

    QGroupBox* complianceBox = new QGroupBox("Compliance Documentation");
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

    QGroupBox* bookingsBox = new QGroupBox("Vendor Bookings");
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

    QGroupBox* waitlistBox = new QGroupBox("Vendor Waitlist Positions");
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

    QGroupBox* notificationsBox = new QGroupBox("Vendor Notifications");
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
    notificationsList->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    notificationsLayout->addWidget(notificationsList);
    notificationsBox->setLayout(notificationsLayout);
    mainLayout->addWidget(notificationsBox);

    QGroupBox* overviewBox = new QGroupBox("Market Date Overview");
    styleGroupBox(overviewBox);

    QVBoxLayout* overviewLayout = new QVBoxLayout();
    overviewLayout->setContentsMargins(18, 18, 18, 18);
    overviewLayout->setSpacing(12);

    QFormLayout* overviewSelectionLayout = new QFormLayout();
    overviewSelectionLayout->setSpacing(10);

    overviewDateSelector = new QComboBox();
    overviewDateSelector->setMinimumHeight(42);
    overviewDateSelector->setStyleSheet(comboStyle);

    overviewSelectionLayout->addRow("Select Overview Date:", overviewDateSelector);
    overviewLayout->addLayout(overviewSelectionLayout);

    QLabel* bookedLabel = new QLabel("Booked Vendors for Selected Date");
    bookedLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: bold;"
        "color: #374151;"
    );
    overviewLayout->addWidget(bookedLabel);

    bookedVendorsByDateTable = new QTableWidget();
    bookedVendorsByDateTable->setColumnCount(4);
    bookedVendorsByDateTable->setHorizontalHeaderLabels(
        QStringList() << "Business Name"
                      << "Owner Name"
                      << "Category"
                      << "Booking Time"
    );
    styleTable(bookedVendorsByDateTable);
    bookedVendorsByDateTable->setMinimumHeight(180);
    bookedVendorsByDateTable->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    overviewLayout->addWidget(bookedVendorsByDateTable);

    QLabel* waitlistDateLabel = new QLabel("Waitlist for Selected Date");
    waitlistDateLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: bold;"
        "color: #374151;"
    );
    overviewLayout->addWidget(waitlistDateLabel);

    waitlistByDateTable = new QTableWidget();
    waitlistByDateTable->setColumnCount(5);
    waitlistByDateTable->setHorizontalHeaderLabels(
        QStringList() << "Queue Position"
                      << "Business Name"
                      << "Owner Name"
                      << "Category"
                      << "Username"
    );
    styleTable(waitlistByDateTable);
    waitlistByDateTable->setMinimumHeight(180);
    waitlistByDateTable->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    overviewLayout->addWidget(waitlistByDateTable);

    overviewBox->setLayout(overviewLayout);
    mainLayout->addWidget(overviewBox);

    auto adjustComplianceHeight = [this]() {
        if (!complianceTable) return;

        complianceTable->resizeRowsToContents();
        int height = complianceTable->horizontalHeader()->height() + 10;
        for (int i = 0; i < complianceTable->rowCount(); ++i) {
            height += complianceTable->rowHeight(i);
        }

        complianceTable->setMinimumHeight(height);
        complianceTable->setMaximumHeight(height);
    };

    auto adjustBookingsHeight = [this]() {
        if (!bookingsTable) return;

        bookingsTable->resizeRowsToContents();
        int height = bookingsTable->horizontalHeader()->height() + 10;
        for (int i = 0; i < bookingsTable->rowCount(); ++i) {
            height += bookingsTable->rowHeight(i);
        }

        bookingsTable->setMinimumHeight(height);
        bookingsTable->setMaximumHeight(height);
    };

    auto adjustWaitlistHeight = [this]() {
        if (!waitlistTable) return;

        waitlistTable->resizeRowsToContents();
        int height = waitlistTable->horizontalHeader()->height() + 10;
        for (int i = 0; i < waitlistTable->rowCount(); ++i) {
            height += waitlistTable->rowHeight(i);
        }

        waitlistTable->setMinimumHeight(height);
        waitlistTable->setMaximumHeight(height);
    };

    auto adjustNotificationsHeight = [this]() {
        if (!notificationsList) return;

        int height = 10;
        for (int i = 0; i < notificationsList->count(); ++i) {
            height += notificationsList->sizeHintForRow(i);
        }

        notificationsList->setMinimumHeight(height + 10);
        notificationsList->setMaximumHeight(height + 10);
    };

    connect(complianceTable->model(), &QAbstractItemModel::rowsInserted,
            this, adjustComplianceHeight);
    connect(complianceTable->model(), &QAbstractItemModel::rowsRemoved,
            this, adjustComplianceHeight);

    connect(bookingsTable->model(), &QAbstractItemModel::rowsInserted,
            this, adjustBookingsHeight);
    connect(bookingsTable->model(), &QAbstractItemModel::rowsRemoved,
            this, adjustBookingsHeight);

    connect(waitlistTable->model(), &QAbstractItemModel::rowsInserted,
            this, adjustWaitlistHeight);
    connect(waitlistTable->model(), &QAbstractItemModel::rowsRemoved,
            this, adjustWaitlistHeight);

    connect(notificationsList->model(), &QAbstractItemModel::rowsInserted,
            this, adjustNotificationsHeight);
    connect(notificationsList->model(), &QAbstractItemModel::rowsRemoved,
            this, adjustNotificationsHeight);

    adjustComplianceHeight();
    adjustBookingsHeight();
    adjustWaitlistHeight();
    adjustNotificationsHeight();

    mainLayout->addStretch();

    scrollArea->setWidget(contentWidget);
    outerLayout->addWidget(scrollArea);

    rootLayout->addWidget(leftPanel);
    rootLayout->addWidget(rightPanel, 1);

    connect(vendorSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &OrganizerDashboardView::onVendorSelectionChanged);

    connect(marketDateSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &OrganizerDashboardView::onVendorSelectionChanged);

    connect(overviewDateSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &OrganizerDashboardView::onOverviewDateChanged);

    connect(bookForVendorButton, &QPushButton::clicked,
            this, &OrganizerDashboardView::onBookForVendorClicked);

    connect(cancelForVendorButton, &QPushButton::clicked,
            this, &OrganizerDashboardView::onCancelForVendorClicked);

    connect(removeWaitlistButton, &QPushButton::clicked,
            this, &OrganizerDashboardView::onRemoveWaitlistClicked);
}

void OrganizerDashboardView::loadVendors()
{
    vendorSelector->clear();
    marketDateSelector->clear();

    vendorSelector->addItem("Select Vendor");
    marketDateSelector->addItem("Select Market Date");

    if (!dataRepository || !dataRepository->getSchedule()) {
        return;
    }

    QList<Vendor*> vendors = dataRepository->getVendors();
    for (Vendor* vendor : vendors) {
        if (vendor) {
            vendorSelector->addItem(
                vendor->getBusinessName() + " (" + vendor->getName() + ")",
                QVariant::fromValue<void*>(vendor)
            );
        }
    }

    QList<MarketDate*> dates = dataRepository->getSchedule()->getMarketDates();
    for (MarketDate* date : dates) {
        if (date) {
            marketDateSelector->addItem(date->getDate());
        }
    }

    vendorSelector->setCurrentIndex(0);
    marketDateSelector->setCurrentIndex(0);

    selectedVendor = nullptr;
    clearDashboardData();
    cancelForVendorButton->setEnabled(false);
}

void OrganizerDashboardView::loadOverviewDates()
{
    if (!overviewDateSelector) return;

    overviewDateSelector->clear();
    overviewDateSelector->addItem("Select Market Date");

    if (!dataRepository || !dataRepository->getSchedule()) {
        clearMarketDateOverview();
        return;
    }

    QList<MarketDate*> dates = dataRepository->getSchedule()->getMarketDates();
    for (MarketDate* date : dates) {
        if (date) {
            overviewDateSelector->addItem(date->getDate());
        }
    }

    overviewDateSelector->setCurrentIndex(0);
    clearMarketDateOverview();
}

void OrganizerDashboardView::onVendorSelectionChanged(int)
{
    int currentVendorIndex = vendorSelector->currentIndex();
    int currentMarketDateIndex = marketDateSelector->currentIndex();

    if (currentVendorIndex <= 0) {
        selectedVendor = nullptr;

        QSignalBlocker blocker(marketDateSelector);
        marketDateSelector->setCurrentIndex(0);

        businessNameValue->setText("-");
        ownerNameValue->setText("-");
        emailValue->setText("-");
        phoneValue->setText("-");
        addressValue->setText("-");
        categoryValue->setText("-");

        clearDashboardData();
        cancelForVendorButton->setEnabled(false);
        return;
    }

    if (!dataRepository) {
        selectedVendor = nullptr;
        clearDashboardData();
        cancelForVendorButton->setEnabled(false);
        return;
    }

    QList<Vendor*> vendors = dataRepository->getVendors();
    int vendorIndex = currentVendorIndex - 1;

    if (vendorIndex < 0 || vendorIndex >= vendors.size()) {
        selectedVendor = nullptr;
        clearDashboardData();
        cancelForVendorButton->setEnabled(false);
        return;
    }

    selectedVendor = vendors[vendorIndex];
    refreshSelectedVendor();

    if (currentMarketDateIndex <= 0) {
        cancelForVendorButton->setEnabled(false);
        return;
    }

    MarketDate* marketDate = findMarketDateByString(marketDateSelector->currentText());

    if (!marketDate) {
        cancelForVendorButton->setEnabled(false);
        return;
    }

    Stall* existingStall = dataRepository->getVendorStall(
        selectedVendor->getCategory(),
        selectedVendor->getBusinessName(),
        *marketDate
    );

    cancelForVendorButton->setEnabled(existingStall != nullptr);
}

void OrganizerDashboardView::onOverviewDateChanged(int)
{
    refreshMarketDateOverview();
}

void OrganizerDashboardView::refreshSelectedVendor()
{
    if (!selectedVendor) {
        businessNameValue->setText("-");
        ownerNameValue->setText("-");
        emailValue->setText("-");
        phoneValue->setText("-");
        addressValue->setText("-");
        categoryValue->setText("-");
        clearDashboardData();
        return;
    }

    businessNameValue->setText(selectedVendor->getBusinessName());
    ownerNameValue->setText(selectedVendor->getName());
    emailValue->setText(selectedVendor->getEmail());
    phoneValue->setText(selectedVendor->getPhone());
    addressValue->setText(selectedVendor->getMailingAddress());
    categoryValue->setText(categoryToString(selectedVendor));

    clearDashboardData();
    loadCompliance();
    loadVendorBookings();
    loadWaitlistPositions();
    loadVendorNotifications();

    QMetaObject::invokeMethod(this, [this]() {
        if (complianceTable) {
            complianceTable->resizeRowsToContents();
            int height = complianceTable->horizontalHeader()->height() + 10;
            for (int i = 0; i < complianceTable->rowCount(); ++i) {
                height += complianceTable->rowHeight(i);
            }
            complianceTable->setMinimumHeight(height);
            complianceTable->setMaximumHeight(height);
        }

        if (bookingsTable) {
            bookingsTable->resizeRowsToContents();
            int height = bookingsTable->horizontalHeader()->height() + 10;
            for (int i = 0; i < bookingsTable->rowCount(); ++i) {
                height += bookingsTable->rowHeight(i);
            }
            bookingsTable->setMinimumHeight(height);
            bookingsTable->setMaximumHeight(height);
        }

        if (waitlistTable) {
            waitlistTable->resizeRowsToContents();
            int height = waitlistTable->horizontalHeader()->height() + 10;
            for (int i = 0; i < waitlistTable->rowCount(); ++i) {
                height += waitlistTable->rowHeight(i);
            }
            waitlistTable->setMinimumHeight(height);
            waitlistTable->setMaximumHeight(height);
        }

        if (notificationsList) {
            int height = 10;
            for (int i = 0; i < notificationsList->count(); ++i) {
                height += notificationsList->sizeHintForRow(i);
            }
            notificationsList->setMinimumHeight(height + 10);
            notificationsList->setMaximumHeight(height + 10);
        }
    }, Qt::QueuedConnection);
}

void OrganizerDashboardView::refreshMarketDateOverview()
{
    clearMarketDateOverview();

    if (!overviewDateSelector || overviewDateSelector->currentIndex() <= 0) {
        return;
    }

    QString selectedDate = overviewDateSelector->currentText();
    MarketDate* marketDate = findMarketDateByString(selectedDate);

    if (!marketDate || !dataRepository) {
        return;
    }

    loadBookedVendorsForDate(marketDate);
    loadWaitlistForDate(selectedDate);
}

void OrganizerDashboardView::clearDashboardData()
{
    complianceTable->setRowCount(0);
    bookingsTable->setRowCount(0);
    waitlistTable->setRowCount(0);
    notificationsList->clear();
}

void OrganizerDashboardView::clearMarketDateOverview()
{
    if (bookedVendorsByDateTable) {
        bookedVendorsByDateTable->setRowCount(0);
    }

    if (waitlistByDateTable) {
        waitlistByDateTable->setRowCount(0);
    }
}

void OrganizerDashboardView::loadCompliance()
{
    if (!selectedVendor) return;

    ComplianceDocument* doc = selectedVendor->getCompliance();
    if (!doc) return;

    QDate expiry = QDate::fromString(doc->getExpiryDate(), "yyyy-MM-dd");
    QString status = doc->isExpired() ? "Expired" : "Valid";

    int row = complianceTable->rowCount();
    complianceTable->insertRow(row);
    complianceTable->setItem(row, 0, new QTableWidgetItem(doc->getType()));
    complianceTable->setItem(row, 1, new QTableWidgetItem(doc->getDocumentNumber()));
    complianceTable->setItem(row, 2, new QTableWidgetItem(doc->getDetails()));
    complianceTable->setItem(row, 3, new QTableWidgetItem(expiry.toString("yyyy-MM-dd")));
    complianceTable->setItem(row, 4, new QTableWidgetItem(status));
}


void OrganizerDashboardView::loadVendorBookings()
{
    if (!selectedVendor || !dataRepository || !dataRepository->getSchedule()) {
        return;
    }

    QList<MarketDate*> allDates = dataRepository->getSchedule()->getMarketDates();

    for (MarketDate* date : allDates) {
        if (!date) continue;

        Stall* vendorStall = dataRepository->getVendorStall(
            selectedVendor->getCategory(),
            selectedVendor->getBusinessName(),
            *date
        );

        if (vendorStall != nullptr) {
            int row = bookingsTable->rowCount();
            bookingsTable->insertRow(row);
            bookingsTable->setItem(row, 0, new QTableWidgetItem(date->getDate()));
            bookingsTable->setItem(row, 1, new QTableWidgetItem("Accepted"));
            bookingsTable->setItem(row, 2, new QTableWidgetItem("Booked at: " + vendorStall->getBookingTime()));
        }
    }
}

void OrganizerDashboardView::loadWaitlistPositions()
{
    if (!selectedVendor || !dataRepository || !dataRepository->getSchedule()) return;
    if (!waitlistControl) return;

    for (MarketDate* date : dataRepository->getSchedule()->getMarketDates()) {
        int position = waitlistControl->getPosition(selectedVendor, date);

        if (position != -1) {
            int row = waitlistTable->rowCount();
            waitlistTable->insertRow(row);
            waitlistTable->setItem(row, 0, new QTableWidgetItem(date->getDate()));
            waitlistTable->setItem(row, 1, new QTableWidgetItem(QString::number(position)));
        }
    }
}

void OrganizerDashboardView::loadVendorNotifications()
{
    if (!selectedVendor || !dataRepository || !sessionControl) return;

    User* currentActor = sessionControl->getCurrentUser();
    if (!currentActor) return;

    notificationsList->clear();

    QString actorUsername = currentActor->getUsername();
    QList<Notification> personalNotes =
        dataRepository->getNotificationsForVendorFromSender(selectedVendor->getUsername(), actorUsername);

    QList<Notification> globalNotes = dataRepository->getGlobalNotifications();

    QList<Notification> all = globalNotes;
    all.append(personalNotes);

    std::sort(all.begin(), all.end(),
              [](const Notification& a, const Notification& b) {
                  return a.getSentAt() > b.getSentAt();
              });

    QString vendorLabel = selectedVendor->getBusinessName() + " (" + selectedVendor->getName() + ")";

    for (const Notification& n : all) {
        QString prefix = "[" + n.categoryToString() + "] ";
        QString time = n.getSentAt().toString("yyyy-MM-dd hh:mm");

        QString senderLabel = "System";
        if (!n.getSenderUsername().isEmpty()) {
            if (n.getSenderUsername() == actorUsername) {
                senderLabel = "You";
            } else {
                User* senderUser = dataRepository->findUserByNameOrUsername(n.getSenderUsername());
                senderLabel = senderUser ? senderUser->getName() : n.getSenderUsername();
            }
        }

        QString context;
        if (n.getCategory() == NotificationCategory::Global) {
            context = "Sent by " + senderLabel + " to all users";
        } else {
            context = "Sent by " + senderLabel + " to " + vendorLabel;
        }

        notificationsList->addItem(time + " — " + prefix + context + ": " + n.getMessage());
    }
}

void OrganizerDashboardView::loadBookedVendorsForDate(MarketDate* marketDate)
{
    if (!marketDate || !dataRepository || !bookedVendorsByDateTable) {
        return;
    }

    const QList<Stall*>& foodStalls = dataRepository->getFoodStalls(*marketDate);
    const QList<Stall*>& artisanStalls = dataRepository->getArtisanStalls(*marketDate);

    auto addStallRow = [this](Stall* stall, const QString& categoryText) {
        if (!stall || !bookedVendorsByDateTable) return;

        Vendor* vendor = findVendorByBusinessName(stall->getVendor());
        QString ownerName = vendor ? vendor->getName() : "-";

        int row = bookedVendorsByDateTable->rowCount();
        bookedVendorsByDateTable->insertRow(row);
        bookedVendorsByDateTable->setItem(row, 0, new QTableWidgetItem(stall->getVendor()));
        bookedVendorsByDateTable->setItem(row, 1, new QTableWidgetItem(ownerName));
        bookedVendorsByDateTable->setItem(row, 2, new QTableWidgetItem(categoryText));
        bookedVendorsByDateTable->setItem(row, 3, new QTableWidgetItem(stall->getBookingTime()));
    };

    for (Stall* stall : foodStalls) {
        addStallRow(stall, "Food");
    }

    for (Stall* stall : artisanStalls) {
        addStallRow(stall, "Artisan");
    }
}

void OrganizerDashboardView::loadWaitlistForDate(const QString& marketDateString)
{
    if (!dataRepository || !waitlistByDateTable) {
        return;
    }

    QList<WaitlistEntry> entries = dataRepository->getWaitlistEntriesForDate(marketDateString);

    for (int i = 0; i < entries.size(); ++i) {
        const WaitlistEntry& entry = entries[i];
        Vendor* vendor = findVendorByUsername(entry.getVendorUsername());

        QString businessName = vendor ? vendor->getBusinessName() : "-";
        QString ownerName = vendor ? vendor->getName() : "-";
        QString categoryText = categoryToString(entry.getCategory());

        int row = waitlistByDateTable->rowCount();
        waitlistByDateTable->insertRow(row);
        waitlistByDateTable->setItem(row, 0, new QTableWidgetItem(QString::number(i + 1)));
        waitlistByDateTable->setItem(row, 1, new QTableWidgetItem(businessName));
        waitlistByDateTable->setItem(row, 2, new QTableWidgetItem(ownerName));
        waitlistByDateTable->setItem(row, 3, new QTableWidgetItem(categoryText));
        waitlistByDateTable->setItem(row, 4, new QTableWidgetItem(entry.getVendorUsername()));
    }
}

Vendor* OrganizerDashboardView::findVendorByBusinessName(const QString& businessName) const
{
    if (!dataRepository) return nullptr;

    QList<Vendor*> vendors = dataRepository->getVendors();
    for (Vendor* vendor : vendors) {
        if (vendor && vendor->getBusinessName() == businessName) {
            return vendor;
        }
    }

    return nullptr;
}

Vendor* OrganizerDashboardView::findVendorByUsername(const QString& username) const
{
    if (!dataRepository) return nullptr;

    QList<Vendor*> vendors = dataRepository->getVendors();
    for (Vendor* vendor : vendors) {
        if (vendor && vendor->getUsername() == username) {
            return vendor;
        }
    }

    return nullptr;
}

void OrganizerDashboardView::refreshPage()
{
    if (!selectedVendor) {
        refreshMarketDateOverview();
        return;
    }

    clearDashboardData();

    loadCompliance();
    loadVendorBookings();
    loadWaitlistPositions();
    loadVendorNotifications();

    MarketDate* marketDate = findMarketDateByString(marketDateSelector->currentText());

    if (!marketDate || !dataRepository) {
        cancelForVendorButton->setEnabled(false);
        refreshMarketDateOverview();
        return;
    }

    Stall* existingStall = dataRepository->getVendorStall(
        selectedVendor->getCategory(),
        selectedVendor->getBusinessName(),
        *marketDate
    );

    cancelForVendorButton->setEnabled(existingStall != nullptr);
    refreshMarketDateOverview();
}

MarketDate* OrganizerDashboardView::findMarketDateByString(const QString& dateString) const
{
    if (!dataRepository || !dataRepository->getSchedule()) return nullptr;

    QList<MarketDate*> dates = dataRepository->getSchedule()->getMarketDates();
    for (MarketDate* date : dates) {
        if (date && date->getDate() == dateString) {
            return date;
        }
    }

    return nullptr;
}

void OrganizerDashboardView::removeBookingRow(const QString& marketDate)
{
    for (int row = 0; row < bookingsTable->rowCount(); ++row) {
        QTableWidgetItem* dateItem = bookingsTable->item(row, 0);
        if (dateItem != nullptr && dateItem->text() == marketDate) {
            bookingsTable->removeRow(row);
            break;
        }
    }
}

void OrganizerDashboardView::removeWaitlistRow(const QString& marketDate)
{
    for (int row = 0; row < waitlistTable->rowCount(); ++row) {
        QTableWidgetItem* dateItem = waitlistTable->item(row, 0);
        if (dateItem != nullptr && dateItem->text() == marketDate) {
            waitlistTable->removeRow(row);
            break;
        }
    }
}

void OrganizerDashboardView::onBookForVendorClicked()
{
    if (!selectedVendor) {
        QMessageBox::warning(this, "No Vendor Selected", "Please select a vendor first.");
        return;
    }

    MarketDate* marketDate = findMarketDateByString(marketDateSelector->currentText());
    if (!marketDate) {
        QMessageBox::warning(this, "No Market Date", "Please select a market date.");
        return;
    }

    if (!dataRepository) {
        QMessageBox::critical(this, "Error", "Data repository is unavailable.");
        return;
    }

    Stall* existingStall = dataRepository->getVendorStall(
        selectedVendor->getCategory(),
        selectedVendor->getBusinessName(),
        *marketDate
    );

    if (existingStall != nullptr) {
        QMessageBox::warning(this,
                             "Booking Already Exists",
                             "This vendor already has a stall booked for the selected market date.");
        return;
    }

    if (waitlistControl) {
        waitlistControl->optOutOfWaitlist(selectedVendor, marketDate);
    }

    int status = static_cast<int>(bookingControl->bookStall(*selectedVendor, *marketDate));

    if (status == 0) {
        dataRepository->addNotification(Notification(
            selectedVendor->getUsername(),
            actionActorName + " booked a stall for you on " + marketDate->getDate(),
            NotificationCategory::Personal,
            sessionControl->getCurrentUser()->getUsername()
        ));

        refreshPage();
        QMessageBox::information(this, "Success", "Stall booked on behalf of vendor.");
    }
    else if (status == -1) {
        QMessageBox::warning(this, "Booking Failed", "Vendor compliance is incomplete or expired.");
    }
    else if (status == -2) {
        QMessageBox::warning(this, "Booking Failed", "No stalls are available for this vendor category.");
    }
    else {
        QMessageBox::critical(this, "Error", "Unknown booking error.");
    }
}

void OrganizerDashboardView::onCancelForVendorClicked()
{
    if (!selectedVendor) {
        QMessageBox::warning(this, "No Vendor Selected", "Please select a vendor first.");
        return;
    }

    MarketDate* marketDate = findMarketDateByString(marketDateSelector->currentText());
    if (!marketDate) {
        QMessageBox::warning(this, "No Market Date", "Please select a market date.");
        return;
    }

    int status = static_cast<int>(bookingControl->cancelStall(*selectedVendor, *marketDate));

    if (status == 0) {
        dataRepository->addNotification(Notification(
            selectedVendor->getUsername(),
            actionActorName + " cancelled your stall booking for " + marketDate->getDate(),
            NotificationCategory::Personal,
            sessionControl->getCurrentUser()->getUsername()
        ));

        if (waitlistControl) {
            QList<WaitlistEntry> entries =
                waitlistControl->getWaitlistEntriesForDateAndCategory(marketDate->getDate(), selectedVendor->getCategory());

            if (!entries.isEmpty()) {
                const QString firstUsername = entries.first().getVendorUsername();
                User* user = dataRepository->findUserByNameOrUsername(firstUsername);
                Vendor* firstVendorOnWaitlist = dynamic_cast<Vendor*>(user);

                if (firstVendorOnWaitlist) {
                    QString categoryStr =
                        (selectedVendor->getCategory() == VendorCategory::Food) ? "Food" : "Artisan";

                    dataRepository->addNotification(Notification(
                        firstVendorOnWaitlist->getUsername(),
                        "A(n) " + categoryStr + " stall just opened up for " + marketDate->getDate() + ". You can now book it!",
                        NotificationCategory::System
                    ));
                }
            }
        }

        refreshPage();
        QMessageBox::information(this, "Cancelled", "Vendor booking cancelled successfully.");
    } else {
        QMessageBox::critical(this, "Error", "Could not cancel the booking.");
    }
}

void OrganizerDashboardView::onRemoveWaitlistClicked()
{
    if (!selectedVendor) {
        QMessageBox::warning(this, "No Vendor Selected", "Please select a vendor first.");
        return;
    }

    MarketDate* marketDate = findMarketDateByString(marketDateSelector->currentText());
    if (!marketDate) {
        QMessageBox::warning(this, "No Market Date", "Please select a market date.");
        return;
    }

    if (!waitlistControl) {
        QMessageBox::critical(this, "Error", "Waitlist control is unavailable.");
        return;
    }

    int result = waitlistControl->optOutOfWaitlist(selectedVendor, marketDate);

    if (result == -1) {
        QMessageBox::warning(this, "Failed", "Vendor was not removed from the waitlist.");
        return;
    }

    dataRepository->addNotification(Notification(
        selectedVendor->getUsername(),
        actionActorName + " removed you from the waitlist for " + marketDate->getDate(),
        NotificationCategory::Personal,
        sessionControl->getCurrentUser()->getUsername()
    ));

    refreshPage();
    QMessageBox::information(this, "Success", "Vendor removed from waitlist.");
}

void OrganizerDashboardView::onLogoutClicked()
{
    if (sessionControl != nullptr) {
        sessionControl->logout();
    }

    MainWindow* loginWindow = new MainWindow(sessionControl, dataRepository, bookingControl, waitlistControl);
    loginWindow->showMaximized();
    this->close();
}