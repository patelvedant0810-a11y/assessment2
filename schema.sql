-- Pedal Point (Sabarmati Riverfront, Ahmedabad)
-- Module 5: Database Schema & Seed Data

DROP DATABASE IF EXISTS rental_db;
CREATE DATABASE rental_db;
USE rental_db;

CREATE TABLE customers (
    customer_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    city VARCHAR(100) NOT NULL
);

CREATE TABLE items (
    item_code INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    type VARCHAR(50) NOT NULL,
    rate DECIMAL(10, 2) NOT NULL,
    deposit DECIMAL(10, 2) NOT NULL,
    available BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE rentals (
    rental_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT NOT NULL,
    item_code INT NOT NULL,
    start_date DATE NOT NULL,
    days INT NOT NULL,
    amount DECIMAL(10, 2) NOT NULL,
    CONSTRAINT fk_rentals_customer FOREIGN KEY (customer_id) REFERENCES customers(customer_id),
    CONSTRAINT fk_rentals_item FOREIGN KEY (item_code) REFERENCES items(item_code)
);

-- Seed Customers
INSERT INTO customers (customer_id, name, city) VALUES
(1, 'Aman', 'Ahmedabad'),
(2, 'Bela', 'Surat'),
(3, 'Chirag', 'Vadodara'),
(4, 'Disha', 'Rajkot');

-- Seed 6 Items
INSERT INTO items (item_code, name, type, rate, deposit, available) VALUES
(101, 'Roadster', 'City bike', 150.00, 500.00, TRUE),
(102, 'Breeze', 'City bike', 150.00, 500.00, TRUE),
(103, 'Ridge', 'Geared bike', 250.00, 1000.00, TRUE),
(104, 'Trail', 'Geared bike', 250.00, 1000.00, TRUE),
(105, 'Sparky', 'Kids bike', 100.00, 300.00, TRUE),
(106, 'Tiny', 'Kids bike', 100.00, 300.00, TRUE);

-- Seed 8 Rentals
INSERT INTO rentals (rental_id, customer_id, item_code, start_date, days, amount) VALUES
(1, 1, 101, '2026-06-05', 2, 300.00),
(2, 2, 103, '2026-06-12', 3, 750.00),
(3, 2, 105, '2026-06-20', 1, 100.00),
(4, 3, 102, '2026-06-28', 4, 600.00),
(5, 1, 104, '2026-07-02', 2, 500.00),
(6, 3, 106, '2026-07-08', 3, 200.00),
(7, 2, 101, '2026-07-15', 5, 750.00),
(8, 1, 105, '2026-07-22', 2, 200.00);
