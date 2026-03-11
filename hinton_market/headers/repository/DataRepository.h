#ifndef DATAREPOSITORY_H
#define DATAREPOSITORY_H

#include <QString>
#include "RepositoryImplementor.h"
#include "../model/Vendor.h"

class DataRepository {
public:
    DataRepository(RepositoryImplementor* implementor);
    ~DataRepository();

    Vendor* findVendorByNameOrUsername(const QString& text) const;

private:
    RepositoryImplementor* implementor;
};

#endif