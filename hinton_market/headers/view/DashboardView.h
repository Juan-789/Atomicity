#ifndef DASHBOARDVIEW_H
#define DASHBOARDVIEW_H

#include "./headers/model/Vendor.h"
#include "./headers/control/SessionControl.h"
#include "./headers/control/WaitlistControl.h"
#include "./headers/control/BookingControl.h"
#include "./headers/repository/DataRepository.h"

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

class DashboardView : public QWidget
{
    Q_OBJECT
    
public slots:
    void addBookingRow(const QString& marketDate,
                       const QString& paymentStatus,
                       const QString& confirmationDetails);
    void removeBookingRow(const QString& marketDate,
                       const QString& paymentStatus,
                       const QString& confirmationDetails);

public:
    explicit DashboardView(Vendor* vendor, SessionControl* sessionControl, DataRepository* dataRepository, BookingControl* bookingControl, QWidget *parent = nullptr);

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

    void clearDashboardData();

    void loadVendorBookings();

private slots:
    void onBookStallClicked();
    void onLogoutClicked();

private:
    QString teamName = "✦ Atomicity ✦";

    void buildUI();
    QString categoryToString() const;

    Vendor* vendor;
    SessionControl* sessionControl;
    DataRepository* dataRepository;
    BookingControl* bookingControl;


    QPushButton* bookStallButton;
    QPushButton* logoutButton;
    void onWaitlistButtonClicked();   // one slot handles both cases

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

    // just for testing
    WaitlistControl* testWaitlistControl;
    QPushButton* waitlistButton;      // one button, two states
    bool         isInWaitlist;        // tracks current state
    void setWaitlistButtonJoinState();
    void setWaitlistButtonOptOutState();
};

#endif // DASHBOARDVIEW_H
