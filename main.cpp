#include <iostream>
#include <chrono>
#include <omp.h>
#include <mysqlx/xdevapi.h>
#include "db_init.h"
#include "db_filler.h"

void clearDatabase(mysqlx::Session& session) {
    session.sql("USE rpg_parallel").execute();
    session.sql("SET FOREIGN_KEY_CHECKS = 0").execute();
    session.sql("DELETE FROM dialog").execute();
    session.sql("DELETE FROM quest_progress").execute();
    session.sql("DELETE FROM inventory").execute();
    session.sql("DELETE FROM achievement").execute();
    session.sql("DELETE FROM quest").execute();
    session.sql("DELETE FROM skill").execute();
    session.sql("DELETE FROM npc").execute();
    session.sql("DELETE FROM `character`").execute();
    session.sql("DELETE FROM player").execute();
    session.sql("DELETE FROM item").execute();
    session.sql("DELETE FROM location").execute();
    session.sql("DELETE FROM class").execute();
    session.sql("SET FOREIGN_KEY_CHECKS = 1").execute();
}

// Заполняет все таблицы последовательно – каждая функция работает в одном потоке
void fillSequential(int n) {
    fillClass(n, false);
    fillItem(n, false);
    fillLocation(n, false);
    fillPlayer(n, false);

    fillCharacter(n, false);
    fillSkill(n, false);
    fillNpc(n, false);
    fillAchievement(n, false);

    fillQuest(n, false);
    fillInventory(n, false);

    fillQuestProgress(n, false);
    fillDialog(n, false);
}

// Заполняет таблицы параллельно на двух уровнях одновременно:
// между таблицами одной волны через omp parallel sections
// и внутри каждой таблицы через omp parallel for
void fillParallel(int n) {
    // Волна 1 – таблицы без внешних ключей
    #pragma omp parallel sections num_threads(4)
    {
        #pragma omp section
        {
            fillClass(n, true);
        }
        #pragma omp section
        {
            fillItem(n, true);
        }
        #pragma omp section
        {
            fillLocation(n, true);
        }
        #pragma omp section
        {
            fillPlayer(n, true);
        }
    }

    // Волна 2 – зависят от волны 1
    #pragma omp parallel sections num_threads(4)
    {
        #pragma omp section
        {
            fillCharacter(n, true);
        }
        #pragma omp section
        {
            fillSkill(n, true);
        }
        #pragma omp section
        {
            fillNpc(n, true);
        }
        #pragma omp section
        {
            fillAchievement(n, true);
        }
    }

    // Волна 3 – зависят от волны 2
    #pragma omp parallel sections num_threads(2)
    {
        #pragma omp section
        {
            fillQuest(n, true);
        }
        #pragma omp section
        {
            fillInventory(n, true);
        }
    }

    // Волна 4 – зависят от волны 3
    #pragma omp parallel sections num_threads(2)
    {
        #pragma omp section
        {
            fillQuestProgress(n, true);
        }
        #pragma omp section
        {
            fillDialog(n, true);
        }
    }
}

int main() {
    try {
        // Включаем вложенный параллелизм – потоки могут создавать свои потоки
        omp_set_nested(1);

        // Ограничиваем потоки внутри функций – при 4 внешних секциях
        // каждой достаётся примерно по 2-3 внутренних потока из 10 доступных
        omp_set_max_active_levels(2);

        mysqlx::Session session("localhost", 33060, "root", "qwerty");
        initDatabase(session);

        std::vector<int> testValues = {10, 50, 100, 500, 1000, 5000, 10000};

        std::cout << "\n=== Последовательное заполнение ===" << std::endl;
        for (int n : testValues) {
            clearDatabase(session);

            auto start = std::chrono::high_resolution_clock::now();
            fillSequential(n);
            auto end = std::chrono::high_resolution_clock::now();

            long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            std::cout << "N = " << n << " | Время: " << ms << " мс" << std::endl;
        }

        std::cout << "\n=== Параллельное заполнение ===" << std::endl;
        for (int n : testValues) {
            clearDatabase(session);

            auto start = std::chrono::high_resolution_clock::now();
            fillParallel(n);
            auto end = std::chrono::high_resolution_clock::now();

            long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
            std::cout << "N = " << n << " | Время: " << ms << " мс" << std::endl;
        }

        session.close();

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}