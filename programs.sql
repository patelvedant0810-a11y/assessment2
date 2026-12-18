-- Pedal Point: Stored Procedures & Trigger (D1, D5)
USE rental_db;

DROP PROCEDURE IF EXISTS monthly_summary;
DROP PROCEDURE IF EXISTS new_rental;
DROP TRIGGER IF EXISTS trg_after_rental_insert;

DELIMITER //

CREATE TRIGGER trg_after_rental_insert
AFTER INSERT ON rentals
FOR EACH ROW
BEGIN
    UPDATE items
    SET available = FALSE
    WHERE item_code = NEW.item_code;
END //

CREATE PROCEDURE monthly_summary(IN p_month INT, IN p_year INT)
BEGIN
    SELECT
        i.type AS bike_type,
        COUNT(r.rental_id) AS total_rentals,
        COALESCE(SUM(r.amount), 0.00) AS type_revenue
    FROM rentals r
    JOIN items i ON r.item_code = i.item_code
    WHERE MONTH(r.start_date) = p_month
      AND YEAR(r.start_date) = p_year
    GROUP BY i.type
    ORDER BY i.type;

    SELECT
        COALESCE(SUM(amount), 0.00) AS grand_total
    FROM rentals
    WHERE MONTH(start_date) = p_month
      AND YEAR(start_date) = p_year;
END //

CREATE PROCEDURE new_rental(
    IN p_customer_id INT,
    IN p_item_code INT,
    IN p_start_date DATE,
    IN p_days INT,
    IN p_amount DECIMAL(10, 2)
)
BEGIN
    DECLARE v_available BOOLEAN DEFAULT FALSE;

    START TRANSACTION;

    SELECT available INTO v_available
    FROM items
    WHERE item_code = p_item_code
    FOR UPDATE;

    IF v_available = TRUE THEN
        INSERT INTO rentals (customer_id, item_code, start_date, days, amount)
        VALUES (p_customer_id, p_item_code, p_start_date, p_days, p_amount);
        COMMIT;
        SELECT CONCAT('Rental added for item ', p_item_code) AS status;
    ELSE
        ROLLBACK;
        SELECT 'Item not available' AS status;
    END IF;
END //

DELIMITER ;
