#ifndef MARKETSCHEDULEVIEW_H
#define MARKETSCHEDULEVIEW_H

#include <QWidget>
#include <QVector>

#include "./headers/model/Vendor.h"
#include "./headers/repository/DataRepository.h"
#include "./headers/model/MarketDate.h"
#include "./headers/control/SessionControl.h"

class QVBoxLayout;
class BookingControl;

class MarketScheduleView : public QWidget
{
    Q_OBJECT

public:
    explicit MarketScheduleView(Vendor* vendor,
                                SessionControl* sessionControl,
                                DataRepository* dataRepository,
                                BookingControl* bookingControl,
                                QWidget *parent = nullptr);

private slots:
    void onBackToDashboardClicked();

private:
    void buildUI();
    void loadMarketDates();
    QWidget* createDateCard(MarketDate* marketDate);

    Vendor* vendor;
    SessionControl* sessionControl;
    DataRepository* dataRepository;
    BookingControl* bookingControl;
    QVBoxLayout* cardsLayout;

signals:
    void bookingSuccessful(const QString& marketDate, const QString& paymentStatus, const QString confirmationDetails);
    void cancelBooking(const QString& marketDate, const QString& paymentStatus, const QString confirmationDetails);
    
    void backRequested();
};

#endif // MARKETSCHEDULEVIEW_H