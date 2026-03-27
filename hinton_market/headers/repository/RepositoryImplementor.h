#ifndef REPOSITORYIMPLEMENTOR_H
#define REPOSITORYIMPLEMENTOR_H

#include <QString>
#include "../model/User.h"

class RepositoryImplementor {
public:
    virtual ~RepositoryImplementor() = default;

    virtual User* findUserByNameOrUsername(const QString& text) const = 0;

    virtual QList<User*> getUsers() const = 0;
};

#endif
