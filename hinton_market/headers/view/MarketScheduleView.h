#ifndef MARKETSCHEDULEVIEW_H
#define MARKETSCHEDULEVIEW_H

#include <QWidget>
#include <QVector>

#include "./headers/model/Vendor.h"
#include "./headers/repository/DataRepository.h"
#include "./headers/model/MarketDate.h"

class QVBoxLayout;

class MarketScheduleView : public QWidget
{
    Q_OBJECT

public:
    explicit MarketScheduleView(Vendor* vendor,
                                DataRepository* dataRepository,
                                QWidget *parent = nullptr);

private:
    void buildUI();
    void loadMarketDates();
    QWidget* createDateCard(MarketDate* marketDate);

    Vendor* vendor;
    DataRepository* dataRepository;
    QVBoxLayout* cardsLayout;
};

#endif // MARKETSCHEDULEVIEW_H