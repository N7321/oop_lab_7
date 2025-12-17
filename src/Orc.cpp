#include "../include/Orc.h"

Orc::Orc(const std::string& name, int x, int y) 
    : NPC(name, x, y) {
    health = MAX_HEALTH;
}

std::string Orc::getType() const { 
    return "Орк"; 
}

std::string Orc::getSymbol() const { 
    return "👹"; 
}

bool Orc::canAttack(NPC* other) const {
    return true;
}

int Orc::getAttackPower() const {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}

int Orc::getDefensePower() const {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}

int Orc::getMoveDistance() const {
    return MOVE_DISTANCE;
}

int Orc::getKillDistance() const {
    return KILL_DISTANCE;
}