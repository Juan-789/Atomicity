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
- [ ] UML diagram created with professional tool (draw.io)
- [ ] Diagram shows 4 subsystems with package notation:
  - [ ] View Layer subsystem
  - [ ] Control Layer subsystem
  - [ ] Data Access Layer subsystem (Repository)
  - [ ] Model Layer subsystem
- [ ] All classes shown with stereotypes (<<boundary>>, <<control>>, etc.)
- [ ] Associations between individual classes shown
- [ ] Dependencies between subsystems shown (dashed arrows)
- [ ] Figure title present
- [ ] Diagram embedded in PDF
- [ ] Coupling explanation (1 page)
- [ ] Cohesion explanation (1 page)
- [ ] Professional formatting with cover page

**Part 2: Functional Implementation (All Members)**

*Izu Checklist:*
- [x] LoginView implemented and functional
- [x] SessionControl validates vendor names
- [ ] Logout clears session data correctly
- [ ] MarketScheduleView displays 4 weeks of dates
- [ ] Stall availability shown by category
- [ ] MarketScheduleControl retrieves data from DataRepository

*Juan Checklist:*
- [ ] StallBookingView implemented
- [ ] BookingControl creates bookings correctly
- [ ] Stall availability updated after booking
- [ ] "One booking at a time" rule enforced
- [ ] Capacity limits enforced (2 Food, 2 Artisan per date)
- [ ] BookingConfirmationNotice displays after successful booking
- [ ] CancellationView implemented
- [ ] CancellationControl removes bookings correctly
- [ ] Cancellation triggers waitlist notification (integration)

*Raphael Checklist:*
- [x] implemented waitlist required entities (Vendor, MarketDate, WaitlistEntry, Waitlist)
- [ ] WaitlistView implemented
- [x] WaitlistControl adds vendors to queue
- [ ] FIFO ordering maintained correctly
- [ ] Queue position calculated and displayed
- [x] Waitlist organized by category AND week (8 possible queues)
- [ ] WaitlistNotificationNotice displays when stall available
- [ ] Cancel waitlist placement works
- [ ] Remaining vendors' positions updated after removal

*Fargol Checklist:*
- [ ] DashboardView implemented
- [ ] Business information displayed correctly
- [ ] Compliance documentation shown with document numbers
- [ ] Expiry dates displayed for all compliance docs
- [ ] Active bookings section shows current bookings
- [ ] Active waitlist section shows queue positions
- [ ] Notifications section displays alerts
- [ ] Dashboard updates when bookings/waitlists change
- [ ] System decomposition diagram complete
- [ ] Coupling/cohesion explanation written

*Team Integration Checklist:*
- [ ] DataRepository singleton implemented
- [ ] All entity classes defined and working
- [ ] 10 user accounts loaded at startup (4 Food, 4 Artisan, 1 Operator, 1 Admin)
- [ ] 4 weeks of market dates initialized
- [ ] Default compliance documentation for all vendors
- [ ] Browse → Book → Confirm flow works end-to-end
- [ ] Book → Cancel → Waitlist notification flow works
- [ ] Waitlist FIFO ordering verified with test cases
- [ ] Multiple vendors can operate simultaneously
- [ ] Program restart resets all data correctly

*Submission Files:*
- [ ] All .cpp and .h files included in ZIP
- [ ] Organized into folders: src/view/, src/control/, src/model/, src/repository/
- [ ] HintonMarket.pro file included (CRITICAL!)
- [ ] README.md with user account names
- [ ] team_atomicity_D1.pdf with diagram and explanation
- [ ] No object files (.o) included
- [ ] No compiled executables included
- [ ] ZIP file named correctly: team_atomicity_D1.zip
- [ ] Project opens in Qt Creator without errors
- [ ] Project builds in < 3 minutes
- [ ] Project runs without crashes

---
# Deliverable 2: Persistent Storage Integration and Advanced Logic (Coming Soon)
Status: In Progress / Upcoming

*Section for upcoming features such as SQLite integration, Operator/Admin tools, and more business rule enforcement.*
---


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
