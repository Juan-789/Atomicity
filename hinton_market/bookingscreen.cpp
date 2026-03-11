#include "bookingscreen.h"
#include "ui_bookingscreen.h"
#include "./headers/control/BookingControl.h"
BookingScreen::BookingScreen(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BookingScreen)
{
    ui->setupUi(this);
}

BookingScreen::~BookingScreen()
{
    delete ui;
}

void BookingScreen::setBookingContext(Vendor* currentVendor, MarketDate* chosenDate) {
    vendor = currentVendor;
    market_date = chosenDate;
}

void BookingScreen::on_BookStall_clicked()
{
    if (vendor == nullptr || market_date == nullptr) {
        return;
    }
    BookingControl controller;

    int status = controller.bookStall(*vendor, *market_date);

    if (status == 0) {
        ui->statusLabel->setText("Success!, your stall was booked");
        // send notification
    } else{
        //send the error notifications
    }
    // //TODO: DELETE THESE AFTER THE MARKED DOES THE SCREEN DATE
    // Vendor* placeHolderVendor = new Vendor(
    //     "Jane Doe",                       // name
    //     "jane_v",                         // username
    //     "613-555-0199",                   // phone
    //     "jane@example.com",               // email
    //     "Hintonburg Hot Sauce",           // businessName
    //     "1000 Wellington St W, Ottawa",   // mailingAddress
    //     VendorCategory::Food,             // category (make sure to match your actual Enum name!)
    //     nullptr                             //compliance
    // );

    // MarketDate* placeHolderDate = MarketDate(
    //     "2026-06-15", 5, 10
    // );


    // BookingControl.bookStall(Vendor&, MarketDate&)
}

