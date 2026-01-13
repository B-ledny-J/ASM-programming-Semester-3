//+===================================================================
// File Lab_1.cpp
// Лінійні програми. Арифметичні команди МП INTEL x86
// Вариант 5
// Ця програма перевіряє арифметичну тотожність
// (a^2 - b^2) = (a+b)*(a-b),
// де a = a/(N+2), b = b/(N+3), N = 5
//
// Для цього обчислюють значення лівої та правої частин цієї тотожності
// на C та на ассемблері
//
// (C) Дарчук Г.С., 2025
//-===================================================================
#include <stdio.h>
#define N 5

int a, b, a1, b1, left_c, right_c, left_a, right_a;
int err_a;


int main() {
    printf("\n\t\t(C) Дарчук Г.С., 2025\n");

    for (;;) {
        // Введення значень
        printf("\nВведіть ціле числа a та b: ");
        scanf_s("%li%li", &a, &b);

        //===================== C =====================
        a1 = a / (N + 2);
        b1 = b / (N + 3);

        // Ліва частина: (a1^2 - b1^2)
        left_c = (a1 * a1 - b1 * b1);
        // Права частина: (a1+b1)*(a1-b1)
        right_c = (a1 + b1) * (a1 - b1);

        //============================ Assembler =============================
        __asm {
            mov err_a, 0

            // a1 = a/(N+2)
            mov eax, a
            mov ebx, N
			add ebx, 2
            cdq
            idiv ebx
            mov esi, eax

            // b1 = b/(N+3)
            mov eax, b
            mov ebx, N
            add ebx, 3
            cdq
        	idiv ebx
            mov edi, eax

            // left_a = (a1*a1-b1*b1)
            mov eax, esi
            imul eax, eax
            jo Error
            mov ebx, edi
            imul ebx, ebx
            jo Error
            sub eax, ebx
            jo Error
            mov left_a, eax

            //right_a = (a1+b1)*(a1-b1)
			mov eax, esi
            add eax, edi
            jo Error
            mov ebx, esi
            sub ebx, edi
            jo Error
            imul eax, ebx
            jo Error
            mov right_a, eax

            jmp Exit

            Error:
            mov err_a, 1

            Exit:
        }
        //================= Вивід результатів =================
    	printf("C: %li\t%li", left_c, right_c);
        
        if (err_a) printf("\n***(ASM)*** Помилка у виразі\n");
        else printf("\nAsm: %li\t%li\n\n", left_a, right_a);
    }
    return 0;
}