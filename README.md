<div style="align-items: center;">
  <img  src="banner.png" alt="Logo" style="max-width: 100%; height: auto;">
  <img align="right"; src="hero.png"   alt="Logo" style="max-width: 100%; height: auto;">
</div>
<br />


# Hinton Farmers Market Management System

## Project Overview

HintonMarket is a comprehensive Farmers Market Management System designed for the Town of Hintonville to manage their new farmers market operation. The system supports vendor account management, stall bookings, compliance verification, and waitlist management with clear separation of responsibilities across three user types: vendors, market organizers, and system administrators.

#### Background

Following the successful deployment of the Hintonville Library Information and Borrowing System (HinLIBS), the Hintonville City Council and Library Board converted the library's underused parking lot into a farmers market to generate revenue and create a community gathering space. HintonMarket was developed to efficiently manage this new venture.

---

## Team ***Atomicity***
 * Fargol
 * Juan
 * Izu
 * Raphaël

---

# Deliverable 1 

### Features

1.  **Vendor Identification:** Verification against in-memory data to launch the correct dashboard
2.  **Browse Market:** View 4 weeks of availability (2 food/2 artisan stalls per week)
3.  **Book Stall:** Real-time booking with confirmation messages and dashboard updates
4.  **Cancel Booking:** Immediate removal of stall bookings and system state update
5.  **Waitlist Management:** FIFO-based queueing when a category is full for a specific date
6.  **Waitlist Cancellation:** Automatic notification of the next vendor in line upon vacancy
7.  **Status Dashboard:** Comprehensive view of business info, compliance status, and active bookings/waitlists

## Technical Constraints
* **Persistence:** No database is used; all data is held in memory and resets on restart
* **Exclusions:** Payment processing, booking deadlines, and refund logic are not included in this prototype


### Team Member Responsibilities

| Team Member | Assigned Features |
|-------------|------------------|
| **Izu** | - Feature 1: Vendor Identification (Login) <br> - Feature 2: Browse Available Market Dates |
| **Juan** | - Feature 3: Book a Stall <br> - Feature 4: Cancel Stall Booking |
| **Raphaël** | - Feature 5: Join Waitlist <br> - Feature 6: Cancel Waitlist Placement |
| **Fargol** | - Part 1: UML System Decomposition Diagram & Explanation <br> - Feature 7: Vendor Status Dashboard  |


**Entity Layer (All Members)**
- Define all entity class interfaces (.h files)
- Implement entity classes (.cpp files)
- Create DataRepository interface
- Initialize default data (10 users, 4 market dates)
- Fargol: Finalize system decomposition diagram

**Control Layer**
- Izu: SessionControl, MarketScheduleControl
- Juan: BookingControl, CancellationControl
- Raphael: WaitlistControl
- All: Implement DataRepository methods as needed

**View Layer**
- Izu: LoginView, MarketScheduleView
- Juan: StallBookingView, CancellationView, BookingConfirmationNotice
- Raphael: WaitlistView, WaitlistNotificationNotice
- Fargol: DashboardView


---
## Implementation Checklist

**Part 1: System Decomposition (Fargol Lead, All Review)**
- [x] UML diagram created with professional tool (draw.io)
- [x] Diagram shows 4 subsystems with package notation:
  - [x] View Layer subsystem
  - [x] Control Layer subsystem
  - [x] Data Access Layer subsystem (Repository)
  - [x] Model Layer subsystem
- [x] All classes shown with stereotypes (<<boundary>>, <<control>>, etc.)
- [x] Associations between individual classes shown
- [x] Dependencies between subsystems shown (dashed arrows)
- [x] Figure title present
- [x] Diagram embedded in PDF
- [x] Coupling explanation
- [x] Cohesion explanation 
- [x] Professional formatting with cover page

**Part 2: Functional Implementation (All Members)**

