-- 1. Создание схемы
CREATE SCHEMA IF NOT EXISTS habit_tracker;


-- 2. Создание таблиц

-- Пользователи
CREATE TABLE habit_tracker.users (
    id          SERIAL          PRIMARY KEY,
    username    VARCHAR(50)     NOT NULL UNIQUE
);

-- Привычки
CREATE TABLE habit_tracker.habits (
    id          SERIAL          PRIMARY KEY,
    user_id     INTEGER         NOT NULL REFERENCES habit_tracker.users(id) ON DELETE CASCADE,
    name        VARCHAR(100)    NOT NULL,
    start_date  DATE            NOT NULL DEFAULT CURRENT_DATE
);

-- Отметки выполнения
CREATE TABLE habit_tracker.habit_entries (
    id          SERIAL          PRIMARY KEY,
    habit_id    INTEGER         NOT NULL REFERENCES habit_tracker.habits(id) ON DELETE CASCADE,
    entry_date  DATE            NOT NULL,
    done        BOOLEAN         NOT NULL DEFAULT FALSE,
    UNIQUE (habit_id, entry_date)
);

-- Индексы
CREATE INDEX idx_habits_user_id      ON habit_tracker.habits(user_id);
CREATE INDEX idx_entries_habit_id    ON habit_tracker.habit_entries(habit_id);


-- 3. Создание пользователя приложения

-- Самого пользователя
CREATE USER habit_app WITH PASSWORD 'habit_pass';

-- Базу данных (если еще не создана)
-- CREATE DATABASE habit_db OWNER habit_app;


-- ============================================
-- 4. Выдача прав
-- ============================================
-- Права на схему
GRANT USAGE ON SCHEMA habit_tracker TO habit_app;

-- Права на все таблицы в схеме
GRANT SELECT, INSERT, UPDATE, DELETE ON ALL TABLES IN SCHEMA habit_tracker TO habit_app;

-- Права на последовательности (для SERIAL)
GRANT USAGE, SELECT ON ALL SEQUENCES IN SCHEMA habit_tracker TO habit_app;

-- Права на будущие таблицы (если схема будет дополняться)
ALTER DEFAULT PRIVILEGES IN SCHEMA habit_tracker
    GRANT SELECT, INSERT, UPDATE, DELETE ON TABLES TO habit_app;

ALTER DEFAULT PRIVILEGES IN SCHEMA habit_tracker
    GRANT USAGE, SELECT ON SEQUENCES TO habit_app;