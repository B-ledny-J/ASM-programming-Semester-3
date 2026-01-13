#include <stdio.h>
unsigned long origin;
unsigned long coded;

int main() {
	printf("--- Block Coding ---\n");
	for (;;) {
		printf("Input hex number: ");
		scanf_s("%x", &origin);
		__asm {
			mov		edx, origin
			xor eax, eax
			// mod
			mov		ebx, edx
			ror		ebx, 10
			and bl, 0x1f
			or al, bl
			shl		eax, 9
			// reg2
			mov		ebx, edx
			and bx, 0x1ff
			or ax, bx
			shl		eax, 1
			// X
			mov		ebx, edx
			ror		ebx, 9
			and bl, 0x1
			or al, bl
			shl		eax, 11
			// kop
			mov		ebx, edx
			rol		ebx, 11
			and bx, 0x7ff
			or ax, bx
			shl		eax, 6
			//reg
			mov		ebx, edx
			ror		ebx, 15
			and bl, 0x3f
			or al, bl
			//
			mov		coded, eax
		}
		printf("Coded number: %x\n", coded);
	}
	return 0;
}