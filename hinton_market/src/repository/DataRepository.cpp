#include "../../headers/repository/DataRepository.h"

DataRepository::DataRepository(RepositoryImplementor* implementor)
    : implementor(implementor) {
}

DataRepository::~DataRepository() {
    delete implementor;
}

Vendor* DataRepository::findVendorByNameOrUsername(const QString& text) const {
    return implementor->findVendorByNameOrUsername(text);
}