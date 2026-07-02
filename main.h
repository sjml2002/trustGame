#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <random>
using ll = long long int;


int percentP_in_N(int N, int P); // N에서 p비율의 수 반환


/**
 * 게임 환경 설정
 */
class GameSetting {
public:
    int peoples = 0; //사람 수
    int changed; //한 경기당 하위 n명이 상위 n명으로 변할 때 n명을 결정하는 people 대비 비율 (0 ~ 100 사이)
    int Rounds; //한 경기당 라운드 수
    int Games; //1년동안 진행한 게임 수
    int Year; //최대 년수
    ll Cooperation; //협력 시 얻는 코인
    ll Betray; //자기만 배신했을 때 얻는 코인
    ll betrayed; //배신 당했을 때 잃는 코인
    int changed_coinDiff; //하위에서 상위로 바뀔 때, 자신의 코인에 비례해서 몇% 이상 차이나야 바뀌는지
    int miss_ctob; //상대방이 협력했는데, 배신으로 오해할 확률
    int miss_btoc; //상대방이 배신했는데, 협력으로 오해할 확률
    int tax; //세금 비율 (0 ~ 100) int

    std::vector<std::pair<std::string, int>> peopleRatio; //사람별 비율 (sum(peopleRatio) == 100)

    GameSetting(int p, int ch, int r, int g, int y, int coop, int B, int b, int ccd, int misctob, int misbtoc, int tax) {
        this->peoples = p;
        this->changed = percentP_in_N(p, ch); //ch는 비율이라 실제로 계산해야됨.
        this->Rounds = r;
        this->Games = g;
        this->Year = y;
        this->Cooperation = coop;
        this->Betray = B;
        this->betrayed = b;
        this->changed_coinDiff;
        this->miss_ctob = misctob;
        this->miss_btoc = misbtoc;
        this->tax = tax;
    }
};

/**
 * 상대가 마지막에 한 행동에 따라 내가 취할 행동들
 */
class NextAction {
public:
    int prob_coop; //협력할 확률 (배신할 확률은 필요 없는게 어차피 협력 or 배신이라)
    int prob_exit; //게임을 끝낼 확률
    NextAction() {}
    NextAction(int c, int e) {
        this->prob_coop = c;
        this->prob_exit = e;
    }
};


/**
 * 캐릭터 기본 정보
 */
class Character {
public:
    std::string name;
    int firstAction; //첫 행동 (1: 협력, 0: 배신)
    NextAction lastCoop; //상대가 협력했을 때, 내가 취할 행동
    NextAction lastBetray; //상대가 배신했을 때, 내가 취할 행동
    ll coins = 0; //가지고 있는 코인

    Character() { this->coins = 0; }

    Character(std::string name, int fa, NextAction lc, NextAction lb) {
        this->name = name;
        this->firstAction = fa;
        this->lastCoop = lc;
        this->lastBetray = lb;
    }

    void output() {
        std::cout << this->name << ": " << this->coins << "\n";
    }
};

extern std::map<std::string, Character> CharacterInfo;