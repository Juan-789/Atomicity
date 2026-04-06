PRAGMA foreign_keys = ON;

BEGIN TRANSACTION;


DROP TABLE IF EXISTS stalls;
DROP TABLE IF EXISTS notifications;
DROP TABLE IF EXISTS waitlist_entries;
DROP TABLE IF EXISTS market_dates;
DROP TABLE IF EXISTS compliance_documents;
DROP TABLE IF EXISTS vendors;
DROP TABLE IF EXISTS users;


CREATE TABLE IF NOT EXISTS users (
            username TEXT PRIMARY KEY,
            name TEXT NOT NULL,
            email TEXT NOT NULL,
            phone TEXT NOT NULL,
            user_type TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS vendors (
            username TEXT PRIMARY KEY,
            business_name TEXT NOT NULL,
            mailing_address TEXT NOT NULL,
            category TEXT NOT NULL,
            FOREIGN KEY(username) REFERENCES users(username) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS compliance_documents (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT NOT NULL UNIQUE,
            compliance_type TEXT NOT NULL,
            document_number TEXT NOT NULL,
            details TEXT NOT NULL,
            expiry_date TEXT NOT NULL,
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS market_dates (
            date TEXT PRIMARY KEY,
            food_capacity INTEGER NOT NULL,
            artisan_capacity INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS waitlist_entries (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT NOT NULL,
            market_date TEXT NOT NULL,
            category TEXT NOT NULL,
            joined_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            UNIQUE(vendor_username, market_date, category),
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS notifications (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT,
            sender_username TEXT,
            message TEXT NOT NULL,
            category TEXT NOT NULL,
            sent_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE,
            FOREIGN KEY(sender_username) REFERENCES users(username) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS stalls (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            vendor_username TEXT NOT NULL,
            market_date TEXT NOT NULL,
            category TEXT NOT NULL,
            booking_time TEXT NOT NULL,
            UNIQUE(vendor_username, market_date),
            FOREIGN KEY(vendor_username) REFERENCES vendors(username) ON DELETE CASCADE,
            FOREIGN KEY(market_date) REFERENCES market_dates(date) ON DELETE CASCADE
);


INSERT INTO users (username, name, email, phone, user_type) VALUES
('rapha-pro', 'Raphael Onana', 'raphael@market.com', '555-1001', 'Vendor'),
('izuamadi', 'Izuchukwu Amadi', 'izuchukwu@market.com', '555-1002', 'Vendor'),
('cynthiab', 'Cynthia Brown', 'cynthia@market.com', '555-1003', 'Vendor'),
('danielg', 'Daniel Green', 'daniel@market.com', '555-1004', 'Vendor'),
('fargolazi', 'Fargol Azimi', 'fargol@market.com', '555-2001', 'Vendor'),
('juanm', 'Juan Marulanda', 'juan@market.com', '555-2002', 'Vendor'),
('gracel', 'Grace Lee', 'grace@market.com', '555-2003', 'Vendor'),
('henryw', 'Henry Walker', 'henry@market.com', '555-2004', 'Vendor'),
('marketop', 'Market Operator', 'operator@market.com', '555-3001', 'MarketOperator'),
('sysadmin', 'System Administrator', 'admin@market.com', '555-4001', 'SystemAdministrator');

INSERT INTO vendors (username, business_name, mailing_address, category) VALUES
('rapha-pro', 'Raphael Fresh Foods', '12 Maple Street', 'Food'),
('izuamadi', 'Izuchukwu Farm Kitchen', '45 Oak Avenue', 'Food'),
('cynthiab', 'Cynthia Organics', '78 Pine Road', 'Food'),
('danielg', 'Green Harvest', '30 Cedar Lane', 'Food'),
('fargolazi', 'Fargol Artisan Crafts', '14 Birch Street', 'Artisan'),
('juanm', 'Juan Handmade Goods', '90 Willow Drive', 'Artisan'),
('gracel', 'Grace Studio Works', '22 Spruce Court', 'Artisan'),
('henryw', 'Walker Woodcraft', '61 Elm Street', 'Artisan');

INSERT INTO compliance_documents
(vendor_username, compliance_type, document_number, details, expiry_date) VALUES
('rapha-pro', 'Food', 'EF774637', 'City of Hintonville Business Licence', '2027-04-15'),
('izuamadi', 'Food', 'EF776346', 'City of Hintonville Business Licence', '2027-04-15'),
('cynthiab', 'Food', 'EF774333', 'City of Hintonville Business Licence', '2023-04-15'),
('danielg', 'Food', 'EF772226', 'City of Hintonville Business Licence', '2027-04-15'),
('fargolazi', 'Artisan', 'EF7762343', 'City of Hintonville Business Licence', '2027-04-15'),
('juanm', 'Artisan', 'EF734333', 'City of Hintonville Business Licence', '2027-04-15'),
('gracel', 'Artisan', 'EF734332', 'City of Hintonville Business Licence', '2022-03-15'),
('henryw', 'Artisan', 'EF776111', 'City of Hintonville Business Licence', '2021-03-15');

INSERT INTO market_dates (date, food_capacity, artisan_capacity) VALUES
('2026-05-04', 2, 2),
('2026-05-11', 2, 2),
('2026-05-18', 2, 2),
('2026-05-25', 2, 2);

COMMIT;