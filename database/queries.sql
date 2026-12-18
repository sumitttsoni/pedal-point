-- Pedal Point: view and report queries (M5-A1, R7)
-- Run after schema.sql.
USE rental_db;

-- The view: one readable row per rental
CREATE OR REPLACE VIEW rental_details AS
SELECT r.rental_id,
       c.name       AS customer,
       i.name       AS item,
       i.type       AS type,
       r.start_date,
       r.days,
       r.amount
FROM rentals r
JOIN customers c ON c.customer_id = r.customer_id
JOIN items i     ON i.item_code   = r.item_code;

-- D2: customer 2 (Bela), newest first -> rentals 7, 3, 2
SELECT * FROM rental_details
WHERE customer = 'Bela'
ORDER BY start_date DESC;

-- D2 total -> Rs. 1600.00
SELECT SUM(amount) AS total_amount
FROM rental_details
WHERE customer = 'Bela';

-- D3: rentals above the average (subquery) -> average 425.00; rentals 2, 4, 5, 7
SELECT AVG(amount) AS average_amount FROM rentals;

SELECT rental_id, customer, item, amount
FROM rental_details
WHERE amount > (SELECT AVG(amount) FROM rentals)
ORDER BY rental_id;

-- D4: customers with no rentals (LEFT JOIN) -> Disha only
SELECT c.customer_id, c.name, c.city
FROM customers c
LEFT JOIN rentals r ON r.customer_id = c.customer_id
WHERE r.rental_id IS NULL;