*Izu Checklist:*
- [x] LoginView implemented and functional
- [x] SessionControl validates vendor names
- [x] Logout clears session data correctly
- [x] MarketScheduleView displays 4 weeks of dates
- [x] Stall availability shown by category
- [x] MarketScheduleControl retrieves data from DataRepository

*Juan Checklist:*
- [x] StallBookingView implemented
- [x] BookingControl creates bookings correctly
- [x] Stall availability updated after booking
- [x] "One booking at a time" rule enforced
- [x] Capacity limits enforced (2 Food, 2 Artisan per date)
- [x] BookingConfirmationNotice displays after successful booking
- [x] CancellationView implemented
- [x] CancellationControl removes bookings correctly
- [x] Cancellation triggers waitlist notification (integration)

*Raphael Checklist:*
- [x] implemented waitlist required entities (Vendor, MarketDate, WaitlistEntry, Waitlist)
- [x] WaitlistControl adds vendors to queue
- [x] FIFO ordering maintained correctly
- [x] Queue position calculated and displayed
- [x] Waitlist organized by category AND week (8 possible queues)
- [x] WaitlistNotificationNotice displays when stall available
- [x] Cancel waitlist placement works
- [x] Remaining vendors' positions updated after removal

*Fargol Checklist:*
- [x] DashboardView implemented
- [x] Business information displayed correctly
- [x] Compliance documentation shown with document numbers
- [x] Expiry dates displayed for all compliance docs
- [x] Active bookings section shows current bookings
- [x] Active waitlist section shows queue positions
- [x] Notifications section displays alerts
- [x] Dashboard updates when bookings/waitlists change
- [x] System decomposition diagram complete
- [x] Coupling/cohesion explanation written

*Team Integration Checklist:*
- [x] DataRepository singleton implemented
- [x] All entity classes defined and working
- [ ] 10 user accounts loaded at startup (4 Food, 4 Artisan, 1 Operator, 1 Admin)
- [x] 4 weeks of market dates initialized
- [x] Default compliance documentation for all vendors
- [x] Browse → Book → Confirm flow works end-to-end
- [x] Book → Cancel → Waitlist notification flow works
- [x] Waitlist FIFO ordering verified with test cases
- [x] Multiple vendors can operate simultaneously
- [x] Program restart resets all data correctly

*Submission Files:*
- [x] All .cpp and .h files included in ZIP
- [x] Organized into folders: src/view/, src/control/, src/model/, src/repository/
- [x] HintonMarket.pro file included (CRITICAL!)
- [x] README.md with user account names
- [x] team_atomicity_D1.pdf with diagram and explanation
- [x] No object files (.o) included
- [x] No compiled executables included
- [x] ZIP file named correctly: team_atomicity_D1.zip
- [x] Project opens in Qt Creator without errors
- [x] Project builds in < 3 minutes
- [x] Project runs without crashes

-----
<br />

# Deliverable 2: Persistent Storage Integration and Market Operator Features

##### *Due: Thursday april 2nd, 2026*

Status: work in Progress...

 
### Part 1: System Decomposition Diagrams (20 marks)
- **Two diagrams** in one PDF:
  1. Original D1 diagram (unchanged)
  2. Updated D2 diagram (reflecting current implementation)
- **Written explanation** covering:
  - What changed between D1 and D2
  - Impact on coupling and cohesion
  - Architecture identification
 
### Part 2: Implementation (80 marks)
- **SQLite Database** with persistent storage
- **All D1 Vendor features** working with database
- **3 Market Operator features** (book, cancel, remove from waitlist on behalf of vendor)
- **Pre-populated database file** included in submission
 
---
 
## Team Member Responsibilities

 
| Team Member | Tasks |
|-------------|--------------|
| **Izu** | Market Operator Dashboard UI <br /> Market Operator authentication |
| **Juan** | **Bridge Pattern Refactoring** <br /> SQLite integration for all booking features |
| **Raphaël** | **Bridge Pattern Refactoring**, Waitlist SQLite migration <br /> Waitlist notification persistence |
| **Fargol** | Market Operator feature views <br /> **Part 1: System Decomposition Diagrams & Explanation** |
---


