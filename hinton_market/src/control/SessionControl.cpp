#include "../../headers/control/SessionControl.h"

SessionControl::SessionControl(DataRepository* dataRepository)
    : dataRepository(dataRepository), currentUser(nullptr) {
}

bool SessionControl::login(const QString& enteredText) {
    QString cleanedText = enteredText.trimmed();

    if (cleanedText.isEmpty()) {
        return false;
    }

    User* foundUser = dataRepository->findUserByNameOrUsername(cleanedText);

    if (foundUser == nullptr) {
        return false;
    }

    currentUser = foundUser;
    return true;
}

void SessionControl::logout() {
    currentUser = nullptr;
}

User* SessionControl::getCurrentUser() const {
    return currentUser;
}

Vendor* SessionControl::getCurrentVendor() const {
    return dynamic_cast<Vendor*>(currentUser);
}

bool SessionControl::isLoggedIn() const {
    return currentUser != nullptr;
}

QString SessionControl::getCurrentUserName() const {
    if (currentUser == nullptr) {
        return "";
    }

    return currentUser->getName();
}

DataRepository* SessionControl::getDataRepository() const {
    return dataRepository;
}