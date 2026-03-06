#include <iostream>
using namespace std;


void setStatus(int status[]);
void setPotion(int count, int* p_HPPotion, int* p_MPPotion);

int main()
{
    int status[4] = { 0, };
    int HPPotion;
    int MPPotion;
    int* p_HPPotion = &HPPotion;
    int* p_MPPotion = &MPPotion;
    int SelectMenu;
    setStatus(status);
    setPotion(5,p_HPPotion, p_MPPotion);
    std::cout << "=============================" << endl; // 이 부분을 걍 함수로 빼버리면 이쁠듯
    std::cout << "HP: " << status[0] << " MP: " << status[1] << " ATK: " << status[2] << " DEF: " << status[3] << endl;
    std::cout << "Health Potion: " << HPPotion << " MP Potion: " << MPPotion << endl;
    std::cout << "Game Start!" << endl;
    std::cout << "<Stat Management Game>" << endl;
    std::cout << "1. HP UP" << endl;
    std::cout << "2. MP UP" << endl;
    std::cout << "3. ATK UP" << endl;
    std::cout << "4. DEF UP" << endl;
    std::cout << "5. Display Status" << endl;
    std::cout << "0. Exit" << endl;
    std::cout << "Select a Number" << endl;
    std::cin >> SelectMenu;
        
    while (true) //무한루프(while true) 로 돌아가는 switch 조건문. return 0을 case 0 안에 둬서 0 누르면 exit 가능함.
    {
        switch (SelectMenu)
        {
        case 1:
            if (HPPotion > 0)
            {
                status[0] += 20;
                HPPotion -= 1;
                std::cout << "Health increased to: " << status[0] <<" and " << HPPotion << " health potions remaining." << endl;
            }
            else
            {
                HPPotion = 0; // 혹시 몰라서 확실히 0 값 대입해 주기 << 언리얼 벡터의 습관
                std::cout << "Out of health potions!" << endl;
            }
            std::cout << "Select another action" << endl;
            std::cin >> SelectMenu;
            break;

        case 2:
            if (MPPotion > 0)
            {
                status[1] += 20;
                MPPotion -= 1;
                std::cout << "Mana increased to: " << status[1] << " and " << MPPotion << " mana potions remaining." << endl;
            }
            else
            {
                MPPotion = 0; // 혹시 몰라서 확실히 0 값 대입해 주기 << 언리얼 벡터의 습관
                std::cout << "Out of mana potions!" << endl;
            }
            std::cout << "Select another action" << endl;
            std::cin >> SelectMenu;
            break;

        case 3:
            status[2] *= 2;
            std::cout << "Attack increased by 2 times. Current ATK: " << status[2] << endl;
            std::cout << "Select another action" << endl;
            std::cin >> SelectMenu;
            break;

        case 4:
            status[3] *= 2;
            std::cout << "Defense increased by 2 times. Current DEF: " << status[3] << endl;
            std::cout << "Select another action" << endl;
            std::cin >> SelectMenu;
            break;
        case 5:
            std::cout << "HP: " << status[0] << " MP: " << status[1] << " ATK: " << status[2] << " DEF: " << status[3] << endl;
            std::cout << "Select another action" << endl;
            std::cin >> SelectMenu;
            break;
        case 6:
            std::cout << "LEVEL UP!!!" << endl;
            HPPotion += 1;
            MPPotion += 1;
            std::cout << "HP, MP potions added. Current health potion: " << HPPotion << " mana potion: " << MPPotion << endl;
            std::cout << "Select another action" << endl;
            std::cin >> SelectMenu;
            break;
        case 0:
            std::cout << "Game Ended! Goodbye, World!" << endl;
            return 0;
        default:
            std::cout << "Invalid Number! Try Again" << endl;
            std::cin >> SelectMenu;
            break;
        }
    }
}


void setStatus(int status[]) //배열 전달은 배열에 대한 포인터 전달과 비슷해 함수 내에서도 내부값 수정이 바로바로 적용됨
{
    std::cout << "Set your HP&MP: (Must be over 50)" << endl;
    std::cin >> status[0]>>status[1];
    while (status[0] <= 50 || status[1] <=50)
    {
        std::cout << "Invalid Number. Set your HP&MP: (Must be over 50)" << endl;
        std::cin >> status[0] >> status[1];
    }

    std::cout << "Set your ATK & DEF: (Must be over 0)" << endl;
    std::cin >> status[2] >> status[3];
    while (status[2] <= 0 || status[3] <=0)
    {
        std::cout << "Invalid Number. Set your ATK & DEF: (Must be over 0)" << endl;
        std::cin >> status[2] >> status[3];
    }
    return;
}

void setPotion(int count, int* p_HPPotion, int* p_MPPotion) // 포션 갯수 count만큼 초기화해주고 - 그 값을 전달받을 main()의 HPPotion, MPPotion 변수들에 대한 포인터
{
    *p_HPPotion = count;
    *p_MPPotion = count; 
    std::cout << "You acquired " << count << " HP, MP potions. " << endl;
    return;
}