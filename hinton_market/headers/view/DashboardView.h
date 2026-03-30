#ifndef DASHBOARDVIEW_H
#define DASHBOARDVIEW_H

#include "./headers/model/Vendor.h"
#include "./headers/control/SessionControl.h"
#include "./headers/control/WaitlistControl.h"
#include "./headers/control/BookingControl.h"
#include "./headers/repository/DataRepository.h"
#include <algorithm>

#include <QLabel>
#include <QTableWidget>
#include <QListWidget>
#include <QPushButton>
#include <QMessageBox>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QScrollArea>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QWidget>
#include <QString>
#include <QDate>
#include <QDateTime>
#include <QScreen>
#include <QGuiApplication>
#include <QRect>
#include <QList>

class DashboardView : public QWidget
{
    Q_OBJECT
    
public slots:
    void addBookingRow(const QString& marketDate,
                       const QString& paymentStatus,
                       const QString& confirmationDetails);
    void removeBookingRow(const QString& marketDate);

public:
    explicit DashboardView(Vendor* vendor, SessionControl* sessionControl, DataRepository* dataRepository, BookingControl* bookingControl, WaitlistControl* waitlistControl, QWidget *parent = nullptr);

    void refreshVendorInfo();

    void addComplianceDocumentRow(const QString& type,
                                  const QString& documentNumber,
                                  const QString& details,
                                  const QDate& expiryDate,
                                  const QString& status);



    void addWaitlistRow(const QString& marketDate,
                        int queuePosition);

    void addNotificationItem(const QString& message,
                             const QDateTime& timestamp);

    void loadVendorNotifications();
    void loadWaitlistPositions();


    void clearDashboardData();


public slots:
    void onWaitlistJoined(const QString& marketDate, int position);
    void onWaitlistOptedOut(const QString& marketDate);
    void loadVendorBookings();
    void loadCompliance();

private slots:
    void onBookStallClicked();
    void onLogoutClicked();

private:
    QString teamName = "✦ Atomicity ✦";

    void buildUI();
    QString categoryToString() const;

    Vendor* vendor;
    SessionControl* sessionControl;
    BookingControl* bookingControl;
    WaitlistControl* waitlistControl;
    DataRepository* dataRepository;


    QPushButton* bookStallButton;
    QPushButton* logoutButton;

    // Business info labels
    QLabel* businessNameValue;
    QLabel* ownerNameValue;
    QLabel* emailValue;
    QLabel* phoneValue;
    QLabel* addressValue;
    QLabel* categoryValue;

    // Tables / lists
    QTableWidget* complianceTable;
    QTableWidget* bookingsTable;
    QTableWidget* waitlistTable;
    QListWidget* notificationsList;
};

#endif // DASHBOARDVIEW_H
