#include "main.h"

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<int> dist(1, 100);

//환경설정
GameSetting gs = GameSetting(
    1000, //사람 수
    10, //한 경기당 하위 n명이 상위 n명으로 변할 때 그 n명의 people 대비 비율 (0 ~ 100 int)
    7, //한 경기당 라운드 수
    100, //1년동안 진행한 게임 수
    10, //최대 년수
    2, //협력시 얻는 코인
    3, //(자기만) 배신시 얻는 코인
    1, //배신당했을 때 잃는 코인
    1, //하위에서 상위로 바뀔 때, 자신의 코인에 비례해서 몇% 이상 차이나야 바뀌는지 (0 ~ 100 int)
    10, //상대방이 협력했는데, 배신으로 오해할 확률
    2, //상대방이 배신했는데, 협력으로 오해할 확률
    10 //세금 비율 (비례조세 설정 시 사용)
);

std::vector<std::pair<std::string, int>> peopleRatio = {
    {"협력자", 40},
    {"따라쟁이", 30},
    {"배신자", 30},
};

std::vector<Character> people; //실제 실험 대상

// N에서 p비율의 수 반환
int percentP_in_N(int N, int P) {
    return ((int)((double)N * ((double)P / (double)100)));
}

/**
 * 1 ~ 100 랜덤 수 뽑아서 p 이하로 나오면
 * return 1, p 초과면 return 0
 */
int selectUnderP(int p) {
    int rnd = dist(gen);
    return (rnd <= p);
}


int cmp(Character p1, Character p2) {
    return (p1.coins > p2.coins);   
}

/**
 * 현황 출력
 */
void status(int Year, std::vector<Character>& v) {
    std::cout << "============= " << Year << "년 째 =============\n";

    std::map<std::string, int> res;
    for(int i=0; i<v.size(); i++) {
        std::string name = v[i].name;

        auto it = res.find(name);
        if (it != res.end()) //find
            it->second++;
        else
            res.insert({name, 1});
    }

    for(auto it=res.begin(); it != res.end(); it++) {
        std::cout << it->first << ": " << it->second << " (" << (double)((double)it->second / (double)v.size())*100 << "%)\n";
    }
    std::cout << "\n";
}

/**
 * 한번의 게임을 진행
 */
void game(std::vector<Character>& people) {
    for(int g=0; g<gs.Games; g++) {
        //리그전 방식으로 i와 j가 한 게임을 진행
        for(int i=0; i<people.size(); i++) {
            // //1경기당 고정 지출
            // int payed = gs.peoples * gs.Betray; //세금 (한번 배신 후 돈을 잃지 않는다면 세금 납부 가능
            // people[i].coins = std::max((ll)0, people[i].coins - payed);
            //1경기당 비례 지출
            people[i].coins = (int)((double)people[i].coins * (double)((double)(100 - gs.tax)/(double)100));

            for(int j=i+1; j<people.size(); j++) {
                // 1: 협력, 0: 배신
                int p1_act = people[i].firstAction;
                int p2_act = people[j].firstAction;
                for(int r=0; r<gs.Rounds; r++) {
                    //0. 상대방이 오해할 확률 계산
                    p1_act = p1_act ? (p1_act && !selectUnderP(gs.miss_ctob)) : !(!p1_act && !selectUnderP(gs.miss_btoc));
                    p2_act = p2_act ? (p2_act && !selectUnderP(gs.miss_ctob)) : !(!p2_act && !selectUnderP(gs.miss_btoc));

                    if (p1_act && p2_act) {
                        // 1. 코인 계산
                        people[i].coins += gs.Cooperation;
                        people[j].coins += gs.Cooperation;
                        // 2. 다음 행동 계산
                        p1_act = selectUnderP(people[i].lastCoop.prob_coop);
                        p2_act = selectUnderP(people[j].lastCoop.prob_coop);
                    }
                    else if (p1_act && !p2_act) {
                        people[i].coins = std::max((ll)0, people[i].coins - gs.betrayed);
                        people[j].coins += gs.Betray;
                        p1_act = selectUnderP(people[i].lastBetray.prob_coop);
                        p2_act = selectUnderP(people[j].lastCoop.prob_coop);
                    }
                    else if (!p1_act && p2_act) {
                        people[i].coins += gs.Betray;
                        people[j].coins = std::max((ll)0, people[j].coins - gs.betrayed);
                        p1_act = selectUnderP(people[i].lastCoop.prob_coop);
                        p2_act = selectUnderP(people[j].lastBetray.prob_coop);
                    }
                    else {
                        p1_act = selectUnderP(people[i].lastBetray.prob_coop);
                        p2_act = selectUnderP(people[j].lastBetray.prob_coop);
                    }
                }
            }
        }

        //한 경기가 끝나고 하위 gs.changed명을 coins 상위 gs.changed명 만큼 바꿈
        sort(people.begin(), people.end(), cmp);
        for(int i=0; i<gs.changed; i++) {
            int lastidx = people.size()-1-i;

            ll diff = 0;
            if (people[lastidx].coins!=0)
                diff = people[i].coins / people[lastidx].coins;
            if (people[lastidx].coins==0 || diff >= gs.changed_coinDiff) {
                ll c = people[lastidx].coins;
                Character tmp = CharacterInfo[people[i].name];
                people[lastidx] = tmp;
                people[lastidx].coins = c;
            }
        }

        if (g % 10 == 0) {
            people[0].output(); //debug
            people.back().output();
            status(0, people); //debug
        }
    }

    //return 전 coin별 sort하고 return
    sort(people.begin(), people.end(), cmp);
}




int main() {
    std::cout.precision(3);

    // peopleRatio에 따라 인원 배치
    int sump = 0;
    for(int i=0; i<peopleRatio.size(); i++) {
        std::string name = peopleRatio[i].first;
        int p = peopleRatio[i].second;
        sump += p;

        if (gs.peoples == 0) {
            std::cout << "Error! GameSetting->Peoples 초기화 안함";
            return (0);
        }
        int n = percentP_in_N(gs.peoples, p);
        for(int j=0; j<n; j++) {
            people.push_back(CharacterInfo[name]);
        }
    }
    if (sump != 100) {
        std::cout << "Error! 사람들의 비율 총합이 100이 아님.\n";
        return (0);
    }
    else if (gs.peoples != people.size()) {
        std::cout << "people pop이 잘못 생성됨. " << people.size() << "명..? \n";
        return (0);
    }

    //게임 시작
    std::cout << "GameStart\n";
    for(int y=1; y<=gs.Year; y++) {
        game(people);
        status(y, people);
    }

    return (0);
}