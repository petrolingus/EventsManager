-- =====================================================================
--  Организация массовых мероприятий (вариант №29)
--  Полная схема базы данных: структура + связи + каскады + тестовые данные.
--
--  Назначение: поднять всю БД за один запуск.
--  Запуск (указывайте кодировку клиента, иначе кириллица сохранится «кракозябрами»):
--    mysql -u root -p --default-character-set=utf8mb4 < schema.sql
--    -- или из контейнера:
--    docker exec -i kurs-mysql mysql -uroot -pprikol123 --default-character-set=utf8mb4 < schema.sql
--
--  ВНИМАНИЕ: файл пересоздаёт базу events_db с нуля (DROP DATABASE),
--  все текущие данные будут удалены.
--
--  СУБД: MySQL 8.0, движок InnoDB (нужен для внешних ключей).
-- =====================================================================

-- Кодировка соединения на время импорта (защита от latin1-клиента и двойной перекодировки).
SET NAMES utf8mb4;

DROP DATABASE IF EXISTS events_db;
CREATE DATABASE events_db CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE events_db;

-- ---------------------------------------------------------------------
--  ТАБЛИЦЫ
--  Порядок создания важен: родительские таблицы идут раньше дочерних,
--  чтобы внешние ключи ссылались на уже существующие таблицы.
-- ---------------------------------------------------------------------

-- Организаторы (корень цепочки связей)
CREATE TABLE Organizers (
    organizer_id   INT AUTO_INCREMENT PRIMARY KEY,
    organizer_name VARCHAR(255) NOT NULL,
    contacts       VARCHAR(255)
) ENGINE=InnoDB;

