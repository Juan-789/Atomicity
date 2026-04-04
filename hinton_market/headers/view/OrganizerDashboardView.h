#ifndef ORGANIZERDASHBOARDVIEW_H
#define ORGANIZERDASHBOARDVIEW_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QListWidget>
#include <QComboBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QScrollArea>
#include <QFrame>
#include <QHeaderView>
#include <QGraphicsDropShadowEffect>
#include <QGroupBox>
#include <QMessageBox>
#include <QScreen>
#include <QGuiApplication>
#include <QDate>
#include <QDateTime>
#include <QAbstractItemModel>
#include <QAbstractScrollArea>
#include <QMetaObject>

#include "../control/SessionControl.h"
#include "../control/BookingControl.h"
#include "../control/WaitlistControl.h"
#include "../repository/DataRepository.h"
#include "../model/Vendor.h"
#include "../model/MarketDate.h"
#include "../model/Notification.h"

class OrganizerDashboardView : public QWidget
{
    Q_OBJECT

public:
    explicit OrganizerDashboardView(SessionControl* sessionControl,
                                    DataRepository* dataRepository,
                                    BookingControl* bookingControl,
                                    WaitlistControl* waitlistControl,
                                    QWidget* parent = nullptr);

private slots:
    void onVendorSelectionChanged(int index);
    void onOverviewDateChanged(int index);
    void onBookForVendorClicked();
    void onCancelForVendorClicked();
    void onRemoveWaitlistClicked();
    void onLogoutClicked();
    void refreshPage();

protected:
    void setDashboardBranding(const QString& sidePanelTitle,
                              const QString& mainHeaderTitle,
                              const QString& mainHeaderSubtitle,
                              const QString& actionActorName);

private:
    void buildUI();
    void loadVendors();
    void loadOverviewDates();
    void refreshSelectedVendor();
    void refreshMarketDateOverview();
    void clearDashboardData();
    void clearMarketDateOverview();
    void loadCompliance();
    void loadVendorBookings();
    void loadWaitlistPositions();
    void loadVendorNotifications();
    void loadBookedVendorsForDate(MarketDate* marketDate);
    void loadWaitlistForDate(const QString& marketDateString);

    QString categoryToString(Vendor* vendor) const;
    QString categoryToString(VendorCategory category) const;
    MarketDate* findMarketDateByString(const QString& dateString) const;
    Vendor* findVendorByBusinessName(const QString& businessName) const;
    Vendor* findVendorByUsername(const QString& username) const;
    void removeBookingRow(const QString& marketDate);
    void removeWaitlistRow(const QString& marketDate);

private:
    SessionControl* sessionControl;
    DataRepository* dataRepository;
    BookingControl* bookingControl;
    WaitlistControl* waitlistControl;
    Vendor* selectedVendor;

    QString actionActorName;

    QPushButton* logoutButton;
    QPushButton* bookForVendorButton;
    QPushButton* cancelForVendorButton;
    QPushButton* removeWaitlistButton;

    QComboBox* vendorSelector;
    QComboBox* marketDateSelector;
    QComboBox* overviewDateSelector;

    QLabel* sideTitleLabel;
    QLabel* headerLabel;
    QLabel* subHeaderLabel;

    QLabel* businessNameValue;
    QLabel* ownerNameValue;
    QLabel* emailValue;
    QLabel* phoneValue;
    QLabel* addressValue;
    QLabel* categoryValue;

    QTableWidget* complianceTable;
    QTableWidget* bookingsTable;
    QTableWidget* waitlistTable;
    QTableWidget* bookedVendorsByDateTable;
    QTableWidget* waitlistByDateTable;
    QListWidget* notificationsList;
};

#endif