## Architecture: Bridge Design Pattern
 
### Overview
 
The Bridge pattern separates the **abstraction** (DataRepository) from its **implementation** (InMemory vs SQLite) so they can vary independently.
 
```
                    DataRepository (Abstraction)
                            |
                            | uses
                            ▼
                  RepositoryImplementor (Interface)
                            |
              ______________|______________
             |                             |
    InMemoryImplementor          SqliteImplementor
    (D1 implementation)          (D2 implementation)
```
 
### Why Bridge Pattern?
 
- **Flexibility:** Switch between in-memory and SQLite without changing application code
- **Maintainability:** Changes to storage don't affect business logic
- **Testing:** Easy to test with in-memory before deploying SQLite
- **Open/Closed Principle:** Open for extension (new storage types), closed for modification
 
---


### Part 1: System Decomposition (Fargol Lead, All Review)
 
- [ ] **team_41_atomicity_D2.pdf** includes:
  - [ ] Cover page with team info
  - [ ] Figure 1: D1 System Decomposition (original, unchanged)
  - [ ] Figure 2: D2 System Decomposition (updated with Bridge pattern)
  - [ ] Written explanation (3-4 pages):
    - [ ] What Changed section
    - [ ] Impact on Coupling and Cohesion section
    - [ ] Architecture section
  - [ ] Professional formatting, embedded diagrams (not links)
 
### Part 2: Implementation
 
**Juan Checklist:**
- [x] Refactor booking code with inMemoryImplementor to use bridge patter
- [ ] SqliteImplementor fully implemented
- [ ] DataRepository refactored to use Bridge pattern
- [ ] Database schema created (all tables)
- [ ] Object-Relational Mapping works (queries create objects)
- [ ] Database persists between program restarts
- [ ] All D1 vendor features work with SQLite
 
**Raphaël Checklist:**
- [x] Refactor waitlist code with inMemoryImplementor to use bridge patter
- [ ] WaitlistControl uses DataRepository (SQLite)
- [ ] Join waitlist persists to database
- [ ] Remove from waitlist persists to database
- [ ] FIFO ordering maintained in database
- [ ] Waitlist data survives program restart
- [ ] Notification system persists to database
- [ ] Integration tested with cancellation flow
- [ ] when booking is available to first in waitlist, ensure queue removal
 
**Izu Checklist:**
- [ ] Market operator and sys admin can login with username
- [ ] sessionControl use Bridge pattern
- [ ] implement user login queries from sqlite


**Fargol Checklist:**
- [ ] Part 1 diagrams complete and embedded in PDF
- [ ] Part 1 explanation written


**Izu and Fargol Checklist:**
- [ ] MarketOperatorDashboardView displays correctly
- [ ] market operator ui clearly distinguished from vendor ui
- [ ] Navigation to all 3 operator features works
- [ ] consistent ui
- [ ] BookOnBehalfView implemented
- [ ] Changes reflect in vendor dashboard

 
**Team Integration Checklist:**
- [ ] All D1 vendor features still work with SQLite (***!! VERY IMPORTANT !!***)
- [ ] Operator can book stall on behalf of vendor
- [ ] market operator can cancel booking on behalf of vendor
- [ ] market operator can remove vendor from waitlist
- [ ] Changes made by operator appear on vendor dashboard
- [ ] Database file `hintonMarket.sqlite3` in correct location
- [ ] Program loads database on startup
- [ ] Program works without database (creates new if missing)
- [ ] Project opens in Qt Creator without errors
- [ ] Project builds in < 3 minutes
- [ ] Project runs without crashes
 
