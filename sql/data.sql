BEGIN;

INSERT INTO clients (full_name, phone)
SELECT entry.full_name, entry.phone
FROM (VALUES
    ('Анна Иванова', '+79000000001'),
    ('Олег Петров', '+79000000002'),
    ('Мария Смирнова', '+79000000003'),
    ('Ирина Волкова', '+79000000004')
) AS entry(full_name, phone)
WHERE NOT EXISTS (
    SELECT 1 FROM clients AS c WHERE c.phone = entry.phone
)
ORDER BY entry.phone;

INSERT INTO plans (name, duration_days, price)
VALUES
    ('Месячный', 30, 2500.00),
    ('Квартальный', 90, 6500.00)
ON CONFLICT (name) DO NOTHING;

INSERT INTO trainers (full_name, specialization)
SELECT entry.full_name, entry.specialization
FROM (VALUES
    ('Елена Соколова', 'Йога'),
    ('Александр Морозов', 'Растяжка')
) AS entry(full_name, specialization)
WHERE NOT EXISTS (
    SELECT 1 FROM trainers AS t WHERE t.full_name = entry.full_name
);

-- Находим номера записей по их данным, а не по порядку вставки.
WITH sample AS (
    SELECT
        (SELECT MIN(id) FROM clients WHERE phone = entry.phone) AS client_id,
        p.id AS plan_id,
        CURRENT_DATE + entry.start_offset AS start_date,
        CURRENT_DATE + entry.start_offset + p.duration_days - 1 AS end_date
    FROM (VALUES
        ('+79000000001', 'Месячный', 0),
        ('+79000000002', 'Квартальный', 0),
        ('+79000000003', 'Месячный', -27)
    ) AS entry(phone, plan_name, start_offset)
    JOIN plans AS p ON p.name = entry.plan_name
)
INSERT INTO memberships (client_id, plan_id, start_date, end_date)
SELECT client_id, plan_id, start_date, end_date
FROM sample AS s
WHERE NOT EXISTS (
    SELECT 1 FROM memberships AS m
    WHERE m.client_id = s.client_id AND m.plan_id = s.plan_id
      AND m.start_date = s.start_date
);

WITH sample AS (
    SELECT
        entry.title,
        CURRENT_DATE + 1 + entry.start_time AS start_at,
        (SELECT MIN(id) FROM trainers WHERE full_name = entry.trainer) AS trainer_id
    FROM (VALUES
        ('Йога', TIME '18:30', 'Елена Соколова'),
        ('Растяжка', TIME '19:30', 'Александр Морозов'),
        ('Растяжка для начинающих', TIME '20:30', 'Александр Морозов')
    ) AS entry(title, start_time, trainer)
)
INSERT INTO workouts (title, start_at, trainer_id)
SELECT title, start_at, trainer_id
FROM sample AS s
WHERE NOT EXISTS (
    SELECT 1 FROM workouts AS w
    WHERE w.title = s.title AND w.start_at = s.start_at AND w.trainer_id = s.trainer_id
)
ORDER BY s.start_at, s.title;

INSERT INTO bookings (client_id, workout_id)
SELECT
    (SELECT MIN(id) FROM clients WHERE phone = entry.phone),
    (SELECT MIN(id) FROM workouts
     WHERE title = entry.title AND start_at = CURRENT_DATE + 1 + entry.start_time)
FROM (VALUES
    ('+79000000001', 'Йога', TIME '18:30'),
    ('+79000000002', 'Йога', TIME '18:30'),
    ('+79000000003', 'Растяжка', TIME '19:30')
) AS entry(phone, title, start_time)
ON CONFLICT (client_id, workout_id) DO NOTHING;

COMMIT;
