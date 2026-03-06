#include <iostream>
#include <cstdlib> // 화면 갱신 기능을 추가하기 위해
using namespace std;


void setStatus(int status[]);
void setPotion(int count, int* p_HPPotion, int* p_MPPotion);
void addPotion(int count, int* p_HPPotion, int* p_MPPotion); //포션 추가해 주는 함수도 추가
void setEnemyStatus(int enemyStatus[]); // 적 스탯 결정해 주는 함수
void mainMenu(int status[], int* p_HPPotion, int* p_MPPotion, int* p_level, int* p_actionCount); // 매 액션마다 화면 갱신해 주는 함수


int main()
{
    int status[4] = { 0, };
    int initAttack; // 복리연산 하지 않고 2배, 3배, 4배... 이런 식으로 공격력 늘어나게
    int initDefense; // 위와 같음
    int HPPotion;
    int MPPotion;
    int* p_HPPotion = &HPPotion;
    int* p_MPPotion = &MPPotion;
    int level = 1; //Level 추가
    int* p_level = &level;
    int actionCount = 10; // "준비 기간" 줘서 10개의 액션만 취할 수 있게. 액션마다 1씩 차감.
    int* p_actionCount = &actionCount;
    int enemyStatus[3] = { 0, };// 적 스탯. 체력 - 공격력 - 방어력
    int selectMenu;
    setStatus(status);
    initAttack = status[2];
    initDefense = status[3];
    setEnemyStatus(enemyStatus);
    setPotion(5, p_HPPotion, p_MPPotion);
    mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount); //화면 갱신하고 메인 화면(스탯 갱신되는) 계속 보여주는 함수
    std::cout << "Select a Number" << endl;
    std::cin >> selectMenu;

    while (actionCount > 0) // action Count가 남아있을 동안만 루프 돌아가게
    {
        switch (selectMenu)
        {
        case 1:
            mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount);
            if (HPPotion > 0)
            {
                actionCount--; // 이런 식으로 모든 action마다 1씩 차감
                status[0] += 20;
                HPPotion -= 1;
                std::cout << "Health increased to: " << status[0] << " and " << HPPotion << " health potions remaining." << endl;
            }
            else
            {
                HPPotion = 0;
                std::cout << "Out of health potions!" << endl;
            }
            std::cout << "Select another action" << endl;
            std::cin >> selectMenu;
            break;

        case 2:
            mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount);
            if (MPPotion > 0)
            {
                actionCount--;
                status[1] += 20;
                MPPotion -= 1;
                std::cout << "Mana increased to: " << status[1] << " and " << MPPotion << " mana potions remaining." << endl;
            }
            else
            {
                MPPotion = 0;
                std::cout << "Out of mana potions!" << endl;
            }
            std::cout << "Select another action" << endl;
            std::cin >> selectMenu;
            break;

        case 3:
            mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount);
            actionCount--;
            status[2] += initAttack;//2배, 3배...
            std::cout << "Attack increased by 100%. Current ATK: " << status[2] << endl;
            std::cout << "Select another action" << endl;
            std::cin >> selectMenu;
            break;

        case 4:
            mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount);
            actionCount--;
            status[3] += initDefense;//2배, 3배...
            std::cout << "Defense increased by 100%. Current DEF: " << status[3] << endl;
            std::cout << "Select another action" << endl;
            std::cin >> selectMenu;
            break;
        case 5:
            mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount); //스탯 표시는 액션 카운트 차감 안하도록 설정
            std::cout << "Level: " << level << " HP: " << status[0] << " MP: " << status[1] << " ATK: " << status[2] << " DEF: " << status[3] << endl;
            std::cout << "Health potions: " << HPPotion << " Mana potions: " << MPPotion << endl;
            std::cout << "Select another action" << endl;
            std::cin >> selectMenu;
            break;
        case 6:
            actionCount--;
            mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount);
            std::cout << "LEVEL UP!!!" << endl;
            level += 1; //레벨 업 시 레벨도 추가하도록
            //원래 레벨업에 있던 포션충전기능을 함수로 빼버림
            addPotion(1, p_HPPotion, p_MPPotion);
            std::cout << "Current Level: " << level << endl;
            std::cout << "Select another action" << endl;
            std::cin >> selectMenu;
            break;
        case 0:
            std::cout << "Game Ended! Goodbye, World!" << endl;
            return 0;
        default:
            std::cout << "Invalid Number! Try Again" << endl; // 잘못된 입력도 액션카운트 차감 안함
            std::cin >> selectMenu;
            break;
        }
    }
    mainMenu(status, p_HPPotion, p_MPPotion, p_level, p_actionCount);
    std::cout << "Action Over!" << endl; // 액션 종료 후 나와 적 스탯 비교
    std::cout << "========================" << endl;
    std::cout << "Your Level: " <<level<<" Your HP: "<<status[0] << " Your MP: "<<status[1] << " Your ATK: " << status[2] << " Your DEF: " << status[3] << endl;
    std::cout << "Health potion: " << HPPotion << " Mana potion: " << MPPotion << endl;
    std::cout << "========================" << endl;
    std::cout << "Enemy Health: " << enemyStatus[0] << " Enemy ATK: " << enemyStatus[1] << " Enemy DEF: " << enemyStatus[2] << endl;
    std::cout << "Think you can win? Buy the DLC to find out!" << endl;
    return 0;
}


