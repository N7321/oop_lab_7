#include "../include/Editor.h"
#include "../include/NPCFactory.h"
#include "../include/NPC.h"
#include "../include/FightVisitor.h"
#include <iostream>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>

using namespace std::chrono_literals;

Editor::Editor() 
    : mapWidth(100), mapHeight(100), 
      gameRunning(false), stopThreads(false) {
    fightVisitor = std::make_unique<FightVisitor>(coutMutex);
}

Editor::~Editor() {
    stopGame();
}

void Editor::initializeGame(int width, int height) {
    mapWidth = width;
    mapHeight = height;

    {
        std::unique_lock lock(npcsMutex);
        npcs.clear();
    }
    
    gameRunning = true;
    stopThreads = false;

    movementThread = std::thread(&Editor::movementWorker, this);
    combatThread = std::thread(&Editor::combatWorker, this);
    printThread = std::thread(&Editor::printWorker, this);
    
    {
        std::lock_guard lock(coutMutex);
        std::cout << "Игра инициализирована. Карта: " 
                  << mapWidth << "x" << mapHeight << std::endl;
    }
}

void Editor::startGame(int durationSeconds) {
    if (!gameRunning) {
        std::lock_guard lock(coutMutex);
        std::cout << "Игра не инициализирована!" << std::endl;
        return;
    }
    
    {
        std::lock_guard lock(coutMutex);
        std::cout << "Игра началась! Длительность: " 
                  << durationSeconds << " секунд" << std::endl;
    }
    
    // Ждем указанное время
    auto startTime = std::chrono::steady_clock::now();
    
    while (std::chrono::duration_cast<std::chrono::seconds>(
           std::chrono::steady_clock::now() - startTime).count() < durationSeconds) {
        if (!gameRunning) break;
        std::this_thread::sleep_for(100ms);
    }
    
    stopGame();
}

void Editor::stopGame() {
    if (!gameRunning) return;
    
    {
        std::lock_guard lock(coutMutex);
        std::cout << "🤔 Остановка игры..." << std::endl;
    }
    
    stopThreads = true;
    gameRunning = false;

    battleQueueCV.notify_all();

    if (movementThread.joinable()) {
        movementThread.join();
    }
    if (combatThread.joinable()) {
        combatThread.join();
    }
    if (printThread.joinable()) {
        printThread.join();
    }
    
    {
        std::lock_guard lock(coutMutex);
        std::cout << "🤣 Все потоки остановлены" << std::endl;
    }
}

void Editor::addNPC(const std::string& type, const std::string& name, int x, int y) {
    if (x < 0 || x >= mapWidth || y < 0 || y >= mapHeight) {
        std::lock_guard lock(coutMutex);
        std::cout << "Координаты вне карты: (" << x << ", " << y << ")" << std::endl;
        return;
    }
    
    auto npc = NPCFactory::createNPC(type, name, x, y);
    {
        std::unique_lock lock(npcsMutex);
        npcs.push_back(std::move(npc));
    }
    
    {
        std::lock_guard lock(coutMutex);
        std::cout << "➕ Добавлен " << type << ": " << name 
                  << " в (" << x << ", " << y << ")" << std::endl;
    }
}

void Editor::addRandomNPCs(int count) {
    static std::vector<std::string> types = {"Орк", "Друид", "Работорговец"};

    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<> typeDist(0, types.size() - 1);
    
    for (int i = 0; i < count; ++i) {
        std::string type = types[typeDist(gen)];
        std::string name = NPCFactory::generateRandomName(type);
        auto [x, y] = generateRandomPosition();
        
        addNPC(type, name, x, y);
    }
    
    std::lock_guard lock(coutMutex);
    std::cout << "Создано " << count << " случайных NPC" << std::endl;
}

void Editor::printMap() const {
    
    std::cout << "КАРТА ИГРЫ (" << mapWidth << "x" << mapHeight << ")" << std::endl;
    
    static auto startTime = std::chrono::steady_clock::now();
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(currentTime - startTime);
    
    std::cout << "Время: " << elapsed.count() << " сек" << std::endl;
    std::cout << "Живых NPC: " << getNPCCount() << std::endl;
    std::cout << std::string(std::min(mapWidth * 2, 80) + 2, '=') << std::endl;

    int displayWidth = std::min(mapWidth, 40);
    int displayHeight = std::min(mapHeight, 20);

    std::vector<std::vector<std::string>> grid(displayHeight, 
        std::vector<std::string>(displayWidth, "  "));

    std::shared_lock lock(npcsMutex);
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            auto [x, y] = npc->getPosition();
            if (x >= 0 && x < displayWidth && y >= 0 && y < displayHeight) {
                grid[y][x] = npc->getSymbol() + " ";
            }
        }
    }
    lock.unlock();

    for (int y = 0; y < displayHeight; ++y) {
        std::cout << "|";
        for (int x = 0; x < displayWidth; ++x) {
            std::cout << grid[y][x];
        }
        std::cout << "|" << std::endl;
    }
    
    std::cout << std::string(std::min(mapWidth * 2, 80) + 2, '=') << std::endl;

}

