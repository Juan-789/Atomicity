#ifndef REPOSITORYIMPLEMENTOR_H
#define REPOSITORYIMPLEMENTOR_H

#include <QString>
#include "../model/Vendor.h"

class RepositoryImplementor {
public:
    virtual ~RepositoryImplementor() = default;

    virtual Vendor* findVendorByNameOrUsername(const QString& text) const = 0;
};

#endif