**Submission Files Checklist:**
- [ ] All .cpp and .h files in ZIP
- [ ] Organized folders: src/view/, src/control/, src/model/, src/repository/, src/database/
- [ ] **HintonMarket.pro** file included
- [ ] **hintonMarket.sqlite3** database file included
- [ ] **README.md** with installation instructions and user accounts
- [ ] pdf with both diagrams and explanation
- [ ] No .o files or executables
- [ ] ZIP named correctly: **team_41_atomicity_D2.zip**
 
---
 
## Database File Location
 
The database file must be accessible to the application when it runs.
 



### Installation & Build (Qt Creator)

#### Prerequisites

- Ubuntu 24
- Qt development libraries
- SQLite3
- C++ compiler (g++)


```bash
# 1. Extract submission
unzip team_atomicity_D1.zip
cd team_atomicity_D1

# 2. Open in Qt Creator
# File → Open File or Project → Select HintonMarket.pro

# 3. Build & Run
# Build → Build Project
# Run → Run
```

---

# Quick Reference

### System Limits
| Parameter | Value |
|-----------|-------|
| Total stalls per market day | 30 |
| Food vendor stalls per day | 20 (max) |
| Artisan vendor stalls per day | 10 (max) |
| Vendor booking window | 4 weeks |
| Booking deadline | Wednesday 11:59 PM |
| Cancellation deadline | Wednesday 12:00 PM |
| Waitlist acceptance window | 24 hours |
| Max concurrent waitlists | 8 |
| Default stall price | $75 |
| Session timeout | 30 minutes |
| Market season | First Sunday May - Last Sunday Sept |



## Business Rules

### User Role Summary
- **Vendors:** Browse, book, cancel, join waitlist, view dashboard
- **Organizers:** Manage schedule, assist vendors, view compliance, post notifications
- **Administrators:** Configure system, manage accounts, generate reports, full oversight

### Market Operations
- **Season**: First Sunday in May through last Sunday in September
- **Market Days**: Sundays only
- **Capacity**: Maximum 30 stalls per market day
  - Food vendors: Maximum 20 stalls
  - Artisan vendors: Maximum 10 stalls
- **Default Pricing**: $75 per stall per market day (configurable)


### Performance Requirements
- **Vendor search**: < 2 seconds for up to 500 accounts
- **Market schedule queries**: < 2 seconds for typical seasonal schedules
- **System uptime**: 99% during market operating hours and business hours
- **Session timeout**: 30 minutes of inactivity

### Dates Format
All dates must use ISO 8601 format: `YYYY-MM-DD`

**Database Schema Requirements:**
- Atomic transactions
- Efficient searching and sorting
- No duplicate records
- Pre-configured with 20 vendor accounts and 10 market dates

---



### Code Organization

```
atomicity/
├── src/
│   ├── main.cpp
│   ├── view/                   
│   │   ├── LoginView
│   │   ├── DashboardView
│   │   ├── MarketScheduleView
│   │   ├── StallBookingView
│   │   ├── CancellationView
│   │   ├── WaitlistView
│   │   ├── BookingConfirmationNotice
│   │   └── WaitlistNotificationNotice
│   ├── control/            
│   │   ├── SessionControl
│   │   ├── MarketScheduleControl
│   │   ├── BookingControl
│   │   ├── CancellationControl
│   │   └── WaitlistControl
│   ├── model/                  
│   │   ├── User
│   │   ├── Vendor
│   │   ├── FoodVendor
│   │   ├── ArtisanVendor
│   │   ├── ComplianceDocumentation
│   │   ├── MarketSchedule
│   │   ├── MarketDate
│   │   ├── Booking
│   │   ├── Waitlist
│   │   └── WaitlistEntry
│   └── repository/           
│       └── DataRepository
├── HintonMarket.pro
├── README.md
└── team_atomicity_D1.pdf
```


<!-- authors -->
[fargol]: Fargol Azimi
[juan] : Juan Marulanda
[izu] : Izu. Amadi
[raphael] : Raphaël Onana