void setStatus(int status[])
{
    std::cout << "Set your HP&MP: (Must be over 50)" << endl;
    std::cin >> status[0] >> status[1];
    while (status[0] <= 50 || status[1] <= 50)
    {
        std::cout << "Invalid Number. Set your HP&MP: (Must be over 50)" << endl;
        std::cin >> status[0] >> status[1];
    }

    std::cout << "Set your ATK & DEF: (Must be over 0)" << endl;
    std::cin >> status[2] >> status[3];
    while (status[2] <= 0 || status[3] <= 0)
    {
        std::cout << "Invalid Number. Set your ATK & DEF: (Must be over 0)" << endl;
        std::cin >> status[2] >> status[3];
    }
    return;
}

void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
    *p_HPPotion = count;
    *p_MPPotion = count;
    std::cout << "You acquired " << count << " HP, MP potions. " << endl;
    return;
}

void addPotion(int count, int* p_HPPotion, int* p_MPPotion) //체력, 마나포션 count 만큼 충전해 주는 기능
{
    *p_HPPotion += count;
    *p_MPPotion += count;
    std::cout << count << " HP, MP potions added to your stash. " << endl;
    return;
}

void setEnemyStatus(int enemyStatus[]) //가상의 적 스탯 설정해 주기
{
    std::cout << "Set your enemy's HP: (Must be over 100)" << endl;
    std::cin >> enemyStatus[0];
    while (enemyStatus[0] <= 100)
    {
        std::cout << "Invalid Number. Set your enemy's HP: (Must be over 100)" << endl;
        std::cin >> enemyStatus[0];
    }

    std::cout << "Set your enemy's ATK & DEF: (Must be over 20)" << endl;
    std::cin >> enemyStatus[1] >> enemyStatus[2];
    while (enemyStatus[1] <= 20 || enemyStatus[2] <= 20)
    {
        std::cout << "Invalid Number. Set your enemy's ATK & DEF: (Must be over 20)" << endl;
        std::cin >> enemyStatus[1] >> enemyStatus[2];
    }
    return;
}


void mainMenu(int status[], int* p_HPPotion, int* p_MPPotion, int* p_level, int* p_actionCount) // 매 액션마다 불러와져서 화면에 스탯 갱신해 줌
{
    system("cls");
    std::cout << "Level: " << *p_level << " HP: " << status[0] << " MP: " << status[1] << " ATK: " << status[2] << " DEF: " << status[3] << endl;
    std::cout << "Actions Left: " << *p_actionCount << " Health Potion : " << *p_HPPotion << " MP Potion : " << *p_MPPotion << endl;
    std::cout << "=============================" << endl;
    std::cout << "<Stat Management Game>" << endl;
    std::cout << "1. HP UP" << endl;
    std::cout << "2. MP UP" << endl;
    std::cout << "3. ATK UP" << endl;
    std::cout << "4. DEF UP" << endl;
    std::cout << "5. Display Status" << endl;
    std::cout << "6. Level Up" << endl;
    std::cout << "0. Exit" << endl;
    return;
}