-- Массовые мероприятия. Каждое мероприятие проводит один организатор.
-- Удаление организатора каскадно удаляет его мероприятия (и всё, что под ними).
CREATE TABLE Events (
    event_id     INT AUTO_INCREMENT PRIMARY KEY,
    event_name   VARCHAR(255) NOT NULL,
    event_date   DATETIME NOT NULL,
    organizer_id INT NOT NULL,
    CONSTRAINT fk_events_organizer
        FOREIGN KEY (organizer_id) REFERENCES Organizers(organizer_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- Павильоны. Каждый павильон относится к одному мероприятию.
CREATE TABLE Stalls (
    stall_id      INT AUTO_INCREMENT PRIMARY KEY,
    stall_name    VARCHAR(255) NOT NULL,
    booth_location VARCHAR(150),
    event_id      INT NOT NULL,
    CONSTRAINT fk_stalls_event
        FOREIGN KEY (event_id) REFERENCES Events(event_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- Волонтёры. Каждый волонтёр закреплён за одним мероприятием.
CREATE TABLE Volunteers (
    volunteer_id   INT AUTO_INCREMENT PRIMARY KEY,
    volunteer_name VARCHAR(255) NOT NULL,
    duties         TEXT,
    event_id       INT NOT NULL,
    CONSTRAINT fk_volunteers_event
        FOREIGN KEY (event_id) REFERENCES Events(event_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- Материалы и ресурсы. Закреплены за конкретным павильоном.
CREATE TABLE Supplies (
    supply_id          INT AUTO_INCREMENT PRIMARY KEY,
    supply_name        VARCHAR(255) NOT NULL,
    quantity_available INT DEFAULT 0,
    stall_id           INT NOT NULL,
    CONSTRAINT fk_supplies_stall
        FOREIGN KEY (stall_id) REFERENCES Stalls(stall_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- Участники. Один участник может посещать несколько мероприятий,
-- поэтому связь с Events реализована через таблицу-связку (многие-ко-многим).
CREATE TABLE Participants (
    participant_id     INT AUTO_INCREMENT PRIMARY KEY,
    participant_name   VARCHAR(255) NOT NULL,
    participation_role VARCHAR(100)
) ENGINE=InnoDB;

-- Связка «мероприятие <-> участник» (многие-ко-многим).
-- Составной первичный ключ не допускает дубликатов пары.
CREATE TABLE EventParticipants (
    event_id       INT NOT NULL,
    participant_id INT NOT NULL,
    PRIMARY KEY (event_id, participant_id),
    CONSTRAINT fk_ep_event
        FOREIGN KEY (event_id) REFERENCES Events(event_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_ep_participant
        FOREIGN KEY (participant_id) REFERENCES Participants(participant_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- Пользователи приложения. Используются для входа и разделения прав.
-- Пароль хранится открытым текстом (учебный проект).
CREATE TABLE Users (
    user_id   INT AUTO_INCREMENT PRIMARY KEY,
    username  VARCHAR(100) NOT NULL UNIQUE,
    password  VARCHAR(255) NOT NULL,
    role      ENUM('admin','user') NOT NULL DEFAULT 'user',
    full_name VARCHAR(255),
    email     VARCHAR(255)
) ENGINE=InnoDB;

-- ---------------------------------------------------------------------
--  ТЕСТОВЫЕ ДАННЫЕ
--  id заданы явно, чтобы внешние ключи ссылались на корректные строки.
-- ---------------------------------------------------------------------

INSERT INTO Organizers (organizer_id, organizer_name, contacts) VALUES
(1, 'ООО "Арт-Ивент"',     'info@artevent.com, +7(999)123-45-67'),
(2, 'Мэрия города',         'cityhall@gov.local, +7(495)000-00-00'),
(3, 'Фонд "Доброе сердце"', 'help@goodheart.org, +7(800)555-35-35');

INSERT INTO Events (event_id, event_name, event_date, organizer_id) VALUES
(1, 'Городской музыкальный фестиваль', '2026-08-15 14:00:00', 1),
(2, 'Выставка современных технологий', '2026-09-10 10:00:00', 2),
(3, 'Благотворительный марафон',       '2026-07-20 08:00:00', 3),
(4, 'Ярмарка фермерских продуктов',    '2026-10-05 09:00:00', 2);

INSERT INTO Stalls (stall_id, stall_name, booth_location, event_id) VALUES
(1, 'Сцена А',            'Главная площадь, Сектор 1', 1),
(2, 'Техно-зона',         'Павильон №3, Место 15',      2),
(3, 'Фуд-корт "Вкусно"',  'Аллея парка, Сектор 2',      1),
(4, 'Медицинский пункт',  'Входная группа, Сектор 0',   3);

INSERT INTO Volunteers (volunteer_id, volunteer_name, duties, event_id) VALUES
(1, 'Ольга Новикова',    'Регистрация участников, выдача бейджей',        1),
(2, 'Дмитрий Морозов',   'Навигация посетителей, помощь на парковке',     1),
(3, 'Екатерина Волкова', 'Помощь на фуд-корте, уборка',                   4),
(4, 'Сергей Лебедев',    'Техническая поддержка на сцене',                1);

INSERT INTO Supplies (supply_id, supply_name, quantity_available, stall_id) VALUES
(1, 'Бейджи и шнурки',                  1500, 1),
(2, 'Бутылки с питьевой водой (0.5л)',  3000, 3),
(3, 'Рации для персонала',                45, 1),
(4, 'Медицинская аптечка',                 5, 4),
(5, 'Раздаточные материалы (буклеты)',  5000, 2);

INSERT INTO Participants (participant_id, participant_name, participation_role) VALUES
(1, 'Иван Иванов',      'Спикер'),
(2, 'Мария Смирнова',   'Специальный гость'),
(3, 'Алексей Петров',   'Участник выставки'),
(4, 'Анна Сидорова',    'Музыкант'),
(5, 'Евгений Кузнецов', 'Зритель VIP');

-- Кто на каком мероприятии участвует (многие-ко-многим).
INSERT INTO EventParticipants (event_id, participant_id) VALUES
(1, 1), (1, 4), (1, 5),   -- фестиваль: спикер, музыкант, VIP
(2, 1), (2, 3),           -- выставка: спикер, участник выставки
(3, 2),                   -- марафон: специальный гость
(4, 2), (4, 5);           -- ярмарка: специальный гость, VIP

INSERT INTO Users (user_id, username, password, role, full_name, email) VALUES
(1, 'admin', 'admin123', 'admin', 'Администратор системы', 'admin@events.local'),
(2, 'user',  'user123',  'user',  'Обычный пользователь',  'user@events.local');
