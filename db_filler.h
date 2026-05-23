#pragma once
#include <mysqlx/xdevapi.h>
#include <iostream>
#include <string>
#include <vector>
#include "generator.h"
#include <omp.h>

// Открывает новое подключение к MySQL для текущего потока
mysqlx::Session openConnection() {
    mysqlx::Session session("localhost", 33060, "root", "qwerty");
    session.sql("USE rpg_parallel").execute();
    return session;
}


// Вставляет N записей в таблицу class
void fillClass(int n, bool parallel) {
    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();
            std::vector<std::string> stats = {"strength", "agility", "intellect"};

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO class (name, description, base_hp, base_mp, main_stat) VALUES ('"
                    + randomString(8) + "', '"
                    + randomString(20) + "', "
                    + std::to_string(randomInt(50, 200)) + ", "
                    + std::to_string(randomInt(20, 100)) + ", '"
                    + randomFrom(stats) + "')";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в class: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();
        std::vector<std::string> stats = {"strength", "agility", "intellect"};

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO class (name, description, base_hp, base_mp, main_stat) VALUES ('"
                + randomString(8) + "', '"
                + randomString(20) + "', "
                + std::to_string(randomInt(50, 200)) + ", "
                + std::to_string(randomInt(20, 100)) + ", '"
                + randomFrom(stats) + "')";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в class: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу item
void fillItem(int n, bool parallel) {
    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();
            std::vector<std::string> types = {"weapon", "armor", "potion", "accessory"};
            std::vector<std::string> rarities = {"common", "rare", "epic", "legendary"};

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO item (name, type, rarity, weight, cost, description, req_level) VALUES ('"
                    + randomString(10) + "', '"
                    + randomFrom(types) + "', '"
                    + randomFrom(rarities) + "', "
                    + std::to_string(randomInt(1, 50)) + ".0, "
                    + std::to_string(randomInt(10, 10000)) + ", '"
                    + randomString(20) + "', "
                    + std::to_string(randomInt(1, 60)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в item: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();
        std::vector<std::string> types = {"weapon", "armor", "potion", "accessory"};
        std::vector<std::string> rarities = {"common", "rare", "epic", "legendary"};

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO item (name, type, rarity, weight, cost, description, req_level) VALUES ('"
                + randomString(10) + "', '"
                + randomFrom(types) + "', '"
                + randomFrom(rarities) + "', "
                + std::to_string(randomInt(1, 50)) + ".0, "
                + std::to_string(randomInt(10, 10000)) + ", '"
                + randomString(20) + "', "
                + std::to_string(randomInt(1, 60)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в item: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу location
void fillLocation(int n, bool parallel) {
    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();
            std::vector<std::string> types = {"dungeon", "forest", "city", "desert", "cave"};
            std::vector<std::string> climates = {"tropical", "cold", "temperate", "arid"};
            std::vector<std::string> statuses = {"Доступна", "Недоступна", "Временно закрыта"};

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO location (name, type, description, rec_level, climate, status, max_players) VALUES ('"
                    + randomString(10) + "', '"
                    + randomFrom(types) + "', '"
                    + randomString(30) + "', "
                    + std::to_string(randomInt(1, 60)) + ", '"
                    + randomFrom(climates) + "', '"
                    + randomFrom(statuses) + "', "
                    + std::to_string(randomInt(10, 100)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в location: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();
        std::vector<std::string> types = {"dungeon", "forest", "city", "desert", "cave"};
        std::vector<std::string> climates = {"tropical", "cold", "temperate", "arid"};
        std::vector<std::string> statuses = {"Доступна", "Недоступна", "Временно закрыта"};

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO location (name, type, description, rec_level, climate, status, max_players) VALUES ('"
                + randomString(10) + "', '"
                + randomFrom(types) + "', '"
                + randomString(30) + "', "
                + std::to_string(randomInt(1, 60)) + ", '"
                + randomFrom(climates) + "', '"
                + randomFrom(statuses) + "', "
                + std::to_string(randomInt(10, 100)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в location: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу player
void fillPlayer(int n, bool parallel) {
    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();
            std::vector<std::string> statuses = {"Активен", "Заблокирован", "Неактивен"};

            #pragma omp for
            for (int i = 0; i < n; i++) {
                int threadId = omp_get_thread_num();
                int threadNum = omp_get_thread_num();
                std::string login = randomString(8) + std::to_string(threadId) + "_" + std::to_string(i);
                std::string email = randomString(6) + std::to_string(threadNum) + "_" + std::to_string(i) + "@mail.com";

                std::string sql = "INSERT INTO player (login, email, password_hash, reg_date, account_status) VALUES ('"
                    + login + "', '"
                    + email + "', '"
                    + randomString(32) + "', '"
                    + randomDate() + "', '"
                    + randomFrom(statuses) + "')";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в player: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();
        std::vector<std::string> statuses = {"Активен", "Заблокирован", "Неактивен"};

        for (int i = 0; i < n; i++) {
            std::string login = randomString(8) + std::to_string(randomInt(1, 99999));
            std::string email = randomString(6) + std::to_string(randomInt(1, 99999)) + "@mail.com";

            std::string sql = "INSERT INTO player (login, email, password_hash, reg_date, account_status) VALUES ('"
                + login + "', '"
                + email + "', '"
                + randomString(32) + "', '"
                + randomDate() + "', '"
                + randomFrom(statuses) + "')";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в player: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу character
// Требует чтобы в базе уже были записи в player и class
void fillCharacter(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> playerIds, classIds;

    auto playerResult = mainSession.sql("SELECT id_player FROM player").execute();
    for (auto row : playerResult.fetchAll()) {
        playerIds.push_back(row[0].get<int>());
    }

    auto classResult = mainSession.sql("SELECT id_class FROM class").execute();
    for (auto row : classResult.fetchAll()) {
        classIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (playerIds.empty() || classIds.empty()) {
        std::cerr << "Невозможно заполнить character: нет записей в player или class" << std::endl;
        return;
    }

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO `character` (id_player, id_class, name, level, experience, max_hp, max_mp, strength, agility, intellect, created_at) VALUES ("
                    + std::to_string(playerIds[randomInt(0, playerIds.size() - 1)]) + ", "
                    + std::to_string(classIds[randomInt(0, classIds.size() - 1)]) + ", '"
                    + randomString(10) + "', "
                    + std::to_string(randomInt(1, 60)) + ", "
                    + std::to_string(randomInt(0, 100000)) + ", "
                    + std::to_string(randomInt(100, 5000)) + ", "
                    + std::to_string(randomInt(50, 2000)) + ", "
                    + std::to_string(randomInt(5, 100)) + ", "
                    + std::to_string(randomInt(5, 100)) + ", "
                    + std::to_string(randomInt(5, 100)) + ", '"
                    + randomDate() + "')";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в character: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO `character` (id_player, id_class, name, level, experience, max_hp, max_mp, strength, agility, intellect, created_at) VALUES ("
                + std::to_string(playerIds[randomInt(0, playerIds.size() - 1)]) + ", "
                + std::to_string(classIds[randomInt(0, classIds.size() - 1)]) + ", '"
                + randomString(10) + "', "
                + std::to_string(randomInt(1, 60)) + ", "
                + std::to_string(randomInt(0, 100000)) + ", "
                + std::to_string(randomInt(100, 5000)) + ", "
                + std::to_string(randomInt(50, 2000)) + ", "
                + std::to_string(randomInt(5, 100)) + ", "
                + std::to_string(randomInt(5, 100)) + ", "
                + std::to_string(randomInt(5, 100)) + ", '"
                + randomDate() + "')";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в character: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу skill
// Требует чтобы в базе уже были записи в class
void fillSkill(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> classIds;

    auto classResult = mainSession.sql("SELECT id_class FROM class").execute();
    for (auto row : classResult.fetchAll()) {
        classIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (classIds.empty()) {
        std::cerr << "Невозможно заполнить skill: нет записей в class" << std::endl;
        return;
    }

    std::vector<std::string> types = {"attack", "heal", "buff", "debuff"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO skill (id_class, name, description, type, damage, mana_cost, cooldown_sec, min_level) VALUES ("
                    + std::to_string(classIds[randomInt(0, classIds.size() - 1)]) + ", '"
                    + randomString(10) + "', '"
                    + randomString(20) + "', '"
                    + randomFrom(types) + "', "
                    + std::to_string(randomInt(0, 500)) + ", "
                    + std::to_string(randomInt(0, 100)) + ", "
                    + std::to_string(randomInt(0, 60)) + ", "
                    + std::to_string(randomInt(1, 60)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в skill: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO skill (id_class, name, description, type, damage, mana_cost, cooldown_sec, min_level) VALUES ("
                + std::to_string(classIds[randomInt(0, classIds.size() - 1)]) + ", '"
                + randomString(10) + "', '"
                + randomString(20) + "', '"
                + randomFrom(types) + "', "
                + std::to_string(randomInt(0, 500)) + ", "
                + std::to_string(randomInt(0, 100)) + ", "
                + std::to_string(randomInt(0, 60)) + ", "
                + std::to_string(randomInt(1, 60)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в skill: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу npc
// Требует чтобы в базе уже были записи в location
void fillNpc(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> locationIds;

    auto locationResult = mainSession.sql("SELECT id_location FROM location").execute();
    for (auto row : locationResult.fetchAll()) {
        locationIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (locationIds.empty()) {
        std::cerr << "Невозможно заполнить npc: нет записей в location" << std::endl;
        return;
    }

    std::vector<std::string> types = {"enemy", "merchant", "quest_giver", "neutral"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO npc (id_location, name, type, level, hp, reward_exp, reward_gold) VALUES ("
                    + std::to_string(locationIds[randomInt(0, locationIds.size() - 1)]) + ", '"
                    + randomString(10) + "', '"
                    + randomFrom(types) + "', "
                    + std::to_string(randomInt(1, 60)) + ", "
                    + std::to_string(randomInt(50, 10000)) + ", "
                    + std::to_string(randomInt(0, 1000)) + ", "
                    + std::to_string(randomInt(0, 500)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в npc: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO npc (id_location, name, type, level, hp, reward_exp, reward_gold) VALUES ("
                + std::to_string(locationIds[randomInt(0, locationIds.size() - 1)]) + ", '"
                + randomString(10) + "', '"
                + randomFrom(types) + "', "
                + std::to_string(randomInt(1, 60)) + ", "
                + std::to_string(randomInt(50, 10000)) + ", "
                + std::to_string(randomInt(0, 1000)) + ", "
                + std::to_string(randomInt(0, 500)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в npc: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу achievement
// Требует чтобы в базе уже были записи в player
void fillAchievement(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> playerIds;

    auto playerResult = mainSession.sql("SELECT id_player FROM player").execute();
    for (auto row : playerResult.fetchAll()) {
        playerIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (playerIds.empty()) {
        std::cerr << "Невозможно заполнить achievement: нет записей в player" << std::endl;
        return;
    }

    std::vector<std::string> types = {"combat", "exploration", "social", "crafting"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO achievement (id_player, name, description, type, reward_exp, reward_gold) VALUES ("
                    + std::to_string(playerIds[randomInt(0, playerIds.size() - 1)]) + ", '"
                    + randomString(15) + "', '"
                    + randomString(25) + "', '"
                    + randomFrom(types) + "', "
                    + std::to_string(randomInt(0, 1000)) + ", "
                    + std::to_string(randomInt(0, 500)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в achievement: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO achievement (id_player, name, description, type, reward_exp, reward_gold) VALUES ("
                + std::to_string(playerIds[randomInt(0, playerIds.size() - 1)]) + ", '"
                + randomString(15) + "', '"
                + randomString(25) + "', '"
                + randomFrom(types) + "', "
                + std::to_string(randomInt(0, 1000)) + ", "
                + std::to_string(randomInt(0, 500)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в achievement: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу quest
// Требует чтобы в базе уже были записи в npc
void fillQuest(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> npcIds;

    auto npcResult = mainSession.sql("SELECT id_npc FROM npc").execute();
    for (auto row : npcResult.fetchAll()) {
        npcIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (npcIds.empty()) {
        std::cerr << "Невозможно заполнить quest: нет записей в npc" << std::endl;
        return;
    }

    std::vector<std::string> types = {"main", "side", "daily", "repeatable"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO quest (id_npc, name, description, `condition`, type, min_level, reward_exp, reward_gold) VALUES ("
                    + std::to_string(npcIds[randomInt(0, npcIds.size() - 1)]) + ", '"
                    + randomString(15) + "', '"
                    + randomString(30) + "', '"
                    + randomString(20) + "', '"
                    + randomFrom(types) + "', "
                    + std::to_string(randomInt(1, 60)) + ", "
                    + std::to_string(randomInt(0, 5000)) + ", "
                    + std::to_string(randomInt(0, 1000)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в quest: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO quest (id_npc, name, description, `condition`, type, min_level, reward_exp, reward_gold) VALUES ("
                + std::to_string(npcIds[randomInt(0, npcIds.size() - 1)]) + ", '"
                + randomString(15) + "', '"
                + randomString(30) + "', '"
                + randomString(20) + "', '"
                + randomFrom(types) + "', "
                + std::to_string(randomInt(1, 60)) + ", "
                + std::to_string(randomInt(0, 5000)) + ", "
                + std::to_string(randomInt(0, 1000)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в quest: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу inventory
// Требует чтобы в базе уже были записи в character и item
void fillInventory(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> characterIds, itemIds;

    auto characterResult = mainSession.sql("SELECT id_character FROM `character`").execute();
    for (auto row : characterResult.fetchAll()) {
        characterIds.push_back(row[0].get<int>());
    }

    auto itemResult = mainSession.sql("SELECT id_item FROM item").execute();
    for (auto row : itemResult.fetchAll()) {
        itemIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (characterIds.empty() || itemIds.empty()) {
        std::cerr << "Невозможно заполнить inventory: нет записей в character или item" << std::endl;
        return;
    }

    std::vector<std::string> slots = {"head", "chest", "legs", "weapon", "offhand", "ring"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO inventory (id_character, id_item, quantity, slot, hotkey_slot) VALUES ("
                    + std::to_string(characterIds[randomInt(0, characterIds.size() - 1)]) + ", "
                    + std::to_string(itemIds[randomInt(0, itemIds.size() - 1)]) + ", "
                    + std::to_string(randomInt(1, 99)) + ", '"
                    + randomFrom(slots) + "', "
                    + std::to_string(randomInt(1, 10)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в inventory: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO inventory (id_character, id_item, quantity, slot, hotkey_slot) VALUES ("
                + std::to_string(characterIds[randomInt(0, characterIds.size() - 1)]) + ", "
                + std::to_string(itemIds[randomInt(0, itemIds.size() - 1)]) + ", "
                + std::to_string(randomInt(1, 99)) + ", '"
                + randomFrom(slots) + "', "
                + std::to_string(randomInt(1, 10)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в inventory: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу quest_progress
// Требует чтобы в базе уже были записи в character и quest
void fillQuestProgress(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> characterIds, questIds;

    auto characterResult = mainSession.sql("SELECT id_character FROM `character`").execute();
    for (auto row : characterResult.fetchAll()) {
        characterIds.push_back(row[0].get<int>());
    }

    auto questResult = mainSession.sql("SELECT id_quest FROM quest").execute();
    for (auto row : questResult.fetchAll()) {
        questIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (characterIds.empty() || questIds.empty()) {
        std::cerr << "Невозможно заполнить quest_progress: нет записей в character или quest" << std::endl;
        return;
    }

    std::vector<std::string> statuses = {"Активен", "Завершён", "Провален"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string sql = "INSERT INTO quest_progress (id_character, id_quest, status, progress_value, date_started, date_finished) VALUES ("
                    + std::to_string(characterIds[randomInt(0, characterIds.size() - 1)]) + ", "
                    + std::to_string(questIds[randomInt(0, questIds.size() - 1)]) + ", '"
                    + randomFrom(statuses) + "', "
                    + std::to_string(randomInt(0, 100)) + ", '"
                    + randomDate() + "', '"
                    + randomDate() + "')";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в quest_progress: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string sql = "INSERT INTO quest_progress (id_character, id_quest, status, progress_value, date_started, date_finished) VALUES ("
                + std::to_string(characterIds[randomInt(0, characterIds.size() - 1)]) + ", "
                + std::to_string(questIds[randomInt(0, questIds.size() - 1)]) + ", '"
                + randomFrom(statuses) + "', "
                + std::to_string(randomInt(0, 100)) + ", '"
                + randomDate() + "', '"
                + randomDate() + "')";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в quest_progress: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}

// Вставляет N записей в таблицу dialog
// Требует чтобы в базе уже были записи в npc и quest
void fillDialog(int n, bool parallel) {
    mysqlx::Session mainSession = openConnection();
    std::vector<int> npcIds, questIds;

    auto npcResult = mainSession.sql("SELECT id_npc FROM npc").execute();
    for (auto row : npcResult.fetchAll()) {
        npcIds.push_back(row[0].get<int>());
    }

    auto questResult = mainSession.sql("SELECT id_quest FROM quest").execute();
    for (auto row : questResult.fetchAll()) {
        questIds.push_back(row[0].get<int>());
    }

    mainSession.close();

    if (npcIds.empty()) {
        std::cerr << "Невозможно заполнить dialog: нет записей в npc" << std::endl;
        return;
    }

    std::vector<std::string> states = {"Активен", "Завершён", "Недоступен"};

    if (parallel) {
        #pragma omp parallel num_threads(3)
        {
            mysqlx::Session session = openConnection();

            #pragma omp for
            for (int i = 0; i < n; i++) {
                std::string questIdStr = questIds.empty() ? "NULL" : std::to_string(questIds[randomInt(0, questIds.size() - 1)]);

                std::string sql = "INSERT INTO dialog (id_npc, id_quest, replica_text, state, order_num) VALUES ("
                    + std::to_string(npcIds[randomInt(0, npcIds.size() - 1)]) + ", "
                    + questIdStr + ", '"
                    + randomString(30) + "', '"
                    + randomFrom(states) + "', "
                    + std::to_string(randomInt(1, 20)) + ")";

                try {
                    session.sql(sql).execute();
                } catch (const std::exception& e) {
                    std::cerr << "Ошибка вставки в dialog: " << e.what() << std::endl;
                }
            }

            session.close();
        }
    } else {
        mysqlx::Session session = openConnection();

        for (int i = 0; i < n; i++) {
            std::string questIdStr = questIds.empty() ? "NULL" : std::to_string(questIds[randomInt(0, questIds.size() - 1)]);

            std::string sql = "INSERT INTO dialog (id_npc, id_quest, replica_text, state, order_num) VALUES ("
                + std::to_string(npcIds[randomInt(0, npcIds.size() - 1)]) + ", "
                + questIdStr + ", '"
                + randomString(30) + "', '"
                + randomFrom(states) + "', "
                + std::to_string(randomInt(1, 20)) + ")";

            try {
                session.sql(sql).execute();
            } catch (const std::exception& e) {
                std::cerr << "Ошибка вставки в dialog: " << e.what() << std::endl;
            }
        }

        session.close();
    }
}