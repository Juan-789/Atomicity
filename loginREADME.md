### Added `SessionControl.h`
Created the header file for the `SessionControl` class in `src/control/`.

This file defines the session-management interface for the login feature. It is responsible for:
- validating login input through the repository,
- storing the currently logged-in user,
- checking login state,
- and clearing the session on logout.