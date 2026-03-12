#include "../../headers/view/MarketScheduleView.h"
#include "../../headers/view/DashboardView.h"
#include "../../headers/control/BookingControl.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QMessageBox>
#include <iostream>

MarketScheduleView::MarketScheduleView(Vendor* vendor,
                                       SessionControl* sessionControl,
                                       DataRepository* dataRepository,
                                       BookingControl* bookingControl,
                                       QWidget *parent)
    : QWidget(parent),
      vendor(vendor),
      sessionControl(sessionControl),
      dataRepository(dataRepository),
      bookingControl(bookingControl),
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
    bool isBooked = marketDate->isVendorBooked(vendor->getCategory(), vendor->getBusinessName());
    bool isDateAvailable = marketDate->isStallSpotsAvailable(vendor->getCategory());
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
    if (isBooked) {
        bookingStatusLabel->setText("Current Booking Status: Booked");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;");
        
        bookButton->setText("Cancel");
        bookButton->setStyleSheet("background-color: #DC2626; color: white; border-radius: 10px; font-weight: bold;");
    
    } else if (!isDateAvailable) {
        bookingStatusLabel->setText("Current Booking Status: Full");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;");
        
        bookButton->setText("Full");
        bookButton->setStyleSheet("background-color: #DC2626; color: white; border-radius: 10px; font-weight: bold;");
    }
    else {
        // Set the standard "Not Booked" state
        bookingStatusLabel->setText("Current Booking Status: Not Booked");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #6D28D9; font-weight: bold;");
    }

    connect(bookButton, &QPushButton::clicked, this, [=]() {

        if (vendor == nullptr || marketDate == nullptr) {
            QMessageBox::critical(this, "Error", "Missing user or date information.");
            return;
        }

        BookingControl controller;
        bool isBooked = marketDate->isVendorBooked(vendor->getCategory(), vendor->getBusinessName());
       
        if (isBooked) {
            //cancel logic
            int cancelStatus = (int)controller.cancelStall(*vendor, *marketDate); 

            if (cancelStatus == 0) { // Success
                QMessageBox::information(this, "Cancelled", "Your stall booking has been cancelled.");
                
                // Flip UI back to Bookable State
                bookingStatusLabel->setText("Current Booking Status: Not Booked");
                bookingStatusLabel->setStyleSheet("font-size: 14px; color: #6D28D9; font-weight: bold;"); 
                
                bookButton->setText("Book Stall");
                bookButton->setStyleSheet(
                    "background-color: #6D28D9; color: white; border-radius: 10px; font-weight: bold;"
                );

                //  UPDATE STALL COUNT LABELS 
                foodLabel->setText("Food Stalls Available: " + QString::number(marketDate->getFoodSpotsAvailable()));
                artisanLabel->setText("Artisan Stalls Available: " + QString::number(marketDate->getArtisanSpotsAvailable()));
                
                emit cancelBooking(marketDate->getDate(), "Pending", "random details?");
            } else {
                QMessageBox::critical(this, "Error", "Could not cancel the booking.");
            }
        } else if (!isDateAvailable) {
            //join waitlist
            std::cout<<"join waitlist"<<std::endl;
        } else {
            //booking logic
            int status = (int)controller.bookStall(*vendor, *marketDate); 

            if (status == 0) { // SUCCESS
                // Pop up success alert
                QMessageBox::information(this, "Success", "Your stall was successfully booked!");
                
                // Update the card UI so they know they booked it
                bookingStatusLabel->setText("Current Booking Status: Booked");
                bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;"); // Green text
                
                bookButton->setText("Cancel");
                bookButton->setStyleSheet("background-color: #DC2626; color: white; border-radius: 10px; font-weight: bold;");

                QString timeString = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm AP");
                emit bookingSuccessful(marketDate->getDate(), "Pending", "Booked at: " + timeString);

            } else if (status == 1) { // STALLS_ARE_FULL
                QMessageBox::warning(this, "Booking Failed", "Sorry, no stalls of your category are available on this date.");
            } else if (status == 2) { // BAD_DOCUMENTATION
                QMessageBox::warning(this, "Booking Failed", "Your compliance documentation is incomplete or expired.");
            } else {
                QMessageBox::critical(this, "Error", "An unknown error occurred while booking.");
            }
        }

    });

    cardLayout->addLayout(infoLayout, 1);
    cardLayout->addWidget(bookButton, 0, Qt::AlignCenter);

    return card;
}

void MarketScheduleView::onBackToDashboardClicked()
{
    // DashboardView* dashboardView = new DashboardView(vendor, sessionControl, dataRepository);
    emit backRequested();
    // dashboardView->show();
    this->close();
}
