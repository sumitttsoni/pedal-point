-- Pedal Point: stored procedures and trigger (M5-A1, R8)
-- Run after schema.sql (queries.sql may run before or after).
USE rental_db;

DROP PROCEDURE IF EXISTS monthly_summary;
DROP PROCEDURE IF EXISTS new_rental;
DROP TRIGGER   IF EXISTS mark_item_unavailable;

DELIMITER //

-- D1: rentals and money per bike type for one month, plus a grand total
CREATE PROCEDURE monthly_summary(IN p_month INT, IN p_year INT)
BEGIN
    SELECT bike_type, rentals, total_amount
    FROM (
        SELECT i.type AS bike_type,
               COUNT(*) AS rentals,
               SUM(r.amount) AS total_amount,
               0 AS sort_key
        FROM rentals r
        JOIN items i ON i.item_code = r.item_code
        WHERE MONTH(r.start_date) = p_month
          AND YEAR(r.start_date)  = p_year
        GROUP BY i.type
        UNION ALL
        SELECT 'Total',
               COUNT(*),
               COALESCE(SUM(r.amount), 0),
               1
        FROM rentals r
        WHERE MONTH(r.start_date) = p_month
          AND YEAR(r.start_date)  = p_year
    ) AS summary
    ORDER BY sort_key, bike_type;
END //

-- D5: rent an item only if it is available, all inside one transaction
CREATE PROCEDURE new_rental(
    IN p_customer INT,
    IN p_item     INT,
    IN p_date     DATE,
    IN p_days     INT,
    IN p_amount   DECIMAL(10,2)
)
BEGIN
    DECLARE v_available TINYINT DEFAULT NULL;

    -- any error (e.g. unknown customer): undo everything and re-raise
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    START TRANSACTION;

    -- lock the item row so two counters cannot rent it at the same moment
    SELECT available INTO v_available
    FROM items
    WHERE item_code = p_item
    FOR UPDATE;

    IF v_available IS NULL THEN
        ROLLBACK;
        SELECT 'Item not found' AS message;
    ELSEIF v_available = 1 THEN
        INSERT INTO rentals (customer_id, item_code, start_date, days, amount)
        VALUES (p_customer, p_item, p_date, p_days, p_amount);
        -- the AFTER INSERT trigger marks the item unavailable
        COMMIT;
        SELECT CONCAT('Rental ', LAST_INSERT_ID(), ' added') AS message;
    ELSE
        ROLLBACK;
        SELECT 'Item not available' AS message;
    END IF;
END //

-- Every new rental takes its item off the shelf
CREATE TRIGGER mark_item_unavailable
AFTER INSERT ON rentals
FOR EACH ROW
BEGIN
    UPDATE items SET available = 0 WHERE item_code = NEW.item_code;
END //

DELIMITER ;
