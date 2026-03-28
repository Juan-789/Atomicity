#ifndef MARKETOPERATOR_H
#define MARKETOPERATOR_H

#include "User.h"

class MarketOperator : public User {
public:
    MarketOperator(const QString& name,
                   const QString& username,
                   const QString& phone,
                   const QString& email);
};

#endif