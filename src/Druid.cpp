#include "../include/Druid.h"

Druid::Druid(const std::string& name, int x, int y) 
    : NPC(name, x, y) {
    health = MAX_HEALTH;
}

std::string Druid::getType() const { 
    return "Друид"; 
}

std::string Druid::getSymbol() const { 
    return "🧙"; 
}

bool Druid::canAttack(NPC* other) const {
    return false; 
}

int Druid::getAttackPower() const {
    return 0;
}

int Druid::getDefensePower() const {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}

int Druid::getMoveDistance() const {
    return MOVE_DISTANCE;
}

int Druid::getKillDistance() const {
    return KILL_DISTANCE;
}