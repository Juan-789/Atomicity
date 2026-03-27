#ifndef INMEMORYREPOSITORYIMPLEMENTOR_H
#define INMEMORYREPOSITORYIMPLEMENTOR_H

#include "RepositoryImplementor.h"
#include "../model/User.h"
#include "../model/Vendor.h"
#include "../model/MarketOperator.h"
#include "../model/SystemAdministrator.h"
#include <QVector>
#include <QList>

class InMemoryRepositoryImplementor : public RepositoryImplementor {
public:
    InMemoryRepositoryImplementor();
    ~InMemoryRepositoryImplementor();

    User* findUserByNameOrUsername(const QString& text) const override;
    QList<User*> getUsers() const override;

private:
    void loadDefaultUsers();

    QList<User*> users;
};

#endif
