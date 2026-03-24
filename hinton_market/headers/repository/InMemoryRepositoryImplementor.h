#ifndef INMEMORYREPOSITORYIMPLEMENTOR_H
#define INMEMORYREPOSITORYIMPLEMENTOR_H

#include "RepositoryImplementor.h"
#include "../model/Vendor.h"
#include <QVector>

class InMemoryRepositoryImplementor : public RepositoryImplementor {
public:
    InMemoryRepositoryImplementor();
    ~InMemoryRepositoryImplementor();

    Vendor* findVendorByNameOrUsername(const QString& text) const override;

private:
    void loadDefaultVendors();

    QVector<Vendor*> vendors;
};

#endif
