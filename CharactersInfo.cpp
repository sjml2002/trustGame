#include "main.h"

//1: 협력, 0: 배신
std::map<std::string, Character> CharacterInfo = {
    //이름, Character(이름, 첫행동, 상대행동협력(협력확률, 즉시종료확률), 상대행동배신(협력확률, 즉시종료확률))
    {"협력자", Character("협력자", 1, NextAction(100, 0), NextAction(100, 0))},
    {"따라쟁이", Character("따라쟁이", 1, NextAction(100, 0), NextAction(0, 0))},
    {"배신자", Character("배신자", 0, NextAction(0, 0), NextAction(0, 0))},

    
    
    
    
    
    
};