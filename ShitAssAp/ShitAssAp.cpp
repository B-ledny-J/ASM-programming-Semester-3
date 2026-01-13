#include <stdio.h>
char text1[] = "Mr Sherlock Holmes, who was usually very late in the mornings, \n"
"save upon those not infrequent occasions when he was up all night, \n"
"was seated at the breakfast table. I stood upon the hearth-rug and \n"
"picked up the stick which our visitor had left behind him the night \n"
"before. It was a fine, thick piece of wood, bulbous-headed, of the \n"
"sort which is known as a 'Penang lawyer'. Just under the head was a \n"
"broad silver band nearly an inch across. 'To James Mortimer, \n"
"MRCS, from his friends of the CCH', was engraved upon it, with \n"
"the date '1884'. It was just such a stick as the old-fasioned family \n"
"practitioner used to carry - dignified, solid and reassuring.\n";
char text2[] = "'Well, Watson, what do you make of it?' \n"
"Holmes was sitting with his back to me, and I had given him no \n"
"sign of my occupation. \n"
"'How did you know what I was doing? I believe you have eyes in \n"
"the back of your head.' \n"
"I have, at least, a well-polished, silver-plated coffee-pot in front \n"
"of me,' said he. 'But, tell me, Watson, what do you make of our \n"
"visitor's stick? Since we have been so unfortunate as to miss him and \n"
"have no notion of his errand, this accidental souvenir becomes of \n"
"importance. Let me hear you reconstruct the man by an examination \n"
"of it. \n";
char text3[] = "'I think,' said I, following as far as I could the methods of my \n"
"companion, 'that Mr Mortimer is a successful, elderly medical man, \n"
"well esteemed since those who know him give him this mark of their \n"
"appreciation.' \n"
"'Good!' said Holmes. 'Excellent!' \n"
"'I think also that the probability is in favour of his being a country \n"
"practitioner who does a great deal of his visiting on foot.' \n"
"'Why so?' \n";
char coded_text1[1000];
char decoded_text1[1000];
char coded_text2[1000];
char decoded_text2[1000];
char coded_text3[1000];
char decoded_text3[1000];
char key = 0x4c;
char wrong_key = 0x7c;
char shift_key = 5;
char wrong_shift_key = 3;
int main() {
	printf("Input text:\n-------------\n%s\n-------------\n", text1);
	__asm {
		lea esi, text1
		lea edi, coded_text1
		mov bl, key
		mov cl, shift_key
		ToCode :
	ForInputText:
		mov al, [esi]
		test al, al
		je Exit
		xor al, bl
		rol al, cl
		or al, al //пуста команда
		not al
		mov[edi], al
		inc esi
		inc edi
		jmp ForInputText 
	Exit :
		mov al, 0
		mov[edi], al
	}
	printf("Coded text:\n-------------\n%s\n-------------\n", coded_text1);
	__asm {
	ToDecode:
		lea esi, coded_text1
		lea edi, decoded_text1
		mov bl, key
		mov cl, shift_key
	ForDecodedText :
		mov al, [esi]
		test al, al
		je Exit1
		not al
		ror al, cl
		and al, 0xFF //пуста команда
		xor al, bl
		mov[edi], al
		inc esi
		inc edi
		jmp ForDecodedText
	Exit1 :
		mov al, 0
		mov[edi], al
	}
	printf("Decoded text:\n-------------\n%s\n-------------\n", decoded_text1);
	return 0;
}