#include "Character.h"
#include <iostream>

// // 필수 4번, 도전 2번
// 포션 충전 함수 구현
void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {
    if (p_HPPotion != nullptr && p_MPPotion != nullptr) {
        *p_HPPotion += count;
        *p_MPPotion += count;
    }
}

// 필수 3번, 필수 4번, 도전 3번, 도전 4번
// RunGameMenu 함수에서 선택지에 따른 기능을 처리하는 함수 구현
int GetInput() {
    int input;
    if (!(std::cin >> input)) { // 숫자가 아닌 입력 예외 처리
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return -1; // 잘못된 입력임을 알림
    }
    return input;
}

// 필수 3번, 필수 4번, 도전 3번, 도전 4번
// 메뉴 처리 함수 구현
bool RunGameMenu(Character* player) {
    std::cout << "\n--------------------------------------------------" << std::endl;
    std::cout << "1.HP UP | 2.MP UP | 3.공격력 UP | 4.방어력 UP | 5.현재 능력치 | 6.Level Up | 0.나가기" << std::endl;
    std::cout << "선택: ";

    if (GetInput() == 0) return false; // 0 입력 시 프로그램 종료
    switch (GetInput()) {
    case 1: // HP 포션 사용
        if (player->hpPotion > 0) {
            player->hpPotion--;
            player->status[0] += 20;
            std::cout << "[SYSTEM] HP 포션을 사용했습니다. (현재 HP: " << player->status[0] << ")" << std::endl;
        }
        else {
            std::cout << "[WARNING] HP 포션이 없습니다." << std::endl;
        }
        break;

    case 2: // MP 포션 사용
        if (player->mpPotion > 0) {
            player->mpPotion--;
            player->status[1] += 20;
            std::cout << "[SYSTEM] MP 포션을 사용했습니다. (현재 MP: " << player->status[1] << ")" << std::endl;
        }
        else {
            std::cout << "[WARNING] MP 포션이 없습니다." << std::endl;
        }
        break;

        // 공격력 UP과 방어력 UP은 2배로 증가시키는 기능으로 비트 시프트 연산자 [<<] 또는 곱하기 [* 2] 를 활용하여 구현할 수 있습니다.
        // 공격력 UP은 비트 시프트 연산자 [<<]를 활용하여 2배로 증가시키는 방법입니다.
        // 방어력 UP은 곱하기 [* 2]를 활용하여 2배로 증가시키는 방법입니다.
        // 둘 다 같은 결과를 출력하지만 최적화 면에서는 비트 시프트 연산자가 더 효율적이라고 알려져 있습니다. (컴파일러 최적화에 따라 다를 수 있음)
        // 비트 시프트 연산자는 이진수에서 비트를 직접 옆으로 미는 방식입니다. 예를 들어, 5 (0000 0101)를 1비트 왼쪽으로 이동하면 10 (0000 1010)이 됩니다.
    case 3: // 공격력 UP (비트 시프트 연산자 << 활용)
        player->status[2] = player->status[2] << 1;
        std::cout << "[SYSTEM] 공격력이 2배로 증가했습니다! (현재: " << player->status[2] << ")" << std::endl;
        break;

    case 4: // 방어력 UP (곱하기 2)
        player->status[3] *= 2;
        std::cout << "[SYSTEM] 방어력이 2배로 증가했습니다! (현재: " << player->status[3] << ")" << std::endl;
        break;

    case 5: // 현재 능력치 출력 (도전 기능 포함)
        std::cout << "\n======= [ 현재 캐릭터 정보 ] =======" << std::endl;
        std::cout << "Level : "         << player->level     << std::endl;
        std::cout << "HP    : "         << player->status[0] << " | MP : " << player->status[1] << std::endl;
        std::cout << "ATK   : "         << player->status[2] << " | DEF: " << player->status[3] << std::endl;
        std::cout << "남은 포션 - HP: " << player->hpPotion  << "개, MP: " << player->mpPotion  << "개" << std::endl;
        break;

    case 6: // Level Up!
        player->level++;
        setPotion(1, &player->hpPotion, &player->mpPotion);
        std::cout << "[SYSTEM] Level Up! 포션이 1개씩 지급됩니다!" << std::endl;
        break;

    default:
        std::cout << "[WARNING] 잘못된 입력입니다." << std::endl;
        break;
    }
    return true;
}

void InitCharacter(Character* player) {
    std::cout << "<=== 캐릭터 생성 ===>" << std::endl;

    // 1. HP / MP 입력 검사
    while (true) {
        std::cout << "HP와 MP를 입력하세요 (각 50 초과): ";
        std::cin >> player->status[0] >> player->status[1];

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "[ERROR] 숫자만 입력해주세요!" << std::endl;
            continue;
        }

        if (player->status[0] > 50 && player->status[1] > 50) break;
        std::cout << ">> 체력, 마나를 50 이하로 지정할수 없습니다.\n" << std::endl;
    }

    // 2. 공격력 / 방어력 입력 검사
    while (true) {
        std::cout << "공격력과 방어력을 입력하세요 (각 0 초과): ";
        std::cin >> player->status[2] >> player->status[3];

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "[ERROR] 숫자만 입력해주세요!" << std::endl;
            continue;
        }

        if (player->status[2] > 0 && player->status[3] > 0) break;
        std::cout << ">> 공격력, 방어력을 0 이하로 지정할수 없습니다.\n" << std::endl;
    }

    std::cout << ">> 설정이 완료되었습니다!\n" << std::endl;
}