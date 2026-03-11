#include "../../headers/control/SessionControl.h"

SessionControl::SessionControl(DataRepository* dataRepository)
    : dataRepository(dataRepository), currentVendor(nullptr) {
}

bool SessionControl::login(const QString& enteredText) {
    QString cleanedText = enteredText.trimmed();

    if (cleanedText.isEmpty()) {
        return false;
    }

    Vendor* foundVendor = dataRepository->findVendorByNameOrUsername(cleanedText);

    if (foundVendor == nullptr) {
        return false;
    }

    currentVendor = foundVendor;
    return true;
}

void SessionControl::logout() {
    currentVendor = nullptr;
}

Vendor* SessionControl::getCurrentVendor() const {
    return currentVendor;
}

bool SessionControl::isLoggedIn() const {
    return currentVendor != nullptr;
}

QString SessionControl::getCurrentVendorName() const {
    if (currentVendor == nullptr) {
        return "";
    }

    return currentVendor->getName();
}

DataRepository* SessionControl::getDataRepository() const {
    return dataRepository;
}