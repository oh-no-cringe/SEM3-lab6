ALTER TABLE plans
ADD CONSTRAINT plans_duration_positive CHECK (duration_days > 0);