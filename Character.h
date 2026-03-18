#pragma once

// 캐릭터 구조체 정의
struct Character {
	int status[4] = { 0, 0, 0, 0 };     // HP, MP, 공격력, 방어력
	int hpPotion  = 5;                   // HP 포션 개수
	int mpPotion  = 5;                   // MP 포션 개수
	int level	  = 1;                      // 레벨 (도전 기능 1)
};

// 필수 4번, 도전 2번
// 포션을 충전하는 함수 선언
void setPotion(int count, int* p_HPPotion, int* p_MPPotion);

// 필수 3번, 필수 4번, 도전 3번, 도전 4번
// 메뉴 로직 함수 선언
bool RunGameMenu(Character* character);

// 초기 캐릭터 설정 함수 선언
void InitCharacter(Character* character);

// RunGameMenu 함수에서 선택지에 따른 기능을 처리하는 함수 선언
int GetInput();