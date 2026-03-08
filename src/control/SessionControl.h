#ifndef SESSIONCONTROL_H
#define SESSIONCONTROL_H

#include <QString>

class DataRepository;
class User;

class SessionControl {
private:
    DataRepository* repository;   // Shared system data
    User* currentUser;            // Currently logged-in user

public:
    SessionControl(DataRepository* repository);

    bool login(const QString& enteredText);   // Try to log in with name/username
    void logout();                            // Clear current session

    User* getCurrentUser() const;
    bool isLoggedIn() const;
    bool currentUserIsVendor() const;
    QString getCurrentUserDisplayName() const;
};

#endif