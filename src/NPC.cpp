#include "../include/NPC.h"
#include <cmath>
#include <random>

NPC::NPC(const std::string& n, int xPos, int yPos) 
    : name(n), x(xPos), y(yPos), health(100) {}

int NPC::getHealth() const { 
    return health.load(); 
}

std::string NPC::getName() const { 
    return name; 
}

int NPC::getX() const { 
    return x; 
}

int NPC::getY() const { 
    return y; 
}

void NPC::setPosition(int newX, int newY) {
    std::lock_guard<std::mutex> lock(mtx);
    x = newX;
    y = newY;
}

std::pair<int, int> NPC::getPosition() const {
    return {x, y};
}

double NPC::distanceTo(NPC* other) const {
    auto [otherX, otherY] = other->getPosition();
    int dx = x - otherX;
    int dy = y - otherY;
    return std::sqrt(dx*dx + dy*dy);
}

bool NPC::isAlive() const {
    return health.load() > 0;
}

void NPC::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
}

std::string NPC::save() const {
    std::stringstream ss;
    ss << getType() << "," << name << "," << x << "," << y << "," << health;
    return ss.str();
}

std::unique_lock<std::mutex> NPC::getLock() {
    return std::unique_lock<std::mutex>(mtx);
}