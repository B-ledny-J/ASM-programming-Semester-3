#include <stdio.h>
#include <iostream>
using namespace std;
#define TOTAL_STEPS 20 //довжина послідовності бітів
//маска визначається поліномом polynom (12, 6, 4, 1, 0)
unsigned long pattern = 0x1053; //1 0000 0101 0011
unsigned long key_galois, key_lfsr;
unsigned char next_bit;
int countOnes, countZeros;
int main() {
	cout << "--- Galois configurator ---" << endl;
	cout << "Input hex key: ";
	cin >> hex >> key_galois;
	key_lfsr = key_galois;
	countOnes = 0;
	for (int i = 1; i <= TOTAL_STEPS; i++) {
		__asm {
			mov eax, key_galois
			and eax, 0x00001FFF
			shr eax, 1
			setc next_bit
			jnc Go
			bts eax, 12
			xor eax, pattern
			inc countOnes
		Go :
			mov key_galois, eax
		}
		cout << "t=" << dec << i << "\t" << hex << (int)next_bit << "\t" << hex << (int)key_galois << endl;
	}
	countZeros = TOTAL_STEPS - countOnes;
	cout << dec << "Number of '1s': " << countOnes << endl << "Number of '0s': " << countZeros << endl;
	//--------------
	cout << "--- LFSR ---" << endl;
	countOnes = 0;
	for (int i = 1; i <= TOTAL_STEPS; i++) {
		__asm {
			mov eax, key_lfsr
			and eax, 0x00001FFF
			xor cl, cl
			bt eax, 12
			adc cl, 0
			bt eax, 6
			adc cl, 0
			bt eax, 4
			adc cl, 0
			bt eax, 1
			adc cl, 0
			bt eax, 0
			adc cl, 0
			test cl, 1
			jp Go1
			bts eax, 13
		Go1:
			shr eax, 1
			setc next_bit
			adc countOnes, 0
			mov key_lfsr, eax
		}
		cout << "t=" << dec << i << "\t" << hex << (int)next_bit << "\t" << hex << (int)key_lfsr << endl;
		}
	countZeros = TOTAL_STEPS - countOnes;
	cout << dec << "Number of '1s': " << countOnes << endl << "Number of '0s': " << countZeros << endl;
	return 0;
}