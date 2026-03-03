#include <iostream>
//Стек, типичный набор (раздел 4.1), массив натуральных чисел
void push(int x, int* S, int* top, int len) {
	if (*top >= len-1) {return;}
	(*top)++;
	S[*top] = x;
	return;
}
int pop(int* S, int* top) {
	if (*top < 0) { return -1; }
	else
	{
		(*top)--;
		return S[*top+1];
	}
}
int output_top(int* S, int* top) {
	if (*top < 0) { return -1; }
	else
	{
		return S[*top];
	}
}
void clear(int* top) {
	*top = -1;
	return;
}
bool isempty(int* top) {
	if (*top == -1) { return true; }
	else { return false; }
}
int main()
{
	int STEK[100] = {0};
	int len = (sizeof(STEK) / sizeof(int));
	int top = -1;
	push(123, STEK, &top, len);
	push(27, STEK, &top, len);
	push(432, STEK, &top, len);
	printf("%d\n", pop(STEK, &top));
	printf("%d\n", output_top(STEK, &top));
	clear(&top);
	printf("%d\n", isempty(&top));
	return 0;
}