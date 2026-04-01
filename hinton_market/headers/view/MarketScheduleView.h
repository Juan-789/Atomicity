#ifndef MARKETSCHEDULEVIEW_H
#define MARKETSCHEDULEVIEW_H

#include "./headers/repository/DataRepository.h"
#include "./headers/model/MarketDate.h"
#include "./headers/control/SessionControl.h"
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
#include <QWidget>
#include <QVector>
#include <QList>
#include <iostream>
#include <QScreen>
#include <QGuiApplication>
#include <QRect>
#include <memory>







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
                                WaitlistControl* waitlistControl,
                                QWidget *parent = nullptr);

signals:
    void vendorJoinedWaitlist(const QString& marketDate, int position);

    // emitted when vendor opts out - dashboard listens to this
    void vendorOptedOutWaitlist(const QString& marketDate);

private slots:
    void onBackToDashboardClicked();
    // emitted when vendor joins - dashboard listens to this

private:
    void buildUI();
    void loadMarketDates();
    QWidget* createDateCard(MarketDate* marketDate);

    Vendor* vendor;
    SessionControl* sessionControl;
    DataRepository* dataRepository;
    BookingControl* bookingControl;
    WaitlistControl* waitlistControl;
    QVBoxLayout* cardsLayout;

    QString bookStall_btnColor = "#8040e7";
    QString bookStall_hoverColor = "#6D28D9";
    QString bookStall_onPressColor = "#641ed4";
    QString cancelStall_btnColor = "#d92e2e";
    QString joinWaitlist_btnColor = "#f68840";
    QString optOutWaitlist_btnColor = "#d92e2e";
    QString currentBookingStatus_color = "#10b336";

signals:
    void bookingSuccessful(const QString& marketDate, const QString& paymentStatus, const QString confirmationDetails);
    void cancelBooking(const QString& marketDate, const QString& paymentStatus, const QString confirmationDetails);
    
    void backRequested();
};

#endif // MARKETSCHEDULEVIEW_H
