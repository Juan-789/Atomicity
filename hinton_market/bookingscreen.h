#ifndef BOOKINGSCREEN_H
#define BOOKINGSCREEN_H

#include <QWidget>
#include "./headers/model/Vendor.h"
#include "./headers/model/MarketDate.h"

namespace Ui {
class BookingScreen;
}

class BookingScreen : public QWidget
{
    Q_OBJECT

public:
    explicit BookingScreen(QWidget *parent = nullptr);
    ~BookingScreen();

    void setBookingContext(Vendor* currentVendor, MarketDate* chosen_date);

private slots:
    void on_BookStall_clicked();

private:
    Ui::BookingScreen *ui;

    //variables to hold the context
    Vendor* vendor;
    MarketDate* market_date;
};

#endif // BOOKINGSCREEN_H
