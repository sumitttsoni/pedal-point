-- Pedal Point: database schema + seed data (M5-A1, R6)
-- Run this first. Safe to run any number of times.
DROP DATABASE IF EXISTS rental_db;
CREATE DATABASE rental_db;
USE rental_db;

CREATE TABLE customers (
    customer_id INT          NOT NULL AUTO_INCREMENT,
    name        VARCHAR(50)  NOT NULL,
    city        VARCHAR(50)  NOT NULL,
    PRIMARY KEY (customer_id)
);

CREATE TABLE items (
    item_code INT           NOT NULL,
    name      VARCHAR(50)   NOT NULL,
    type      VARCHAR(20)   NOT NULL,
    rate      DECIMAL(8,2)  NOT NULL,
    deposit   DECIMAL(8,2)  NOT NULL,
    available TINYINT(1)    NOT NULL DEFAULT 1,
    PRIMARY KEY (item_code)
);

CREATE TABLE rentals (
    rental_id   INT            NOT NULL AUTO_INCREMENT,
    customer_id INT            NOT NULL,
    item_code   INT            NOT NULL,
    start_date  DATE           NOT NULL,
    days        INT            NOT NULL,
    amount      DECIMAL(10,2)  NOT NULL,
    PRIMARY KEY (rental_id),
    FOREIGN KEY (customer_id) REFERENCES customers (customer_id),
    FOREIGN KEY (item_code)   REFERENCES items (item_code)
);

-- The six bikes
INSERT INTO items (item_code, name, type, rate, deposit, available) VALUES
    (101, 'Roadster', 'City bike',   150.00,  500.00, 1),
    (102, 'Breeze',   'City bike',   150.00,  500.00, 1),
    (103, 'Ridge',    'Geared bike', 250.00, 1000.00, 1),
    (104, 'Trail',    'Geared bike', 250.00, 1000.00, 1),
    (105, 'Sparky',   'Kids bike',   100.00,  300.00, 1),
    (106, 'Tiny',     'Kids bike',   100.00,  300.00, 1);

-- Seed customers
INSERT INTO customers (customer_id, name, city) VALUES
    (1, 'Aman',   'Ahmedabad'),
    (2, 'Bela',   'Surat'),
    (3, 'Chirag', 'Vadodara'),
    (4, 'Disha',  'Rajkot');

-- Seed rentals (the trigger does not exist yet, so items stay available)
INSERT INTO rentals (rental_id, customer_id, item_code, start_date, days, amount) VALUES
    (1, 1, 101, '2026-06-05', 2, 300.00),
    (2, 2, 103, '2026-06-12', 3, 750.00),
    (3, 2, 105, '2026-06-20', 1, 100.00),
    (4, 3, 102, '2026-06-28', 4, 600.00),
    (5, 1, 104, '2026-07-02', 2, 500.00),
    (6, 3, 106, '2026-07-08', 3, 200.00),
    (7, 2, 101, '2026-07-15', 5, 750.00),
    (8, 1, 105, '2026-07-22', 2, 200.00);
