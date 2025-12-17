#include "../include/SlaveTrader.h"

SlaveTrader::SlaveTrader(const std::string& name, int x, int y) 
    : NPC(name, x, y) {
    health = MAX_HEALTH;
}

std::string SlaveTrader::getType() const { 
    return "Работорговец"; 
}

std::string SlaveTrader::getSymbol() const { 
    return "🤡"; 
}

bool SlaveTrader::canAttack(NPC* other) const {
    return other->getType() == "Друид";
}

int SlaveTrader::getAttackPower() const {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}

int SlaveTrader::getDefensePower() const {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}

int SlaveTrader::getMoveDistance() const {
    return MOVE_DISTANCE;
}

int SlaveTrader::getKillDistance() const {
    return KILL_DISTANCE;
}