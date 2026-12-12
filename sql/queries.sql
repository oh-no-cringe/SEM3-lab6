-- 1. Расписание на выбранную дату
SELECT w.id, w.title AS workout, w.start_at, t.full_name AS trainer
FROM workouts AS w
INNER JOIN trainers AS t ON t.id = w.trainer_id
WHERE w.start_at::date = COALESCE(NULLIF('', '')::date, CURRENT_DATE + 1)
ORDER BY w.start_at, w.id;

-- 2. Участники выбранного занятия
SELECT w.title AS workout, c.full_name AS client
FROM bookings AS b
INNER JOIN clients AS c ON c.id = b.client_id
INNER JOIN workouts AS w ON w.id = b.workout_id
WHERE w.id = 1::integer
ORDER BY c.full_name, c.id;

-- 3. Клиенты с действующими абонементами
SELECT c.full_name AS client, p.name AS plan, m.start_date, m.end_date
FROM memberships AS m
INNER JOIN clients AS c ON c.id = m.client_id
INNER JOIN plans AS p ON p.id = m.plan_id
WHERE CURRENT_DATE BETWEEN m.start_date AND m.end_date
ORDER BY m.end_date, c.full_name;

-- 4. Клиенты без записей
SELECT c.id, c.full_name, c.phone
FROM clients AS c
LEFT JOIN bookings AS b ON b.client_id = c.id
WHERE b.id IS NULL
ORDER BY c.full_name, c.id;

-- 5. Количество записей на каждое занятие
SELECT w.id, w.title, w.start_at, COUNT(b.id) AS booking_count
FROM workouts AS w
LEFT JOIN bookings AS b ON b.workout_id = w.id
GROUP BY w.id, w.title, w.start_at
ORDER BY w.start_at, w.id;

-- 6. Занятия с заданным минимумом записей
SELECT w.id, w.title, w.start_at, COUNT(b.id) AS booking_count
FROM workouts AS w
INNER JOIN bookings AS b ON b.workout_id = w.id
GROUP BY w.id, w.title, w.start_at
HAVING COUNT(b.id) >= 2::integer
ORDER BY booking_count DESC, w.start_at, w.id;

-- 7. Абонементы, которые скоро заканчиваются
SELECT c.full_name AS client, p.name AS plan,
       m.end_date, m.end_date - CURRENT_DATE AS days_left
FROM memberships AS m
INNER JOIN clients AS c ON c.id = m.client_id
INNER JOIN plans AS p ON p.id = m.plan_id
WHERE m.start_date <= CURRENT_DATE
  AND m.end_date BETWEEN CURRENT_DATE AND CURRENT_DATE + 7::integer
ORDER BY m.end_date, c.full_name;

-- 8. Добавить клиента
INSERT INTO clients (full_name, phone)
VALUES ('Денис Козлов', '+79000000005')
RETURNING id, full_name, phone;

-- 9. Изменить телефон клиента
UPDATE clients
SET phone = '+79000000101'
WHERE id = 1::integer
RETURNING id, full_name, phone;

-- 10. Отменить запись клиента на занятие
DELETE FROM bookings
WHERE client_id = 1::integer AND workout_id = 1::integer
RETURNING id, client_id, workout_id;
