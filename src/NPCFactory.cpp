#include "../include/NPCFactory.h"
#include "../include/Orc.h"
#include "../include/Druid.h"
#include "../include/SlaveTrader.h"
#include <sstream>
#include <stdexcept>
#include <random>
#include <vector>

std::unique_ptr<NPC> NPCFactory::createNPC(const std::string& type, 
                                           const std::string& name, 
                                           int x, int y) {
    if (type == "Орк") {
        return std::make_unique<Orc>(name, x, y);
    } else if (type == "Друид") {
        return std::make_unique<Druid>(name, x, y);
    } else if (type == "Работорговец") {
        return std::make_unique<SlaveTrader>(name, x, y);
    }
}

std::unique_ptr<NPC> NPCFactory::loadfromString(const std::string& data) {
    std::stringstream ss(data);
    std::string type, name;
    int x, y, health;
    
    std::getline(ss, type, ',');
    std::getline(ss, name, ',');
    ss >> x;
    ss.ignore();
    ss >> y;
    ss.ignore();
    ss >> health;
    
    auto npc = createNPC(type, name, x, y);
    return npc;
}

std::string NPCFactory::generateRandomName(const std::string& type) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    
    if (type == "Орк") {
        static std::vector<std::string> names = {
            "Долболоб", "Дебилус", "Тупорыл", "Кретинус", "Идиотикус",
            "Безмозгл", "Придурк", "Оболтус", "Балбесарь", "Тупострел"
        };
        std::uniform_int_distribution<> dis(0, names.size() - 1);
        return names[dis(gen)] + "_" + std::to_string(gen() % 1000);
    }
    else if (type == "Друид") {
        static std::vector<std::string> names = {
            "Пеньковский", "Бревнов", "Корягин", "Лопухов", "Одуванчик",
            "Мохнатый", "Травяной", "Листопад", "Кустовой", "Грибной"
        };
        std::uniform_int_distribution<> dis(0, names.size() - 1);
        return names[dis(gen)] + "_" + std::to_string(gen() % 1000);
    }
    else { // Работорговец
        static std::vector<std::string> names = {
            "Жадюга", "Ворюгин", "Мошенников", "Кровопийц", "Паразитус",
            "Хапугов", "Скрягин", "Скупердяй", "Крохоборов", "Жмотенко"
        };
        std::uniform_int_distribution<> dis(0, names.size() - 1);
        return names[dis(gen)] + "_" + std::to_string(gen() % 1000);
    }
}