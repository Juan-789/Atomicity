#ifndef VENDORDASHBOARDWIDGET_H
#define VENDORDASHBOARDWIDGET_H

#include <QWidget>
#include <QString>
#include <QDate>
#include <QDateTime>

class QLabel;
class QTableWidget;
class QListWidget;
class QPushButton;
class Vendor;

class VendorDashboardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit VendorDashboardWidget(Vendor* vendor, QWidget *parent = nullptr);

    void refreshVendorInfo();

    void addComplianceDocumentRow(const QString& type,
                                  const QString& documentNumber,
                                  const QString& details,
                                  const QDate& expiryDate,
                                  const QString& status);

    void addBookingRow(const QString& marketDate,
                       const QString& paymentStatus,
                       const QString& confirmationDetails);

    void addWaitlistRow(const QString& marketDate,
                        int queuePosition);

    void addNotificationItem(const QString& message,
                             const QDateTime& timestamp);

    void clearDashboardData();

private slots:
    void onBookStallClicked();

private:
    void buildUI();
    QString categoryToString() const;

    Vendor* vendor;

    QPushButton* bookStallButton;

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

#endif // VENDORDASHBOARDWIDGET_H
