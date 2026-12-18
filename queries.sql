-- Pedal Point: View & Analytical Queries (D2 - D4)
USE rental_db;

CREATE OR REPLACE VIEW rental_details AS
SELECT
    r.rental_id,
    c.customer_id,
    c.name AS customer,
    i.name AS item,
    i.type,
    r.start_date,
    r.days,
    r.amount
FROM rentals r
JOIN customers c ON r.customer_id = c.customer_id
JOIN items i ON r.item_code = i.item_code;

-- D2: View rental_details for customer 2, newest first, plus total
SELECT rental_id, customer, item, type, start_date, days, amount
FROM rental_details
WHERE customer_id = 2
ORDER BY start_date DESC;

SELECT SUM(amount) AS total_customer_2
FROM rental_details
WHERE customer_id = 2;

-- D3: Rentals above the average amount (subquery)
SELECT AVG(amount) AS average_rental_amount FROM rentals;

SELECT rental_id, customer_id, item_code, start_date, days, amount
FROM rentals
WHERE amount > (SELECT AVG(amount) FROM rentals)
ORDER BY rental_id;

-- D4: Customers with no rentals (LEFT JOIN)
SELECT c.customer_id, c.name, c.city
FROM customers c
LEFT JOIN rentals r ON c.customer_id = r.customer_id
WHERE r.rental_id IS NULL;
