#pragma once
#include <mysqlx/xdevapi.h>
#include <iostream>

inline void initDatabase(mysqlx::Session& session) {
    try {
        // Создаём базу данных если её ещё нет
        session.sql("CREATE DATABASE IF NOT EXISTS rpg_parallel").execute();
        session.sql("USE rpg_parallel").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS class (
                id_class INT AUTO_INCREMENT PRIMARY KEY,
                name VARCHAR(30) NOT NULL,
                description VARCHAR(200),
                base_hp INT DEFAULT 0,
                base_mp INT DEFAULT 0,
                main_stat VARCHAR(20)
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS item (
                id_item INT AUTO_INCREMENT PRIMARY KEY,
                name VARCHAR(50) NOT NULL,
                type VARCHAR(20),
                rarity VARCHAR(20),
                weight DECIMAL(5,2),
                cost INT DEFAULT 0,
                description VARCHAR(200),
                req_level INT DEFAULT 1
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS location (
                id_location INT AUTO_INCREMENT PRIMARY KEY,
                name VARCHAR(100) NOT NULL,
                type VARCHAR(30),
                description VARCHAR(500),
                rec_level INT DEFAULT 1,
                climate VARCHAR(30),
                status VARCHAR(20) DEFAULT 'Доступна',
                max_players INT DEFAULT 50
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS player (
                id_player INT AUTO_INCREMENT PRIMARY KEY,
                login VARCHAR(30) NOT NULL UNIQUE,
                email VARCHAR(50) NOT NULL UNIQUE,
                password_hash VARCHAR(64) NOT NULL,
                reg_date DATE,
                account_status VARCHAR(20) DEFAULT 'Активен'
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS `character` (
                id_character INT AUTO_INCREMENT PRIMARY KEY,
                id_player INT NOT NULL,
                id_class INT NOT NULL,
                name VARCHAR(30) NOT NULL,
                level INT DEFAULT 1,
                experience INT DEFAULT 0,
                max_hp INT DEFAULT 100,
                max_mp INT DEFAULT 50,
                strength INT DEFAULT 10,
                agility INT DEFAULT 10,
                intellect INT DEFAULT 10,
                created_at DATE,
                FOREIGN KEY (id_player) REFERENCES player(id_player)
                    ON UPDATE CASCADE ON DELETE CASCADE,
                FOREIGN KEY (id_class) REFERENCES class(id_class)
                    ON UPDATE CASCADE ON DELETE RESTRICT
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS npc (
                id_npc INT AUTO_INCREMENT PRIMARY KEY,
                id_location INT NOT NULL,
                name VARCHAR(50) NOT NULL,
                type VARCHAR(30),
                level INT DEFAULT 1,
                hp INT DEFAULT 100,
                reward_exp INT DEFAULT 0,
                reward_gold INT DEFAULT 0,
                FOREIGN KEY (id_location) REFERENCES location(id_location)
                    ON UPDATE CASCADE ON DELETE RESTRICT
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS skill (
                id_skill INT AUTO_INCREMENT PRIMARY KEY,
                id_class INT NOT NULL,
                name VARCHAR(50) NOT NULL,
                description VARCHAR(200),
                type VARCHAR(20),
                damage INT DEFAULT 0,
                mana_cost INT DEFAULT 0,
                cooldown_sec INT DEFAULT 0,
                min_level INT DEFAULT 1,
                FOREIGN KEY (id_class) REFERENCES class(id_class)
                    ON UPDATE CASCADE ON DELETE CASCADE
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS quest (
                id_quest INT AUTO_INCREMENT PRIMARY KEY,
                id_npc INT NOT NULL,
                name VARCHAR(100) NOT NULL,
                description VARCHAR(500),
                `condition` VARCHAR(200),
                type VARCHAR(20),
                min_level INT DEFAULT 1,
                reward_exp INT DEFAULT 0,
                reward_gold INT DEFAULT 0,
                FOREIGN KEY (id_npc) REFERENCES npc(id_npc)
                    ON UPDATE CASCADE ON DELETE RESTRICT
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS inventory (
                id_inventory INT AUTO_INCREMENT PRIMARY KEY,
                id_character INT NOT NULL,
                id_item INT NOT NULL,
                quantity INT DEFAULT 1,
                slot VARCHAR(20),
                hotkey_slot INT,
                FOREIGN KEY (id_character) REFERENCES `character`(id_character)
                    ON UPDATE CASCADE ON DELETE CASCADE,
                FOREIGN KEY (id_item) REFERENCES item(id_item)
                    ON UPDATE CASCADE ON DELETE RESTRICT
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS quest_progress (
                id_progress INT AUTO_INCREMENT PRIMARY KEY,
                id_character INT NOT NULL,
                id_quest INT NOT NULL,
                status VARCHAR(20) DEFAULT 'Активен',
                progress_value INT DEFAULT 0,
                date_started DATE,
                date_finished DATE,
                FOREIGN KEY (id_character) REFERENCES `character`(id_character)
                    ON UPDATE CASCADE ON DELETE CASCADE,
                FOREIGN KEY (id_quest) REFERENCES quest(id_quest)
                    ON UPDATE CASCADE ON DELETE RESTRICT
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS dialog (
                id_dialog INT AUTO_INCREMENT PRIMARY KEY,
                id_npc INT NOT NULL,
                id_quest INT,
                replica_text VARCHAR(500),
                state VARCHAR(20) DEFAULT 'Активен',
                order_num INT DEFAULT 1,
                FOREIGN KEY (id_npc) REFERENCES npc(id_npc)
                    ON UPDATE CASCADE ON DELETE CASCADE,
                FOREIGN KEY (id_quest) REFERENCES quest(id_quest)
                    ON UPDATE CASCADE ON DELETE RESTRICT
            )
        )").execute();

        session.sql(R"(
            CREATE TABLE IF NOT EXISTS achievement (
                id_achievement INT AUTO_INCREMENT PRIMARY KEY,
                id_player INT NOT NULL,
                name VARCHAR(100) NOT NULL,
                description VARCHAR(200),
                type VARCHAR(30),
                reward_exp INT DEFAULT 0,
                reward_gold INT DEFAULT 0,
                FOREIGN KEY (id_player) REFERENCES player(id_player)
                    ON UPDATE CASCADE ON DELETE CASCADE
            )
        )").execute();

        std::cout << "База данных успешно инициализирована" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Ошибка инициализации базы данных: " << e.what() << std::endl;
    }
}