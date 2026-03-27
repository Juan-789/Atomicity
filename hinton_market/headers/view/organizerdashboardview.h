#ifndef ORGANIZERDASHBOARDVIEW_H
#define ORGANIZERDASHBOARDVIEW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QListWidget>
#include <QComboBox>

#include "../control/SessionControl.h"
#include "../control/BookingControl.h"
#include "../repository/DataRepository.h"
#include "../model/Vendor.h"
#include "../model/MarketDate.h"

class OrganizerDashboardView : public QWidget
{
    Q_OBJECT

public:
    explicit OrganizerDashboardView(SessionControl* sessionControl,
                                    DataRepository* dataRepository,
                                    BookingControl* bookingControl,
                                    QWidget* parent = nullptr);

private slots:
    void onVendorSelectionChanged(int index);
    void onBookForVendorClicked();
    void onCancelForVendorClicked();
    void onRemoveWaitlistClicked();
    void onLogoutClicked();
    void refreshPage();

private:
    void buildUI();
    void loadVendors();
    void refreshSelectedVendor();
    void clearDashboardData();
    void loadCompliance();
    void loadVendorBookings();
    void loadWaitlistPositions();
    void loadVendorNotifications();

    QString categoryToString(Vendor* vendor) const;
    MarketDate* findMarketDateByString(const QString& dateString) const;
    void removeBookingRow(const QString& marketDate);
    void removeWaitlistRow(const QString& marketDate);

private:
    SessionControl* sessionControl;
    DataRepository* dataRepository;
    BookingControl* bookingControl;

    Vendor* selectedVendor;

    QPushButton* logoutButton;
    QPushButton* bookForVendorButton;
    QPushButton* cancelForVendorButton;
    QPushButton* removeWaitlistButton;

    QComboBox* vendorSelector;
    QComboBox* marketDateSelector;

    QLabel* businessNameValue;
    QLabel* ownerNameValue;
    QLabel* emailValue;
    QLabel* phoneValue;
    QLabel* addressValue;
    QLabel* categoryValue;

    QTableWidget* complianceTable;
    QTableWidget* bookingsTable;
    QTableWidget* waitlistTable;
    QListWidget* notificationsList;
};

#endif
