#include "../../headers/model/MarketOperator.h"

MarketOperator::MarketOperator(const QString& name,
                               const QString& username,
                               const QString& phone,
                               const QString& email)
    : User(name, username, phone, email, UserRole::MarketOperator) {
}