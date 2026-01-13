#include <stdio.h>

char text1[] = "\"Would you tell me, please, which way I ought to go from here?\"\n"
"\"That depends a good deal on where you want to get to,\" said the Cat.\n"
"\"I don’t much care where—\" said Alice.\n"
"\"Then it doesn’t matter which way you go,\" said the Cat.\n"
"\"—so long as I get somewhere,\" Alice added as an explanation.\n"
"\"Oh, you’re sure to do that,\" said the Cat, \"if you only walk long enough.\"\n"
"\"In that direction,\" the Cat said, waving its right paw round, "
"\"lives a Hatter: and in that direction,\" waving the other paw, "
"\"lives a March Hare. Visit either you like: they’re both mad.\"\n"
"\"But I don’t want to go among mad people,\" Alice remarked.\n"
"\"Oh, you can’t help that,\" said the Cat: \"we’re all mad here. I’m mad. You’re mad.\"\n"
"\"How do you know I’m mad?\" said Alice.\n"
"\"You must be,\" said the Cat, \"or you wouldn’t have come here.\"\n";
char text2[] = "Every record has been destroyed or falsified, every book rewritten, "
"every picture has been repainted, every statue and street building "
"has been renamed, every date has been altered. And the process is continuing "
"day by day and minute by minute. History has stopped. "
"Nothing exists except an endless present in which the Party is always right.\n";
char text3[] = "At that moment, when I had the TV sound off, I was in a 382 mood; "
"I had just dialed it. So although I heard the emptiness intellectually, "
"I didn't feel it. My first reaction consisted of being grateful that we could afford a "
"Penfield mood organ. But then I realized how unhealthy it was, "
"sensing the absence of life, not just in this building but everywhere, "
"and not reacting—do you see? I guess you don't. But that used to be considered "
"a sign of mental illness; they called it 'absence of appropriate affect.' "
"So I left the TV sound off and I sat down at my mood organ and I experimented. "
"And I finally found a setting for despair. So I put it on my schedule for twice a month; "
"I think that's a reasonable amount of time to feel hopeless about everything, "
"about staying here on Earth after everybody who's smart has emigrated, don't you think?\n";
char coded_text1[1000];
char decoded_text1[1000];
char coded_text2[1000];
char decoded_text2[1000];
char coded_text3[1000];
char decoded_text3[1000];
char key = 0x13;
char wrong_key = 0x67;
char shift_key = 13;
char wrong_shift_key = 5;
int main() {
	printf("Input text:\n-------------\n%s\n-------------\n", text1);
	__asm {
		lea esi, text1
		lea edi, coded_text1
		mov bl, key
		mov cl, shift_key
		nop	// пуста команда

	ForInputText:
		mov al, [esi]
		test al, al
		je Exit
		xor al, bl
		rol al, cl
		or al, al // пуста команда
		not al
		mov[edi], al
		and al, al	// пуста команда
		inc esi
		inc edi
		jmp ForInputText
	Exit :
		mov al, 0
		mov[edi], al
	}
	printf("Coded text:\n-------------\n%s\n-------------\n", coded_text1);
	__asm {
		lea esi, coded_text1
		lea edi, decoded_text1
		mov bl, key
		mov cl, shift_key

	ForDecodedText :
		mov al, [esi]
		test al, al
		je Exit1
		not al
		or al, al	// пуста команда
		ror al, cl
		xor al, bl
		mov[edi], al
		inc esi
		inc edi
		nop // пуста команда
		jmp ForDecodedText
	Exit1 :
		mov al, 0
		mov[edi], al
	}
	printf("Decoded text:\n-------------\n%s\n-------------\n", decoded_text1);
	return 0;
}