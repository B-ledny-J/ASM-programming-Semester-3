//+===================================================================
// File Lab_2.cpp
// Лінійна логічна програма
// Варіант 5
// Ця програма обчислює три логічні функції
//
// F1(x3,x2,x1,x0)=(2,4,6,8,12,13,14)
// F2(x3,x2,x1,x0)=(5,7,9,11,12,15)
// F3(x3,x2,x1,x0)=(1,2,12,13,14)
//
// (C) Дарчук Г.С., 2025
//-===================================================================
#include <stdio.h>
#include <iostream>
#include <iomanip>
using namespace std;
bool x3, x2, x1, x0, f1, f2, f3, f1_a, f2_a, f3_a;
int main()
{
	printf("\n\t\t(C) Дарчук Г.С., 2023");
	printf("\n\t Обчислити значення логічних функцій:");
	printf("\n\tF1(x3,x2,x1,x0)=(2,4,6,8,12,13,14)");
	printf("\n\tF2(x3,x2,x1,x0)=(5,7,9,11,12,15)");
	printf("\n\tF3(x3,x2,x1,x0)=(1,2,12,13,14)");
	for (;;)
	{
		printf("\n\t Введіть булеві змінні x3, x2, x1, x0: ");
		cin >> x3 >> x2 >> x1 >> x0;
		//=============================== C ==================================
		f1 = x2 && (!x0 || (x3 && !x1)) || !x0 && (x3 != x1);
		f2 = x0 && ((x3 != x2) || (x3 && x1)) || x3 && x2 && !(x1 || x0);
		f3 = x3 && x2 && !(x1 && x0) || !(x3 && x2) && (x1 != x0);
		//============================ Assembler =============================
		// Обчислити функцію F1 = x2 && (!x0 || (x3 && !x1)) || !x0 && (x3 != x1)
		__asm {
			// x2 && (!x0 || (x3 && !x1)) ->al
			// (x3 && !x1) -> al
			mov al, x1
			not al
			and al, x3
			// !x0 -> ah
			mov ah, x0
			not ah
			// x2 && (ah || al) -> al
			or al, ah
			and al, x2
			// !x0 && (x3 != x1) -> ah
			// (x3 != x1) -> ah
			mov ah, x1
			xor ah, x3
			// !x0 -> bl
			mov bl, x0
			not bl
			// ah && bl -> ah
			and ah, bl
			// al || ah -> f1_a
			or al, ah
			and al, 1
			mov f1_a, al
		};

		// Обчислити функцію F2 = x0 && ((x3 != x2) || (x3 && x1)) 
		// || x3 && x2 && !(x1 || x0)
		__asm {
			// x0 && ((x3 != x2) || (x3 && x1)) -> al
			// (x3 != x2) -> al
			mov al, x2
			xor al, x3
			// (x3 && x1) -> ah
			mov ah, x1
			and ah, x3
			// x0 && (al || ah) -> al
			or al, ah
			and al, x0
			// x3 && x2 && !(x1 || x0) -> ah
			// !(x1 || x0) -> ah
			mov ah, x0
			or ah, x1
			not ah
			// x3 && x2 && ah -> ah
			and ah, x2
			and ah, x3
			// al || ah -> f2_a
			or al, ah
			and al, 1
			mov f2_a, al
		};

		// Обчислити функцію F3 = x3 && x2 && !(x1 && x0) 
		// || !(x3 && x2) && (x1 != x0)
		__asm {
			// x3 && x2 && !(x1 && x0) -> al
			// !(x1 && x0) -> al
			mov al, x0
			and al, x1
			not al
			// x3 && x2 && al -> al
			and al, x2
			and al, x3
			// !(x3 && x2) && (x1 != x0) -> ah
			// !(x3 && x2) -> ah
			mov ah, x2
			and ah, x3
			not ah
			// (x1 != x0) -> bl
			mov bl, x0
			xor bl, x1
			// ah && bl -> ah
			and ah, bl
			// al || ah -> f3_a
			or al, ah
			and al, 1
			mov f3_a, al
		};

		cout << "F1( C )= " << f1 << " "
			<< "F2( C )= " << f2 << " "
			<< "F3( C )= " << f3 << endl
			<< "F1(Asm)= " << f1_a << " "
			<< "F2(Asm)= " << f2_a << " "
			<< "F3(Asm)= " << f3_a << endl;
	}
	return 0;
}