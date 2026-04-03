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
#include <QScreen>
#include <QGuiApplication>
#include <QRect>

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

    QList<MarketDate*> dates = dataRepository->getSchedule()->getMarketDates();

    for (MarketDate* marketDate : dates) {
        cardsLayout->addWidget(createDateCard(marketDate));
    }

    cardsLayout->addStretch();
}

QWidget* MarketScheduleView::createDateCard(MarketDate* marketDate)
{   //before it was all the market date, so now i gotta add it as an arg/parameter
    bool isBooked = bookingControl->isVendorBooked(vendor->getCategory(), vendor->getBusinessName(), *marketDate);
    bool isDateAvailable = bookingControl->isStallSpotsAvailable(vendor->getCategory(), *marketDate);
    bool isWaitlist = waitlistControl->getWaitlistEntriesForDateAndCategory(marketDate->getDate(), vendor->getCategory()).size()>0;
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

    // --------- LEFT: info ----------------
    QVBoxLayout* infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(8);

    QLabel* dateLabel = new QLabel("Market Date: " + marketDate->getDate());
    dateLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "color: #111827;"
    );

    QLabel* foodLabel = new QLabel("Food Stalls Available: "
                                   + QString::number(bookingControl->getFoodSpotsAvailable(*marketDate)));
    foodLabel->setStyleSheet("font-size: 14px; color: #374151;");

    QLabel* artisanLabel = new QLabel("Artisan Stalls Available: "
                                      + QString::number(bookingControl->getArtisanSpotsAvailable(*marketDate)));
    artisanLabel->setStyleSheet("font-size: 14px; color: #374151;");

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

    QVBoxLayout* buttonLayout = new QVBoxLayout();
    buttonLayout->setSpacing(10);

    QPushButton* bookButton = new QPushButton("Book Stall");
    bookButton->setFixedSize(160, 42);
    
    QPushButton* waitlistButton = new QPushButton("Join Waitlist");
    waitlistButton->setFixedSize(160, 42);

    auto styleJoin = [waitlistButton]() {
        waitlistButton->setText("Join Waitlist");
        waitlistButton->setStyleSheet(
            "QPushButton { background-color: #F87171; color: white; border-radius: 10px; font-size: 14px; font-weight: bold; }"
            "QPushButton:hover { background-color: #FCA5A5; }"
            "QPushButton:pressed { background-color: #FCA5A5; }"
        );
    };

    auto styleOptOut = [waitlistButton]() {
        waitlistButton->setText("Opt Out of Waitlist");
        waitlistButton->setStyleSheet(
            "QPushButton { background-color: #DC2626; color: white; border-radius: 10px; font-size: 14px; font-weight: bold; }"
            "QPushButton:hover { background-color: #B91C1C; }"
            "QPushButton:pressed { background-color: #991B1B; }"
        );
    };

    WaitlistControl* wlControl = dataRepository->getWaitlistControl();
    int existingPosition = wlControl->getPosition(vendor, marketDate);
    bool* isInWaitlist = new bool(existingPosition != -1);

    if (*isInWaitlist) {
        styleOptOut();
    } else {
        styleJoin();
    }

    if (isBooked) {
        bookingStatusLabel->setText("Current Booking Status: Booked");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;");
        
        bookButton->setText("Cancel");
        bookButton->setStyleSheet("background-color: #DC2626; color: white; border-radius: 10px; font-weight: bold;");
        bookButton->show();
        waitlistButton->hide();

    } else if (*isInWaitlist && existingPosition == 1) {
// Vendor is in waitlist — let them opt out AND optionally book if stalls open iff they are on the front, and theres a stall availble
        bookingStatusLabel->setText("Current Booking Status: On Waitlist (Position " + QString::number(existingPosition) + ")");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #F59E0B; font-weight: bold;"); // orange for waitlist
        
        styleOptOut();
        waitlistButton->show();

        // Show both buttons if stalls are available
        if (isDateAvailable) {
            bookButton->setText("Book Now");
            bookButton->setStyleSheet(
                "QPushButton {"
                "   background-color: #6D28D9;"
                "   color: white;"
                "   border-radius: 10px;"
                "   font-size: 14px;"
                "   font-weight: bold;"
                "}"
                "QPushButton:hover { background-color: #5B21B6; }"
                "QPushButton:pressed { background-color: #4C1D95; }"
            );
            bookButton->show();
        } else {
            bookButton->hide();
        } 
    } else if (*isInWaitlist) {
        bookingStatusLabel->setText("Current Booking Status: On Waitlist (Position " + QString::number(existingPosition) + ")");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #F59E0B; font-weight: bold;"); // orange for waitlist
        
        styleOptOut();
        waitlistButton->show();

        // Show only opt out since they are not first in the waitlist and there's no space for more
        bookButton->hide();
    } else if (!isDateAvailable) {
        //make the waitlist button

        bookingStatusLabel->setText("Current Booking Status: Full");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;");
        
        bookButton->hide();
        waitlistButton->show();

    } else if (isDateAvailable && isWaitlist) { //so there is a spot available but since theres a waitlist, you can only join the waitlist
        //the waitlist exists for a reason lol
        bookingStatusLabel->setText("Current Booking Status: with space but there's a Waitlist");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #F59E0B; font-weight: bold;"); // orange for waitlist
       
        styleJoin();
        bookButton->hide();
        waitlistButton->show();
    } 
    
    else {
        // Vendor not on waitlist, stalls available -> show book
        bookingStatusLabel->setText("Current Booking Status: Not Booked");
        bookingStatusLabel->setStyleSheet("font-size: 14px; color: #6D28D9; font-weight: bold;");
        bookButton->setText("Book Stall");
        bookButton->setStyleSheet(
            "QPushButton {"
            "   background-color: #6D28D9;"
            "   color: white;"
            "   border-radius: 10px;"
            "   font-size: 14px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover { background-color: #5B21B6; }"
            "QPushButton:pressed { background-color: #4C1D95; }"
        );
        bookButton->show();
        waitlistButton->hide();
    }

    


    connect(waitlistButton, &QPushButton::clicked, this, [=]() {
        if (!*isInWaitlist) {
            // ---JOIN ---
            int added = waitlistControl->addToWaitlist(vendor, marketDate);

            if (added == 1) {
                // already on waitlist, show dialogue box
                QMessageBox::information(
                    this,
                    "Already on Waitlist",
                    "You are already on the waitlist for " + marketDate->getDate() + "."
                );
                return;
            } else if (added == 2) {
                // compliance is expired
                QMessageBox::information(
                    this,
                    "Waitlist join failed",
                    "Your compliance documentation is incomplete or expired"
                );
                return;
            }

            int position = waitlistControl->getPosition(vendor, marketDate);

            vendor->addNotification(new Notification(
                "You joined the waitlist for " + marketDate->getDate()
                + " — position " + QString::number(position),
                NotificationCategory::System
            ));

            // tell dashboard to add the row
            emit vendorJoinedWaitlist(marketDate->getDate(), position);
            
            *isInWaitlist = true;
            styleOptOut();
            int existingPosition_u = waitlistControl->getPosition(vendor, marketDate);

            bookingStatusLabel->setText("Current Booking Status: On Waitlist (Position " + QString::number(existingPosition_u) + ")");
            bookingStatusLabel->setStyleSheet("font-size: 14px; color: #F59E0B; font-weight: bold;"); // orange for waitlist

        } else {
            // ---- OPT OUT ----
            int result = wlControl->optOutOfWaitlist(vendor, marketDate);

            if (result == -1) {
                // failed - show dialogue box
                QMessageBox::warning(
                    this,
                    "Opt Out Failed",
                    "Could not opt out of waitlist for " + marketDate->getDate() + "."
                );
                return;
            }

            vendor->addNotification(new Notification(
                "You opted out of the waitlist for " + marketDate->getDate(),
                NotificationCategory::System
            ));

            // tell dashboard to remove the row ✅
            emit vendorOptedOutWaitlist(marketDate->getDate());

            *isInWaitlist = false;
            styleJoin();
            
            // Update button visibility back to normal state
            if (!isDateAvailable && isInWaitlist) { //full, but must check if a waitlist exists
                bookButton->hide();
                waitlistButton->show();
                bookingStatusLabel->setText("Current Booking Status: Full");
                // bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;");
                bookingStatusLabel->setStyleSheet("font-size: 14px; color: #6D28D9; font-weight: bold;");
            } else { //not full
                bookingStatusLabel->setText("Current Booking Status: Not Booked");
                bookingStatusLabel->setStyleSheet("font-size: 14px; color: #6D28D9; font-weight: bold;");
                bookButton->show();
                waitlistButton->hide();
            }
        }
    });

    connect(bookButton, &QPushButton::clicked, this, [=]() {

        if (vendor == nullptr || marketDate == nullptr) {
            QMessageBox::critical(this, "Error", "Missing user or date information.");
            return;
        }

        bool isBooked = bookingControl->isVendorBooked(vendor->getCategory(), vendor->getBusinessName(), *marketDate);
       
        if (isBooked) {
            //cancel logic
            int cancelStatus = (int)this->bookingControl->cancelStall(*vendor, *marketDate); 

            if (cancelStatus == 0) { // Success
                QMessageBox::information(this, "Cancelled", "Your stall booking has been cancelled.");
                vendor->addNotification(new Notification(
                    "You Cancelled the stall for " + marketDate->getDate(),NotificationCategory::System
                ));
                bookButton->show();
                waitlistButton->hide();
                // Flip UI back to Bookable State
                bookingStatusLabel->setText("Current Booking Status: Not Booked");
                bookingStatusLabel->setStyleSheet("font-size: 14px; color: #6D28D9; font-weight: bold;"); 
                
                bookButton->setText("Book Stall");
                bookButton->setStyleSheet(
                    "background-color: #6D28D9; color: white; border-radius: 10px; font-weight: bold;"
                );

                //  UPDATE STALL COUNT LABELS 
                foodLabel->setText("Food Stalls Available: " + QString::number(bookingControl->getFoodSpotsAvailable(*marketDate)));
                artisanLabel->setText("Artisan Stalls Available: " + QString::number(bookingControl->getArtisanSpotsAvailable(*marketDate)));

                emit cancelBooking(marketDate->getDate(), "Accepted", "random details?");
                // tell the person first on the waitlist that they can now book
                Waitlist* curr_wl = wlControl->getDateWaitlist(vendor->getCategory(), marketDate->getDate());
                if (curr_wl != nullptr) {
                    Vendor* firstVendorOnWaitlist = curr_wl->getFirst();
                    if (firstVendorOnWaitlist!=nullptr) { 
                        QString categoryStr = (vendor->getCategory() == VendorCategory::Food) ? "Food" : "Artisan";
                        firstVendorOnWaitlist->addNotification(new Notification(
                            "A(n) " + categoryStr + " stall just opened up for " + marketDate->getDate() + ". You can now book it!",
                            NotificationCategory::System
                        ));
                    } 
                }
            } else {
                QMessageBox::critical(this, "Error", "Could not cancel the booking.");
            }
        } else if (!isDateAvailable) {
            //join waitlist
            std::cout<<"join waitlist"<<std::endl;
        } else {
            // Booking logic (not already booked)

            // remove vendor from waitlist if present (Option A: direct repo call)
            // if (waitlistControl && *isInWaitlist) {
            //     waitlistControl->optOutOfWaitlist(vendor, marketDate);
            // }
            int waitlist_status = waitlistControl->getPosition(vendor, marketDate);
            if ( waitlist_status == 1) { //front of waitlist, a.k.a get them out
                waitlistControl->optOutOfWaitlist(vendor, marketDate);
                emit vendorOptedOutWaitlist(marketDate->getDate());
                *isInWaitlist = false;
            }

            int status = (int)bookingControl->bookStall(*vendor, *marketDate); 

            if (status == 0) { // SUCCESS
                // Pop up success alert
                QMessageBox::information(this, "Success", "Your stall was successfully booked!");
                bookButton->show();
                waitlistButton->hide();
                vendor->addNotification(new Notification(
                    "You booked a stall for " + marketDate->getDate(),NotificationCategory::System
                ));
                // Update the card UI so they know they booked it
                bookingStatusLabel->setText("Current Booking Status: Booked");
                bookingStatusLabel->setStyleSheet("font-size: 14px; color: #155724; font-weight: bold;"); // Green text
                
                bookButton->setText("Cancel");
                bookButton->setStyleSheet("background-color: #DC2626; color: white; border-radius: 10px; font-weight: bold;");
                //  UPDATE STALL COUNT LABELS 
                foodLabel->setText("Food Stalls Available: " + QString::number(bookingControl->getFoodSpotsAvailable(*marketDate)));
                artisanLabel->setText("Artisan Stalls Available: " + QString::number(bookingControl->getArtisanSpotsAvailable(*marketDate)));
                QString timeString = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm AP");
                emit bookingSuccessful(marketDate->getDate(), "Accepted", "Booked at: " + timeString);
                

            } else if (status == -1) { // compliance documents
                QMessageBox::warning(this, "Booking Failed", "Your compliance documentation is incomplete or expired.");
            } else if (status == -2) { // fulll
                QMessageBox::warning(this, "Booking Failed", "Sorry, no stalls of your category are available on this date.");
            } else {
                QMessageBox::critical(this, "Error", "An unknown error occurred while booking.");
            }
        }

    });

    buttonLayout->addWidget(bookButton);
    buttonLayout->addWidget(waitlistButton);

    cardLayout->addLayout(infoLayout, 1);
    cardLayout->addLayout(buttonLayout, 0);

    return card;
}

void MarketScheduleView::onBackToDashboardClicked()
{
    emit backRequested();
    this->close();
}
