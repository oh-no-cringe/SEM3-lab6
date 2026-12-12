#include "queries.h"

const char* const queries[] = {
    R"sql(
SELECT w.id, w.title AS workout, w.start_at, t.full_name AS trainer
FROM workouts AS w
INNER JOIN trainers AS t ON t.id = w.trainer_id
WHERE w.start_at::date = COALESCE(NULLIF($1, '')::date, CURRENT_DATE + 1)
ORDER BY w.start_at, w.id
)sql",

    R"sql(
SELECT w.title AS workout, c.full_name AS client
FROM bookings AS b
INNER JOIN clients AS c ON c.id = b.client_id
INNER JOIN workouts AS w ON w.id = b.workout_id
WHERE w.id = $1::integer
ORDER BY c.full_name, c.id
)sql",

    R"sql(
SELECT c.full_name AS client, p.name AS plan, m.start_date, m.end_date
FROM memberships AS m
INNER JOIN clients AS c ON c.id = m.client_id
INNER JOIN plans AS p ON p.id = m.plan_id
WHERE CURRENT_DATE BETWEEN m.start_date AND m.end_date
ORDER BY m.end_date, c.full_name
)sql",

    R"sql(
SELECT c.id, c.full_name, c.phone
FROM clients AS c
LEFT JOIN bookings AS b ON b.client_id = c.id
WHERE b.id IS NULL
ORDER BY c.full_name, c.id
)sql",

    R"sql(
SELECT w.id, w.title, w.start_at, COUNT(b.id) AS booking_count
FROM workouts AS w
LEFT JOIN bookings AS b ON b.workout_id = w.id
GROUP BY w.id, w.title, w.start_at
ORDER BY w.start_at, w.id
)sql",

    R"sql(
SELECT w.id, w.title, w.start_at, COUNT(b.id) AS booking_count
FROM workouts AS w
INNER JOIN bookings AS b ON b.workout_id = w.id
GROUP BY w.id, w.title, w.start_at
HAVING COUNT(b.id) >= $1::integer
ORDER BY booking_count DESC, w.start_at, w.id
)sql",

    R"sql(
SELECT c.full_name AS client, p.name AS plan,
       m.end_date, m.end_date - CURRENT_DATE AS days_left
FROM memberships AS m
INNER JOIN clients AS c ON c.id = m.client_id
INNER JOIN plans AS p ON p.id = m.plan_id
WHERE m.start_date <= CURRENT_DATE
  AND m.end_date BETWEEN CURRENT_DATE AND CURRENT_DATE + $1::integer
ORDER BY m.end_date, c.full_name
)sql",

    R"sql(
INSERT INTO clients (full_name, phone)
VALUES ($1, $2)
RETURNING id, full_name, phone
)sql",

    R"sql(
UPDATE clients
SET phone = $2
WHERE id = $1::integer
RETURNING id, full_name, phone
)sql",

    R"sql(
DELETE FROM bookings
WHERE client_id = $1::integer AND workout_id = $2::integer
RETURNING id, client_id, workout_id
)sql",
};

int query_count() {
    return sizeof(queries) / sizeof(queries[0]);
}

const char* get_query(int choice) {
    return queries[choice - 1];
}
