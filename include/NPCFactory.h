#ifndef NPC_FACTORY_H
#define NPC_FACTORY_H

#include <memory>
#include <string>
#include "NPC.h"

class NPCFactory {
public:
    static std::unique_ptr<NPC> createNPC(const std::string& type, 
                                          const std::string& name, 
                                          int x, int y);
    static std::unique_ptr<NPC> loadfromString(const std::string& data);
    
    static std::string generateRandomName(const std::string& type);
};

#endif