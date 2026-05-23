#pragma once
#include <string>
#include <vector>
#include <random>
#include <sstream>

// Генератор случайных чисел, один на всю программу
static std::mt19937 rng(std::random_device{}());

// Возвращает случайное целое число в диапазоне от min до max включительно
int randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

// Возвращает случайную строку из букв заданной длины
std::string randomString(int length) {
    const std::string chars = "abcdefghijklmnopqrstuvwxyz";
    std::string result;
    for (int i = 0; i < length; i++) {
        result += chars[randomInt(0, chars.size() - 1)];
    }
    return result;
}

// Возвращает случайную дату в формате YYYY-MM-DD между 2020 и 2025 годом
std::string randomDate() {
    int year = randomInt(2020, 2025);
    int month = randomInt(1, 12);
    int day = randomInt(1, 28);
    std::ostringstream oss;
    oss << year << "-"
        << (month < 10 ? "0" : "") << month << "-"
        << (day < 10 ? "0" : "") << day;
    return oss.str();
}

// Возвращает случайный элемент из переданного списка
std::string randomFrom(const std::vector<std::string>& options) {
    return options[randomInt(0, options.size() - 1)];
}