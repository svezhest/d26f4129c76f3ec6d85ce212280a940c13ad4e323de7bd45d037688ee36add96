CREATE OR REPLACE FUNCTION update_property_rating()
RETURNS TRIGGER AS $$
DECLARE
  v_property_id UUID;
  v_avg_rating DECIMAL(3, 2);
  v_review_count INTEGER;
BEGIN
  SELECT b.property_id INTO v_property_id
  FROM bookings b
  WHERE b.id = NEW.booking_id;

  SELECT 
    ROUND(AVG(r.rating)::numeric, 2),
    COUNT(r.id)::integer
  INTO v_avg_rating, v_review_count
  FROM reviews r
  JOIN bookings b ON b.id = r.booking_id
  WHERE b.property_id = v_property_id;

  UPDATE properties
  SET 
    avg_rating = v_avg_rating,
    review_count = v_review_count
  WHERE id = v_property_id;

  RETURN NULL;
END;
$$ LANGUAGE plpgsql;

DROP TRIGGER IF EXISTS trg_review_insert_update_rating ON reviews;
CREATE TRIGGER trg_review_insert_update_rating
AFTER INSERT ON reviews
FOR EACH ROW
EXECUTE FUNCTION update_property_rating();
