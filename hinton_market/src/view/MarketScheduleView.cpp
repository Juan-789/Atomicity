#include "../../headers/view/MarketScheduleView.h"
#include "../../headers/view/DashboardView.h"

#include "bookingscreen.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QMessageBox>

MarketScheduleView::MarketScheduleView(Vendor* vendor,
                                       SessionControl* sessionControl,
                                       DataRepository* dataRepository,
                                       QWidget *parent)
    : QWidget(parent),
      vendor(vendor),
      sessionControl(sessionControl),
      dataRepository(dataRepository),
      cardsLayout(nullptr)
{
    buildUI();
    loadMarketDates();
}

void MarketScheduleView::buildUI()
{
    setWindowTitle("Browse Market Dates");
    setMinimumSize(900, 600);
    setStyleSheet("background-color: #F5F3FF;");

    QVBoxLayout* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(30, 25, 30, 25);
    rootLayout->setSpacing(20);

    QLabel* titleLabel = new QLabel("Available Market Dates");
    titleLabel->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        "color: #3730A3;"
    );

    QLabel* subtitleLabel = new QLabel("Browse the next four market dates and choose where to book your stall.");
    subtitleLabel->setStyleSheet(
        "font-size: 14px;"
        "color: #6B7280;"
    );

    rootLayout->addWidget(titleLabel);
    rootLayout->addWidget(subtitleLabel);

    QPushButton* backButton = new QPushButton("Back to Dashboard");
    backButton->setFixedSize(180, 40);
    backButton->setStyleSheet(
        "QPushButton {"
        "   background-color: white;"
        "   color: #6D28D9;"
        "   border: 2px solid #DDD6FE;"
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

    connect(backButton, &QPushButton::clicked, this, &MarketScheduleView::onBackToDashboardClicked);

    rootLayout->addWidget(backButton, 0, Qt::AlignLeft);

    QScrollArea* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* scrollContent = new QWidget();
    cardsLayout = new QVBoxLayout(scrollContent);
    cardsLayout->setSpacing(18);
    cardsLayout->setContentsMargins(5, 5, 5, 5);

    scrollArea->setWidget(scrollContent);
    rootLayout->addWidget(scrollArea);
}

void MarketScheduleView::loadMarketDates()
{
    if (dataRepository == nullptr || dataRepository->getSchedule() == nullptr) {
        QMessageBox::warning(this, "Error", "Market schedule data is not available.");
        return;
    }

    QVector<MarketDate*> dates = dataRepository->getSchedule()->getMarketDates();

    for (MarketDate* marketDate : dates) {
        cardsLayout->addWidget(createDateCard(marketDate));
    }

    cardsLayout->addStretch();
}

QWidget* MarketScheduleView::createDateCard(MarketDate* marketDate)
{
    QFrame* card = new QFrame();
    card->setStyleSheet(
        "QFrame {"
        "   background-color: white;"
        "   border-radius: 16px;"
        "}"
    );

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(18);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 25));
    card->setGraphicsEffect(shadow);

    QHBoxLayout* cardLayout = new QHBoxLayout(card);
    cardLayout->setContentsMargins(24, 20, 24, 20);
    cardLayout->setSpacing(20);

    QVBoxLayout* infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(8);

    QLabel* dateLabel = new QLabel("Market Date: " + marketDate->getDate());
    dateLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "color: #111827;"
    );

    QLabel* foodLabel = new QLabel("Food Stalls Available: " + QString::number(marketDate->getFoodSpotsAvailable()));
    foodLabel->setStyleSheet(
        "font-size: 14px;"
        "color: #374151;"
    );

    QLabel* artisanLabel = new QLabel("Artisan Stalls Available: " + QString::number(marketDate->getArtisanSpotsAvailable()));
    artisanLabel->setStyleSheet(
        "font-size: 14px;"
        "color: #374151;"
    );

    QLabel* bookingStatusLabel = new QLabel("Current Booking Status: Not Booked");
    bookingStatusLabel->setStyleSheet(
        "font-size: 14px;"
        "color: #6D28D9;"
        "font-weight: bold;"
    );

    infoLayout->addWidget(dateLabel);
    infoLayout->addWidget(foodLabel);
    infoLayout->addWidget(artisanLabel);
    infoLayout->addWidget(bookingStatusLabel);

    QPushButton* bookButton = new QPushButton("Book Stall");
    bookButton->setFixedSize(160, 42);
    bookButton->setStyleSheet(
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

    connect(bookButton, &QPushButton::clicked, this, [=]() {
        BookingScreen* bookingScreen = new BookingScreen();
        bookingScreen->setBookingContext(vendor, marketDate);
        bookingScreen->show();
        this->close();
    });

    cardLayout->addLayout(infoLayout, 1);
    cardLayout->addWidget(bookButton, 0, Qt::AlignCenter);

    return card;
}

void MarketScheduleView::onBackToDashboardClicked()
{
    DashboardView* dashboardView = new DashboardView(vendor, sessionControl, dataRepository);
    dashboardView->show();
    this->close();
}