void Editor::printSurvivors() const {
    std::shared_lock lock(npcsMutex);
    
    std::cout << "\nВЫЖИВШИЕ NPC" << std::endl;
    
    int aliveCount = 0;
    std::map<std::string, int> typeCount;
    std::map<std::string, std::vector<std::string>> survivorsByType;
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            aliveCount++;
            std::string type = npc->getType();
            typeCount[type]++;
            survivorsByType[type].push_back(npc->getName());
        }
    }
    
    std::cout << "Всего выжило: " << aliveCount << std::endl;

    for (const auto& [type, count] : typeCount) {
        std::cout << "\n" << type << "s: " << count << std::endl;
        for (const auto& name : survivorsByType[type]) {
            std::cout << "  " << name << std::endl;
        }
    }
    
    if (aliveCount == 0) {
        std::cout << "\n😢 Никто не выжил..." << std::endl;
    }
}

int Editor::getNPCCount() const {
    std::shared_lock lock(npcsMutex);
    int count = 0;
    for (const auto& npc : npcs) {
        if (npc->isAlive()) count++;
    }
    return count;
}

bool Editor::isGameRunning() const {
    return gameRunning;
}

void Editor::movementWorker() {
    while (!stopThreads) {
        processMovement();
        std::this_thread::sleep_for(200ms);
    }
}

void Editor::combatWorker() {
    while (!stopThreads) {
        processCombat();
        std::this_thread::sleep_for(100ms);
    }
}

void Editor::printWorker() {
    while (!stopThreads) {
        {
            std::lock_guard lock(coutMutex);
            printMap();
        }
        std::this_thread::sleep_for(1s);
    }
}

void Editor::processMovement() {
    std::shared_lock lock(npcsMutex);
    
    for (auto& npc : npcs) {
        if (!npc->isAlive()) continue;
        moveNPC(npc);

        for (auto& other : npcs) {
            if (other == npc || !other->isAlive()) continue;
            
            double dist = npc->distanceTo(other.get());
            if (dist <= npc->getKillDistance() && dist <= other->getKillDistance()) {
                addBattleTask(npc, other);
            }
        }
    }
}

void Editor::processCombat() {
    BattlePair battle;
    bool hasBattle = false;
    
    {
        std::unique_lock lock(battleQueueMutex);
        if (battleQueueCV.wait_for(lock, 100ms, [this]() {
            return !battleQueue.empty() || stopThreads;
        })) {
            if (!battleQueue.empty()) {
                battle = battleQueue.front();
                battleQueue.pop();
                hasBattle = true;
            }
        }
    }
    
    if (hasBattle) {
        executeBattle(battle.first, battle.second);
    }
}

void Editor::executeBattle(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) {
    if (!attacker || !defender) return;
    if (!attacker->isAlive() || !defender->isAlive()) return;

    fightVisitor->visitBattle(attacker, defender);

    removeDeadNPCs();
}

void Editor::moveNPC(std::shared_ptr<NPC> npc) {
    if (!npc->isAlive()) return;

    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());

    std::uniform_int_distribution<> dirDist(-1, 1);
    std::uniform_int_distribution<> moveDistDist(0, npc->getMoveDistance());
    
    int dx = dirDist(gen) * moveDistDist(gen);
    int dy = dirDist(gen) * moveDistDist(gen);
    
    auto [x, y] = npc->getPosition();
    int newX = std::clamp(x + dx, 0, mapWidth - 1);
    int newY = std::clamp(y + dy, 0, mapHeight - 1);

    if (x != newX || y != newY) {
        npc->setPosition(newX, newY);
    }
}

void Editor::addBattleTask(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) {
    std::unique_lock lock(battleQueueMutex);

    bool alreadyExists = false;
    std::queue<BattlePair> tempQueue = battleQueue;
    while (!tempQueue.empty()) {
        auto [a, d] = tempQueue.front();
        tempQueue.pop();
        if ((a == attacker && d == defender) || (a == defender && d == attacker)) {
            alreadyExists = true;
            break;
        }
    }
    
    if (!alreadyExists) {
        battleQueue.push({attacker, defender});
        battleQueueCV.notify_one();
    }
}

void Editor::removeDeadNPCs() {
    std::unique_lock lock(npcsMutex);
    size_t initialSize = npcs.size();
    
    auto newEnd = std::remove_if(npcs.begin(), npcs.end(),
        [](const std::shared_ptr<NPC>& npc) {
            return !npc->isAlive();
        });
    
    npcs.erase(newEnd, npcs.end());
    
    size_t removed = initialSize - npcs.size();
    if (removed > 0) {
        std::lock_guard lock(coutMutex);
        std::cout << "🤮 Удалено " << removed << " мертвых NPC" << std::endl;
    }
}

std::pair<int, int> Editor::generateRandomPosition() const {
    static thread_local std::random_device rd;
    static thread_local std::mt19937 gen(rd());
    
    std::uniform_int_distribution<> xDist(0, mapWidth - 1);
    std::uniform_int_distribution<> yDist(0, mapHeight - 1);
    
    return {xDist(gen), yDist(gen)};
}